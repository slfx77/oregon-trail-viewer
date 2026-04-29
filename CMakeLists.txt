cmake_minimum_required(VERSION 3.24)

project(OTWINRe VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)

include(CTest)

# Recovered Oregon Trail source lives under src/otwin/<subsystem>/ as
# match-candidate C++ (32-bit MSVC only; compiled by tools/otmatch/) and
# *_notes.cpp javadoc-style documentation. Neither is built by this CMake
# project — see tools/otmatch/build-match-candidates.ps1 for the matching
# pipeline.

add_executable(otprobe
    tools/otprobe/main.cpp
    tools/otprobe/probe.cpp
)

target_include_directories(otprobe PRIVATE tools/otprobe)

if(MSVC)
    target_compile_options(otprobe PRIVATE /W4 /permissive- /EHsc)
else()
    target_compile_options(otprobe PRIVATE -Wall -Wextra -Wpedantic)
endif()

add_executable(otresdump
    tools/otresdump/main.cpp
    tools/otresdump/raw_resource_dump.cpp
)

target_include_directories(otresdump PRIVATE tools/otresdump)

if(MSVC)
    target_compile_options(otresdump PRIVATE /W4 /permissive- /EHsc)
else()
    target_compile_options(otresdump PRIVATE -Wall -Wextra -Wpedantic)
endif()

add_executable(otdialogdump
    tools/otdialogdump/main.cpp
)

if(MSVC)
    target_compile_options(otdialogdump PRIVATE /W4 /permissive- /EHsc)
else()
    target_compile_options(otdialogdump PRIVATE -Wall -Wextra -Wpedantic)
endif()

add_executable(otroutedump
    tools/otroutedump/main.cpp
)

if(MSVC)
    target_compile_options(otroutedump PRIVATE /W4 /permissive- /EHsc)
else()
    target_compile_options(otroutedump PRIVATE -Wall -Wextra -Wpedantic)
endif()

add_executable(otassetdump
    tools/otassetdump/main.cpp
)

if(MSVC)
    target_compile_options(otassetdump PRIVATE /W4 /permissive- /EHsc)
else()
    target_compile_options(otassetdump PRIVATE -Wall -Wextra -Wpedantic)
endif()

if(BUILD_TESTING)
    add_test(NAME otprobe_help COMMAND otprobe --help)
endif()
