cmake_minimum_required(VERSION 3.21)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
if ("${CMAKE_SYSTEM_NAME}" STREQUAL "iOS" OR IOS)
    set(CMAKE_OSX_ARCHITECTURES "arm64")
else()
    set(CMAKE_OSX_ARCHITECTURES "arm64;x86_64")
endif()
set(CMAKE_CXX_VISIBILITY_PRESET hidden)

project(Milestone_Percentage_Flashes VERSION 1.0.0)

file(GLOB_RECURSE SOURCES CONFIGURE_DEPENDS src/*.cpp)

add_library(${PROJECT_NAME} SHARED ${SOURCES})

if (NOT DEFINED ENV{GEODE_SDK})
    message(FATAL_ERROR "Unable to find Geode SDK! Please define GEODE_SDK environment variable to point to Geode")
else()
    message(STATUS "Found Geode: $ENV{GEODE_SDK}")
endif()

# Pin bindings to the local clone (../geode-bindings) instead of the CPM fetch
# of bindings main — main drifts and can break against the SDK checkout. Keep
# the clone at the commit the installed Geode loader was built with (shown in
# the loader's log header). Override with GEODE_BINDINGS_REPO_PATH (env or -D).
# Codegen must be built from that same commit: prebuilt codegen releases can
# emit a source layout the pinned bindings' CMake doesn't compile.
set(SKIP_BUILDING_CODEGEN OFF)
if (NOT DEFINED ENV{GEODE_BINDINGS_REPO_PATH} AND NOT GEODE_BINDINGS_REPO_PATH)
    set(PINNED_BINDINGS "${CMAKE_CURRENT_SOURCE_DIR}/../geode-bindings")
    if (EXISTS "${PINNED_BINDINGS}/CMakeLists.txt")
        set(GEODE_BINDINGS_REPO_PATH "${PINNED_BINDINGS}")
        message(STATUS "Using pinned bindings: ${GEODE_BINDINGS_REPO_PATH}")
    else()
        message(WARNING "Pinned bindings clone not found at ${PINNED_BINDINGS}; "
            "falling back to CPM fetch of bindings main, which may not match the SDK")
    endif()
endif()

add_subdirectory($ENV{GEODE_SDK} ${CMAKE_CURRENT_BINARY_DIR}/geode)

setup_geode_mod(${PROJECT_NAME})
