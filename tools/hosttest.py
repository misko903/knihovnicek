"""Build and run the host unit tests without CMake (local use).

Usage: python tools/hosttest.py   (compiler: $CXX / $CC, default `python -m ziglang c++` / `cc`)
"""
import glob, os, shlex, subprocess, sys

root = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
os.chdir(root)
zig = [sys.executable, "-m", "ziglang"]
cxx = shlex.split(os.environ["CXX"]) if "CXX" in os.environ else zig + ["c++"]
cc = shlex.split(os.environ["CC"]) if "CC" in os.environ else zig + ["cc"]
out = os.path.join("build-host")
os.makedirs(out, exist_ok=True)
objs = []
miniz = ["-DMINIZ_NO_DEFLATE_APIS", "-DMINIZ_NO_ZLIB_COMPATIBLE_NAMES"]  # as in src/core/CMakeLists.txt
for src in ["third_party/cjson/cJSON.c", "third_party/monocypher/monocypher.c",
            "third_party/monocypher/monocypher-ed25519.c", "third_party/miniz/miniz.c",
            "third_party/miniz/miniz_tinfl.c", "third_party/miniz/miniz_zip.c"]:
    cobj = os.path.join(out, os.path.basename(src)[:-2] + ".o")
    subprocess.check_call(cc + miniz + ["-c", "-O1", src, "-o", cobj])
    objs.append(cobj)
srcs = glob.glob("src/core/*.cpp") + glob.glob("tests/*.cpp")
srcs += ["src/net/katalog_client.cpp", "src/net/palm_client.cpp", "src/net/libraries_client.cpp"]  # over tests/fake_http.cpp
exe = os.path.join(out, "ktests.exe" if os.name == "nt" else "ktests")
subprocess.check_call(cxx + miniz + ["-std=c++14", "-Wall", "-Wextra", "-O1", "-Isrc/core", "-Isrc/net", "-Ithird_party/cjson",
                             "-Ithird_party/monocypher", "-Ithird_party/miniz"]
                      + srcs + objs + ["-o", exe])
sys.exit(subprocess.call([exe]))
