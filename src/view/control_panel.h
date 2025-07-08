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
    QPushButton *background_button_;
};

} // namespace s21
H
