#pragma once

#include <QWidget>
#include <QComboBox>
#include <QPushButton>
#include <QColor>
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
namespace s21
{
    class RelativeSlider : public QSlider
    {
        Q_OBJECT
    public:
        explicit RelativeSlider(QWidget *parent = nullptr)
            : QSlider(Qt::Horizontal, parent), start_value_(0) {}

    signals:
        void relativeValueChanged(int delta);

    protected:
        void mousePressEvent(QMouseEvent *event) override
        {
            start_value_ = value();
            QSlider::mousePressEvent(event);
        }

        void mouseMoveEvent(QMouseEvent *event) override
        {
            QSlider::mouseMoveEvent(event); // Важно: даём базовому классу обновить значение
            int new_value = value();
            int delta = new_value - start_value_;
            start_value_ = new_value; // Обновляем стартовое значение!
            emit relativeValueChanged(delta);
        }

    private:
        int start_value_;
    };
    class ControlPanel : public QWidget
    {
        Q_OBJECT

    public:
        explicit ControlPanel(QWidget *parent = nullptr);
        struct AxisControl
        {
            RelativeSlider *slider = nullptr;
            ;
            QDoubleSpinBox *spinbox = nullptr;
            ;
            float base_value = 0.0f;
        };

    signals:
        void ProjectionChanged(int index);
        void BackgroundColorChanged(const QColor &color);
        void TranslationChanged(float x, float y, float z);
        void RotationChanged(float x, float y, float z);
        void ScaleChanged(float factor);
        void ResetTransformations();
    public slots:
        void UpdateModelInfo(const QString &filename, size_t vertices, size_t edges);
        void ResetUI();

    protected:
        void paintEvent(QPaintEvent *event) override;

    private:
        QComboBox *projection_box_ = nullptr;
        ;
        QPushButton *background_button_ = nullptr;
        ; // Кнопка выбора цвета фона
          // Информация о модели
        QLabel *filename_label_ = nullptr;
        ;
        QLabel *vertices_label_ = nullptr;
        ;
        QLabel *edges_label_ = nullptr;
        ;

        // Элементы управления трансформациями
        AxisControl translate_x_, translate_y_, translate_z_;
        AxisControl rotate_x_, rotate_y_, rotate_z_;
        AxisControl scale_;

        QPushButton *reset_btn_ = nullptr;
        ; // Только кнопка сброса

        // Вспомогательные методы
        AxisControl CreateAxisControl(double min, double max, double step);
        QWidget *CreateAxisLayout(AxisControl &control);
        void ConnectAxisSignals(AxisControl &control);
    };

} // namespace s21