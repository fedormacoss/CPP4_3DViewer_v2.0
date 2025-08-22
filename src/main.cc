#include "view/main_window.h"
#include <QApplication>

int main(int argc, char* argv[]) {
    QApplication app(argc, argv);  
    
    s21::MainWindow mainWindow;  
    mainWindow.show(); 
    
    return app.exec();  
}