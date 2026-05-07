cmake_minimum_required(VERSION 3.10)
project(radar_mini)

# Set C++ standard
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Add include directories
include_directories(${PROJECT_SOURCE_DIR}/include)
include_directories(${PROJECT_SOURCE_DIR}/utils/uinclude)

# Source files
set(SOURCES
    main.cpp
    src/pdw.cpp
    src/nav.cpp
    src/etf.cpp
    src/erta.cpp
    utils/usrc/cluster.cpp
    utils/usrc/lut.cpp
)

# Create executable
add_executable(radar_mini ${SOURCES})

# Output directory for executable
set_target_properties(radar_mini PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_SOURCE_DIR}/output"
)
