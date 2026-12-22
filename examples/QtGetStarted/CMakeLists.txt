cmake_minimum_required(VERSION 3.20)
project(QtGetStarted LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

find_package(Qt6 QUIET COMPONENTS Core)
if (Qt6_FOUND)
    set(THINGBOOT_QT_PACKAGE Qt6)
else ()
    find_package(Qt5 REQUIRED COMPONENTS Core)
    set(THINGBOOT_QT_PACKAGE Qt5)
endif ()

if (NOT TARGET thingboot_device)
    if (EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/../../CMakeLists.txt")
        add_subdirectory(${CMAKE_CURRENT_SOURCE_DIR}/../..
            ${CMAKE_BINARY_DIR}/thingboot-sdk)
    else ()
        file(GLOB_RECURSE THINGBOOT_LIB
            "${CMAKE_CURRENT_SOURCE_DIR}/../../lib/*/thingboot_device.lib"
            "${CMAKE_CURRENT_SOURCE_DIR}/../../lib/*/libthingboot_device.a")
        if (NOT THINGBOOT_LIB)
            message(FATAL_ERROR "thingboot_device 预编译库未找到（lib/<os>-<arch>/）")
        endif ()
        list(GET THINGBOOT_LIB 0 THINGBOOT_LIB)
        message(STATUS "using prebuilt thingboot_device: ${THINGBOOT_LIB}")
        add_library(thingboot_device STATIC IMPORTED)
        set_target_properties(thingboot_device PROPERTIES
            IMPORTED_LOCATION "${THINGBOOT_LIB}"
            INTERFACE_INCLUDE_DIRECTORIES "${CMAKE_CURRENT_SOURCE_DIR}/../../include"
        )
        if (WIN32)
            target_link_libraries(thingboot_device INTERFACE ws2_32 advapi32 bcrypt)
            if (MSVC)
                target_compile_options(thingboot_device INTERFACE /utf-8)
            elseif (MINGW)
                target_link_options(thingboot_device INTERFACE -static -static-libgcc -static-libstdc++)
            endif ()
        endif ()
    endif ()
endif ()

add_executable(qt_get_started main.cpp)
target_link_libraries(qt_get_started PRIVATE thingboot_device ${THINGBOOT_QT_PACKAGE}::Core)
if (WIN32)
    add_custom_command(TARGET qt_get_started POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
        $<TARGET_FILE:${THINGBOOT_QT_PACKAGE}::Core>
        $<TARGET_FILE_DIR:qt_get_started>)
endif ()
