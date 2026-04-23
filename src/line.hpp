#ifndef LINE_HPP
#define LINE_HPP
#include "graphicsObject.hpp"
#include <memory> 

class Line : public GraphicsObject {
private:
    int x1, y1, x2, y2; // Start and End points
public:
    Line(int startX,int startY,int endX,int endY,
                const std::string& stroke,int sw);
    void draw(QPainter& painter) const override;
    std::string toSVG() const override;
    /// Interaction functions
    bool contains(int px,int py) const override;
    void move(int dx,int dy) override ;
    void selection(QPainter& painter) const override ;
    void resize_as(int px,int py) override ;

    std::shared_ptr<GraphicsObject> clone() const override;
};
#endif 