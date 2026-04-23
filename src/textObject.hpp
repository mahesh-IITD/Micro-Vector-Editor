#ifndef TEXTOBJECT_HPP
#define TEXTOBJECT_HPP
#include "graphicsObject.hpp"
#include <string>
#include <QPainter>
class TextObject : public GraphicsObject {
public:
    TextObject(int x, int y, const std::string& text, const std::string& color, int fontSize);
    ~TextObject();
    void draw(QPainter& painter) const override;
    void selection(QPainter& painter) const override;
    void move(int dx, int dy) override;
    void resize_as(int x, int y) override; 
    bool contains(int x, int y) const override;
    std::string toSVG() const override;
    std::shared_ptr<GraphicsObject> clone() const override;
    void setText(const std::string& newText);
private:
    int x, y;
    std::string textContent;
    int fontSize;
};
#endif