#ifndef MAINWINDOW_H
#define MAINWINDOW_H
#include <QOpenGLBuffer>
#include <QMainWindow>
#include "viewport.h"
#include "camera.h"

class MainWindow : public QMainWindow
{
    Q_OBJECT
protected:
    ViewportTool::Viewport *m_viewport;
    ViewportTool::Camera *m_camera;
    //отключить остальные конструкторы
public:

    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

    void loadMesh();
};
#endif // MAINWINDOW_H
