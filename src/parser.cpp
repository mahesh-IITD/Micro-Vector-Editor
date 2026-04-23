#include "parser.hpp"
#include "line.hpp"
#include "rectangle.hpp"
#include "circle.hpp"
#include "roundedRectangle.hpp"
#include "hexagon.hpp"
#include "freehand.hpp"
#include "textObject.hpp"
#include <fstream>
#include <sstream>

std::string Parser::get_vals(const std::string& svglines, const std::string& key) {
    std::string search = key + "=\"";
    size_t start = svglines.find(search);      // find starting of key
    if (start == std::string::npos) return "0";    //take 0 as default if not found
    start += search.length();
    size_t end = svglines.find("\"", start);      // find end of value of key 
    return svglines.substr(start, end - start);
} 

std::vector<std::shared_ptr<GraphicsObject>> Parser::loadSVG(const std::string& filename) {
    std::vector<std::shared_ptr<GraphicsObject>> objects;
    std::ifstream file(filename);
    if (!file.is_open()) return objects;
    std::string svgline;
    while (std::getline(file, svgline)) {
        std::string s = get_vals(svgline, "stroke"), f = get_vals(svgline, "fill");
        int sw = std::stoi(get_vals(svgline, "stroke-width"));

        if (svgline.find("<line") != std::string::npos) {
            objects.push_back(std::make_shared<Line>(
                    std::stoi(get_vals(svgline, "x1")),
                    std::stoi(get_vals(svgline, "y1")),
                    std::stoi(get_vals(svgline, "x2")),
                    std::stoi(get_vals(svgline, "y2")), s, sw));

        } else if (svgline.find("<rect") != std::string::npos) {
            int x = std::stoi(get_vals(svgline, "x"));
            int y = std::stoi(get_vals(svgline, "y"));
            int w = std::stoi(get_vals(svgline, "width")) ;
            int h = std::stoi(get_vals(svgline, "height"));
            if (get_vals(svgline, "rx") != "0") {
                objects.push_back(std::make_shared<RoundedRectangle>(
                    x, y, w, h, std::stoi(get_vals(svgline, "rx")),
                    std::stoi(get_vals(svgline, "ry")), s, f, sw));
            }else objects.push_back(std::make_shared<Rectangle>(x,y,w,h,s,f,sw));

        } else if (svgline.find("<circle") != std::string::npos) {
            objects.push_back(std::make_shared<Circle>(
                    std::stoi(get_vals(svgline, "cx")),
                    std::stoi(get_vals(svgline, "cy")), 
                    std::stoi(get_vals(svgline, "r")), s, f, sw));

        } else if (svgline.find("<polygon") != std::string::npos) {
            std::stringstream ss(get_vals(svgline, "points")); 
            int px, py; char c; ss >> px >> c >> py;
            objects.push_back(std::make_shared<Hexagon>(
                    px, py + 50, 50, 0, s, f, sw));
                    
        } else if (svgline.find("<polyline") != std::string::npos) {
            auto fh = std::make_shared<Freehand>(s, sw); 
            std::stringstream ss(get_vals(svgline, "points")); 
            std::string seg;
            while(std::getline(ss, seg, ' ')) {
                size_t c = seg.find(',');
                if (c != std::string::npos) fh->addPoint(
                    std::stoi(seg.substr(0, c)),
                     std::stoi(seg.substr(c+1)));
            }
            objects.push_back(fh);
        } else if (svgline.find("<text") != std::string::npos) {
            int x = std::stoi(get_vals(svgline, "x")), y = std::stoi(get_vals(svgline, "y"));
            int fs = std::stoi(get_vals(svgline, "font-size"));
            size_t start = svgline.find(">") + 1, end = svgline.find("</text>");
            objects.push_back(std::make_shared<TextObject>(
                x, y, svgline.substr(start, end - start), f, fs));
        }
    }
    return objects;
}
void Parser::saveSVG(const std::string& filename,
        const std::vector<std::shared_ptr<GraphicsObject>>& shapes) {
    std::ofstream file;
    file.open(filename);
    if (!file.is_open()) return;
        // svg header tag
    file << "<svg width=\"1200\" height=\"800\" xmlns=\"http://www.w3.org/2000/svg\">\n";
    
    for (const auto& shape : shapes) {
        if (shape) {
            // This calls the specific toSVG() 
            file << "  " << shape->toSVG() << "\n";
        }
    }
    
    file << "</svg>";
    file.close();
}