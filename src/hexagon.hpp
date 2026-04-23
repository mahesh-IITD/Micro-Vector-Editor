#ifndef HEXAGON_HPP
#define HEXAGON_HPP
#include "graphicsObject.hpp"
#include <QPainter> 

class Hexagon : public GraphicsObject{
public:
    Hexagon(int cx,int cy,int size,int rotation,
         const std::string& stroke,const std::string& fill,int width) ;
    ~Hexagon() ;
    void draw(QPainter& painter) const override ;
    bool contains(int x,int y ) const override ;
    void selection(QPainter& painter) const override ;
    void move(int dx,int dy ) override ;
    void resize_as(int x,int y ) override ;
    
    std::string toSVG() const override ;
    std::shared_ptr<GraphicsObject>clone() const override ;
private:
    int cx;   // center x
    int cy;   // center x
    int size;    // radius size
    int rotation;
};

#endif // HEXAGON_HPP