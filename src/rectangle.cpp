#include "rectangle.hpp"
#include <QPainter>
#include <sstream>
#include <algorithm>

Rectangle::Rectangle(int x,int y,int w,int h,const std::string& stroke, 
                        const std::string& fill, int sw)
    : GraphicsObject(stroke, fill, sw) {
    this->x= x;
    this->y= y;
    this->width= w;
    this->height= h;
    // Set bounding box dimensions 
    this->bbox_width = w;
    this->bbox_height = h;
}
std::shared_ptr<GraphicsObject> Rectangle::clone() const{
    return std::make_shared<Rectangle>(*this);
}

void Rectangle::draw(QPainter& painter) const {
    QPen pen(QColor(QString::fromStdString(stroke_color)));
    pen.setWidth(stroke_width);
    painter.setPen(pen);
    if (fill_color == "transparent" || fill_color == "none") {
        painter.setBrush(Qt::NoBrush);
    } else {
        painter.setBrush(QColor(QString::fromStdString(fill_color)));
    }
    painter.drawRect(x,y,width,height);
}
std::string Rectangle::toSVG() const {
    std::stringstream ss;
    ss << "<rect x=\"" << x << "\" y=\"" << y << "\" "
       << "width=\"" << width << "\" height=\"" << height << "\" "
       << "stroke=\"" <<stroke_color<< "\" stroke-width=\"" 
       << stroke_width<< "\" "<< "fill=\"" <<fill_color<<"\" />";
    return ss.str();
}
bool Rectangle::contains(int px, int py) const {
    return (px >=x && px <= x+width && py >=y && py <= y+height);
}
void Rectangle::move(int dx,int dy){
    x += dx; //shift cordinates
    y += dy;
}
void Rectangle::selection(QPainter& painter) const{
    QPen pen(Qt::blue) ;
    pen.setStyle(Qt::DashLine) ;
    pen.setWidth(2);
    painter.setPen(pen);
    painter.setBrush(Qt::NoBrush);
    painter.drawRect(x-5,y-5,width+10,height+10) ;
}
void Rectangle::resize_as(int px, int py) {
    width = px - x;
    height = py - y;
    bbox_width = width;
    bbox_height = height;
}