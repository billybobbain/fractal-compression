cmake_minimum_required(VERSION 3.15)
project(FractalCompression VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Build type
if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Release)
endif()

# Compiler flags
set(CMAKE_CXX_FLAGS_DEBUG "-g -Wall -Wextra")
set(CMAKE_CXX_FLAGS_RELEASE "-O3 -DNDEBUG")

# Core library
add_library(fractal_core STATIC
    src/transform.cpp
    src/encoder.cpp
    src/decoder.cpp
    src/image_io.cpp
)

target_include_directories(fractal_core PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

# Optional: OpenMP for parallelization
find_package(OpenMP)
if(OpenMP_CXX_FOUND)
    target_link_libraries(fractal_core PUBLIC OpenMP::OpenMP_CXX)
    message(STATUS "OpenMP found - parallel encoding enabled")
else()
    message(STATUS "OpenMP not found - using sequential encoding")
endif()

# Demo executable
add_executable(fractal_demo examples/basic_demo.cpp)
target_link_libraries(fractal_demo fractal_core)

# Install targets
install(TARGETS fractal_core fractal_demo
    LIBRARY DESTINATION lib
    ARCHIVE DESTINATION lib
    RUNTIME DESTINATION bin
)

install(DIRECTORY include/ DESTINATION include/fractal
    FILES_MATCHING PATTERN "*.h"
)

# Print configuration
message(STATUS "")
message(STATUS "Fractal Compression Library Configuration:")
message(STATUS "  Build type: ${CMAKE_BUILD_TYPE}")
message(STATUS "  C++ standard: ${CMAKE_CXX_STANDARD}")
message(STATUS "  Install prefix: ${CMAKE_INSTALL_PREFIX}")
message(STATUS "")
