#include "control_panel.h"
#include <QVBoxLayout>
#include <QFormLayout>
#include <QGroupBox>
#include <QSignalBlocker>
#include <QHBoxLayout>

namespace s21 {

ControlPanel::ControlPanel(QWidget *parent) : QWidget(parent) {
    QVBoxLayout *main_layout = new QVBoxLayout(this);
    
    // Группа информации о модели
    QGroupBox *info_group = new QGroupBox("Model Information");
    QFormLayout *info_layout = new QFormLayout;
    
    filename_label_ = new QLabel("None");
    vertices_label_ = new QLabel("0");
    edges_label_ = new QLabel("0");
    
    info_layout->addRow("File:", filename_label_);
    info_layout->addRow("Vertices:", vertices_label_);
    info_layout->addRow("Edges:", edges_label_);
    
    info_group->setLayout(info_layout);
    main_layout->addWidget(info_group);
    
    // Группа перемещения
    QGroupBox *translate_group = new QGroupBox("Translation");
    QFormLayout *translate_layout = new QFormLayout;
    
    // Создание элементов для осей X, Y, Z
    translate_x_ = CreateAxisControl(-10, 10, 0.1);
    translate_y_ = CreateAxisControl(-10, 10, 0.1);
    translate_z_ = CreateAxisControl(-10, 10, 0.1);
    
    // Связывание сигналов
    ConnectAxisSignals(translate_x_);
    ConnectAxisSignals(translate_y_);
    ConnectAxisSignals(translate_z_);
    
    // Добавление в компоновку
    translate_layout->addRow("X:", CreateAxisLayout(translate_x_));
    translate_layout->addRow("Y:", CreateAxisLayout(translate_y_));
    translate_layout->addRow("Z:", CreateAxisLayout(translate_z_));
    
    apply_translate_ = new QPushButton("Apply Translation");
    translate_layout->addWidget(apply_translate_);
    
    translate_group->setLayout(translate_layout);
    main_layout->addWidget(translate_group);
    
    // Группа вращения
    QGroupBox *rotate_group = new QGroupBox("Rotation");
    QFormLayout *rotate_layout = new QFormLayout;
    
    rotate_x_ = CreateAxisControl(-360, 360, 1);
    rotate_y_ = CreateAxisControl(-360, 360, 1);
    rotate_z_ = CreateAxisControl(-360, 360, 1);
    
    ConnectAxisSignals(rotate_x_);
    ConnectAxisSignals(rotate_y_);
    ConnectAxisSignals(rotate_z_);
    
    rotate_layout->addRow("X-Axis:", CreateAxisLayout(rotate_x_));
    rotate_layout->addRow("Y-Axis:", CreateAxisLayout(rotate_y_));
    rotate_layout->addRow("Z-Axis:", CreateAxisLayout(rotate_z_));
    
    apply_rotate_ = new QPushButton("Apply Rotation");
    rotate_layout->addWidget(apply_rotate_);
    
    rotate_group->setLayout(rotate_layout);
    main_layout->addWidget(rotate_group);
    
    // Группа масштабирования
    QGroupBox *scale_group = new QGroupBox("Scale");
    QFormLayout *scale_layout = new QFormLayout;
    
    scale_ = CreateAxisControl(0.1, 5.0, 0.01);
    scale_.spinbox->setValue(1.0);
    scale_.slider->setValue(100);  // 100% = 1.0
    
    ConnectAxisSignals(scale_);
    
    scale_layout->addRow("Scale Factor:", CreateAxisLayout(scale_));
    
    apply_scale_ = new QPushButton("Apply Scale");
    scale_layout->addWidget(apply_scale_);
    
    scale_group->setLayout(scale_layout);
    main_layout->addWidget(scale_group);
    
    // Соединяем кнопки
    connect(apply_translate_, &QPushButton::clicked, this, &ControlPanel::OnTranslate);
    connect(apply_rotate_, &QPushButton::clicked, this, &ControlPanel::OnRotate);
    connect(apply_scale_, &QPushButton::clicked, this, &ControlPanel::OnScale);
}

ControlPanel::AxisControl ControlPanel::CreateAxisControl(double min, double max, double step) {
    AxisControl control;
    
    control.slider = new QSlider(Qt::Horizontal);
    control.slider->setRange(0, 200);  // 0-200% для преобразования
    
    control.spinbox = new QDoubleSpinBox;
    control.spinbox->setRange(min, max);
    control.spinbox->setSingleStep(step);
    control.spinbox->setDecimals(3);
    
    return control;
}

QWidget* ControlPanel::CreateAxisLayout(const AxisControl& control) {
    QWidget *container = new QWidget;
    QHBoxLayout *layout = new QHBoxLayout(container);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->addWidget(control.slider);
    layout->addWidget(control.spinbox);
    return container;
}

void ControlPanel::ConnectAxisSignals(AxisControl& control) {
    // Связь: ползунок -> спинбокс
    connect(control.slider, &QSlider::valueChanged, [=, &control](int value) {
        QSignalBlocker blocker(control.spinbox);
        double min = control.spinbox->minimum();
        double max = control.spinbox->maximum();
        double new_value = min + (max - min) * (value / 200.0);
        control.spinbox->setValue(new_value);
    });
    
    // Связь: спинбокс -> ползунок
    connect(control.spinbox, QOverload<double>::of(&QDoubleSpinBox::valueChanged), 
            [=, &control](double value) {
        QSignalBlocker blocker(control.slider);
        double min = control.spinbox->minimum();
        double max = control.spinbox->maximum();
        int slider_value = static_cast<int>(200 * (value - min) / (max - min));
        control.slider->setValue(slider_value);
    });
}

void ControlPanel::UpdateModelInfo(const QString& filename, size_t vertices, size_t edges) {
    filename_label_->setText(filename);
    vertices_label_->setText(QString::number(vertices));
    edges_label_->setText(QString::number(edges));
}

void ControlPanel::OnTranslate() {
    emit TranslationChanged(
        translate_x_.spinbox->value(),
        translate_y_.spinbox->value(),
        translate_z_.spinbox->value()
    );
}

void ControlPanel::OnRotate() {
    emit RotationChanged(
        rotate_x_.spinbox->value(),
        rotate_y_.spinbox->value(),
        rotate_z_.spinbox->value()
    );
}

void ControlPanel::OnScale() {
    emit ScaleChanged(scale_.spinbox->value());
}

} // namespace s21