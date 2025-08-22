#pragma once
#include <QMainWindow>
#include <QFileDialog>
#include "../controller/controller.h"    
#include "opengl_widget/opengl_widget.h" 
#include "control_panel.h"             

namespace s21
{
  class MainWindow : public QMainWindow
  {
    Q_OBJECT

  public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow() override = default;

  private slots:
    void OpenFile(); // Слот для открытия файла
    void HandleTranslation(float x, float y, float z);
    void HandleRotation(float x, float y, float z);
    void HandleScale(float factor);
    void HandleResetTransformations();

  private:
    Controller controller_;       // Экземпляр контроллера
    OpenGLWidget *opengl_widget_; // Виджет для отображения 3D
    ControlPanel *control_panel_;
    void CreateUI(); 
  };
} // namespace s21