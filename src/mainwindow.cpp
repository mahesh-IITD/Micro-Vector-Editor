#include "mainwindow.hpp"
#include "canvas.hpp"
#include "parser.hpp"
#include <QMenuBar>
#include <QToolBar>
#include <QMessageBox>
#include <QStatusBar>
#include <QFileDialog>
#include <QColorDialog>

MainWindow::MainWindow(QWidget *parent) : QMainWindow( parent) {
    resize(1200 , 800);
    setWindowTitle("Vector Editor");
    canvas = new Canvas(this);  // Initiate Canvas
    setCentralWidget(canvas); 
    createMenus();          // calling menu setters
    setupToolbar();
    statusBar()->showMessage("Ready for you", 2000);      // for 2000 ms = 2 sec 
}
MainWindow::~MainWindow() {}       // default destructor
void MainWindow::createMenus() {
    QMenu *File = menuBar()->addMenu("File");      // it become title for these funtions on canvas
    File->addAction("New", QKeySequence::New, [this] () {
        if(QMessageBox::question(this,"New","Clear?",QMessageBox::Yes|QMessageBox::No)==QMessageBox::Yes)
            canvas-> removeall();                    // this just clear all avaible objects on canvas
    });
    File->addAction("Open..", QKeySequence::Open, this, &MainWindow::onOpen);
    File->addAction("Save", QKeySequence::Save, this, &MainWindow::onSave);
    File->addAction("Save As..", QKeySequence::SaveAs, this, &MainWindow::onSaveAs);
    File-> addSeparator( ) ;
    File->addAction("Quit", QKeySequence::Quit,this,&QWidget::close );      // simply close program 
}
// implementing funtionality  for file menus
void MainWindow::onOpen() {
    QString fn = QFileDialog::getOpenFileName(this, "Open SVG", "", "SVG Files (*.svg)");
    if (!fn.isEmpty()) {
        file_path = fn ;
        canvas->loadShapes( Parser:: loadSVG( fn.toStdString()) ) ;
        statusBar()-> showMessage ("opened: " + fn, 2000);
    }
}
void MainWindow::onSave(){
    if (file_path.isEmpty()) onSaveAs();      // checking which save
    else {
        Parser::saveSVG(file_path.toStdString(),canvas->getShapes());
        statusBar()->showMessage("saved: " + file_path, 2000);      // shown for 2 sec
    }
}
void MainWindow::onSaveAs(){
    QString fn = QFileDialog::getSaveFileName( this, "Save As", "", "SVG Files (*.svg)");
    if (!fn.isEmpty()) {
        if (!fn.endsWith (".svg")) fn += ".svg";
        file_path = fn ;
        onSave() ;
   }
}
void MainWindow::setupToolbar() {
    //TOP TOOLBAR: History & Shapes
    QToolBar *topBar = addToolBar("Top Bar");
    topBar->addAction("Undo", canvas, &Canvas::undo);
    topBar->addAction("Redo", canvas, &Canvas::redo);
    topBar->addSeparator();
    auto addT = [&](const QString &n, ToolType t) {
        connect(topBar->addAction(n), &QAction::triggered, [=](){ canvas->setTool(t); });
    };
    addT("Line",TOOL_LINE); addT("Circle",TOOL_CIRCLE);
    addT("Rect",TOOL_RECTANGLE); addT("R-rect",TOOL_ROUNDED_RECT);
    addT("Hexagon",TOOL_HEXAGON); addT("Freehand",TOOL_FREEHAND);
    addT("Text",TOOL_TEXT);

    //LEFT TOOLBAR: Manipulation, Colors & Clipboard
    QToolBar *leftBar = new QToolBar("Left Bar", this);
    addToolBar(Qt::LeftToolBarArea, leftBar);
    leftBar->setMovable(false);

    auto addL = [&](const QString &n, ToolType t) {
        connect(leftBar->addAction(n), &QAction::triggered, [=]() { canvas->setTool(t); });
    };
    addL("Select", TOOL_SELECT ); 
    addL("Resize", TOOL_RESIZE );
    leftBar->addSeparator();

    leftBar->addAction("Cut",  canvas, &Canvas::cut );
    leftBar->addAction("Copy", canvas, &Canvas::copy );
    leftBar->addAction("Paste",canvas, &Canvas::paste) ;
    leftBar->addAction("Delete", canvas, &Canvas::removepick);
    leftBar->addSeparator();

    connect(leftBar->addAction("Stroke"), &QAction::triggered, [this]() {
        QColor c = QColorDialog::getColor(Qt::black, this, "Stroke");
        if(c.isValid()) canvas->change_stroke(c.name().toStdString());
    });
    connect(leftBar->addAction("Fill"), &QAction::triggered, [this]() {
        QColor c = QColorDialog::getColor(Qt::yellow, this, "Fill", QColorDialog::ShowAlphaChannel);
        if(c.isValid()) canvas->change_fill(c.name(QColor::HexArgb).toStdString());
    });
    leftBar->addSeparator();
}