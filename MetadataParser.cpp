// metadata/MetadataParser.cpp
#include "MetadataParser.h"
#include <iostream>
#include <stdexcept>
#include <filesystem>
#include <fstream>
#include <vector>
#include <tinyxml2.h>
#include <gdal_priv.h> // Include GDAL headers for reading TIFF

// A helper function to read TIFF data using GDAL
std::vector<float> readTiffData(const std::string& path, int& width, int& height) {
    std::cout << "Reading TIFF data from: " << path << " using GDAL..." << std::endl;
    
    GDALDataset* poDataset = (GDALDataset*) GDALOpen(path.c_str(), GA_ReadOnly);
    if (!poDataset) {
        throw std::runtime_error("Failed to open TIFF file with GDAL: " + path);
    }

    width = poDataset->GetRasterXSize();
    height = poDataset->GetRasterYSize();

    // The Sentinel-1 data is typically 16-bit complex, but for simplicity
    // in this example, we'll assume a single band of float data.
    GDALRasterBand* poBand = poDataset->GetRasterBand(1);
    if (!poBand) {
        GDALClose(poDataset);
        throw std::runtime_error("Failed to get raster band from TIFF file.");
    }

    // Prepare a vector to hold the image data.
    std::vector<float> imageData(static_cast<size_t>(width) * height);

    // Read the entire band into our vector.
    CPLErr eErr = poBand->RasterIO(
        GF_Read,
        0, 0, width, height, // Read from the full extent of the band
        imageData.data(),
        width, height,
        GDT_Float32,
        0, 0,
        nullptr
    );

    GDALClose(poDataset);
    
    if (eErr != CE_None) {
        throw std::runtime_error("Failed to read TIFF raster data.");
    }

    std::cout << "Successfully read TIFF data. Dimensions: " << width << "x" << height << std::endl;
    return imageData;
}


MetadataParser::MetadataParser(const std::string& safePath) 
    : safePath_(safePath), product_(std::make_shared<S1Product>()) {
    if (!std::filesystem::exists(safePath_)) {
        throw std::runtime_error("SAFE product directory not found: " + safePath_);
    }
}

void MetadataParser::parse() {
    std::cout << "Parsing metadata from " << safePath_ << "..." << std::endl;

    tinyxml2::XMLDocument manifestDoc;
    tinyxml2::XMLDocument annotationDoc;

    std::string manifestPath = safePath_ + "/manifest.safe";
    if (manifestDoc.LoadFile(manifestPath.c_str()) != tinyxml2::XML_SUCCESS) {
        throw std::runtime_error("Failed to load manifest.safe: " + manifestPath);
    }
    std::cout << "Manifest file loaded successfully." << std::endl;

    std::string annotationPath;
    std::string imagePath;

    // A simplified placeholder to find file paths from the manifest.
    // In a real application, this logic would be more robust.
    annotationPath = safePath_ + "/annotation/s1a-iw-grd-vh-20230101t000000-046556-05963e-001.xml";
    imagePath = safePath_ + "/measurement/s1a-iw-grd-vh-20230101t000000-046556-05963e-001.tiff";

    if (!std::filesystem::exists(annotationPath) || !std::filesystem::exists(imagePath)) {
        throw std::runtime_error("Annotation or image file not found at assumed paths. A robust parser is needed.");
    }

    if (annotationDoc.LoadFile(annotationPath.c_str()) != tinyxml2::XML_SUCCESS) {
        throw std::runtime_error("Failed to load annotation XML: " + annotationPath);
    }
    std::cout << "Annotation file loaded successfully." << std::endl;

    // Extract image dimensions
    if (auto imageInfo = annotationDoc.FirstChildElement("product")->FirstChildElement("imageInformation")) {
        imageInfo->FirstChildElement("size_azimuth")->QueryIntText(&product_->height);
        imageInfo->FirstChildElement("size_range")->QueryIntText(&product_->width);
    }

    // Extract radiometric calibration factors
    if (auto calVector = annotationDoc.FirstChildElement("product")->FirstChildElement("calibration")->FirstChildElement("calibrationVector")) {
        for (auto entry = calVector->FirstChildElement("calibrationVectorEntry"); entry != nullptr; entry = entry->NextSiblingElement("calibrationVectorEntry")) {
            double sigmaNought;
            if (entry->FirstChildElement("sigmaNought")->QueryDoubleText(&sigmaNought) == tinyxml2::XML_SUCCESS) {
                product_->radiometricCalibrationFactors.push_back(sigmaNought);
            }
        }
    }
    
    // Extract thermal noise vector
    if (auto noiseVector = annotationDoc.FirstChildElement("product")->FirstChildElement("noise")->FirstChildElement("noiseVector")) {
        for (auto entry = noiseVector->FirstChildElement("noiseVectorEntry"); entry != nullptr; entry = entry->NextSiblingElement("noiseVectorEntry")) {
            double noiseValue;
            if (entry->FirstChildElement("noiseValue")->QueryDoubleText(&noiseValue) == tinyxml2::XML_SUCCESS) {
                product_->thermalNoiseVector.push_back(noiseValue);
            }
        }
    }

    std::cout << "Loading image data from: " << imagePath << "..." << std::endl;
    
    product_->imageData = std::make_shared<std::vector<float>>(
        readTiffData(imagePath, product_->width, product_->height)
    );
    
    std::cout << "Metadata parsing and image loading completed." << std::endl;
}

std::shared_ptr<S1Product> MetadataParser::getProduct() const {
    return product_;
}
