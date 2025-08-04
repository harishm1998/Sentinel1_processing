// output/TiffWriter.cpp
#include "TiffWriter.h"
#include <iostream>
#include <stdexcept>
#include <gdal/gdal_priv.h> 

TiffWriter::TiffWriter(std::shared_ptr<S1Product> product) 
    : product_(product) {
    if (!product_) {
        throw std::invalid_argument("S1Product object is null.");
    }
}

void TiffWriter::writeTiff(const std::string& outputPath) {
    std::cout << "Writing processed data to GeoTIFF: " << outputPath << "..." << std::endl;
    
    if (!product_->imageData || product_->width == 0 || product_->height == 0) {
        throw std::runtime_error("Cannot write GeoTIFF. Image data or dimensions are missing.");
    }
    
    // Use a try-catch block to handle any GDAL-related errors.
    try {
        // Register all GDAL drivers to make them available.
        GDALAllRegister();

        // Get the GTiff driver, which is used for creating TIFF files.
        GDALDriver* poDriver = GetGDALDriverManager()->GetDriverByName("GTiff");
        if (!poDriver) {
            throw std::runtime_error("GTiff driver not found. Is GDAL installed and configured correctly?");
        }

        // Create a new dataset (GeoTIFF file).
        // We are creating a single-band raster of type floating-point (32-bit).
        GDALDataset* poDstDS = poDriver->Create(
            outputPath.c_str(),
            product_->width,
            product_->height,
            1, // Number of bands
            GDT_Float32, // Data type
            NULL // Creation options
        );

        if (!poDstDS) {
            throw std::runtime_error("Failed to create output GeoTIFF dataset.");
        }
        
        // Set the georeferencing information using the geotransform array.
        // This array maps pixel coordinates to georeferenced coordinates.
        double adfGeoTransform[6];
        // adfGeoTransform[0]: Top-left X coordinate
        // adfGeoTransform[1]: X-pixel size
        // adfGeoTransform[2]: Rotation (0 if North-up)
        // adfGeoTransform[3]: Top-left Y coordinate
        // adfGeoTransform[4]: Rotation (0 if North-up)
        // adfGeoTransform[5]: Y-pixel size (negative for North-up images)
        
        // Note: The geotransform needs to be calculated accurately from metadata.
        // This is a placeholder calculation assuming top-left corner coordinates.
        // A real-world application would use more precise metadata.
        adfGeoTransform[0] = product_->georeferencedCornerCoordinates[0][0];
        adfGeoTransform[1] = (product_->georeferencedCornerCoordinates[1][0] - product_->georeferencedCornerCoordinates[0][0]) / product_->width;
        adfGeoTransform[2] = 0.0;
        adfGeoTransform[3] = product_->georeferencedCornerCoordinates[0][1];
        adfGeoTransform[4] = 0.0;
        adfGeoTransform[5] = (product_->georeferencedCornerCoordinates[2][1] - product_->georeferencedCornerCoordinates[0][1]) / product_->height;

        poDstDS->SetGeoTransform(adfGeoTransform);

        // A real application would also set the spatial reference system (projection).
        // For example:
        // const char* pszWKT = "PROJCS[\"WGS 84 / UTM zone 32N\", ...]";
        // poDstDS->SetProjection(pszWKT);

        // Get the single raster band we are writing to.
        GDALRasterBand* poBand = poDstDS->GetRasterBand(1);

        // Use RasterIO to write the entire image buffer to the file.
        CPLErr eErr = poBand->RasterIO(
            GF_Write,
            0, // X offset
            0, // Y offset
            product_->width,
            product_->height,
            product_->imageData->data(),
            product_->width,
            product_->height,
            GDT_Float32,
            0,
            0
        );

        if (eErr != CE_None) {
            throw std::runtime_error("Failed to write data to GeoTIFF file.");
        }

        // Close and free the dataset. This is a critical step to ensure data is flushed to disk.
        GDALClose(poDstDS);

        std::cout << "Successfully wrote GeoTIFF to: " << outputPath << std::endl;
        
    } catch (const std::exception& e) {
        std::cerr << "Error writing GeoTIFF: " << e.what() << std::endl;
        // Re-throw the exception to allow the main processor to handle it.
        throw;
    }
}
