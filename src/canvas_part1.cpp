#include "canvas.hpp"
#include "line.hpp"
#include "rectangle.hpp"
#include "circle.hpp"
#include "roundedRectangle.hpp"
#include "hexagon.hpp"
#include "freehand.hpp"
#include "textObject.hpp"
#include <QPainter>
#include <QPalette>
#include <QMouseEvent>
#include <QInputDialog>
// Main constructor for our drawing area
Canvas::Canvas ( QWidget *parent) : QWidget(parent) {
    tool_mode =  TOOL_SELECT;    
    is_active = false ;          

    border_col = "black";       // Default colors for the brush
    fill_col ="transparent";   
    ghost_obj = nullptr;        
    picked_obj = nullptr ;       
    copy_obj = nullptr;         

    QPalette p = this->palette( );
    p.setColor(QPalette::Window, Qt::white);   // Background color settings
    this->setPalette(p);
    this->setAutoFillBackground(true) ;   
}
Canvas::~Canvas () {}
GraphicsObject* Canvas:: find_object (int m_x, int m_y) {
    // Go backward so we find the top most shape first
    for (int i = (int)shapes.size() - 1; i >= 0; i-- ) {
        if (shapes[i]->contains(m_x , m_y)) {
            return shapes[ i].get();
        }
    }return nullptr ;
}
void Canvas::paintEvent( QPaintEvent* e) {
    QPainter qp(this );  
    qp.setRenderHint( QPainter::Antialiasing);
    for (size_t k = 0 ; k < shapes.size(); k++) {
        shapes[k]-> draw(qp);            // Draw every object in the list
    }
    if (ghost_obj) ghost_obj->draw(qp);
    if (picked_obj) picked_obj->selection( qp);  // Highlight whatever is selected
}
void Canvas::mousePressEvent(QMouseEvent *m_ev) {
    if (m_ev->button() != Qt::LeftButton) return;
    m_p1 = m_ev->pos(); // m_p1 for mouse-point-1
    m_last = m_p1; 

    switch (tool_mode) {
        case TOOL_SELECT :
        case TOOL_RESIZE:  {
            GraphicsObject* item= find_object( m_p1.x(), m_p1.y());
            if (item) { // If it's not on top, move it to the end of the list
                if (shapes.back().get() !=item) {
                    savestate() ;
                    for (int j = 0 ; j < (int)shapes.size(); j++) {
                        if (shapes[j].get() == item)  {
                            auto temp = shapes[j] ;
                            shapes.erase( shapes.begin() + j);
                            shapes.push_back (temp);
                            break ;
                        }
                    }
                } picked_obj =item;
            } else {
                picked_obj =nullptr;
            } break ;
        }
        case TOOL_TEXT : {
            bool text_ok;
            QString msg= QInputDialog:: getText( this, "Add Text", "Message:", QLineEdit::Normal, "", &text_ok);
            if (text_ok && !msg.isEmpty() ) {
                savestate() ;
                shapes.push_back(std:: make_shared<TextObject>(m_p1.x(), m_p1.y(), msg.toStdString(), border_col, 20));
            }
            is_active =false;
            picked_obj = nullptr;
            break;
        }default : {    // Handle all shape tools
            is_active = true; 
            picked_obj  = nullptr;
            int px = m_p1.x(), py = m_p1.y() ;
            if (tool_mode == TOOL_LINE ) ghost_obj = new Line(px, py, px, py, border_col, 3);
            else if ( tool_mode ==  TOOL_CIRCLE) ghost_obj = new Circle(px, py, 0, border_col, fill_col, 3);
            else if ( tool_mode == TOOL_RECTANGLE ) ghost_obj = new Rectangle(px, py, 0, 0, border_col, fill_col, 3);
            else if ( tool_mode == TOOL_HEXAGON ) ghost_obj = new Hexagon(px, py, 0, 0, border_col, fill_col, 3);
            else if ( tool_mode == TOOL_ROUNDED_RECT) ghost_obj = new RoundedRectangle(px, py, 0, 0, 20, 20, border_col, fill_col, 3);
            else if ( tool_mode == TOOL_FREEHAND ) {
                Freehand* free_ptr = new Freehand( border_col, 3);
                free_ptr->addPoint(px, py ); 
                ghost_obj = free_ptr;
            } break ;
        }
    }this->update();
}
#include "moc_canvas.cpp"