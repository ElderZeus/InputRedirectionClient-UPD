#include "inputmanager.h"
#include "protocol.h"
#include "settings.h"
#include "widget.h"

#include <QApplication>
#include <QTimer>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);

    loadSettings();

    Widget w;
    InputManager inputManager;

    // Resends the current input state periodically. Input events already
    // trigger immediate sends; this acts as a keepalive in case a UDP datagram
    // is lost or the 3DS side misses an update.
    QTimer keepaliveTimer;
    QObject::connect(&keepaliveTimer, &QTimer::timeout, &a, []() { sendFrame(); });
    keepaliveTimer.start(50);

    w.show();

    return a.exec();
}