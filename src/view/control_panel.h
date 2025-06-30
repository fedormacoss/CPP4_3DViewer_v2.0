#pragma once

#include <QWidget>

namespace s21 {

class ControlPanel : public QWidget {
    Q_OBJECT

public:
    explicit ControlPanel(QWidget *parent = nullptr);
    
protected:
    void paintEvent(QPaintEvent *event) override;
};

} // namespace s21