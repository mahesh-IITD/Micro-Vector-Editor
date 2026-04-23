#ifndef ROUNDEDRECTANGLE_HPP
#define ROUNDEDRECTANGLE_HPP
#include "graphicsObject.hpp"
#include <memory>
class RoundedRectangle : public GraphicsObject{
private:
    int x, y, width, height;
    int rx, ry; // Corner radius
public:
    RoundedRectangle(int x,int y,int w,int h,int rx,int ry, 
            const std::string& stroke,const std::string& fill,int sw);
    void draw(QPainter& painter) const override;
    std::string toSVG() const override;
    bool contains(int px,int py) const override;
    void move(int dx,int dy) override;
    void selection(QPainter& painter) const override;
    void resize_as(int px,int py) override;
    std::shared_ptr<GraphicsObject> clone() const override;
};
#endif