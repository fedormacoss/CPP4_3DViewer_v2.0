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
    void OpenFile();
    void HandleTranslation(float x, float y, float z);
    void HandleRotation(float x, float y, float z);
    void HandleScale(float factor);
    void HandleResetTransformations();

  private:
    void CreateUI();
    Controller controller_;       
    OpenGLWidget *opengl_widget_; 
    ControlPanel *control_panel_;
  };
} // namespace s21