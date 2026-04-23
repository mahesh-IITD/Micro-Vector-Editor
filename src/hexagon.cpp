#include "hexagon.hpp"
#include <QPainter> 
#include <QPen>   
#include <cmath>     // for calculating and angle and all
#include <sstream>


Hexagon::Hexagon( int cx,int cy,int size, int rotation,const std::string& stroke,
                 const std::string& fill, int width)
    :GraphicsObject(stroke,fill ,width){
    this->cx = cx;
    this->cy = cy;
    this->size = size;
    this-> rotation= rotation;
    
 }
Hexagon::~Hexagon(){}
void Hexagon::draw(QPainter& painter)const{
    QPolygon poly ;         // for all coordinates
    for (int i=0 ;i<6 ;++i){   // finding 6 coordinates by rotation
        double degree= 60*i -90 +rotation ;   // -90 for making it pointy_top
        double radian= M_PI/180 * degree;
        int px = cx + (int)(size*cos(radian)) ;
        int py = cy + (int)(size*sin(radian)) ;
        poly << QPoint(px,py);
    }
    QPen pen(QColor(stroke_color.c_str( )));
    pen.setWidth(stroke_width) ;
    painter.setPen(pen);
    painter.setBrush(QColor( fill_color.c_str()));
    painter.drawPolygon(poly) ;
}
bool Hexagon::contains(int x,int y) const{   
    // inside square area (size X size) 
    if (x >= cx-size && x <= cx+size &&
            y >= cy-size && y <= cy+size){
        return true;
    }else return false;
}
void Hexagon::selection(QPainter& painter)const{
    QPen pen(Qt::blue);       // selection color is blue
    pen.setWidth(2) ;
    pen.setStyle(Qt::DashLine) ;
    painter.setPen(pen);
    painter.setBrush(Qt::NoBrush) ;
    painter.drawRect(cx-size-5,cy-size-5,2*size +10 ,2*size+10);
}
void Hexagon::move(int dx,int dy ){
    cx = cx + dx;   //shifting coordinates
    cy = cy + dy;
}
void Hexagon::resize_as(int x,int y){
    int dx = x-cx ;    // distance from center
    int dy = y-cy ;
    size =std::sqrt(dx*dx + dy*dy) ;   // calcualating new size 
 } 

std::string Hexagon::toSVG( )const{
    std::stringstream ss ; 
    ss << "<polygon points=\"" ;
    for (int i=1; i<6 ;++i){   // adding all 6 corners
        int degree= 60*i - 90 +rotation ;
        double radian= (M_PI/180)*degree;  
        int px = cx+ size*cos(radian);   // x,y coordinates by trigo
        int py = cy+ size*sin(radian) ;
        ss << px<<","<<py<<" " ;
    }  
         // adding style properties
    ss <<"\" stroke=\""<<stroke_color<<"\" stroke-width=\""
       <<stroke_width<<"\" fill=\""<<fill_color<<"\" />";
    return ss.str() ;
}

std::shared_ptr<GraphicsObject>Hexagon::clone() const{
    return std::make_shared<Hexagon>(cx,cy,size,rotation,stroke_color,
                                    fill_color,stroke_width );
}