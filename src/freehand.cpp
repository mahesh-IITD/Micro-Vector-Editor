#include "freehand.hpp"
#include <sstream>
#include <limits>                // Required for min/max

Freehand::Freehand(const std::string& stroke, int width)
    : GraphicsObject(stroke, "none", width) {   // not fillable
}
Freehand::~Freehand() {}

void Freehand::addPoint(int x,int y){
    points.push_back(QPoint(x,y)) ;
}

void Freehand::draw(QPainter& painter ) const{
    QPen pen(QColor(stroke_color.c_str()));
    pen.setWidth(stroke_width) ;
    painter.setPen(pen);     
    painter.setBrush(Qt::NoBrush);
    
    if ( !points.empty()){
        painter.drawPolyline(points.data(), points.size());
    }
}

void Freehand::selection(QPainter& painter) const {
    if (points.empty()) return;
    int minX =std::numeric_limits<int>::max() ;
    int minY =std::numeric_limits<int>::max() ;
    int maxX =std::numeric_limits<int>::min() ;
    int maxY =std::numeric_limits<int>::min() ;
    for (const auto& p : points) {
        if (p.x() < minX) minX = p.x();
        if (p.x() > maxX) maxX = p.x();
        if (p.y() < minY) minY = p.y();
        if (p.y() > maxY) maxY = p.y();
    }
    QPen pen(Qt::blue, 2, Qt::DashLine);
    painter.setPen(pen);
    painter.setBrush(Qt::NoBrush);
    painter.drawRect(minX - 5, minY - 5, (maxX - minX) + 10, (maxY - minY) + 10);
}
void Freehand::move(int dx,int dy){
    for (auto& p : points){   // shift every point
        p.setX(p.x() +dx) ;
        p.setY(p.y() +dy) ;
    }
}
void Freehand::resize_as(int x,int y){
    // unable to resize 
}
bool Freehand::contains(int x,int y) const{
    for (const auto& p : points){   // simply checking 10 units from drawing
        if (abs(p.x() - x) < 10 && abs(p.y() - y) < 10) return true;
    }
    return false;
}
std::string Freehand::toSVG() const{
    std::stringstream ss;
    ss << "<polyline points=\"";      // adding name
    for (const auto& p : points) {
        ss << p.x() << "," << p.y() << " ";        // adding all points
    } 
    ss << "\" stroke=\"" << stroke_color << "\" stroke-width=\"" 
       << stroke_width << "\" fill=\"none\" />";   // adding other properties
    return ss.str();
}
std::shared_ptr<GraphicsObject> Freehand::clone() const{
    auto clone = std::make_shared<Freehand>(stroke_color,stroke_width);
    for(const auto& p : points){
        clone->addPoint(p.x(), p.y());
    }
    return clone;
}

const std::vector<QPoint>& Freehand::getPoints() const{
    return points;
}