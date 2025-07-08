#ifndef S21_CONTROL_PANEL_H
#define S21_CONTROL_PANEL_H
#pragma once

#include <QWidget>
#include <QComboBox>
#include <QPushButton>
#include <QColor>

namespace s21 {

class ControlPanel : public QWidget {
    Q_OBJECT

public:
    explicit ControlPanel(QWidget *parent = nullptr);

signals:
    void ProjectionChanged(int index);
    void BackgroundColorChanged(const QColor &color);

protected:
    void paintEvent(QPaintEvent *event) override;

private:
    QComboBox *projection_box_;
    QPushButton *background_button_;  // Кнопка выбора цвета фона
};

} // namespace s21

#endif // S21_CONTROL_PANEL_H
