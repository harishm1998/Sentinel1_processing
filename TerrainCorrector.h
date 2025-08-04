// corrections/TerrainCorrector.h
#pragma once

#include <string>
#include <memory>
#include "../metadata/S1Product.h"

/**
 * @class TerrainCorrector
 * @brief Corrects geometric distortions in the image caused by terrain.
 *
 * This class uses a Digital Elevation Model (DEM) to project the image
 * data into a georeferenced coordinate system, effectively removing
 * foreshortening, layover, and shadow effects.
 */
class TerrainCorrector {
public:
    /**
     * @brief Constructor for TerrainCorrector.
     * @param product A shared pointer to the S1Product data container.
     * @param demPath The file path to the Digital Elevation Model (DEM) used for correction.
     */
    explicit TerrainCorrector(std::shared_ptr<S1Product> product, const std::string& demPath);
    
    /**
     * @brief Applies the terrain correction to the image data.
     */
    void applyCorrection();
    
private:
    std::shared_ptr<S1Product> product_;
    std::string demPath_;
};
