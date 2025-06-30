#include "opengl_widget.h"
#include <cmath> 

namespace s21 {

OpenGLWidget::OpenGLWidget(QWidget* parent) 
    : QOpenGLWidget(parent), controller_(nullptr) {}

// Инициализация OpenGL
void OpenGLWidget::initializeGL() {
    initializeOpenGLFunctions();  // Инициализация функций OpenGL
    glClearColor(0.0f, 0.0f, 0.0f, 1.0f);  // Черный фон
    glEnable(GL_DEPTH_TEST);  // Включение теста глубины
}

// Обработка изменения размера окна
void OpenGLWidget::resizeGL(int w, int h) {
    glViewport(0, 0, w, h);  // Установка области вывода
}

// Основной метод отрисовки
void OpenGLWidget::paintGL() {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);  // Очистка буферов
    
    // Проверка наличия данных для отрисовки
    if (!controller_ || controller_->model().vertex_count() == 0) 
        return;
    
    const auto& vertices = controller_->model().vertices();
    const auto& indices = controller_->model().indices();
    
    // Настройка проекции
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    float aspect = static_cast<float>(width()) / height();  // Соотношение сторон
    glOrtho(-aspect, aspect, -1, 1, -10, 10);  // Ортографическая проекция
    
    // Настройка вида модели
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
    
    // Применение вращения
    glRotatef(rotationX, 1.0f, 0.0f, 0.0f); 
    glRotatef(rotationY, 0.0f, 1.0f, 0.0f); 
    
    // Масштабирование модели
    float scale = 0.1f;
    glScalef(scale, scale, scale);
    
    // Отрисовка линий
    glEnableClientState(GL_VERTEX_ARRAY);
    glVertexPointer(3, GL_FLOAT, 0, vertices.data());  // Указатель на вершины
    glDrawElements(GL_LINES, indices.size(), GL_UNSIGNED_INT, indices.data());  // Рисуем линии
    glDisableClientState(GL_VERTEX_ARRAY);
}

// Обработка нажатия кнопки мыши
void OpenGLWidget::mousePressEvent(QMouseEvent* event) {
    lastMousePosition_ = event->pos();  // Фиксация начальной позиции
}

// Обработка перемещения мыши с зажатой кнопкой
void OpenGLWidget::mouseMoveEvent(QMouseEvent* event) {
    int dx = event->x() - lastMousePosition_.x();  // Смещение по X
    int dy = event->y() - lastMousePosition_.y();  // Смещение по Y
    
    if (event->buttons() & Qt::LeftButton) {  // Если зажата ЛКМ
        rotationX += dy * 0.5f;  // Вращение вокруг X
        rotationY += dx * 0.5f;  // Вращение вокруг Y
        update();  // Триггер перерисовки
    }
    lastMousePosition_ = event->pos();  // Обновление позиции
}
}  // namespace s21