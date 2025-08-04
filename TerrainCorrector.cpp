// corrections/TerrainCorrector.cpp
#include "TerrainCorrector.h"
#include <iostream>
#include <stdexcept>
#include <filesystem>
#include <gdal_priv.h>
#include <gdal_alg.h> // Include GDAL Algorithm headers for Warp API
#include <cpl_conv.h> // For CSLAddNameValue

TerrainCorrector::TerrainCorrector(std::shared_ptr<S1Product> product, const std::string& demPath)
: product_(product), demPath_(demPath) {
    #ifdef DEBUG_ENABLED
    std::cout << "[DEBUG] TerrainCorrector constructor called." << std::endl;
    #endif
    if (!product_) {
        throw std::invalid_argument("S1Product object is null.");
    }
    if (!std::filesystem::exists(demPath_)) {
        throw std::runtime_error("DEM file not found at: " + demPath_);
    }
}

void TerrainCorrector::applyCorrection() {
    std::cout << "Applying terrain correction using GDAL Warp API..." << std::endl;

    #ifdef DEBUG_ENABLED
    std::cout << "[DEBUG] applyCorrection() started." << std::endl;
    #endif

    if (!product_->imageData || product_->width == 0 || product_->height == 0) {
        std::cerr << "Warning: Cannot apply terrain correction. Image data or dimensions are missing." << std::endl;
        return;
    }

    try {
        #ifdef DEBUG_ENABLED
        std::cout << "[DEBUG] Registering GDAL drivers." << std::endl;
        #endif
        GDALAllRegister();

        // 1. Create a "source" GDAL dataset from our in-memory data.
        #ifdef DEBUG_ENABLED
        std::cout << "[DEBUG] Creating in-memory source dataset." << std::endl;
        #endif
        GDALDriver* memDriver = GetGDALDriverManager()->GetDriverByName("MEM");
        if (!memDriver) {
            throw std::runtime_error("MEM GDAL driver not found.");
        }

        GDALDataset* srcDataset = memDriver->Create(
            "", // In-memory dataset
            product_->width,
            product_->height,
            1,
            GDT_Float32,
            NULL
        );
        if (!srcDataset) {
            throw std::runtime_error("Failed to create in-memory source dataset.");
        }
        #ifdef DEBUG_ENABLED
        std::cout << "[DEBUG] In-memory source dataset created. Writing data to it." << std::endl;
        #endif

        // Write our current imageData to this in-memory dataset.
        CPLErr srcWriteErr = srcDataset->GetRasterBand(1)->RasterIO(
            GF_Write, 0, 0, product_->width, product_->height,
            product_->imageData->data(), product_->width, product_->height, GDT_Float32, 0, 0
        );
        if (srcWriteErr != CE_None) {
            GDALClose(srcDataset);
            throw std::runtime_error("Failed to write data to in-memory source dataset.");
        }

        // 2. Open the DEM file.
        #ifdef DEBUG_ENABLED
        std::cout << "[DEBUG] Opening DEM file from path: " << demPath_ << std::endl;
        #endif
        GDALDataset* demDataset = (GDALDataset*) GDALOpen(demPath_.c_str(), GA_ReadOnly);
        if (!demDataset) {
            GDALClose(srcDataset);
            throw std::runtime_error("Failed to open DEM file.");
        }
        #ifdef DEBUG_ENABLED
        std::cout << "[DEBUG] DEM file opened successfully." << std::endl;
        #endif

        // 3. Define the warp options.
        #ifdef DEBUG_ENABLED
        std::cout << "[DEBUG] Creating GDALWarpOptions." << std::endl;
        #endif
        GDALWarpOptions* psWarpOptions = GDALCreateWarpOptions();
        if (!psWarpOptions) {
            throw std::runtime_error("Failed to create GDALWarpOptions.");
        }
        psWarpOptions->papszWarpOptions = CSLAddNameValue(psWarpOptions->papszWarpOptions, "DEM", demPath_.c_str());
        psWarpOptions->papszWarpOptions = CSLAddNameValue(psWarpOptions->papszWarpOptions, "SENSOR_MODEL", "SENTINEL1");

        // ... more warp options would be set here, like SRS, geotransform, etc.
        // These are highly specific to Sentinel-1 data.

        // 4. Create the output dataset for the corrected image.
        #ifdef DEBUG_ENABLED
        std::cout << "[DEBUG] Creating in-memory destination dataset." << std::endl;
        #endif
        int newWidth = product_->width;
        int newHeight = product_->height;
        GDALDataset* dstDataset = memDriver->Create("", newWidth, newHeight, 1, GDT_Float32, NULL);
        if (!dstDataset) {
            GDALClose(srcDataset);
            GDALClose(demDataset);
            throw std::runtime_error("Failed to create in-memory destination dataset.");
        }
        #ifdef DEBUG_ENABLED
        std::cout << "[DEBUG] In-memory destination dataset created with dimensions " << newWidth << "x" << newHeight << "." << std::endl;
        #endif

        // 5. Run the GDAL warp function.
        #ifdef DEBUG_ENABLED
        std::cout << "[DEBUG] Calling GDALWarp()." << std::endl;
        #endif
        CPLErr err = GDALWarp(
            "", // Destination file path (empty for in-memory)
        dstDataset, // Destination dataset
        1, // Number of source datasets
        &srcDataset, // Source dataset array
        psWarpOptions // Warp options
        );

        if (err != CE_None) {
            GDALClose(srcDataset);
            GDALClose(demDataset);
            GDALClose(dstDataset);
            throw std::runtime_error("GDAL Warp failed during terrain correction.");
        }

        // 6. Read the corrected data back into our product object.
        #ifdef DEBUG_ENABLED
        std::cout << "[DEBUG] Reading corrected data back into product object." << std::endl;
        #endif
        product_->imageData->resize(static_cast<size_t>(newWidth) * newHeight);
        CPLErr dstReadErr = dstDataset->GetRasterBand(1)->RasterIO(
            GF_Read, 0, 0, newWidth, newHeight,
            product_->imageData->data(), newWidth, newHeight, GDT_Float32, 0, 0
        );
        if (dstReadErr != CE_None) {
            throw std::runtime_error("Failed to read corrected data from in-memory dataset.");
        }
        #ifdef DEBUG_ENABLED
        std::cout << "[DEBUG] Data successfully read. Updating product dimensions." << std::endl;
        #endif

        product_->width = newWidth;
        product_->height = newHeight;

        // Clean up GDAL datasets and options
        #ifdef DEBUG_ENABLED
        std::cout << "[DEBUG] Cleaning up GDAL resources." << std::endl;
        #endif
        GDALDestroyWarpOptions(psWarpOptions);
        GDALClose(srcDataset);
        GDALClose(demDataset);
        GDALClose(dstDataset);

    } catch (const std::exception& e) {
        std::cerr << "GDAL Terrain Correction Error: " << e.what() << std::endl;
        throw;
    }

    std::cout << "Terrain correction completed." << std::endl;
    #ifdef DEBUG_ENABLED
    std::cout << "[DEBUG] applyCorrection() finished." << std::endl;
    #endif
}
