#ifndef MAINWINDOW_H
#define MAINWINDOW_H
#include <QOpenGLBuffer>
#include <QMouseEvent>
#include <QMainWindow>
#include "viewport.h"
#include "camera.h"

class MainWindow : public QMainWindow
{
    Q_OBJECT
protected:
    ViewportTool::Viewport *m_viewport;
    ViewportTool::Camera *m_camera;

public:

    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

    MainWindow(const MainWindow &other) = delete;
    MainWindow(MainWindow &&other) = delete;
    MainWindow &operator=(const MainWindow &other) = delete;
    MainWindow &operator=(MainWindow &&other) = delete;

    void loadMesh();


};
#endif // MAINWINDOW_H
