#include "graphicsObject.hpp"

// Constructor
GraphicsObject::GraphicsObject(const std::string& stroke,
                const std::string& fill, int width){
    stroke_color =stroke;
    fill_color = fill; 
    stroke_width= width;              
    bbox_width = 0;
    bbox_height = 0;
}

// NOTE: Destructor as defined as '= default' in the .hpp file

void GraphicsObject::change_stroke(const std::string& color) {
    stroke_color = color;
}

void GraphicsObject::change_fill(const std::string& color) {
    fill_color = color;
}