set(MACHI_MODULE_PREFIX "MACHI_MODULE")
set(MACHI_MODULES_KEY "MACHI_MODULES")

#[[
    It build Name Variable,

    ]] #
function(machi_resolve_name OUTPUT)
    string(JOIN "_" KEY ${ARGN})
    set(${OUTPUT} "${KEY}" PARENT_SCOPE)
    message("${KEY}")
endfunction()

if(DEFINED CMAKE_SCRIPT_MODE_FILE)
    set(QUICK "test")
    machi_resolve_name(NAME ${MACHI_MODULE_PREFIX} QUICK)
    # message("")
    # set(${NAME} "test")

    if(DEFINED ${MACHI_MODULE_PREFIX}_QUICK)
        message("Defined")
    endif()
endif()
