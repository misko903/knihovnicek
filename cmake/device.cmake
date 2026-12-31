# PocketBook build (toolchain: SDK-B288/share/cmake/arm_conf.cmake after SDK-B288/bin/update_path.sh).
# For the readers with RK3566: cmake/rk3566.cmake and -DPB_SDK=<SDK-B288>.
if(KN_PLATFORM STREQUAL "rk3566")
    include(cmake/rk3566_stubs.cmake)
    set(PB_SYSROOT ${STUBS})
    set(CMAKE_SKIP_RPATH ON)  # no paths of the building computer in the program
    # only these headers; the rest of the sysroot belongs to another libc
    foreach(header inkview.h hwconfig.h)
        configure_file(${PB_SDK}/usr/arm-obreey-linux-gnueabi/sysroot/usr/local/include/${header}
            ${STUBS}/usr/local/include/${header} COPYONLY)
    endforeach()
    file(COPY ${PB_SDK}/usr/arm-obreey-linux-gnueabi/sysroot/usr/include/curl
        ${PB_SDK}/usr/arm-obreey-linux-gnueabi/sysroot/usr/include/zlib.h
        ${PB_SDK}/usr/arm-obreey-linux-gnueabi/sysroot/usr/include/zconf.h DESTINATION ${STUBS}/usr/include)
else()
    set(PB_SYSROOT ${CMAKE_FIND_ROOT_PATH})
endif()

function(kn_app name main)
    add_executable(${name} ${main}
        ${CMAKE_SOURCE_DIR}/src/ui/fsutil.cpp
        ${CMAKE_SOURCE_DIR}/src/net/http.cpp
        ${CMAKE_SOURCE_DIR}/src/net/palm_client.cpp
        ${CMAKE_SOURCE_DIR}/src/net/katalog_client.cpp
        ${CMAKE_SOURCE_DIR}/src/net/libraries_client.cpp)
    set_target_properties(${name} PROPERTIES SUFFIX ".app")
    target_include_directories(${name} PRIVATE
        ${CMAKE_SOURCE_DIR}/src/net ${CMAKE_SOURCE_DIR}/src/ui
        ${PB_SYSROOT}/usr/local/include ${PB_SYSROOT}/usr/include ${FREETYPE_INCLUDE_DIRS})
    target_compile_definitions(${name} PRIVATE KN_VERSION="${KN_VERSION}")
    target_link_directories(${name} PRIVATE ${PB_LINK_DIRECTORIES})
    target_link_libraries(${name} PRIVATE kcore inkview curl pthread dl)
endfunction()

if(NOT KN_PLATFORM STREQUAL "rk3566")  # the probe needs more functions than the stubs have
    kn_app(probe ${CMAKE_SOURCE_DIR}/src/ui/probe_main.cpp)
endif()
if(EXISTS ${CMAKE_SOURCE_DIR}/src/ui/main.cpp)
    kn_app(knihovnicek ${CMAKE_SOURCE_DIR}/src/ui/main.cpp)
    target_sources(knihovnicek PRIVATE ${CMAKE_SOURCE_DIR}/src/ui/app.cpp
        ${CMAKE_SOURCE_DIR}/src/ui/app_screens.cpp
        ${CMAKE_SOURCE_DIR}/src/ui/app_loans.cpp
        ${CMAKE_SOURCE_DIR}/src/ui/app_update.cpp
        ${CMAKE_SOURCE_DIR}/src/ui/app_catalog.cpp
        ${CMAKE_SOURCE_DIR}/src/ui/app_borrow.cpp
        ${CMAKE_SOURCE_DIR}/src/ui/dark.cpp
        ${CMAKE_SOURCE_DIR}/src/ui/icons.cpp
        ${CMAKE_SOURCE_DIR}/src/ui/cacert.cpp)
    set_source_files_properties(${CMAKE_SOURCE_DIR}/src/ui/cacert.cpp PROPERTIES
        COMPILE_DEFINITIONS "KN_CACERT_FILE=\"${CMAKE_SOURCE_DIR}/assets/cacert.pem\""
        OBJECT_DEPENDS ${CMAKE_SOURCE_DIR}/assets/cacert.pem)
endif()
