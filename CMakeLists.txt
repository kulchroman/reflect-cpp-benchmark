cmake_minimum_required(VERSION 3.25)

project(test-reflection-performance LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(${CMAKE_PROJECT_NAME}
    main.cpp
)

add_library(TestData SHARED)
target_sources(TestData PRIVATE
    libs/data/include/propertyentity.h
    libs/data/include/propertiescontainer.h
    libs/data/include/property.h
    libs/data/include/reflectors.h
)
target_link_libraries(TestData PUBLIC reflectcpp)
set_target_properties(TestData PROPERTIES LANGUAGES CXX LINKER_LANGUAGE CXX)
target_include_directories(TestData PUBLIC libs/data/include PRIVATE src)

add_library(EmptyLib0 SHARED)
target_sources(EmptyLib0 PRIVATE
    libs/empty1/include/test.h
    libs/empty1/src/test.cpp
)
target_include_directories(EmptyLib0 PRIVATE ${CMAKE_BINARY_DIR})
target_link_libraries(EmptyLib0 PRIVATE TestData reflectcpp)
target_include_directories(EmptyLib0 PUBLIC libs/empty1/include PRIVATE src)
set_target_properties(EmptyLib0 PROPERTIES LANGUAGES CXX LINKER_LANGUAGE CXX)

include(FetchContent)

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

set(BUILD_SHARED_LIBS ON CACHE BOOL "" FORCE)
FetchContent_Declare(
    reflect_cpp
    GIT_REPOSITORY https://github.com/getml/reflect-cpp.git
    GIT_TAG        v0.22.0
)

FetchContent_MakeAvailable(reflect_cpp)

target_link_libraries(${CMAKE_PROJECT_NAME} PRIVATE TestData EmptyLib0)

# generate header with types
include(${CMAKE_SOURCE_DIR}/cmake/generate_types.cmake)

set(GENERATED_TYPES_HEADER ${CMAKE_BINARY_DIR}/generated_types.hpp)

add_custom_command(
    OUTPUT ${GENERATED_TYPES_HEADER}
    COMMAND ${CMAKE_COMMAND}
        -DOUTPUT_FILE=${GENERATED_TYPES_HEADER}
        -DCOUNT=10
        -DCONTAINER=MyContainer
        -P ${CMAKE_SOURCE_DIR}/cmake/run_generate_types.cmake
    COMMENT "Generating ${COUNT} types..."
)

add_custom_target(generate_types DEPENDS ${GENERATED_TYPES_HEADER})
add_dependencies(${CMAKE_PROJECT_NAME} generate_types)

target_include_directories(${CMAKE_PROJECT_NAME} PRIVATE ${CMAKE_BINARY_DIR})
