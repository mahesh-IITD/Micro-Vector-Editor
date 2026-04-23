#include "canvas.hpp"
#include  <algorithm>

void Canvas::setTool(ToolType t ) { 
    tool_mode = t ; 
    picked_obj= nullptr; 
    update() ; 
}

void  Canvas:: removepick( ) {
    if ( !picked_obj) return ;
    savestate(); 
    auto it = std:: remove_if(shapes.begin(), shapes.end(), [this]( auto& s) { 
        return s.get()== picked_obj; 
    });
    shapes.erase(it, shapes.end()); 
    picked_obj = nullptr; 
    update() ;
}

void Canvas ::change_stroke(const std:: string& c) {
    border_col = c ;
    if ( picked_obj) { 
        savestate() ; 
        picked_obj->change_stroke( c); 
        update() ; 
    }
}
void Canvas::change_fill(const std::string& c) {
    fill_col = c;
    if (picked_obj) { 
        savestate(); 
        picked_obj -> change_fill(c); 
        update() ; 
    }
}

void Canvas:: cut( ) { 
    if (picked_obj) { 
        copy() ; 
        removepick() ; 
    } 
}
void Canvas:: copy() {
    if (!picked_obj) return; 
    for (size_t i =  0; i < shapes.size(); i++) {
        if (shapes[i].get() == picked_obj ) {
            copy_obj =shapes[i]-> clone( );
            break ; 
        }
    }
}
void Canvas::paste() {
    if (copy_obj ) {
        savestate(); 
        auto new_thing = copy_obj->clone() ;
        // Offset it slightly so we can see it
        new_thing-> move(20 , 20);
        
        shapes.push_back( new_thing); 
        picked_obj= new_thing.get() ; 
        update();
    }}
void Canvas:: addShape (std::shared_ptr<GraphicsObject> s) { 
    savestate (); 
    shapes. push_back(s); 
    update (); 
}

const std::vector<std ::shared_ptr<GraphicsObject>>& Canvas::getShapes() const { 
    return shapes; 
}

void Canvas:: loadShapes(const std ::vector<std::shared_ptr<GraphicsObject>>& s) { 
    shapes = s; 
    undo_list.clear() ; 
    redo_list.clear(); 
    update( ); 
}
void Canvas:: removeall() { 
    savestate(); 
    shapes.clear (); 
    picked_obj =nullptr; 
    update(); 
}