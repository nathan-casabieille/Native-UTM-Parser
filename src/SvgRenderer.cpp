#include "SvgRenderer.hpp"
#include <fstream>
#include <limits>
#include <iomanip>
#include <cmath>

SvgRenderer::SvgRenderer(const std::string& path) : outPath(path) {}

void SvgRenderer::render(const std::vector<Polygon>& data) {
    if (data.empty()) return;

    double minX = std::numeric_limits<double>::max(), minY = minX;
    double maxX = -minX, maxY = -minX;

    // Find bounds using only valid (finite) numbers
    for (const auto& poly : data) {
        for (const auto& pt : poly.points) {
            if (std::isfinite(pt.x) && std::isfinite(pt.y)) {
                if (pt.x < minX) minX = pt.x; if (pt.x > maxX) maxX = pt.x;
                if (pt.y < minY) minY = pt.y; if (pt.y > maxY) maxY = pt.y;
            }
        }
    }

    std::ofstream svg(outPath);
    // Use fixed decimals to avoid scientific notation like '1.2e+06' which SVGs hate
    svg << std::fixed << std::setprecision(2);

    double width = maxX - minX;
    double height = maxY - minY;

    svg << "<svg xmlns='http://www.w3.org/2000/svg' viewBox='" 
        << minX << " " << minY << " " << width << " " << height << "' "
        << "style='background:#2c3e50'>\n";
        
    for (const auto& poly : data) {
        svg << "<polyline fill='#e67e22' stroke='#ecf0f1' stroke-width='" << width/2000.0 << "' points='";
        bool hasPoints = false;
        for (const auto& pt : poly.points) {
            if (std::isfinite(pt.x) && std::isfinite(pt.y)) {
                svg << pt.x << "," << pt.y << " ";
                hasPoints = true;
            }
        }
        svg << "' />\n";
    }
    svg << "</svg>";
}