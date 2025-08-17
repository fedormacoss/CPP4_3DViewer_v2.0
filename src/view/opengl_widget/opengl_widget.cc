#include "opengl_widget.h"
#include <cmath>
#include <QDebug>    // Добавляем этот заголовочный файл
#include <algorithm> // Для std::max_element
#include <GL/glu.h>
namespace s21
{

    OpenGLWidget::OpenGLWidget(QWidget *parent)
        : QOpenGLWidget(parent), controller_(nullptr) {}
    void OpenGLWidget::SetProjectionType(ProjectionType type)
    {
        projection_type_ = type;
        update();
    }

    // Инициализация OpenGL
    void OpenGLWidget::initializeGL()
    {
        initializeOpenGLFunctions();          // Инициализация функций OpenGL
        glClearColor(0.0f, 0.0f, 0.0f, 1.0f); // Черный фон
        glEnable(GL_DEPTH_TEST);              // Включение теста глубины
    }

    // Обработка изменения размера окна
    void OpenGLWidget::resizeGL(int w, int h)
    {
        glViewport(0, 0, w, h); // Установка области вывода
    }

    // Основной метод отрисовки
void OpenGLWidget::paintGL()
{
    // Устанавливаем цвет фона
    glClearColor(
        background_color_.redF(),
        background_color_.greenF(),
        background_color_.blueF(),
        1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    if (!controller_ || controller_->model().vertex_count() == 0)
        return;

    const auto &vertices = controller_->model().vertices();
    const auto &indices = controller_->model().indices();

    // 1. Сначала устанавливаем матрицу проекции
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    
    float aspect = static_cast<float>(width()) / height();
    float max_dim = 1.0f; // Оптимальный размер для видимости модели

    if (projection_type_ == ProjectionType::ORTHO)
    {
        if (aspect > 1.0f) {
            glOrtho(-max_dim * aspect, max_dim * aspect, 
                    -max_dim, max_dim, 
                    -100.0f, 100.0f);
        } else {
            glOrtho(-max_dim, max_dim, 
                    -max_dim / aspect, max_dim / aspect, 
                    -100.0f, 100.0f);
        }
    }
    else // PERSPECTIVE
    {
        gluPerspective(45.0, aspect, 0.1f, 100.0f);
    }

    // 2. Переключаемся на матрицу модели и устанавливаем камеру
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
    
    // Для перспективы отодвигаем камеру
    if (projection_type_ == ProjectionType::PERSPECTIVE) {
        glTranslatef(0.0f, 0.0f, -3.0f);
    }

    // 3. Применяем трансформации к модели
    glRotatef(rotationX, 1.0f, 0.0f, 0.0f);
    glRotatef(rotationY, 0.0f, 1.0f, 0.0f);

    // 4. Отрисовываем модель
    glEnableClientState(GL_VERTEX_ARRAY);
    glVertexPointer(3, GL_FLOAT, 0, vertices.data());
    glDrawElements(GL_LINES, indices.size(), GL_UNSIGNED_INT, indices.data());
    glDisableClientState(GL_VERTEX_ARRAY);
}

    // Обработка нажатия кнопки мыши
    void OpenGLWidget::mousePressEvent(QMouseEvent *event)
    {
        lastMousePosition_ = event->pos(); // Фиксация начальной позиции
    }

    // Обработка перемещения мыши с зажатой кнопкой
    void OpenGLWidget::mouseMoveEvent(QMouseEvent *event)
    {
        int dx = event->x() - lastMousePosition_.x(); // Смещение по X
        int dy = event->y() - lastMousePosition_.y(); // Смещение по Y

        if (event->buttons() & Qt::LeftButton)
        {                           // Если зажата ЛКМ
            rotationX += dy * 0.5f; // Вращение вокруг X
            rotationY += dx * 0.5f; // Вращение вокруг Y
            update();               // Триггер перерисовки
        }
        lastMousePosition_ = event->pos(); // Обновление позиции
    }
    void OpenGLWidget::SetBackgroundColor(const QColor &color)
    {
        background_color_ = color;
        update();
    }

} // namespace s21