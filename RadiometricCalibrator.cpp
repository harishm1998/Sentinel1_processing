// corrections/RadiometricCalibrator.cpp
#include "RadiometricCalibrator.h"
#include <iostream>
#include <stdexcept>
#include <cmath>
#include <algorithm> // For std::min, std::max

RadiometricCalibrator::RadiometricCalibrator(std::shared_ptr<S1Product> product) 
    : product_(product) {
    if (!product_) {
        throw std::invalid_argument("S1Product object is null.");
    }
}

void RadiometricCalibrator::applyCorrection() {
    std::cout << "Applying radiometric calibration..." << std::endl;
    
    if (!product_->imageData || product_->radiometricCalibrationFactors.empty()) {
        std::cerr << "Warning: Cannot apply radiometric calibration. Image data or factors are missing." << std::endl;
        return;
    }
    
    // The calibration formula is typically:
    // Sigma_0 = K_cal * |DN|^2
    // Where K_cal is a calibration factor from the metadata.
    // In a real product, a calibration vector provides a set of factors
    // for different range bins (columns). The factor for a given pixel
    // is interpolated from this vector based on its column index.
    
    size_t width = product_->width;
    size_t height = product_->height;
    auto& imageData = *product_->imageData;
    auto& calFactors = product_->radiometricCalibrationFactors;
    size_t calVectorSize = calFactors.size();

    if (calVectorSize == 0 || width == 0 || height == 0) {
        std::cerr << "Warning: Cannot perform calibration due to invalid dimensions or calibration factors." << std::endl;
        return;
    }
    
    std::cout << "Calibrating " << width * height << " pixels..." << std::endl;

    for (size_t y = 0; y < height; ++y) {
        for (size_t x = 0; x < width; ++x) {
            size_t pixelIndex = y * width + x;
            
            // Simplified interpolation: find the index in the calibration vector.
            // A more complex implementation would use floating-point interpolation
            // but this demonstrates the concept.
            size_t calIndex = static_cast<size_t>((double)x / width * (calVectorSize - 1));
            calIndex = std::min(calIndex, calVectorSize - 1);
            
            double k_cal = calFactors[calIndex];
            float pixelValue = imageData[pixelIndex];
            
            // Apply the calibration formula
            imageData[pixelIndex] = k_cal * std::pow(pixelValue, 2.0f);
        }
    }
    
    std::cout << "Radiometric calibration completed." << std::endl;
}
