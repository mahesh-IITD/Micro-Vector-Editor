#include "textObject.hpp"
#include <QFontMetrics>
#include <sstream>
TextObject::TextObject(int x, int y, const std::string& text, 
                    const std::string& color, int fontSize)
    : GraphicsObject(color, "none", 1){
    this->x=x;
    this-> y=y;
    this-> textContent=text;
    this-> fontSize=fontSize; 
}
TextObject::~TextObject(){}
void TextObject::setText(const std::string& newText){
    textContent =newText ;
}
void TextObject::draw(QPainter& painter) const{
    QPen pen(QColor(stroke_color.c_str())) ;
    painter.setPen(pen) ;      
    QFont font = painter.font( ) ;
    font.setPointSize(fontSize) ;
    painter.setFont(font);      
    painter.drawText(x,y,QString::fromStdString(textContent) );
}
void TextObject::selection(QPainter& painter) const{
    QFont font =painter.font();
    font.setPointSize(fontSize);
    QFontMetrics fm(font) ;
    // finding textbox dimentions
    int w =textContent.length() * fontSize *0.6 ; 
    int h =fontSize;
    
    QPen pen(Qt::blue) ;
    pen.setStyle(Qt::DashLine) ;
    pen.setWidth(2);
    painter.setPen(pen);
    painter.setBrush(Qt::NoBrush);
    painter.drawRect(x-5 ,y-h, w+10 ,h+5);
}
void TextObject::move(int dx, int dy) {
    x += dx;
    y += dy;
}
void TextObject::resize_as(int newX, int newY) {
}

bool TextObject::contains(int px,int py) const{
    int w= textContent.length() * fontSize *0.6 ; 
    int h= fontSize;
    return (px >=x && px <=x+ w && py >=y- h && py <= y);
}
std::string TextObject::toSVG() const{
    std::stringstream ss;
    ss <<"<text x=\""<<x<<"\" y=\""<<y<<"\" fill=\""<<stroke_color
       <<"\" font-size=\""<<fontSize<<"\">"<<textContent<< "</text>";
    return ss.str();
}
std::shared_ptr<GraphicsObject>TextObject::clone()const{
    return std::make_shared<TextObject>(x, 
                y,textContent,stroke_color,fontSize);
}