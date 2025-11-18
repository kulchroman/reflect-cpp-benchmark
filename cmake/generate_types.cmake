function(generate_types)
    cmake_parse_arguments(GT "" "OUTPUT_FILE;COUNT;CONTAINER" "" ${ARGN})

    if(NOT GT_OUTPUT_FILE)
        message(FATAL_ERROR "generate_types: OUTPUT_FILE is required")
    endif()

    if(NOT GT_COUNT)
        message(FATAL_ERROR "generate_types: COUNT is required")
    endif()

    file(WRITE ${GT_OUTPUT_FILE} "#pragma once\n\n")

    # ---------------------------------------
    # Generate struct TypeXXXX
    # ---------------------------------------
    foreach(i RANGE 1 ${GT_COUNT})

        # zero-pad index (compatible with all CMake versions)
        set(idx "${i}")
        while(TRUE)
            string(LENGTH "${idx}" len)
            if(len GREATER_EQUAL 4)
                break()
            endif()
            set(idx "0${idx}")
        endwhile()

        file(APPEND ${GT_OUTPUT_FILE} "struct Type${idx} { int Case0; float Case1; double Case2; };\n")
    endforeach()

    # If no container typedef is requested → exit
    if(NOT GT_CONTAINER)
        return()
    endif()

    # ---------------------------------------
    # Generate container typedef
    # ---------------------------------------
    file(APPEND ${GT_OUTPUT_FILE} "\nusing ${GT_CONTAINER} = PropertiesContainer<\n")

    foreach(i RANGE 1 ${GT_COUNT})

        # zero-pad again
        set(idx "${i}")
        while(TRUE)
            string(LENGTH "${idx}" len)
            if(len GREATER_EQUAL 4)
                break()
            endif()
            set(idx "0${idx}")
        endwhile()

        if(i LESS GT_COUNT)
            file(APPEND ${GT_OUTPUT_FILE} "    Type${idx},\n")
        else()
            file(APPEND ${GT_OUTPUT_FILE} "    Type${idx}\n")
        endif()
    endforeach()

    file(APPEND ${GT_OUTPUT_FILE} ">;\n")
endfunction()
