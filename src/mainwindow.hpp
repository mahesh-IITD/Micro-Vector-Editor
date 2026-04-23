#ifndef MAINWINDOW_HPP
#define MAINWINDOW_HPP

#include <QMainWindow>
#include <QString>

class Canvas;
class QAction;

class MainWindow : public QMainWindow {
    Q_OBJECT
public:
    explicit MainWindow( QWidget *parent = nullptr);
    ~MainWindow();
private slots:
    // File action slots called by menus and buttons
    void onOpen();
    void onSave();
    void onSaveAs();
private:
    Canvas *canvas;
    QString file_path;  // Stores the path for(Ctrl+S)
    void createMenus();
    void setupToolbar();
};

#endif 