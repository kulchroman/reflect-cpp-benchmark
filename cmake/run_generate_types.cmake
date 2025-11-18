# Wrapper to call the function inside generate_types.cmake
include(${CMAKE_SOURCE_DIR}/../../cmake/generate_types.cmake)

generate_types(
    OUTPUT_FILE ${OUTPUT_FILE}
    COUNT       ${COUNT}
    CONTAINER   ${CONTAINER}
)
