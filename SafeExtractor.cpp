// data/SafeExtractor.cpp
#include "SafeExtractor.h"
#include <iostream>
#include <stdexcept>
#include <fstream>
#include <filesystem>
#include <minizip/unzip.h>
#include <cstring> // For strlen

SafeExtractor::SafeExtractor(const std::string& safeZipPath) 
    : safeZipPath_(safeZipPath) {
    if (!std::filesystem::exists(safeZipPath_)) {
        throw std::runtime_error("Input SAFE zip file not found: " + safeZipPath_);
    }
}

SafeExtractor::~SafeExtractor() {
    // Clean up the temporary directory after processing
    if (!extractedPath_.empty() && std::filesystem::exists(extractedPath_)) {
        std::cout << "Cleaning up temporary directory: " << extractedPath_.string() << std::endl;
        std::filesystem::remove_all(extractedPath_);
    }
}

void SafeExtractor::extract() {
    std::cout << "Extracting " << safeZipPath_ << "..." << std::endl;
    
    // Create a unique temporary directory for extraction
    std::string tempDirName = "s1_extract_" + std::to_string(std::chrono::high_resolution_clock::now().time_since_epoch().count());
    extractedPath_ = std::filesystem::temp_directory_path() / tempDirName;
    std::filesystem::create_directories(extractedPath_);

    unzFile uf = unzOpen64(safeZipPath_.c_str());
    if (!uf) {
        throw std::runtime_error("Failed to open zip file: " + safeZipPath_);
    }

    unz_global_info64 global_info;
    if (unzGetGlobalInfo64(uf, &global_info) != UNZ_OK) {
        unzClose(uf);
        throw std::runtime_error("Failed to get global zip info.");
    }
    
    for (size_t i = 0; i < global_info.number_entry; ++i) {
        unz_file_info64 file_info;
        char filename_in_zip[256];

        if (unzGetCurrentFileInfo64(uf, &file_info, filename_in_zip, sizeof(filename_in_zip), nullptr, 0, nullptr, 0) != UNZ_OK) {
            unzClose(uf);
            throw std::runtime_error("Failed to get file info.");
        }
        
        std::filesystem::path outputPath = extractedPath_ / std::string(filename_in_zip);
        
        // Handle directories
        if (filename_in_zip[strlen(filename_in_zip) - 1] == '/') {
            std::filesystem::create_directories(outputPath);
        } else {
            // Ensure parent directories exist
            std::filesystem::create_directories(outputPath.parent_path());

            // Open the file and write to disk
            if (unzOpenCurrentFile(uf) != UNZ_OK) {
                unzClose(uf);
                throw std::runtime_error("Failed to open current file in zip.");
            }

            std::ofstream outfile(outputPath.string(), std::ios::binary);
            char buffer[4096];
            int bytes_read;

            while ((bytes_read = unzReadCurrentFile(uf, buffer, sizeof(buffer))) > 0) {
                outfile.write(buffer, bytes_read);
            }
            outfile.close();
            unzCloseCurrentFile(uf);
        }

        if ((i + 1) < global_info.number_entry) {
            if (unzGoToNextFile(uf) != UNZ_OK) {
                unzClose(uf);
                throw std::runtime_error("Failed to go to next file in zip.");
            }
        }
    }

    unzClose(uf);
    std::cout << "Extraction complete. Data is in: " << extractedPath_.string() << std::endl;
}

const std::filesystem::path& SafeExtractor::getExtractedPath() const {
    return extractedPath_;
}

