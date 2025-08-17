#pragma once
#include <QOpenGLWidget>
#include <QOpenGLFunctions>
#include <QMouseEvent>
#include "../../controller/controller.h" // Контроллер для доступа к данным

namespace s21
{
  class OpenGLWidget : public QOpenGLWidget, protected QOpenGLFunctions
  {
    Q_OBJECT

  public:
    explicit OpenGLWidget(QWidget *parent = nullptr);
    void SetController(Controller *c) { controller_ = c; } // Инъекция зависимостей
    ~OpenGLWidget() override = default;
    void SetBackgroundColor(const QColor &color); // ✅ метод для установки цвета фона

    enum class ProjectionType
    {
      ORTHO,
      PERSPECTIVE
    };
  public slots:
    void SetProjectionType(ProjectionType type);

  protected:
    // Системные методы OpenGL
    void initializeGL() override;         // Инициализация
    void resizeGL(int w, int h) override; // Изменение размера
    void paintGL() override;              // Отрисовка

    // Обработчики событий мыши для вращения
    void mousePressEvent(QMouseEvent *event) override;
    void mouseMoveEvent(QMouseEvent *event) override;

  private:
    Controller *controller_ = nullptr;                       // Ссылка на контроллер
    QPoint lastMousePosition_;                               // Для отслеживания перемещения мыши
    float rotationX = 30.0f;                                 // Угол вращения по X
    float rotationY = 45.0f;                                 // Угол вращения по Y
    QColor background_color_ = Qt::black;                    // ✅ цвет фона
    ProjectionType projection_type_ = ProjectionType::ORTHO; // ✅ тип проекции
  };
} // namespace s21