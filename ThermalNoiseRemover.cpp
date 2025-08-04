// corrections/ThermalNoiseRemover.cpp
#include "ThermalNoiseRemover.h"
#include <iostream>
#include <stdexcept>
#include <algorithm> // For std::min, std::max

ThermalNoiseRemover::ThermalNoiseRemover(std::shared_ptr<S1Product> product) 
    : product_(product) {
    if (!product_) {
        throw std::invalid_argument("S1Product object is null.");
    }
}

void ThermalNoiseRemover::applyCorrection() {
    std::cout << "Applying thermal noise removal..." << std::endl;
    
    if (!product_->imageData || product_->thermalNoiseVector.empty()) {
        std::cerr << "Warning: Cannot apply thermal noise removal. Image data or noise vector is missing." << std::endl;
        return;
    }
    
    // In a real application, the thermal noise is a range-dependent factor.
    // We'll approximate this by using the column index (x) to find the correct
    // value from the thermal noise vector. This is a simplified interpolation.
    
    size_t width = product_->width;
    size_t height = product_->height;
    auto& imageData = *product_->imageData;
    auto& noiseVector = product_->thermalNoiseVector;
    size_t noiseVectorSize = noiseVector.size();

    if (noiseVectorSize == 0 || width == 0 || height == 0) {
        std::cerr << "Warning: Cannot perform thermal noise removal due to invalid dimensions or noise vector." << std::endl;
        return;
    }
    
    std::cout << "Removing thermal noise from " << width * height << " pixels..." << std::endl;

    for (size_t y = 0; y < height; ++y) {
        for (size_t x = 0; x < width; ++x) {
            size_t pixelIndex = y * width + x;
            
            // Determine the appropriate index in the noise vector based on the column.
            size_t noiseIndex = static_cast<size_t>((double)x / width * (noiseVectorSize - 1));
            noiseIndex = std::min(noiseIndex, noiseVectorSize - 1);
            
            double noiseValue = noiseVector[noiseIndex];
            
            // Subtract the noise from the pixel value.
            imageData[pixelIndex] -= static_cast<float>(noiseValue);
            
            // Ensure pixel values don't go below zero.
            if (imageData[pixelIndex] < 0.0f) {
                imageData[pixelIndex] = 0.0f;
            }
        }
    }
    
    std::cout << "Thermal noise removal completed." << std::endl;
}
