cmake_minimum_required(VERSION 3.24)

project(OTWINRe VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)

include(CTest)

add_library(otwinreconstructed_notes OBJECT
    src/otwin/reconstructed/app/crt_allocation.cpp
    src/otwin/reconstructed/app/crt_locale.cpp
    src/otwin/reconstructed/app/crt_termination.cpp
    src/otwin/reconstructed/app/import_thunks.cpp
    src/otwin/reconstructed/app/runtime_audio.cpp
    src/otwin/reconstructed/audio/mci_audio.cpp
    src/otwin/reconstructed/graphics/positioned_bitmap.cpp
    src/otwin/reconstructed/graphics/raw_indexed_bitmap.cpp
    src/otwin/reconstructed/graphics/sprite_blitter.cpp
    src/otwin/reconstructed/graphics/window_helpers.cpp
    src/otwin/reconstructed/hunt/hunt_dialog.cpp
    src/otwin/reconstructed/hunt/hunt_sprites.cpp
    src/otwin/reconstructed/river/rafting_audio.cpp
    src/otwin/reconstructed/river/river_crossing_graphics.cpp
    src/otwin/reconstructed/trail/small_state_helpers.cpp
    src/otwin/reconstructed/trail/trail_map_display.cpp
)

target_compile_features(otwinreconstructed_notes PRIVATE cxx_std_20)

if(MSVC)
    target_compile_options(otwinreconstructed_notes PRIVATE /W4 /permissive- /EHsc)
else()
    target_compile_options(otwinreconstructed_notes PRIVATE -Wall -Wextra -Wpedantic)
endif()

add_library(otwincore
    src/otwin/probe.cpp
)

target_include_directories(otwincore
    PUBLIC
        ${PROJECT_SOURCE_DIR}/include
)

target_compile_features(otwincore PUBLIC cxx_std_20)

if(MSVC)
    target_compile_options(otwincore PRIVATE /W4 /permissive- /EHsc)
else()
    target_compile_options(otwincore PRIVATE -Wall -Wextra -Wpedantic)
endif()

add_executable(otprobe
    tools/otprobe/main.cpp
)

target_link_libraries(otprobe PRIVATE otwincore)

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
