// corrections/RadiometricCalibrator.h
#pragma once

#include <memory>
#include "../metadata/S1Product.h"

/**
 * @class RadiometricCalibrator
 * @brief Applies radiometric calibration to the Sentinel-1 image data.
 *
 * This class converts the raw digital numbers (DNs) in the image to
 * radar backscatter coefficients ($\sigma^0$) using the calibration factors
 * and look-up tables from the metadata.
 */
class RadiometricCalibrator {
public:
    /**
     * @brief Constructor for RadiometricCalibrator.
     * @param product A shared pointer to the S1Product data container.
     */
    explicit RadiometricCalibrator(std::shared_ptr<S1Product> product);
    
    /**
     * @brief Applies the radiometric calibration to the image data.
     */
    void applyCorrection();
    
private:
    std::shared_ptr<S1Product> product_;
};
