#ifndef FREEHAND_HPP
#define FREEHAND_HPP

#include "graphicsObject.hpp"
#include <vector>
#include <QPoint>
#include <QPainter> 

class Freehand : public GraphicsObject{
public:
    Freehand(const std::string& stroke,int width);
    ~Freehand() ;

    void addPoint(int x,int y) ;
    void draw(QPainter& painter) const override ; 
    void selection(QPainter& painter ) const override ;
    void move( int dx,int dy) override ;
    void resize_as( int x,int y) override ;
    bool contains( int x,int y) const override ;
    std::string toSVG() const override ;
    std::shared_ptr<GraphicsObject>clone() const override ;

    const std::vector<QPoint>& getPoints() const ;

private:
    std::vector<QPoint> points;  // for storing all points   
} ;
#endif