if(DEFINED CMAKE_SCRIPT_MODE_FILE)
    message(STATUS "ScriptMode")
    include("${CMAKE_CURRENT_LIST_DIR}/machi_definitions.cmake")
endif()

#[[
    Resolve Module name,
    
#]]
# function(machi_resolve_module_names)
# "MACHI_MODULE_${${PREFIX}_TARGET_NAME}_DIRECTORY"
# machi_resolve_name()
# endfunction()

#[[
this is not build and configure exact Libraries and Executables,s
function make collection for bulid
when Developer explicitly call machi_build() in CMakeLists.txt

    machi_add_module(
        TARGET_NAME <target_name>
        SOURCES <source1>;<source2>;...
        MODULES <module1>;<module2>;...
        EXCLUDE_MODULES <module3>;<module4>;...
        DEFINES <define1>;<define2>;...
    )


    TARGET_NAME : name of the target to build
    SOURCES : list of source files to build
    MODULES : list of modules to build
    EXCLUDE_MODULES : list of modules to exclude from build
    DEFINES : list of preprocessor defines to use when building
]]
function(machi_add_module)
    set(PREFIX "MACHI_MODULE")
    set(OptionalArgs)
    set(oneValueArgs
        TARGET_NAME
    )
    set(multiValueArgs
        SOURCES
        MODULES
        EXCLUDE_MODULES
        DEFINES
    )

    # machi_resolve_name()
    cmake_parse_arguments(PARSE_ARGV 0 "${PREFIX}"
        "${OptionalArgs}"
        "${oneValueArgs}"
        "${multiValueArgs}"
    )

    if(NOT ${PREFIX}_TARGET_NAME)
        message(FATAL_ERROR "TARGET_NAME is required")
    endif()

    get_property(MODULES GLOBAL PROPERTY MACHI_MODULES)

    if(${PREFIX}_TARGET_NAME IN_LIST MODULES)
        message(FATAL_ERROR "Module ${${PREFIX}_TARGET_NAME} is already defined")
    endif()

    # set Module vars
    set_property(GLOBAL APPEND PROPERTY MACHI_MODULES ${${PREFIX}_TARGET_NAME})

    foreach(KEY IN LISTS multiValueArgs OptionalArgs)
        set_property(GLOBAL PROPERTY "MACHI_MODULE_${${PREFIX}_TARGET_NAME}_${KEY}" "${${PREFIX}_${KEY}}")
    endforeach()

    set_property(GLOBAL PROPERTY "MACHI_MODULE_${${PREFIX}_TARGET_NAME}_DIRECTORY" "${CMAKE_CURRENT_SOURCE_DIR}")
endfunction()

#[[

    Visualize the information of a module
    machi_get_module_info(
        MODULE_NAME <module_name>
    )

    MODULE_NAME : name of the module to get info about
]]
function(machi_get_module_info MODULE_NAME)
    get_property(MODULES GLOBAL PROPERTY MACHI_MODULES)

    if(NOT ${MODULE_NAME} IN_LIST MODULES)
        message(FATAL_ERROR "Module ${MODULE_NAME} is not defined")
    endif()

    message("Module ${MODULE_NAME} info:")

    foreach(KEY IN LISTS multiValueArgs OptionalArgs)
        get_property(VALUE GLOBAL PROPERTY "MACHI_MODULE_${MODULE_NAME}_${KEY}")
        message("${KEY}: ${VALUE}")
    endforeach()

    get_property(DIRECTORY GLOBAL PROPERTY "MACHI_MODULE_${MODULE_NAME}_DIRECTORY")
    message("DIRECTORY: ${DIRECTORY}")
endfunction()

if(DEFINED CMAKE_SCRIPT_MODE_FILE)
    message(STATUS "Machi Test Start")
    machi_add_module(TARGET_NAME "target1" SOURCES "a.cpp;b.cpp" MODULES "module1;module2" EXCLUDE_MODULES "module3" DEFINES "DEFINE1;DEFINE2")
    message(STATUS "Machi get Modules info")
    machi_get_module_info("target1")
endif()