#include "circle.hpp"
#include <QPainter>
#include <sstream>
#include <algorithm>
#include <cmath>   // for calculation or pow and sqrt
Circle::Circle(int cx,int cy,int r, 
    const std::string& stroke,const std::string& fill,int sw)
    :GraphicsObject(stroke,fill,sw){ // using parent class
    this->r =r ; 
    this->cx =cx ;
    this->cy =cy ;
    this->bbox_width = 2*r ;
    this->bbox_height = 2*r ;
}
Circle::~Circle(){ }

void Circle::draw( QPainter& painter) const{
    QPen pen ;       // setting stroke
    pen.setColor(QColor( QString::fromStdString(stroke_color))) ;
    pen.setWidth(stroke_width ) ;
    painter.setPen(pen) ;
                        //  checking fill color 
    if (fill_color =="transparent" || fill_color=="none"){
        painter.setBrush(Qt::NoBrush ) ;
    } else {
        painter.setBrush(QColor(QString::fromStdString(fill_color)));
    }           //  main draw call
    painter.drawEllipse(QPoint(cx,cy),r,r) ;
}
std::string Circle::toSVG() const{
    std::stringstream ss;       // fromating as svg 
    ss << "<circle cx=\"" << cx << "\" cy=\"" << cy 
       << "\" r=\"" << r << "\" stroke=\"" << stroke_color 
       << "\" stroke-width=\"" << stroke_width
       << "\" fill=\"" << fill_color << "\" />" ;
    return ss.str() ;
}
bool Circle::contains(int px,int py) const{   // check is point inside !
    return (std::pow(px-cx,2) + std::pow(py-cy,2)) <=(r*r) ;
}
void Circle::selection(QPainter& painter) const{
    QPen pen(Qt::blue) ;       // selection color fix at blue
    pen.setStyle(Qt::DashLine) ;
    pen.setWidth(2) ;
    painter.setPen(pen) ; 
    painter.setBrush(Qt::NoBrush) ;
    int offset= 4;         // we add offset of 4 unit 
    painter.drawRect( cx-r-offset/2, cy-r-offset/2, 2*r +offset, 2*r +offset) ;
}
void Circle::move(int dx,int dy ){
    cx +=dx ;          // changing center coordinates
    cy +=dy ;
}
void Circle::resize_as(int px,int py){   //center same radius change
    r = (int)std::sqrt(std::pow(px-cx,2) + std::pow(py-cy,2));
    bbox_width =2*r ;  // Update bounding box
    bbox_height =2*r ;
}
std::shared_ptr<GraphicsObject> Circle::clone() const{
    return std::make_shared<Circle>(*this) ; 
}