if(DEFINED CMAKE_SCRIPT_MODE_FILE)
    # message(STATUS "ScriptMode")
    include("${CMAKE_CURRENT_LIST_DIR}/machi_definitions.cmake")
endif()

set(MACHI_MODULE_PREFIX "MACHI_MODULE")
set(MACHI_MODULES_KEY "MACHI_MODULES")

# ##################################################################################################
function(set_module_property MODULE KEY)
    set_property(GLOBAL PROPERTY ${MACHI_MODULE_PREFIX}_${MODULE}_${KEY} ${ARGN})
    set_property(GLOBAL APPEND PROPERTY ${MACHI_MODULE_PREFIX}_${MODULE}_KEYS "${KEY}")
endfunction()

function(has_module OUTPUT MODULE)
    get_property(MODULES GLOBAL PROPERTY "${MACHI_MODULES_KEY}")

    if("${MODULE}" IN_LIST MODULES)
        set(${OUTPUT}
            TRUE
            PARENT_SCOPE
        )
    else()
        set(${OUTPUT}
            FALSE
            PARENT_SCOPE
        )
    endif()
endfunction()

function(get_module_property OUTPUT MODULE KEY)
    get_property(VALUE GLOBAL PROPERTY ${MACHI_MODULE_PREFIX}_${MODULE}_${KEY})
    set(${OUTPUT}
        ${VALUE}
        PARENT_SCOPE
    )
endfunction()

function(get_module_keys OUTPUT MODULE)
    get_property(VALUE GLOBAL PROPERTY ${MACHI_MODULE_PREFIX}_${MODULE}_KEYS)
    set(OUTPUT
        ${VALUE}
        PARENT_SCOPE
    )
endfunction()

# ##################################################################################################
function(register_module MODULE)
    get_property(MODULES GLOBAL PROPERTY ${MACHI_MODULES_KEY})

    if(${MODULE} IN_LIST MODULES)
        message(FATAL_ERROR "Module ${MODULE} is already registered.")
    endif()

    set_property(GLOBAL APPEND PROPERTY ${MACHI_MODULES_KEY} ${MODULE})
endfunction()

# ##################################################################################################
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
# ##################################################################################################
function(machi_add_module)
    set(OptionalArgs)
    set(oneValueArgs TARGET_NAME)
    set(multiValueArgs SOURCES MODULES EXCLUDE_MODULES DEFINES)

    # machi_resolve_name()
    cmake_parse_arguments(
        PARSE_ARGV 0 "ARG" "${OptionalArgs}" "${oneValueArgs}" "${multiValueArgs}"
    )

    if(NOT ARG_TARGET_NAME)
        message(FATAL_ERROR "TARGET_NAME is required")
    endif()

    register_module(${ARG_TARGET_NAME})

    foreach(KEY IN LISTS multiValueArgs OptionalArgs)
        message("${KEY} ${ARG_${KEY}}")
        set_module_property(${ARG_TARGET_NAME} "${KEY}" ${ARG_${KEY}})

        # set_property(GLOBAL PROPERTY "MACHI_MODULE_${${PREFIX}_TARGET_NAME}_${KEY}"
        # "${${PREFIX}_${KEY}}")
    endforeach()

    set_module_property(${ARG_TARGET_NAME} "DIRECTORY" "${CMAKE_CURRENT_SOURCE_DIR}")

    # set_property(GLOBAL PROPERTY "MACHI_MODULE_${${PREFIX}_TARGET_NAME}_DIRECTORY"
    # "${CMAKE_CURRENT_SOURCE_DIR}")
endfunction()

# ##################################################################################################
#[[

    Visualize the information of a module
    machi_get_module_info(
        MODULE_NAME <module_name>
    )

    MODULE_NAME : name of the module to get info about
]]
# ##################################################################################################
function(machi_get_module_info MODULE_NAME)
    get_property(MODULES GLOBAL PROPERTY MACHI_MODULES)

    if(NOT ${MODULE_NAME} IN_LIST MODULES)
        message(FATAL_ERROR "Module ${MODULE_NAME} is not defined")
    endif()

    get_module_property(VALUE "${MODULE_NAME}" KEYS)
    message(STATUS "${MODULE_NAME}'s PROPERTIES")

    foreach(KEY IN LISTS VALUE)
        get_module_property(VALUE ${MODULE_NAME} ${KEY})
        message("${KEY} = ${VALUE}")
    endforeach()

    message(STATUS "")
endfunction()

if(DEFINED CMAKE_SCRIPT_MODE_FILE AND CMAKE_SCRIPT_MODE_FILE STREQUAL CMAKE_CURRENT_LIST_FILE)
    message(STATUS "Machi Test Start")
    machi_add_module(
        TARGET_NAME "target1"
        SOURCES a.cpp b.cpp
        MODULES module1 module2
        EXCLUDE_MODULES "module3"
        DEFINES DEFINE1 DEFINE2
    )
    message(STATUS "Machi get Modules info")
    machi_get_module_info("target1")
endif()
