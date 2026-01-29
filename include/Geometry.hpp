#ifndef __GEOMETRY_HPP_
#define __GEOMETRY_HPP_

#include <vector>

/**
 * @struct Point
 * @brief Represents a single 2D coordinate (Longitude/Latitude or X/Y).
 */
struct Point { 
    double x; // Longitude or Projected X
    double y; // Latitude or Projected Y
};

/**
 * @struct Polygon
 * @brief Represents a geographical feature (like a country or island) 
 * composed of a sequence of connected points.
 */
struct Polygon { 
    std::vector<Point> points; 
};

#endif // __GEOMETRY_HPP_