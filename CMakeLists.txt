cmake_minimum_required(VERSION 3.25)

project(test-reflection-performance LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

option(ENABLE_RUNTIME_BENCHMARKS "Build runtime benchmark binaries" ON)
option(ENABLE_REFLECTCPP "Enable reflect-cpp integration targets" ON)
set(GENERATED_TYPE_COUNT "100" CACHE STRING "Number of generated types (Type0001..TypeNNNN)")

include(FetchContent)

set(REFLECTCPP_SOURCE_DIR "" CACHE PATH "Optional path to a local reflect-cpp checkout (avoids network fetch)")

set(REFLECT_CPP_BUILD_TESTS OFF CACHE BOOL "" FORCE)
set(REFLECT_CPP_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)

set(REFLECT_CPP_ENABLE_CLANG_BACKEND OFF CACHE BOOL "" FORCE)
set(REFLECT_CPP_ENABLE_GCC_BACKEND   OFF CACHE BOOL "" FORCE)
set(REFLECT_CPP_ENABLE_LLVM_BACKEND  OFF CACHE BOOL "" FORCE)
set(REFLECT_CPP_ENABLE_BUILTIN_BACKEND ON CACHE BOOL "" FORCE)
set(REFLECTCPP_AVRO OFF)
set(REFLECTCPP_BSON OFF)
set(REFLECTCPP_CAPNPROTO OFF)
set(REFLECTCPP_CBOR OFF)
set(REFLECTCPP_CSV OFF)
set(REFLECTCPP_FLEXBUFFERS OFF)
set(REFLECTCPP_MSGPACK OFF)
set(REFLECTCPP_PARQUET OFF)
set(REFLECTCPP_TOML OFF)
set(REFLECTCPP_UBJSON OFF)
set(REFLECTCPP_XML OFF)
set(REFLECTCPP_YAML OFF)

if(CMAKE_CXX_COMPILER_ID MATCHES "Clang")
    add_compile_options(-ftime-trace)
endif()

# generate header with types
include(${CMAKE_SOURCE_DIR}/cmake/generate_types.cmake)

set(GENERATED_TYPES_HEADER ${CMAKE_BINARY_DIR}/generated_types.hpp)

add_custom_command(
    OUTPUT ${GENERATED_TYPES_HEADER}
    COMMAND ${CMAKE_COMMAND}
        -DOUTPUT_FILE=${GENERATED_TYPES_HEADER}
        -DCOUNT=${GENERATED_TYPE_COUNT}
        -DCONTAINER=MyContainer
        -P ${CMAKE_SOURCE_DIR}/cmake/run_generate_types.cmake
    COMMENT "Generating ${COUNT} types..."
)

if(ENABLE_REFLECTCPP)
    set(BUILD_SHARED_LIBS ON CACHE BOOL "" FORCE)
    if(REFLECTCPP_SOURCE_DIR)
        if(NOT EXISTS "${REFLECTCPP_SOURCE_DIR}/CMakeLists.txt")
            message(FATAL_ERROR "REFLECTCPP_SOURCE_DIR is set but no CMakeLists.txt found at: ${REFLECTCPP_SOURCE_DIR}")
        endif()
        message(STATUS "Using local reflect-cpp from: ${REFLECTCPP_SOURCE_DIR}")
        add_subdirectory("${REFLECTCPP_SOURCE_DIR}" "${CMAKE_BINARY_DIR}/_deps/reflect_cpp-build")
    else()
        FetchContent_Declare(
            reflect_cpp
            GIT_REPOSITORY https://github.com/getml/reflect-cpp.git
            GIT_TAG        v0.24.0
        )
        FetchContent_MakeAvailable(reflect_cpp)
    endif()

    add_library(TestData SHARED)
    target_sources(TestData PRIVATE
        libs/data/include/propertyentity.h
        libs/data/include/propertiescontainer.h
        libs/data/include/property.h
        libs/data/include/reflectors.h
    )
    target_link_libraries(TestData PRIVATE reflectcpp)
    set_target_properties(TestData PROPERTIES LANGUAGES CXX LINKER_LANGUAGE CXX)
    target_include_directories(TestData PUBLIC libs/data/include PRIVATE src)
    add_dependencies(TestData generate_types)
    target_sources(TestData PRIVATE ${GENERATED_TYPES_HEADER})

    add_library(EmptyLib0 SHARED)
    target_sources(EmptyLib0 PRIVATE
        libs/empty1/include/test.h
        libs/empty1/src/test.cpp
    )
    target_include_directories(EmptyLib0 PRIVATE ${CMAKE_BINARY_DIR})
    target_link_libraries(EmptyLib0 PRIVATE TestData reflectcpp)
    target_include_directories(EmptyLib0 PUBLIC libs/empty1/include PRIVATE src)
    set_target_properties(EmptyLib0 PROPERTIES LANGUAGES CXX LINKER_LANGUAGE CXX)
    add_dependencies(EmptyLib0 generate_types)
    target_sources(EmptyLib0 PRIVATE ${GENERATED_TYPES_HEADER})

    add_executable(${CMAKE_PROJECT_NAME} main.cpp)
    target_link_libraries(${CMAKE_PROJECT_NAME} PRIVATE TestData EmptyLib0)
endif()

add_custom_target(generate_types DEPENDS ${GENERATED_TYPES_HEADER})
set_source_files_properties(${GENERATED_TYPES_HEADER} PROPERTIES GENERATED TRUE)
if(TARGET ${CMAKE_PROJECT_NAME})
    add_dependencies(${CMAKE_PROJECT_NAME} generate_types)
    target_include_directories(${CMAKE_PROJECT_NAME} PRIVATE ${CMAKE_BINARY_DIR})
    target_sources(${CMAKE_PROJECT_NAME} PRIVATE ${GENERATED_TYPES_HEADER})
endif()

#
# Compile-time benchmarks (build these targets and measure build time).
# The goal is to isolate the cost of reflect-cpp includes + reflector instantiation.
#
add_library(compile_baseline OBJECT bench/compile_baseline.cpp)
target_include_directories(compile_baseline PRIVATE ${CMAKE_BINARY_DIR} libs/data/include)
target_compile_definitions(compile_baseline PRIVATE GENERATED_TYPE_COUNT=${GENERATED_TYPE_COUNT})
add_dependencies(compile_baseline generate_types)
target_sources(compile_baseline PRIVATE ${GENERATED_TYPES_HEADER})

add_library(compile_reflect OBJECT bench/compile_reflect.cpp)
target_include_directories(compile_reflect PRIVATE ${CMAKE_BINARY_DIR} libs/data/include)
# target_compile_definitions(compile_reflect PRIVATE GENERATED_TYPE_COUNT=${GENERATED_TYPE_COUNT})
add_dependencies(compile_reflect generate_types)
target_sources(compile_reflect PRIVATE ${GENERATED_TYPES_HEADER})
if(ENABLE_REFLECTCPP)
    target_link_libraries(compile_reflect PRIVATE reflectcpp)
endif()

if(ENABLE_RUNTIME_BENCHMARKS)
    if(ENABLE_REFLECTCPP)
        add_executable(bench_runtime_reflect bench/runtime_reflect.cpp)
        target_include_directories(bench_runtime_reflect PRIVATE ${CMAKE_BINARY_DIR} libs/data/include)
        target_link_libraries(bench_runtime_reflect PRIVATE reflectcpp)
        target_compile_definitions(bench_runtime_reflect PRIVATE GENERATED_TYPE_COUNT=${GENERATED_TYPE_COUNT})
        add_dependencies(bench_runtime_reflect generate_types)
        target_sources(bench_runtime_reflect PRIVATE ${GENERATED_TYPES_HEADER})
    endif()

    add_executable(bench_runtime_baseline bench/runtime_baseline.cpp)
    target_include_directories(bench_runtime_baseline PRIVATE ${CMAKE_BINARY_DIR} libs/data/include)
    target_compile_definitions(bench_runtime_baseline PRIVATE GENERATED_TYPE_COUNT=${GENERATED_TYPE_COUNT})
    add_dependencies(bench_runtime_baseline generate_types)
    target_sources(bench_runtime_baseline PRIVATE ${GENERATED_TYPES_HEADER})

    add_executable(bench_runtime_property bench/runtime_property.cpp)
    target_include_directories(bench_runtime_property PRIVATE ${CMAKE_BINARY_DIR} libs/data/include)
    target_compile_definitions(bench_runtime_property PRIVATE GENERATED_TYPE_COUNT=${GENERATED_TYPE_COUNT})
    add_dependencies(bench_runtime_property generate_types)
    target_sources(bench_runtime_property PRIVATE ${GENERATED_TYPES_HEADER})

    add_custom_target(bench_runtime_all
        DEPENDS
            bench_runtime_baseline
            bench_runtime_property
            $<$<BOOL:${ENABLE_REFLECTCPP}>:bench_runtime_reflect>
        COMMENT "Building all runtime benchmark binaries"
    )
endif()
