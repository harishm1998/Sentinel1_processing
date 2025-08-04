// output/TiffWriter.h
#pragma once

#include <string>
#include <memory>
#include "../metadata/S1Product.h"

/**
 * @class TiffWriter
 * @brief Writes the processed image data to a GeoTIFF file.
 *
 * This class uses geospatial libraries (like GDAL) to save the
 * image data and its associated georeferencing information
 * to a standard GeoTIFF format.
 */
class TiffWriter {
public:
    /**
     * @brief Constructor for TiffWriter.
     * @param product A shared pointer to the S1Product data container.
     */
    explicit TiffWriter(std::shared_ptr<S1Product> product);
    
    /**
     * @brief Writes the image data to a GeoTIFF file.
     * @param outputPath The file path where the GeoTIFF will be saved.
     */
    void writeTiff(const std::string& outputPath);
    
private:
    std::shared_ptr<S1Product> product_;
};
