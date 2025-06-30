#include "view/main_window.h"
#include <QApplication>

int main(int argc, char* argv[]) {
    QApplication app(argc, argv);  // Создание приложения Qt
    
    s21::MainWindow mainWindow;  // Создание главного окна
    mainWindow.show();  // Отображение окна
    
    return app.exec();  // Запуск основного цикла
}