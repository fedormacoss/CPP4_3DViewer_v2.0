#pragma once
#include <QWidget>
#include <QSlider>
#include <QLabel>
#include <QPushButton>
#include <QGroupBox>
#include <QDoubleSpinBox>
#include <QHBoxLayout>

namespace s21 {

class ControlPanel : public QWidget {
    Q_OBJECT
public:
    struct AxisControl {
        QSlider *slider;
        QDoubleSpinBox *spinbox;
    };
    
    explicit ControlPanel(QWidget *parent = nullptr);
    
signals:
    void TranslationChanged(float x, float y, float z);
    void RotationChanged(float x, float y, float z);
    void ScaleChanged(float factor);
    
public slots:
    void UpdateModelInfo(const QString& filename, size_t vertices, size_t edges);

private slots:
    void OnTranslate();
    void OnRotate();
    void OnScale();

private:
    // Информация о модели
    QLabel *filename_label_;
    QLabel *vertices_label_;
    QLabel *edges_label_;
    
    // Элементы управления трансформациями
    AxisControl translate_x_, translate_y_, translate_z_;
    AxisControl rotate_x_, rotate_y_, rotate_z_;
    AxisControl scale_;
    
    QPushButton *apply_translate_;
    QPushButton *apply_rotate_;
    QPushButton *apply_scale_;
    
    // Вспомогательные методы
    AxisControl CreateAxisControl(double min, double max, double step);
    void ConnectAxisSignals(AxisControl& control);
    QWidget* CreateAxisLayout(const AxisControl& control);
};

} // namespace s21