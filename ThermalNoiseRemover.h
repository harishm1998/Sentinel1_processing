// corrections/ThermalNoiseRemover.h
#pragma once

#include <memory>
#include "../metadata/S1Product.h"

/**
 * @class ThermalNoiseRemover
 * @brief Applies thermal noise correction to the Sentinel-1 image data.
 *
 * This class reads the thermal noise vector from the S1Product and subtracts
 * the corresponding noise value from each pixel in the image data.
 */
class ThermalNoiseRemover {
public:
    /**
     * @brief Constructor for ThermalNoiseRemover.
     * @param product A shared pointer to the S1Product data container.
     */
    explicit ThermalNoiseRemover(std::shared_ptr<S1Product> product);
    
    /**
     * @brief Applies the thermal noise removal correction to the image data.
     */
    void applyCorrection();
    
private:
    std::shared_ptr<S1Product> product_;
};
