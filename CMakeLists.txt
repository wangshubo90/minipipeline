cmake_minimum_required(VERSION 3.14)
project(ImagePipeline LANGUAGES CXX CUDA)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED True)

set(CMAKE_CUDA_STANDARD 17)
set(CMAKE_CUDA_STANDARD_REQUIRED True)

# Add a library for the main code
add_library(minipipeline_lib
    src/Producer.cpp
    src/Worker.cpp
    src/ConcreteProcessors.cpp
    src/kernels.cu
)
target_include_directories(minipipeline_lib PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)
find_package(Threads REQUIRED)
target_link_libraries(minipipeline_lib PRIVATE Threads::Threads)


add_executable(image_pipeline
    src/main.cpp
)
target_link_libraries(image_pipeline PRIVATE minipipeline_lib)


# Google Test
include(FetchContent)
FetchContent_Declare(
  googletest
  URL https://github.com/google/googletest/archive/refs/tags/v1.14.0.zip
)
FetchContent_MakeAvailable(googletest)

enable_testing()

add_executable(run_tests
    tests/test_ThreadSafeQueue.cpp
    tests/test_kernels.cu
)
target_include_directories(run_tests PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)
target_link_libraries(run_tests PRIVATE GTest::gtest_main minipipeline_lib)

include(GoogleTest)
gtest_discover_tests(run_tests)
