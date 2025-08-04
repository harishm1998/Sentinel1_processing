// S1Processor.h
#pragma once

#include <string>
#include <memory> // For smart pointers
#include "data/SafeExtractor.h"
#include "metadata/MetadataParser.h"
#include "metadata/S1Product.h"
#include "corrections/ThermalNoiseRemover.h"
#include "corrections/RadiometricCalibrator.h"
#include "corrections/TerrainCorrector.h"
#include "output/TiffWriter.h"

/**
 * @class S1Processor
 * @brief The main processor class that orchestrates the entire Sentinel-1 processing workflow.
 * * This class acts as a high-level manager, creating instances of other classes
 * (like SafeExtractor, MetadataParser, etc.) and calling their methods in the
 * correct sequence to transform a Sentinel-1 SAFE.zip file into a GeoTIFF.
 */
class S1Processor {
public:
    /**
     * @brief The public entry point to start the processing.
     * @param safeZipPath The file path to the Sentinel-1 SAFE.zip archive.
     */
    void processSafeFile(const std::string& safeZipPath);
    
private:
    // Member objects for each step of the pipeline.
    // Using smart pointers (std::unique_ptr) for automatic memory management
    // and to indicate ownership.
    std::unique_ptr<SafeExtractor> extractor_;
    std::unique_ptr<MetadataParser> parser_;
    
    // We use a shared pointer for the S1Product because multiple correction
    // classes will need to access and modify the same data object.
    std::shared_ptr<S1Product> s1Product_;
    
    std::unique_ptr<ThermalNoiseRemover> thermalNoiseRemover_;
    std::unique_ptr<RadiometricCalibrator> calibrator_;
    std::unique_ptr<TerrainCorrector> terrainCorrector_;
    std::unique_ptr<TiffWriter> tiffWriter_;
};
