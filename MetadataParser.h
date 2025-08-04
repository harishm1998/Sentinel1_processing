// metadata/MetadataParser.h
#pragma once

#include <string>
#include <memory>
#include "S1Product.h"

/**
 * @class MetadataParser
 * @brief Parses the XML metadata files of a Sentinel-1 product.
 *
 * This class is responsible for reading the various XML files within the
 * extracted .SAFE directory, such as manifest.safe and the annotation XMLs,
 * to extract key information like calibration constants, image dimensions,
 * and georeferencing data. It populates an S1Product object with this data.
 */
class MetadataParser {
public:
    /**
     * @brief Constructor for the MetadataParser.
     * @param safePath The path to the root directory of the extracted SAFE product.
     */
    explicit MetadataParser(const std::string& safePath);

    /**
     * @brief Parses the metadata and loads the image data.
     * @throw std::runtime_error if parsing fails or files are not found.
     */
    void parse();

    /**
     * @brief Get the populated S1Product object.
     * @return A shared pointer to the S1Product object.
     */
    std::shared_ptr<S1Product> getProduct() const;

private:
    std::string safePath_;
    std::shared_ptr<S1Product> product_;
};
