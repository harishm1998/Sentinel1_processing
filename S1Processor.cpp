// S1Processor.cpp
#include "S1Processor.h"
#include <iostream>
#include <stdexcept>

// The processSafeFile method orchestrates the entire pipeline.
void S1Processor::processSafeFile(const std::string& safeZipPath) {
    std::cout << "Starting Sentinel-1 processing pipeline..." << std::endl;
    
    try {
        // Step 1: Data Extraction
        // The extractor handles unzipping the file.
        extractor_ = std::make_unique<SafeExtractor>(safeZipPath);
        extractor_->extract();
        std::cout << "Step 1/5: Data extraction completed." << std::endl;

        // Step 2: Metadata and Image Parsing
        // The parser reads the extracted data and metadata, populating a S1Product object.
        parser_ = std::make_unique<MetadataParser>(extractor_->getExtractedPath());
        parser_->parse();
        s1Product_ = parser_->getProduct(); // Get the populated product object
        std::cout << "Step 2/5: Metadata parsing and image loading completed." << std::endl;

        // Step 3: Corrections (Placeholder calls)
        // These classes will modify the s1Product_ object in place.
        // We pass the shared pointer so they all work on the same data.
        thermalNoiseRemover_ = std::make_unique<ThermalNoiseRemover>(s1Product_);
        thermalNoiseRemover_->applyCorrection();
        std::cout << "Step 3a/5: Thermal noise removal applied." << std::endl;

        calibrator_ = std::make_unique<RadiometricCalibrator>(s1Product_);
        calibrator_->applyCorrection();
        std::cout << "Step 3b/5: Radiometric calibration applied." << std::endl;
        
        // Note: Terrain correction requires a DEM. We'll use a placeholder path for now.
        terrainCorrector_ = std::make_unique<TerrainCorrector>(s1Product_, "path/to/dem.tif"); 
        terrainCorrector_->applyCorrection();
        std::cout << "Step 3c/5: Terrain correction applied." << std::endl;

        // Step 4: Output to GeoTIFF
        // The writer takes the final product and saves it to disk.
        tiffWriter_ = std::make_unique<TiffWriter>(s1Product_);
        tiffWriter_->writeTiff("output.tif");
        std::cout << "Step 4/5: GeoTIFF output written to 'output.tif'." << std::endl;

        std::cout << "Pipeline finished successfully." << std::endl;

    } catch (const std::exception& e) {
        std::cerr << "Pipeline failed with an error: " << e.what() << std::endl;
        // Rethrow the exception to be caught in main.
        throw;
    }
}
