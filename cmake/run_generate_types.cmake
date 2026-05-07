# Wrapper to call the function inside generate_types.cmake
include(${CMAKE_SOURCE_DIR}/../../cmake/generate_types.cmake)

set(GEN_DIR "${CMAKE_CURRENT_BINARY_DIR}/generated")
file(MAKE_DIRECTORY "${GEN_DIR}")


generate_types(
    OUTPUT_FILE ${OUTPUT_FILE}
    COUNT ${COUNT}
    CONTAINER ${CONTAINER}
    LIST_FILE "${GEN_DIR}/types_list.inc"
    LIST_MODE TYPE_NAME
    PAD_WIDTH 4
)
