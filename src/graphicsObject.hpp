#ifndef GRAPHICS_OBJECT_HPP
#define GRAPHICS_OBJECT_HPP

#include <string>
#include <memory> // Required for smart pointers

class QPainter;

class GraphicsObject {
protected:
    std::string stroke_color;
    std::string fill_color;
    int stroke_width;
    int bbox_width;
    int bbox_height;

public:
    GraphicsObject(const std::string& stroke, const std::string& fill, int width);
    virtual ~GraphicsObject() = default;
    
    //create class abstract by Pure Virtual Methods
    virtual void draw(QPainter& painter) const = 0;
    virtual std::string toSVG() const = 0;
    void change_stroke(const std::string& color);
    void change_fill(const std::string& color);

    // Interaction Methods
    virtual bool contains(int px, int py) const = 0;
    virtual void move(int dx, int dy) = 0;
    virtual void selection(QPainter& painter) const = 0;
    virtual void resize_as(int px, int py) = 0;

    // Smart Pointer
    virtual std::shared_ptr<GraphicsObject> clone() const = 0; 
};

#endif // GRAPHICS_OBJECT_HPP