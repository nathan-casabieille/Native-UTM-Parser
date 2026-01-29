#ifndef __SHAPEFILE_PARSER_HPP_
#define __SHAPEFILE_PARSER_HPP_

#include <string>
#include <vector>
#include <stdint.h>
#include "Geometry.hpp"

/**
 * @class ShapefileParser
 * @brief Handles low-level binary parsing of ESRI Shapefiles (.shp).
 * * This class opens a binary file, parses the global header, and iterates through
 * individual records to extract polygon geometry.
 */
class ShapefileParser {
public:
    /**
     * @param path The filesystem path to the .shp file.
     */
    explicit ShapefileParser(const std::string& path);

    /**
     * @brief Parses the file and extracts all polygons.
     * @return A vector of Polygon structures containing raw Longitude/Latitude.
     * @throws std::runtime_error If the file is missing or corrupted.
     */
    std::vector<Polygon> getPolygons();

private:
    std::string filePath;

    /**
     * @brief Converts a 32-bit unsigned integer from Big Endian to Little Endian.
     * Shapefile headers use Big Endian, while x86/ARM CPUs typically use Little Endian.
     */
    uint32_t swapEndian(uint32_t val);
};

#endif // __SHAPEFILE_PARSER_HPP_