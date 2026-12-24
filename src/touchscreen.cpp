#include "touchscreen.h"

#include "protocol.h"
#include "settings.h"
#include "state.h"

#include <QCloseEvent>
#include <QColor>
#include <QMouseEvent>
#include <QPainter>
#include <QPen>

TouchScreen::TouchScreen(QWidget *parent)
    : QDialog(parent)
{
    setFixedSize(TOUCH_SCREEN_WIDTH, TOUCH_SCREEN_HEIGHT);
    setWindowFlags(Qt::CustomizeWindowHint | Qt::WindowTitleHint);
    setWindowTitle(tr("InputRedirectionClient-Qt - Touch screen"));
}

void TouchScreen::mousePressEvent(QMouseEvent *ev)
{
    if (ev->button() == Qt::LeftButton)
    {
        touchScreenPressed = true;
        touchScreenPosition = ev->position().toPoint();
        sendFrame();
    }
}

void TouchScreen::mouseMoveEvent(QMouseEvent *ev)
{
    if (touchScreenPressed && (ev->buttons() & Qt::LeftButton))
    {
        touchScreenPosition = ev->position().toPoint();
        sendFrame();
    }
}

void TouchScreen::mouseReleaseEvent(QMouseEvent *ev)
{
    if (ev->button() == Qt::LeftButton)
    {
        touchScreenPressed = false;
        sendFrame();
    }
}

void TouchScreen::closeEvent(QCloseEvent *ev)
{
    touchScreenPressed = false;
    sendFrame();
    ev->accept();
}

void TouchScreen::paintEvent(QPaintEvent *)
{
    QPainter painter(this);

    // Previews of the configured touch shortcut positions (red = button 1,
    // blue = button 2).
    if (settings.value("ButtonT1", VirtualButton::None).toInt() != VirtualButton::None)
    {
        QPen pen(QColor("#f00"));
        painter.setPen(pen);
        painter.drawEllipse(QPoint(touchButton1X, touchButton1Y), 3, 3);
    }
    if (settings.value("ButtonT2", VirtualButton::None).toInt() != VirtualButton::None)
    {
        QPen pen(QColor("#00f"));
        painter.setPen(pen);
        painter.drawEllipse(QPoint(touchButton2X, touchButton2Y), 3, 3);
    }
}