#include "ShapefileParser.hpp"
#include <fstream>
#include <stdexcept>

ShapefileParser::ShapefileParser(const std::string& path) : filePath(path) {}

uint32_t ShapefileParser::swapEndian(uint32_t val) {
    // Shapefiles use Big Endian for file length and record headers
    return ((val << 24) & 0xff000000) | ((val << 8) & 0x00ff0000) |
           ((val >> 8) & 0x0000ff00) | ((val >> 24) & 0x000000ff);
}

std::vector<Polygon> ShapefileParser::getPolygons() {
    std::ifstream shp(filePath, std::ios::binary);
    if (!shp) throw std::runtime_error("Could not open .shp file: " + filePath);

    // Read file length (pos 24). Length is stored in 16-bit words.
    shp.seekg(24);
    uint32_t fileLengthWords;
    shp.read(reinterpret_cast<char*>(&fileLengthWords), 4);
    uint32_t totalBytes = swapEndian(fileLengthWords) * 2;

    std::vector<Polygon> world;
    shp.seekg(100); // Skip the 100-byte main header

    while (static_cast<uint32_t>(shp.tellg()) < totalBytes) {
        // Record header contains Record Number (4b) and Content Length (4b)
        uint32_t recordHeader[2];
        shp.read(reinterpret_cast<char*>(recordHeader), 8);
        uint32_t contentLen = swapEndian(recordHeader[1]) * 2;
        auto nextPos = shp.tellg() + static_cast<std::streamoff>(contentLen);

        int32_t type;
        shp.read(reinterpret_cast<char*>(&type), 4);
        
        if (type == 5) { // Type 5 = Polygon
            shp.seekg(32, std::ios::cur); // Skip Bounding Box (4 doubles)
            
            int32_t numParts, numPoints;
            shp.read(reinterpret_cast<char*>(&numParts), 4);
            shp.read(reinterpret_cast<char*>(&numPoints), 4);

            // Read part indices and raw point coordinates
            std::vector<int32_t> parts(numParts);
            shp.read(reinterpret_cast<char*>(parts.data()), numParts * 4);
            std::vector<double> coords(numPoints * 2);
            shp.read(reinterpret_cast<char*>(coords.data()), numPoints * 16);

            // Create a Polygon for each 'part' in the record
            for (int i = 0; i < numParts; ++i) {
                Polygon poly;
                int start = parts[i];
                int end = (i == numParts - 1) ? numPoints : parts[i+1];
                for (int p = start; p < end; ++p) {
                    poly.points.push_back({coords[p*2], coords[p*2+1]});
                }
                world.push_back(poly);
            }
        }
        shp.seekg(nextPos); // Jump to next record start
    }
    return world;
}