#include "main_window.h"
#include <QMenuBar>
#include <QMenu>
#include <QAction>
#include <QStatusBar>
#include <QSplitter>
#include <QFileInfo>

namespace s21
{

    MainWindow::MainWindow(QWidget *parent)
        : QMainWindow(parent),
          opengl_widget_(new OpenGLWidget(this)),
          control_panel_(new ControlPanel(this))
    {

        opengl_widget_->SetController(&controller_);
        CreateUI();
        resize(1000, 600);
        setWindowTitle("3D Viewer");
    }

    void MainWindow::CreateUI()
    {
        QSplitter *main_splitter = new QSplitter(Qt::Horizontal, this);

        // Левая часть - OpenGL виджет
        main_splitter->addWidget(opengl_widget_);

        // Правая часть - новая панель управления
        main_splitter->addWidget(control_panel_);

        // Настройка пропорций
        main_splitter->setSizes({700, 300});
        main_splitter->setHandleWidth(3);

        setCentralWidget(main_splitter);

        // Меню
        QMenu *fileMenu = menuBar()->addMenu("&File");
        QAction *openAction = fileMenu->addAction("&Open");
        connect(openAction, &QAction::triggered, this, &MainWindow::OpenFile);

        statusBar()->showMessage("Ready");
        connect(control_panel_, &ControlPanel::TranslationChanged,
                this, &MainWindow::HandleTranslation);
        connect(control_panel_, &ControlPanel::RotationChanged,
                this, &MainWindow::HandleRotation);
        connect(control_panel_, &ControlPanel::ScaleChanged,
                this, &MainWindow::HandleScale);
        connect(control_panel_, &ControlPanel::ResetTransformations,
                this, &MainWindow::HandleResetTransformations);
                connect(control_panel_, &ControlPanel::BackgroundColorChanged,
        opengl_widget_, &OpenGLWidget::SetBackgroundColor);
    }

    void MainWindow::OpenFile()
    {
        QString filename = QFileDialog::getOpenFileName(
            this, "Open OBJ File", "", "OBJ Files (*.obj)");

        if (!filename.isEmpty())
        {
            if (controller_.LoadModel(filename.toStdString()))
            {
                opengl_widget_->update();
                statusBar()->showMessage("Loaded: " + filename);
            }
            else
            {
                statusBar()->showMessage("Failed to load: " + filename);
            }
        }
    }
    void MainWindow::HandleTranslation(float x, float y, float z)
    {
        controller_.TranslateModel(x, y, z);
        opengl_widget_->update();
        statusBar()->showMessage(
            QString("Translation applied: X=%1, Y=%2, Z=%3")
                .arg(x)
                .arg(y)
                .arg(z));
    }

    void MainWindow::HandleRotation(float x, float y, float z)
    {
        controller_.RotateModel(x, y, z);
        opengl_widget_->update();
        statusBar()->showMessage(
            QString("Rotation applied: X=%1°, Y=%2°, Z=%3°")
                .arg(x)
                .arg(y)
                .arg(z));
    }

    void MainWindow::HandleScale(float factor)
    {
        controller_.ScaleModel(factor);
        opengl_widget_->update();
        statusBar()->showMessage(
            QString("Scale applied: %1%").arg(factor * 100));
    }

    void MainWindow::HandleResetTransformations()
    {
        controller_.ResetTransformations();
        opengl_widget_->update();
        statusBar()->showMessage("Transformations reset");
    }

} // namespace s21