#include "ShapefileParser.hpp"
#include "UtmProjector.hpp"
#include "SvgRenderer.hpp"
#include <iostream>

int main(int argc, char **argv) {
    try {
        if (argc < 3) {
            std::cerr << "Usage: " << argv[0] << " <input_shp> <output_svg> [zone]" << std::endl;
            return 1;
        }

        ShapefileParser parser(argv[1]);
        auto data = parser.getPolygons();

        if (data.empty()) throw std::runtime_error("No geometry found in shapefile.");

        // Automatically detect zone if not provided as 3rd argument
        int zone = (argc == 4) ? std::stoi(argv[3]) : UtmProjector::calculateZone(data[0].points[0].x);
        
        std::cout << "Targeting UTM Zone: " << zone << std::endl;
        UtmProjector::project(data, zone);

        SvgRenderer renderer(argv[2]);
        renderer.render(data);

        std::cout << "Success! SVG generated." << std::endl;
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
        return 1;
    }
    return 0;
}