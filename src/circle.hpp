#ifndef CIRCLE_HPP
#define CIRCLE_HPP
#include "graphicsObject.hpp"
#include <memory>        // used for smart pointers

class Circle : public GraphicsObject{
private:
    int cx, cy;   // center coordinates
    int r;
public:
    Circle(int cx,int cy,int r,const std::string& stroke, 
        const std::string& fill,int sw) ;
    ~Circle();
    void draw(QPainter& painter) const override ;     //to draw
    std::string toSVG() const override ;             // to save as svg

    // intractions with canvas
    bool contains(int px,int py) const override;
    void selection(QPainter& painter) const override ;
    void move(int dx,int dy) override ;
    void resize_as(int px,int py) override;

    // Smart Pointer Clone for undo redo
    std::shared_ptr<GraphicsObject> clone() const override ;
} ;

#endif // CIRCLE_HPP