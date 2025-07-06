#pragma once
#include <QWidget>
#include <QSlider>
#include <QLabel>
#include <QPushButton>
#include <QGroupBox>
#include <QDoubleSpinBox>
#include <QHBoxLayout>
#include <QKeyEvent>
#include <QMouseEvent>
#include <QStyle> 

namespace s21 {

class RelativeSlider : public QSlider {
    Q_OBJECT
public:
    explicit RelativeSlider(QWidget *parent = nullptr) 
        : QSlider(Qt::Horizontal, parent), start_value_(0) {}

signals:
    void relativeValueChanged(int delta);

protected:
    void mousePressEvent(QMouseEvent *event) override {
        start_value_ = value();
        QSlider::mousePressEvent(event);
    }

    void mouseMoveEvent(QMouseEvent *event) override {
        if (event->buttons() & Qt::LeftButton) {
            int new_value = QStyle::sliderValueFromPosition(
                minimum(), maximum(), event->pos().x(), width()
            );
            int delta = new_value - start_value_;
            emit relativeValueChanged(delta);
        }
        QSlider::mouseMoveEvent(event);
    }

private:
    int start_value_;
};

class ControlPanel : public QWidget {
    Q_OBJECT
public:
    struct AxisControl {
        RelativeSlider *slider;
        QDoubleSpinBox *spinbox;
        float base_value = 0.0f;
    };
    
    explicit ControlPanel(QWidget *parent = nullptr);
    
signals:
    void TranslationChanged(float x, float y, float z);
    void RotationChanged(float x, float y, float z);
    void ScaleChanged(float factor);
    void ResetTransformations();
    
public slots:
    void UpdateModelInfo(const QString& filename, size_t vertices, size_t edges);
    void ResetUI();

private:
    // Информация о модели
    QLabel *filename_label_;
    QLabel *vertices_label_;
    QLabel *edges_label_;
    
    // Элементы управления трансформациями
    AxisControl translate_x_, translate_y_, translate_z_;
    AxisControl rotate_x_, rotate_y_, rotate_z_;
    AxisControl scale_;
    
    QPushButton *reset_btn_;  // Только кнопка сброса
    
    // Вспомогательные методы
    AxisControl CreateAxisControl(double min, double max, double step);
    QWidget* CreateAxisLayout(AxisControl& control);
    void ConnectAxisSignals(AxisControl& control);
};

} // namespace s21