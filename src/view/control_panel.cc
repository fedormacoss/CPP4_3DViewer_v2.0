#include "control_panel.h"

#include <QPainter>
#include <QBrush>
#include <QColor>
#include <QVBoxLayout>
#include <QLabel>
#include <QColorDialog>

#include <QVBoxLayout>
#include <QFormLayout>
#include <QGroupBox>
#include <QSignalBlocker>
#include <QHBoxLayout>
#include <QKeyEvent>
#include <QStyle>
#include <cmath>

namespace s21
{

    ControlPanel::AxisControl ControlPanel::CreateAxisControl(double min, double max, double step)
    {
        AxisControl control;

        control.slider = new RelativeSlider;
        control.slider->setRange(-1000, 1000);
        control.slider->setValue(0);

        control.spinbox = new QDoubleSpinBox;
        control.spinbox->setRange(min, max);
        control.spinbox->setSingleStep(step);
        control.spinbox->setDecimals(3);
        control.base_value = (min + max) / 2.0; // Инициализация средним значением
        control.spinbox->setValue(control.base_value);

        return control;
    }

    QWidget *ControlPanel::CreateAxisLayout(AxisControl &control)
    {
        QWidget *container = new QWidget;
        QHBoxLayout *layout = new QHBoxLayout(container);
        layout->setContentsMargins(0, 0, 0, 0);
        layout->addWidget(control.slider);
        layout->addWidget(control.spinbox);
        return container;
    }

    void ControlPanel::ConnectAxisSignals(AxisControl &control)
    {
        // Сохраняем начальное значение при изменении спинбокса
        connect(control.spinbox, QOverload<double>::of(&QDoubleSpinBox::valueChanged),
                [&control](double value)
                {
                    control.base_value = value;
                });

        // Обработка относительных изменений ползунка
        connect(control.slider, &RelativeSlider::relativeValueChanged,
                [this, &control](int delta)
                {
                    // Исправлено: используем min/max из spinbox
                    double min_val = control.spinbox->minimum();
                    double max_val = control.spinbox->maximum();

                    double range = max_val - min_val;
                    double step = range / (control.slider->maximum() - control.slider->minimum());

                    double delta_value = delta * step;
                    double new_value = control.base_value + delta_value;

                    // Ограничиваем диапазоном (исправленные переменные)
                    new_value = std::clamp(new_value, min_val, max_val);

                    // Устанавливаем новое значение
                    QSignalBlocker blocker(control.spinbox);
                    control.spinbox->setValue(new_value);

                    // Обновляем базовое значение
                    control.base_value = new_value;

                    // Мгновенное применение для этой оси
                    if (&control == &translate_x_)
                    {
                        emit TranslationChanged(
                            new_value,
                            translate_y_.spinbox->value(),
                            translate_z_.spinbox->value());
                    }
                    else if (&control == &translate_y_)
                    {
                        emit TranslationChanged(
                            translate_x_.spinbox->value(),
                            new_value,
                            translate_z_.spinbox->value());
                    }
                    else if (&control == &translate_z_)
                    {
                        emit TranslationChanged(
                            translate_x_.spinbox->value(),
                            translate_y_.spinbox->value(),
                            new_value);
                    }
                    else if (&control == &rotate_x_)
                    {
                        emit RotationChanged(
                            new_value,
                            rotate_y_.spinbox->value(),
                            rotate_z_.spinbox->value());
                    }
                    else if (&control == &rotate_y_)
                    {
                        emit RotationChanged(
                            rotate_x_.spinbox->value(),
                            new_value,
                            rotate_z_.spinbox->value());
                    }
                    else if (&control == &rotate_z_)
                    {
                        emit RotationChanged(
                            rotate_x_.spinbox->value(),
                            rotate_y_.spinbox->value(),
                            new_value);
                    }
                    else if (&control == &scale_)
                    {
                        emit ScaleChanged(new_value);
                    }
                });
    }

    void ControlPanel::UpdateModelInfo(const QString &filename, size_t vertices, size_t edges)
    {
        filename_label_->setText(filename);
        vertices_label_->setText(QString::number(vertices));
        edges_label_->setText(QString::number(edges));
    }

    void ControlPanel::ResetUI()
    {
        // Сброс значений в UI
        translate_x_.spinbox->setValue(0.0);
        translate_y_.spinbox->setValue(0.0);
        translate_z_.spinbox->setValue(0.0);

        rotate_x_.spinbox->setValue(0.0);
        rotate_y_.spinbox->setValue(0.0);
        rotate_z_.spinbox->setValue(0.0);

        scale_.spinbox->setValue(1.0);

        // Сброс ползунков
        translate_x_.slider->setValue(0);
        translate_y_.slider->setValue(0);
        translate_z_.slider->setValue(0);

        rotate_x_.slider->setValue(0);
        rotate_y_.slider->setValue(0);
        rotate_z_.slider->setValue(0);

        scale_.slider->setValue(0);

        // Обновление базовых значений
        translate_x_.base_value = 0.0;
        translate_y_.base_value = 0.0;
        translate_z_.base_value = 0.0;
        rotate_x_.base_value = 0.0;
        rotate_y_.base_value = 0.0;
        rotate_z_.base_value = 0.0;
        scale_.base_value = 1.0;

        // Отправляем сигнал сброса
        emit ResetTransformations();
    }
    ControlPanel::ControlPanel(QWidget *parent) : QWidget(parent)
    {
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

        // Кнопка сброса
        QHBoxLayout *buttons_layout = new QHBoxLayout;
        reset_btn_ = new QPushButton("Reset");

        buttons_layout->addWidget(reset_btn_);
        main_layout->addLayout(buttons_layout);

        // Соединяем кнопку сброса
        connect(reset_btn_, &QPushButton::clicked, this, &ControlPanel::ResetUI);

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

        rotate_group->setLayout(rotate_layout);
        main_layout->addWidget(rotate_group);

        // Группа масштабирования
        QGroupBox *scale_group = new QGroupBox("Scale");
        QFormLayout *scale_layout = new QFormLayout;

        scale_ = CreateAxisControl(0.1, 5.0, 0.01);
        scale_.spinbox->setValue(1.0);
        scale_.slider->setValue(0); // Начальное положение

        ConnectAxisSignals(scale_);

        scale_layout->addRow("Scale Factor:", CreateAxisLayout(scale_));

        scale_group->setLayout(scale_layout);
        main_layout->addWidget(scale_group);

        // Проекция
        QLabel *proj_label = new QLabel("Projection Type:", this);
        projection_box_ = new QComboBox(this);
        projection_box_->addItem("Ortho");
        projection_box_->addItem("Perspect");

        main_layout->addWidget(proj_label);
        main_layout->addWidget(projection_box_);

        // Цвет фона
        background_button_ = new QPushButton("Background Color", this);
        main_layout->addWidget(background_button_);

        // Растягивающий элемент в конце
        main_layout->addStretch();

        // Установка стилей и размеров
        setMinimumSize(300, 600);
        setStyleSheet("background-color: #f0f0f0; border-left: 1px solid #cccccc;");

        // Подключение сигналов
        connect(projection_box_, QOverload<int>::of(&QComboBox::currentIndexChanged),
                this, &ControlPanel::ProjectionChanged);

        connect(background_button_, &QPushButton::clicked, this, [this]()
                {
        QColor color = QColorDialog::getColor(Qt::black, this, "Select Background Color");
        if (color.isValid()) {
            emit BackgroundColorChanged(color);
        } });
    }

    void ControlPanel::paintEvent(QPaintEvent *event)
    {
        Q_UNUSED(event);

        QPainter painter(this);
        painter.setRenderHint(QPainter::Antialiasing);

        painter.setPen(QPen(Qt::gray, 1));
        painter.setBrush(QBrush(QColor(240, 240, 240)));
        painter.drawRect(rect());
    }

} // namespace s21
