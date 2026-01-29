#ifndef __SVG_RENDERER_HPP_
#define __SVG_RENDERER_HPP_

#include "Geometry.hpp"
#include <string>
#include <cmath>

/**
 * @class SvgRenderer
 * @brief Generates a Scalable Vector Graphics (SVG) file from polygon data.
 */
class SvgRenderer {
public:
    /**
     * @param path The output file path (e.g., "map.svg").
     */
    explicit SvgRenderer(const std::string& path);

    /**
     * @brief Creates the SVG file and draws all polygons.
     * * Uses a predefined viewport and styling (colors, stroke-width).
     * @param data The projected polygon data to render.
     */
    void render(const std::vector<Polygon>& data);

private:
    std::string outPath;
};

#endif // __SVG_RENDERER_HPP_