#ifndef __UTM_PROJECTOR_HPP_
#define __UTM_PROJECTOR_HPP_

#include "Geometry.hpp"

/**
 * @class UtmProjector
 * @brief Handles transformation from WGS84 Lat/Long to UTM Easting/Northing.
 */
class UtmProjector {
public:
    /**
     * @brief Transforms geographic coordinates into UTM projection.
     * @param data Reference to the vector of polygons to be projected.
     * @param zone The UTM zone (1-60).
     */
    static void project(std::vector<Polygon>& data, int zone);
    
    /**
     * @brief Helper to determine the UTM zone based on longitude.
     * @param longitude Longitude in decimal degrees.
     * @return UTM Zone number.
     */
    static int calculateZone(double longitude);
};

#endif