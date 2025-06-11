# Lots of love to this beautiful website:
# https://cliutils.gitlab.io/modern-cmake
#
# Also it was tempting to just glob things, but that is not recommended. See:
# https://stackoverflow.com/a/65191951
#
# However, with CONFIGURE_DEPENDS it's sort-of possible to use globbing without
# worrying about rerunning cmake. See:
# https://stackoverflow.com/a/3201211
#
# NOTE: Don't use CMAKE_SOURCE_DIR, use PROJECT_SOURCE_DIR instead. See:
# https://lesleylai.info/en/cmake_src_directory/

cmake_minimum_required(VERSION 3.25...4.0)

project(
    imperial-armv8
    VERSION 1.0.0
    DESCRIPTION "Our Imperial computing ARMv8 first-year project."
    LANGUAGES C
)

SET(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -save-temps=obj")
SET(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -save-temps=obj")

# Set standards and things
# See: https://matgomes.com/setting-cpp-standard-cmake/
set(CMAKE_C_STANDARD 23) # C standard
set(CMAKE_C_STANDARD_REQUIRED ON) # Force using the standard
set(CMAKE_C_EXTENSIONS OFF) # No gnu extensions
set(CMAKE_EXPORT_COMPILE_COMMANDS ON) # Generate `compile_commands.json`
set(CMAKE_EXECUTABLE_ENABLE_EXPORTS ON) # Allow exports from executables

# Compiler settings/flags
#
# NOTE: Since `AppleClang` is apple's clang, but is essentially the same as
# `Clang`, we can use the same flags for both. So, we use `MATCHES` instead
# of `STREQUAL` to check for both `Clang` and `AppleClang`.
if(${CMAKE_C_COMPILER_ID} MATCHES "Clang")
    #If Clang is too old, we error.
    if(CMAKE_C_COMPILER_VERSION VERSION_LESS 16.0)
        message(FATAL_ERROR "Clang version 16.0 or higher is required.")
    endif()

    add_compile_options(
        -Wall
        -Wpedantic
        -Wextra
        # -Werror
        -O0
    )
elseif(${CMAKE_C_COMPILER_ID} STREQUAL "GNU")
    # If GCC is too old, we error.
    if(CMAKE_C_COMPILER_VERSION VERSION_LESS 14.0)
        message(FATAL_ERROR "GCC version 14.0 or higher is required.")
    endif()

    add_compile_options(
        -Wall
        -Wpedantic
        -Wextra
        # -Werror
        -O0
    )
else()
    message(
        FATAL_ERROR
        "Unsupported compiler: ${CMAKE_C_COMPILER_ID}. Only
    Clang and GCC are supported."
    )
endif()

##############################
# FILE DEFINITIONS/LOCATIONS #
##############################

# NOTE: We use `CONFIGURE_DEPENDS` to ensure that CMake will re-build the
# build-system if the files change. See:
# https://cmake.org/cmake/help/latest/command/file.html#filesystem

## LIBRARIES ##

file(
    GLOB_RECURSE COMMON_SOURCES
    CONFIGURE_DEPENDS
    "${PROJECT_SOURCE_DIR}/src/common/include/common/*.h"
    "${PROJECT_SOURCE_DIR}/src/common/*.c"
)

file(GLOB COMMON_INCLUDE_DIRS "${PROJECT_SOURCE_DIR}/src/common/include")

## BINARIES ##

file(
    GLOB_RECURSE EMULATE_SOURCES
    CONFIGURE_DEPENDS
    "${PROJECT_SOURCE_DIR}/src/emulate/include/emulate/*.h"
    "${PROJECT_SOURCE_DIR}/src/emulate/*.c"
)

file(GLOB EMULATE_INCLUDE_DIRS "${PROJECT_SOURCE_DIR}/src/emulate/include")

file(
    GLOB_RECURSE ASSEMBLE_SOURCES
    CONFIGURE_DEPENDS
    "${PROJECT_SOURCE_DIR}/src/assemble/include/assemble/*.h"
    "${PROJECT_SOURCE_DIR}/src/assemble/*.c"
)

file(GLOB ASSEMBLE_INCLUDE_DIRS "${PROJECT_SOURCE_DIR}/src/assemble/include")

## TESTS ##

file(
    GLOB_RECURSE EMULATE_TEST_SOURCES
    CONFIGURE_DEPENDS
    "${PROJECT_SOURCE_DIR}/test/emulate/*.c"
)

#############
# LIBRARIES #
#############

## COMMON ##

add_library(common OBJECT ${COMMON_SOURCES})
target_include_directories(common PUBLIC ${COMMON_INCLUDE_DIRS})

## EMULATE (for testing) ##

add_library(emulate_lib ${EMULATE_SOURCES})
target_include_directories(emulate_lib PUBLIC ${EMULATE_INCLUDE_DIRS})
target_link_libraries(emulate_lib PUBLIC common)

## ASSEMBLE (for testing) ##

add_executable(assemble_lib ${ASSEMBLE_SOURCES})
target_include_directories(assemble_lib PUBLIC ${ASSEMBLE_INCLUDE_DIRS})
target_link_libraries(assemble_lib PUBLIC common)

############
# BINARIES #
############

## EMULATE ##

add_executable(emulate ${EMULATE_SOURCES})
target_include_directories(emulate PUBLIC ${EMULATE_INCLUDE_DIRS})
target_link_libraries(emulate PUBLIC common)

## ASSEMBLE ##

add_executable(assemble ${ASSEMBLE_SOURCES})
target_include_directories(assemble PUBLIC ${ASSEMBLE_INCLUDE_DIRS})
target_link_libraries(assemble PUBLIC common)

#########
# TESTS #
#########

# Enable testing
include(CTest)
enable_testing()

# Add unity library
add_subdirectory(${PROJECT_SOURCE_DIR}/vendor/Unity)

# Add tests
add_subdirectory(${PROJECT_SOURCE_DIR}/test/emulate)
add_subdirectory(${PROJECT_SOURCE_DIR}/test/assemble)
add_subdirectory(${PROJECT_SOURCE_DIR}/test/common)
