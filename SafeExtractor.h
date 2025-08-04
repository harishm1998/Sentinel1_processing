// data/SafeExtractor.h
#pragma once

#include <string>
#include <filesystem>
#include <memory>

/**
 * @class SafeExtractor
 * @brief Extracts the contents of a Sentinel-1 .SAFE.zip archive.
 *
 * This class handles the unzipping of the product file into a temporary
 * directory for further processing. It uses the minizip library.
 */
class SafeExtractor {
public:
    /**
     * @brief Constructor for the SafeExtractor.
     * @param safeZipPath The path to the input .SAFE.zip file.
     */
    explicit SafeExtractor(const std::string& safeZipPath);

    ~SafeExtractor();

    /**
     * @brief Extracts the archive to a temporary directory.
     */
    void extract();

    /**
     * @brief Gets the path to the extracted directory.
     * @return A std::filesystem::path object pointing to the extracted data.
     */
    const std::filesystem::path& getExtractedPath() const;

private:
    std::string safeZipPath_;
    std::filesystem::path extractedPath_;
};
