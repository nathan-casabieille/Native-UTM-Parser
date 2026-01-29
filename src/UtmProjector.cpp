#include "UtmProjector.hpp"
#include <cmath>
#include <algorithm>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

void UtmProjector::project(std::vector<Polygon>& data, int zone) {
    const double a = 6378137.0;
    const double f = 1 / 298.257223563;
    const double k0 = 0.9996;
    const double fe = 500000.0;

    // Calculate central meridian for the given zone
    double lon0 = (zone - 1) * 6.0 - 180.0 + 3.0;

    for (auto& poly : data) {
        for (auto& pt : poly.points) {
            // Normalize longitude relative to central meridian
            double dLon = pt.x - lon0;
            while (dLon > 180) dLon -= 360;
            while (dLon < -180) dLon += 360;

            // Filter: UTM is mathematically unstable beyond +/- 90 degrees of the meridian
            // For a world map, we set coordinates to NaN if they are too far to avoid "stretching"
            if (std::abs(dLon) > 80.0) {
                pt.x = std::numeric_limits<double>::quiet_NaN();
                pt.y = std::numeric_limits<double>::quiet_NaN();
                continue;
            }

            double lat = pt.y * M_PI / 180.0;
            double lonRad = (lon0 + dLon) * M_PI / 180.0;
            double lon0Rad = lon0 * M_PI / 180.0;

            double e2 = f * (2 - f);
            double ep2 = e2 / (1 - e2);
            double N = a / std::sqrt(1 - e2 * std::sin(lat) * std::sin(lat));
            double T = std::pow(std::tan(lat), 2);
            double C = ep2 * std::pow(std::cos(lat), 2);
            double A = (lonRad - lon0Rad) * std::cos(lat);

            double M = a * ((1 - e2/4 - 3*e2*e2/64 - 5*e2*e2*e2/256) * lat 
                       - (3*e2/8 + 3*e2*e2/32 + 45*e2*e2*e2/1024) * std::sin(2*lat)
                       + (15*e2*e2/256 + 45*e2*e2*e2/1024) * std::sin(4*lat)
                       - (35*e2*e2*e2/3072) * std::sin(6*lat));

            pt.x = k0 * N * (A + (1-T+C)*std::pow(A,3)/6 + (5-18*T+T*T+72*C-58*ep2)*std::pow(A,5)/120) + fe;
            pt.y = -(k0 * (M + N*std::tan(lat)*(A*A/2 + (5-T+9*C+4*C*C)*std::pow(A,4)/24 + (61-58*T+T*T+600*C-330*ep2)*std::pow(A,6)/720)));
        }
    }
}

int UtmProjector::calculateZone(double longitude) {
    int zone = static_cast<int>((longitude + 180) / 6) + 1;
    if (zone < 1) zone = 1;
    if (zone > 60) zone = 60;
    return zone;
}