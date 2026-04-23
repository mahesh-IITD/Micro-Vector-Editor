#include "canvas.hpp"
#include "freehand.hpp"
#include <QMouseEvent>
#include <algorithm>

void Canvas::mouseMoveEvent ( QMouseEvent *m_ev) {
    QPoint cur_p = m_ev->pos();

    // Logic for drawing a new shape
    if ( is_active && ghost_obj ) {
        if ( tool_mode == TOOL_FREEHAND ) {
            // simple cast looks more natural for students
            ((Freehand*)ghost_obj)->addPoint( cur_p.x(), cur_p.y() );
        } else {
             ghost_obj->resize_as( cur_p.x(), cur_p.y() );
        }
    } 
    // Logic for moving an existing shape
    else if ( picked_obj ) {
        int dx = cur_p.x() - m_last.x();
        int dy = cur_p.y() - m_last.y();

        if ( tool_mode == TOOL_SELECT ) {
             picked_obj->move(dx, dy);
             m_last = cur_p ; // update last pos
        } else if ( tool_mode == TOOL_RESIZE ) {
             picked_obj->resize_as( cur_p.x(), cur_p.y() );
        }
    }
    this->update();
}

void Canvas::mouseReleaseEvent(QMouseEvent *m_ev) {
    // Check if we are done drawing
    if (m_ev->button() == Qt::LeftButton && is_active && ghost_obj) {
        savestate(); 
        
        // Convert to shared ptr manually
        shapes.push_back(std::shared_ptr<GraphicsObject>(ghost_obj));
        
        ghost_obj = nullptr ; 
        is_active = false; 
        this->update();
    }
}

void Canvas::savestate() {
    std::vector<std::shared_ptr<GraphicsObject>> snap ;
    // Manual loop copy
    for (size_t i = 0; i < shapes.size(); i++) {
        snap.push_back(shapes[i]->clone());
    }
    undo_list.push_back(snap); 
    redo_list.clear(); 
}
void Canvas:: undo() {
    if ( undo_list.empty())  return ;
    std::vector<std::shared_ptr<GraphicsObject>> cur_s;
    for ( auto& s : shapes) cur_s.push_back(s->clone());
    redo_list.push_back( cur_s);
    shapes= undo_list.back( );     // Get old state
    undo_list.pop_back() ;
    
    picked_obj =nullptr; 
    this->update();
}
void Canvas:: redo() {
    if ( redo_list.empty() ) return ;
     // Save current to undo
    std::vector <std::shared_ptr<GraphicsObject >> cur_s;
    for ( auto& s : shapes) cur_s.push_back( s->clone());
    undo_list.push_back( cur_s);
    shapes= redo_list. back();    // Get future state
    redo_list.pop_back();
    
    picked_obj = nullptr;
    this->update();
}