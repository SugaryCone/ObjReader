#ifndef MAINWINDOW_H
#define MAINWINDOW_H
#include <QOpenGLBuffer>
#include <QMouseEvent>
#include <QMainWindow>
#include "Viewport/viewport.h"
#include "Viewport/camera.h"

enum class NavigationState
{
    StartMove,
    EndMove,
    None
};

class MainWindow : public QMainWindow
{
    Q_OBJECT
protected:
    ViewportTool::Viewport *m_viewport;
    ViewportTool::Camera *m_camera;
    QPoint m_startMousePose;
    NavigationState m_navigationState = NavigationState::None;
public:

    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

    MainWindow(const MainWindow &other) = delete;
    MainWindow(MainWindow &&other) = delete;
    MainWindow &operator=(const MainWindow &other) = delete;
    MainWindow &operator=(MainWindow &&other) = delete;
    void wheelEvent(QWheelEvent *event) override;
    void mousePressEvent(QMouseEvent *event) override;
    void mouseMoveEvent(QMouseEvent *event) override;
    void mouseReleaseEvent(QMouseEvent *event) override;
    void loadMesh();
    void clearWorld();

};
#endif // MAINWINDOW_H
