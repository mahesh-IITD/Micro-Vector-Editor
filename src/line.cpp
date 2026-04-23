#include "line.hpp"
#include <QPainter>
#include <cmath>
#include <algorithm>
#include <sstream>

Line::Line(int startX, int startY, int endX, int endY,
                     const std::string& stroke, int sw)
    : GraphicsObject(stroke, "transparent", sw){
    // Lines don't have a "fill"
    this -> x1= startX;
    this -> y1= startY;
    this -> x2= endX;
    this-> y2= endY;
    // Calculate bounding box roughly
    this->bbox_width = std::abs(x2 - x1);
    this->bbox_height = std::abs(y2 - y1);
}

void Line::draw(QPainter& painter) const{
    QPen pen(QColor(QString::fromStdString(stroke_color)));
    pen.setWidth(stroke_width);
    painter.setPen(pen);
    painter.drawLine(x1,y1,x2,y2);
}
std::shared_ptr<GraphicsObject> Line::clone() const{
    return std::make_shared<Line>(*this);
}
std::string Line::toSVG() const{
    std::stringstream ss ;
    ss << "<line x1=\"" <<x1<< "\" y1=\""<<y1<< "\" "
       << "x2=\"" <<x2<<"\" y2=\"" <<y2<< "\" "
       << "stroke=\"" <<stroke_color<< "\" stroke-width=\"" 
       <<stroke_width<<"\" />" ;
    return ss.str();
}
// by traingule method
bool Line::contains(int px,int py) const{
    //  Calculate total length of line
    double total_len = std::sqrt(std::pow(x2-x1,2) + std::pow(y2-y1,2));
    // Calculate distance of mouse to line ends
    double d1=std::sqrt(std::pow(px-x1,2) + std::pow(py-y1,2));
    double d2=std::sqrt(std::pow(px-x2,2) + std::pow(py-y2,2));
    // if (d1+d2) is almost same as total_len 
    double buffer = 5.0 +(stroke_width / 2.0);
    return (d1+d2) <= (total_len + buffer);
}
void Line::move(int dx,int dy){
    x1 += dx; y1 += dy ;  // shift points
    x2 += dx; y2 += dy ;
}
void Line::resize_as(int px, int py){
    x2 = px ;   // We  move the END point
    y2 = py ;
    // Update bounding box
    const_cast<Line*>(this)->bbox_width = std::abs(x2-x1);
    const_cast<Line*>(this)->bbox_height = std::abs(y2-y1) ;
}
void Line::selection(QPainter& painter) const{
    QPen pen(Qt::blue) ;
    pen.setStyle(Qt::DashLine);
    pen.setWidth(2);
    painter.setPen(pen);
    painter.drawLine(x1,y1,x2,y2) ;
    painter.setBrush(Qt::blue);
    painter.drawEllipse(QPoint(x1,y1),10,10) ; // add curves on ends
    painter.drawEllipse(QPoint(x2,y2),10,10) ;
}