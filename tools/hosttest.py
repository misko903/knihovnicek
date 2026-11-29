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
cobj = os.path.join(out, "cJSON.o")
subprocess.check_call(cc + ["-c", "-O1", "third_party/cjson/cJSON.c", "-o", cobj])
objs.append(cobj)
srcs = glob.glob("src/core/*.cpp") + glob.glob("tests/*.cpp")
exe = os.path.join(out, "ktests.exe" if os.name == "nt" else "ktests")
subprocess.check_call(cxx + ["-std=c++14", "-Wall", "-Wextra", "-O1", "-Isrc/core", "-Ithird_party/cjson"]
                      + srcs + objs + ["-o", exe])
sys.exit(subprocess.call([exe]))
