#include "control_panel.h"
#include <QPainter>
#include <QBrush>
#include <QColor>

namespace s21 {

ControlPanel::ControlPanel(QWidget *parent) : QWidget(parent) {
    // Установка минимального размера
    setMinimumSize(300, 600);
    
    // Простой стиль для визуализации
    setStyleSheet("background-color: #f0f0f0; border-left: 1px solid #cccccc;");
}

void ControlPanel::paintEvent(QPaintEvent *event) {
    Q_UNUSED(event);
    
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);
    
    // Рисуем прямоугольник панели
    painter.setPen(QPen(Qt::gray, 1));
    painter.setBrush(QBrush(QColor(240, 240, 240)));
    painter.drawRect(rect());
    
    // Добавляем текст для визуализации
    painter.setPen(Qt::darkGray);
    painter.setFont(QFont("Arial", 12));
    painter.drawText(rect(), Qt::AlignCenter, "Control Panel");
}

} // namespace s21