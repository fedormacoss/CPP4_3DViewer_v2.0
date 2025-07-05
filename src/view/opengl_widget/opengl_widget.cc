#include "opengl_widget.h"
#include <cmath> 

namespace s21 {

OpenGLWidget::OpenGLWidget(QWidget* parent) 
    : QOpenGLWidget(parent), controller_(nullptr) {}

void OpenGLWidget::initializeGL() {
    initializeOpenGLFunctions();
    glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
    glEnable(GL_DEPTH_TEST);
}

void OpenGLWidget::resizeGL(int w, int h) {
    glViewport(0, 0, w, h);
}

void OpenGLWidget::paintGL() {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    
    if (!controller_ || controller_->model().vertex_count() == 0) 
        return;
    
    const auto& vertices = controller_->model().vertices();
    const auto& indices = controller_->model().indices();
    
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    float aspect = static_cast<float>(width()) / height();
    glOrtho(-aspect, aspect, -1, 1, -10, 10);
    
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
    glRotatef(rotationX, 1.0f, 0.0f, 0.0f); 
    glRotatef(rotationY, 0.0f, 1.0f, 0.0f);
    
    // Убрано фиксированное масштабирование, так как оно теперь
    // обрабатывается в модели через контроллер
    // glScalef(0.1f, 0.1f, 0.1f);
    
    glEnableClientState(GL_VERTEX_ARRAY);
    glVertexPointer(3, GL_FLOAT, 0, vertices.data());
    glDrawElements(GL_LINES, indices.size(), GL_UNSIGNED_INT, indices.data());
    glDisableClientState(GL_VERTEX_ARRAY);
}

void OpenGLWidget::mousePressEvent(QMouseEvent* event) {
    lastMousePosition_ = event->pos();
}

void OpenGLWidget::mouseMoveEvent(QMouseEvent* event) {
    int dx = event->x() - lastMousePosition_.x();
    int dy = event->y() - lastMousePosition_.y();
    
    if (event->buttons() & Qt::LeftButton) {
        rotationX += dy * 0.5f;
        rotationY += dx * 0.5f;
        update();
    }
    lastMousePosition_ = event->pos();
}
}  // namespace s21