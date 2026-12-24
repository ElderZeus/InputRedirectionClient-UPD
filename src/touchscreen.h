#pragma once

#include <QDialog>

// 320x240 dialog mimicking the 3DS touch screen with the mouse.
class TouchScreen : public QDialog
{
public:
    explicit TouchScreen(QWidget *parent = nullptr);

protected:
    void mousePressEvent(QMouseEvent *ev) override;
    void mouseMoveEvent(QMouseEvent *ev) override;
    void mouseReleaseEvent(QMouseEvent *ev) override;
    void closeEvent(QCloseEvent *ev) override;
    void paintEvent(QPaintEvent *) override;
};