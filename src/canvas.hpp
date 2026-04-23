#ifndef CANVAS_HPP
#define CANVAS_HPP

#include <QWidget>
#include <vector>
#include <memory> 
#include <QInputDialog> 
#include "graphicsObject.hpp"
#include "freehand.hpp"
#include "textObject.hpp"

// Tool definitions
enum  ToolType {
    TOOL_SELECT,
    TOOL_RESIZE ,
    TOOL_CIRCLE,
    TOOL_RECTANGLE ,
    TOOL_ROUNDED_RECT,
    TOOL_HEXAGON,
    TOOL_LINE,
    TOOL_FREEHAND , 
    TOOL_TEXT};

class Canvas : public QWidget{
    Q_OBJECT

private: 
    std ::vector<std::shared_ptr< GraphicsObject>> shapes ;
    std:: vector<std::vector<std::shared_ptr<GraphicsObject>>> undo_list;
    std::vector<std:: vector<std::shared_ptr<GraphicsObject>>>redo_list;
    QPoint  m_p1;        // mouse positions
    QPoint m_last;    
    GraphicsObject* ghost_obj;      // Pointers
    GraphicsObject* picked_obj ;
    std::shared_ptr<GraphicsObject>  copy_obj;    // Clipboard 
    GraphicsObject* find_object( int m_x , int m_y);
    ToolType tool_mode; 
    std::string border_col;
    std::string fill_col ;
    void savestate( );
    void mousePressEvent(QMouseEvent *event ) override;
    void mouseMoveEvent(QMouseEvent *event) override ;
    void mouseReleaseEvent (QMouseEvent *event) override;
    void paintEvent( QPaintEvent *event ) override;
    bool is_active ;
public:
    explicit Canvas (QWidget *parent =nullptr );
    virtual ~Canvas(); 
    void loadShapes(const std::vector< std::shared_ptr<GraphicsObject>>& newShapes) ;
    const std::vector<std::shared_ptr<GraphicsObject >>& getShapes() const ;    
    void addShape( std::shared_ptr<GraphicsObject> shape);
    void setTool( ToolType newTool) ;
    void undo();       
    void redo();
    void cut();     // Editing oprations 
    void  copy() ;
    void paste();
    void removepick();
    void removeall() ;   
    
    void change_fill (const std::string& color);  // changing colors
    void change_stroke (const std:: string& color);
};


#endif  // CANVAS_HPP