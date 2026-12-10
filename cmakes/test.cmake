# helper macros for test targets
#
# addTest(<name> <source-files> [<dependency-lib>...])
#
# Creates a GoogleTest executable, links it with the provided dependencies
# (for example your library target), adds the project include directory so
# that headers can be referenced as <Core/header.h>, and registers the
# target with gtest_discover_tests for integration with IDE test explorers.
#
# The signature mirrors the way CMake handles lists: any arguments after the
# source list are treated as dependency libraries.  Example usage:
#
# # file paths are relative to the CMakeLists.txt where addTest is
# # invoked.  If your sources live in subdirectories, include that part
# # of the path (e.g. "Scripting/ScriptManagerTest.cpp").  Quotes are not
# # required unless you need to group multiple files with a semicolon or
# # there are spaces in the path.
# addTest(MachiUiTests
# Scripting/ScriptManagerTest.cpp
# MachiUi
# )
#
# When multiple dependency libraries are needed simply separate them with
# spaces.  They will be passed through to target_link_libraries.

function(addTest targetName sources engineObject)
    # sources may be a semicolon‑separated list; preserve it as-is.
    add_executable(${targetName} ${sources})

    message("ADD TEST : ${targetName} ${sources} engine ${engineObject} args ${ARGN}")

    # link with gtest and any additional libraries passed after the sources
    target_link_libraries(${targetName} PRIVATE GTest::gtest_main GTest::gmock ${engineObject} ${ARGN})

    # target_link_libraries(${targetName} PRIVATE GTest::gtest_main ${ARGN})
    # ensure tests can #include <Core/...> etc. by pointing to project Source
    target_include_directories(${targetName} PRIVATE
        ${PROJECT_SOURCE_DIR}/Source
    )

    # register with GoogleTest so that IDE explorers pick it up
    include(GoogleTest)
    gtest_discover_tests(${targetName}
        WORKING_DIRECTORY ${PROJECT_SOURCE_DIR}
    )
endfunction()

# test statement
if(DEFINED CMAKE_SCRIPT_MODE_FILE)
    message("include ${CMAKE_CURRENT_LIST_DIR}/module.cmake")
    include(${CMAKE_CURRENT_LIST_DIR}/module.cmake)
endif()

# ###########################################################
#[[

    Create Mock Modules
    TargetName 
#]]
# ###########################################################
function(machi_add_test_module)
    set(optionalArgs OPTIONAL)
    set(oneValueArgs ModuleName)
    set(multiValueArgs
        # SOURCES
        REPLACE_SOURCES
        EXCLUDE_SOURCES
        REPLACE_MODULES
        EXCLUDE_MODULES
        DEFINES
    )
    cmake_parse_arguments(PARSE_ARGV 0 "ARG"
        "${optionalArgs}"
        "${oneValueArgs}"
        "${multiValueArgs}")

    if(NOT ARG_ModuleName)
        message(FATAL_ERROR "Module Name is required.")
    endif()

    has_module(EXISTS ARG_ModuleName)

    if(NOT EXISTS)
        message(FATAL_ERROR "Module isn't exists")
    endif()

endfunction()

# this is for testing
if(DEFINED CMAKE_SCRIPT_MODE_FILE)
    machi_add_test(TargetName "target1" SOURCES "a.cpp;b.cpp" REPLACE_SOURCES "c.cpp")
endif()
