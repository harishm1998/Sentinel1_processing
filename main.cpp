// main.cpp
#include <iostream>
#include <string>
#include "S1Processor.h"

/**
 * @brief Main entry point for the Sentinel-1 processor.
 * * This function takes the path to a Sentinel-1 SAFE.zip file as a command-line
 * argument, initializes the S1Processor, and starts the processing workflow.
 * * @param argc The number of command-line arguments.
 * @param argv An array of C-style strings containing the arguments.
 * @return 0 on success, 1 on failure.
 */
int main(int argc, char* argv[]) {
    // Check if a file path was provided as a command-line argument.
    if (argc != 2) {
        std::cerr << "Usage: " << argv[0] << " <path_to_safe.zip>" << std::endl;
        return 1;
    }

    std::string safeZipPath = argv[1];
    
    // Create an instance of the main processor.
    S1Processor processor;

    // Use a try-catch block to handle any exceptions thrown by the pipeline.
    try {
        processor.processSafeFile(safeZipPath);
        std::cout << "Application finished successfully." << std::endl;
    } catch (const std::exception& e) {
        std::cerr << "Fatal error: " << e.what() << std::endl;
        return 1;
    }

    return 0;
}
