#include <QApplication>
#include "mainwindow.hpp"

//Entry point for the Vector Editor application.
 //Initializes the Qt framework and displays the main window.
 
int main(int argc, char *argv[]) {
    QApplication app(argc, argv);   //Initialize the Qt Application context
    MainWindow window;  //Create the main application window
    window.show();  // Display the window on screen
    return app.exec();  //Enter the main event loop
}
