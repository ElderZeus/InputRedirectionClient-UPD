#pragma once

#include <SDL_gamecontroller.h>

#include <QHash>
#include <QObject>

class QTimer;

// SDL2 gamepad backend: opens connected controllers, pumps SDL events from a
// timer, and updates the shared input state (see state.h). Supports any
// SDL_GameController-recognized pad (Xbox, DualShock 4/5, Switch Pro, ...)
// natively, with hotplug.
class InputManager : public QObject
{
public:
    explicit InputManager(QObject *parent = nullptr);
    ~InputManager();

private:
    void openController(int deviceIndex);
    void pumpEvents();
    void handleButtonEvent(qint64 instanceId, int sdlButton, bool pressed);
    void handleAxisEvent(qint64 instanceId, int sdlAxis, short value);

    QHash<qint64, SDL_GameController *> controllers; // keyed by SDL joystick instance ID
    QTimer *timer = nullptr;
};