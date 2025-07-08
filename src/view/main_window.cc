#include "main_window.h"
#include <QMenuBar>      
#include <QMenu>        
#include <QAction>       
#include <QStatusBar>    
#include <QSplitter>
#include <QFileInfo>

namespace s21 {

MainWindow::MainWindow(QWidget* parent) 
    : QMainWindow(parent), 
      opengl_widget_(new OpenGLWidget(this)),
      control_panel_(new ControlPanel(this)) {
    
    opengl_widget_->SetController(&controller_);
    CreateUI();
    resize(1000, 600);
    setWindowTitle("3D Viewer");

    connect(control_panel_, &ControlPanel::ProjectionChanged, this, [this](int index) {
        opengl_widget_->SetProjectionType(
            static_cast<OpenGLWidget::ProjectionType>(index));
    });
    connect(control_panel_, &ControlPanel::BackgroundColorChanged,
        opengl_widget_, &OpenGLWidget::SetBackgroundColor);
}


void MainWindow::CreateUI() {
    QSplitter *main_splitter = new QSplitter(Qt::Horizontal, this);
    
    // Левая часть - OpenGL виджет
    main_splitter->addWidget(opengl_widget_);
    
    // Правая часть - новая панель управления
    main_splitter->addWidget(control_panel_);
    
    // Настройка пропорций
    main_splitter->setSizes({700, 300});
    main_splitter->setHandleWidth(3);
    
    setCentralWidget(main_splitter);
    
    // Меню
    QMenu* fileMenu = menuBar()->addMenu("&File");
    QAction* openAction = fileMenu->addAction("&Open");
    connect(openAction, &QAction::triggered, this, &MainWindow::OpenFile);
    

    statusBar()->showMessage("Ready");
}

void MainWindow::OpenFile() {
    QString filename = QFileDialog::getOpenFileName(
        this, "Open OBJ File", "", "OBJ Files (*.obj)"
    );
    
    if (!filename.isEmpty()) {
        if (controller_.LoadModel(filename.toStdString())) {
            opengl_widget_->update();
            statusBar()->showMessage("Loaded: " + filename);

        } else {
            statusBar()->showMessage("Failed to load: " + filename);
        }
    }
}


}  // namespace s21