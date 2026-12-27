file(GLOB KCORE_SOURCES ${CMAKE_CURRENT_SOURCE_DIR}/*.cpp)
set(KCORE_MONOCYPHER ${CMAKE_SOURCE_DIR}/third_party/monocypher)
set(KCORE_MINIZ ${CMAKE_SOURCE_DIR}/third_party/miniz)
add_library(kcore STATIC ${KCORE_SOURCES} ${CMAKE_SOURCE_DIR}/third_party/cjson/cJSON.c
    ${KCORE_MONOCYPHER}/monocypher.c ${KCORE_MONOCYPHER}/monocypher-ed25519.c
    ${KCORE_MINIZ}/miniz.c ${KCORE_MINIZ}/miniz_tinfl.c ${KCORE_MINIZ}/miniz_zip.c)
target_include_directories(kcore PUBLIC ${CMAKE_CURRENT_SOURCE_DIR} ${CMAKE_SOURCE_DIR}/third_party/cjson)
target_include_directories(kcore PRIVATE ${KCORE_MONOCYPHER} ${KCORE_MINIZ})
# only unpacking is needed, and curl brings the real zlib with the same names
target_compile_definitions(kcore PRIVATE MINIZ_NO_DEFLATE_APIS MINIZ_NO_ZLIB_COMPATIBLE_NAMES)
if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    target_compile_options(kcore PRIVATE $<$<COMPILE_LANGUAGE:CXX>:-Wall -Wextra>)
endif()
if(KN_PLATFORM STREQUAL "rk3566")
    target_compile_definitions(kcore PUBLIC KN_RK3566)
endif()
