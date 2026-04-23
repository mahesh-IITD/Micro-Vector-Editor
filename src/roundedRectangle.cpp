#include "roundedRectangle.hpp"
#include <QPainter>
#include <sstream>
#include <algorithm>

RoundedRectangle::RoundedRectangle(int x,int y,int w,int h,int rx,int ry, 
                const std::string& stroke, const std::string& fill, int sw)
    : GraphicsObject(stroke, fill, sw){
    this->x= x;
    this->y= y;
    this->width= w;
    this->height= h;
    this->rx= rx;     // corner radius
    this ->ry= ry;
    // Set bounding box dimensions 
    this->bbox_width = w;
    this->bbox_height = h;
}
std::shared_ptr<GraphicsObject>RoundedRectangle::clone()const{
    return std::make_shared<RoundedRectangle>(*this);
}

void RoundedRectangle::draw(QPainter& painter)const{
    QPen pen(QColor(QString::fromStdString(stroke_color))) ;
    pen.setWidth(stroke_width);
    painter.setPen(pen);
    if (fill_color =="transparent" || fill_color=="none"){
         painter.setBrush(Qt::NoBrush);
    }else {
        painter.setBrush(QColor(QString::fromStdString(fill_color)));
    }
    QRect rect(x, y, width, height);
    painter.drawRoundedRect(rect.normalized(), rx, ry);
}
std::string RoundedRectangle::toSVG() const{
    std::stringstream ss ;
    ss <<"<rect x=\""<< x <<"\" y=\""<< y << "\" width=\""<< width
       <<"\" height=\""<<height<<"\" "<<"rx=\""<< rx <<"\" ry=\"" 
       <<ry<<"\" stroke=\""<<stroke_color<<"\" "<<"stroke-width=\""
       <<stroke_width<< "\" fill=\"" <<fill_color<<"\" />" ;
    return ss.str();
}
bool RoundedRectangle::contains(int px,int py) const{
    return (px >= std::min(x,x+width) && px <= std::max(x,x+width) &&
            py >= std::min(y,y+height) && py <= std::max(y,y+height)) ;
}
void RoundedRectangle::move(int dx,int dy){ 
    x += dx;   // give shift to coordinates
    y += dy;
}
void RoundedRectangle::selection(QPainter& painter) const {
    QPen pen(Qt::blue) ;
    pen.setStyle(Qt::DashLine) ;
    pen.setWidth(2);
    painter.setPen(pen);
    painter.setBrush(Qt::NoBrush) ;
    painter.drawRect(x-5,y-5,width+10,height+10) ;
}
void RoundedRectangle::resize_as(int px,int py){
    width = px-x;     // calculating new width& height
    height = py-y;    
    bbox_width = width;
    bbox_height = height;
}

