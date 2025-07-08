#include "control_panel.h"

#include <QPainter>
#include <QBrush>
#include <QColor>
#include <QVBoxLayout>
#include <QLabel>
#include <QColorDialog>

namespace s21 {

ControlPanel::ControlPanel(QWidget *parent) : QWidget(parent) {
    setMinimumSize(300, 600);
    setStyleSheet("background-color: #f0f0f0; border-left: 1px solid #cccccc;");

    auto *layout = new QVBoxLayout(this);

    // Проекция
    QLabel *proj_label = new QLabel("Projection Type:", this);
    projection_box_ = new QComboBox(this);
    projection_box_->addItem("Ortho");
    projection_box_->addItem("Perspect");

    layout->addWidget(proj_label);
    layout->addWidget(projection_box_);

    connect(projection_box_, QOverload<int>::of(&QComboBox::currentIndexChanged),
            this, &ControlPanel::ProjectionChanged);

    // Цвет фона
    background_button_ = new QPushButton("Background Color", this);
    layout->addWidget(background_button_);

    connect(background_button_, &QPushButton::clicked, this, [this]() {
        QColor color = QColorDialog::getColor(Qt::black, this, "Select Background Color");
        if (color.isValid()) {
            emit BackgroundColorChanged(color);
        }
    });

    layout->addStretch();
}

void ControlPanel::paintEvent(QPaintEvent *event) {
    Q_UNUSED(event);

    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);

    painter.setPen(QPen(Qt::gray, 1));
    painter.setBrush(QBrush(QColor(240, 240, 240)));
    painter.drawRect(rect());
}

}  // namespace s21
