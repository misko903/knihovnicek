file(GLOB KCORE_SOURCES ${CMAKE_CURRENT_SOURCE_DIR}/*.cpp)
set(KCORE_MONOCYPHER ${CMAKE_SOURCE_DIR}/third_party/monocypher)
add_library(kcore STATIC ${KCORE_SOURCES} ${CMAKE_SOURCE_DIR}/third_party/cjson/cJSON.c
    ${KCORE_MONOCYPHER}/monocypher.c ${KCORE_MONOCYPHER}/monocypher-ed25519.c)
target_include_directories(kcore PUBLIC ${CMAKE_CURRENT_SOURCE_DIR} ${CMAKE_SOURCE_DIR}/third_party/cjson)
target_include_directories(kcore PRIVATE ${KCORE_MONOCYPHER})
if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    target_compile_options(kcore PRIVATE $<$<COMPILE_LANGUAGE:CXX>:-Wall -Wextra>)
endif()
