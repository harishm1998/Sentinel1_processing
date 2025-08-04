// metadata/S1Product.h
#pragma once

#include <string>
#include <vector>
#include <memory>

/**
 * @class S1Product
 * @brief A data structure to hold all information related to a Sentinel-1 product.
 *
 * This class serves as a container for metadata, image data, and
 * any corrections applied during the processing pipeline. It is passed
 * between different processing stages.
 */
class S1Product {
public:
    // Basic product information
    std::string productId;
    std::string acquisitionTime;
    std::string polarization;
    
    // Image dimensions and data
    int width = 0;
    int height = 0;
    
    // We use a shared_ptr for the raw image data to handle large data sets
    // and allow multiple classes to access and modify the same memory block.
    // The image data will be stored as a 2D vector of floats.
    std::shared_ptr<std::vector<float>> imageData;

    // Metadata for corrections (e.g., calibration coefficients)
    std::vector<double> radiometricCalibrationFactors;
    std::vector<double> thermalNoiseVector;

    // Geographic/Geometric information
    double georeferencedCornerCoordinates[4][2]; // [x][y] for each corner
};
