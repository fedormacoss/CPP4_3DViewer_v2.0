#ifndef S21_OPENGL_WIDGET_H
#define S21_OPENGL_WIDGET_H
#pragma once

#include <QOpenGLWidget>
#include <QOpenGLFunctions>
#include <QMouseEvent>
#include <QColor>
#include "../../controller/controller.h"

namespace s21 {

class OpenGLWidget : public QOpenGLWidget, protected QOpenGLFunctions {
    Q_OBJECT

public:
    explicit OpenGLWidget(QWidget *parent = nullptr);
    void SetController(Controller *c) { controller_ = c; }
    ~OpenGLWidget() override = default;

    void SetBackgroundColor(const QColor &color);  // ✅ метод для установки цвета фона

    enum class ProjectionType { ORTHO, PERSPECTIVE };

public slots:
    void SetProjectionType(ProjectionType type);

protected:
    void initializeGL() override;
    void resizeGL(int w, int h) override;
    void paintGL() override;
    void mousePressEvent(QMouseEvent* event) override;
    void mouseMoveEvent(QMouseEvent* event) override;

private:
    Controller *controller_ = nullptr;
    QPoint lastMousePosition_;
    float rotationX = 30.0f;
    float rotationY = 45.0f;

    QColor background_color_ = Qt::black;  // ✅ цвет фона
    ProjectionType projection_type_ = ProjectionType::ORTHO;  // ✅ тип проекции
};

}  // namespace s21

#endif  // S21_OPENGL_WIDGET_H
