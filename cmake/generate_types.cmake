function(generate_types)
    cmake_parse_arguments(
        GT
        ""
        "OUTPUT_FILE;COUNT;CONTAINER;LIST_FILE;LIST_MODE;PAD_WIDTH"
        ""
        ${ARGN}
    )

    if(NOT GT_OUTPUT_FILE)
        message(FATAL_ERROR "generate_types: OUTPUT_FILE is required")
    endif()

    if(NOT GT_COUNT)
        message(FATAL_ERROR "generate_types: COUNT is required")
    endif()

    if(NOT GT_PAD_WIDTH)
        set(GT_PAD_WIDTH 4)
    endif()

    if(NOT GT_LIST_MODE)
        set(GT_LIST_MODE TYPE_NAME) # default is usually most useful
    endif()

    # ---------------------------------------
    # Helper: zero-pad index to GT_PAD_WIDTH
    # ---------------------------------------
    function(_gt_pad_index out_var in_val pad_width)
        set(idx "${in_val}")
        while(TRUE)
            string(LENGTH "${idx}" len)
            if(len GREATER_EQUAL "${pad_width}")
                break()
            endif()
            set(idx "0${idx}")
        endwhile()
        set(${out_var} "${idx}" PARENT_SCOPE)
    endfunction()

    # ---------------------------------------
    # Generate header
    # ---------------------------------------
    file(WRITE "${GT_OUTPUT_FILE}"
        "#pragma once\n\n"
        "#include \"propertiescontainer.h\"\n"
        "#include <string>\n\n"
    )

    # ---------------------------------------
    # Generate struct TypeXXXX
    # ---------------------------------------
    foreach(i RANGE 1 ${GT_COUNT})
        _gt_pad_index(idx "${i}" "${GT_PAD_WIDTH}")
        file(APPEND "${GT_OUTPUT_FILE}"
            "struct Type${idx} { int Case0; std::string Case1; double Case2; int Case3; int Case4; };\n"
        )
    endforeach()

    # ---------------------------------------
    # Generate container typedef (optional)
    # ---------------------------------------
    if(GT_CONTAINER)
        file(APPEND "${GT_OUTPUT_FILE}" "\nusing ${GT_CONTAINER} = PropertiesContainer<\n")

        foreach(i RANGE 1 ${GT_COUNT})
            _gt_pad_index(idx "${i}" "${GT_PAD_WIDTH}")

            if(i LESS GT_COUNT)
                file(APPEND "${GT_OUTPUT_FILE}" "    Type${idx},\n")
            else()
                file(APPEND "${GT_OUTPUT_FILE}" "    Type${idx}\n")
            endif()
        endforeach()

        file(APPEND "${GT_OUTPUT_FILE}" ">;\n")
    endif()

    # ---------------------------------------
    # Generate X-macro list (optional)
    # ---------------------------------------
    if(GT_LIST_FILE)
        file(WRITE "${GT_LIST_FILE}" "// Auto-generated. Do not edit.\n")

        foreach(i RANGE 1 ${GT_COUNT})
            _gt_pad_index(idx "${i}" "${GT_PAD_WIDTH}")

            if(GT_LIST_MODE STREQUAL "INDEX")
                file(APPEND "${GT_LIST_FILE}" "X(${i})\n")
            elseif(GT_LIST_MODE STREQUAL "PADDED_INDEX")
                file(APPEND "${GT_LIST_FILE}" "X(${idx})\n")
            elseif(GT_LIST_MODE STREQUAL "TYPE_NAME")
                file(APPEND "${GT_LIST_FILE}" "X(Type${idx})\n")
            else()
                message(FATAL_ERROR
                    "generate_types: LIST_MODE must be one of: INDEX, PADDED_INDEX, TYPE_NAME. "
                    "Got: ${GT_LIST_MODE}"
                )
            endif()
        endforeach()
    endif()
endfunction()
