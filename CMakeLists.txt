# Set the minimum required version of CMake
cmake_minimum_required(VERSION 3.10)

# Define the project and enable C++17 for std::filesystem
project(S1Processor_Project VERSION 1.0)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# --- Find required external libraries ---
find_package(tinyxml2 REQUIRED)
find_package(GDAL REQUIRED) # Use CMake's built-in find module for GDAL

# Define the source files for the project
set(PROJECT_SOURCES
    main.cpp
    S1Processor.cpp
    data/SafeExtractor.cpp
    metadata/MetadataParser.cpp
    corrections/ThermalNoiseRemover.cpp
    corrections/RadiometricCalibrator.cpp
    corrections/TerrainCorrector.cpp
    output/TiffWriter.cpp
)

# Define the header files (optional, but good practice for IDEs)
set(PROJECT_HEADERS
    S1Processor.h
    data/SafeExtractor.h
    metadata/MetadataParser.h
    metadata/S1Product.h
    corrections/ThermalNoiseRemover.h
    corrections/RadiometricCalibrator.h
    corrections/TerrainCorrector.h
    output/TiffWriter.h
)

# Create the executable target
add_executable(S1Processor ${PROJECT_SOURCES} ${PROJECT_HEADERS})

# --- Link the executable with all necessary libraries ---
target_link_libraries(S1Processor PRIVATE
    minizip
    tinyxml2
    # The GDAL::GDAL target provides all necessary includes and libraries
    GDAL::GDAL
    lzma
    z
    proj
    geos_c
    sqlite3
    curl
    pthread
    dl
    m
)

# --- Include all necessary header directories ---
target_include_directories(S1Processor PRIVATE
    .
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_CURRENT_SOURCE_DIR}/data
    ${CMAKE_CURRENT_SOURCE_DIR}/metadata
    ${CMAKE_CURRENT_SOURCE_DIR}/corrections
    ${CMAKE_CURRENT_SOURCE_DIR}/output
)
