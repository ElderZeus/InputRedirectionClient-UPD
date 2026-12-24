#include "inputmanager.h"

#include "protocol.h"
#include "settings.h"
#include "state.h"

#include <SDL.h>
#include <SDL_gamecontroller.h>

#include <QDebug>
#include <QTimer>

#include <cmath>
#include <utility>

namespace {

constexpr double AxisScale = 1.0 / 32767.0; // SDL axis range: [-32768, 32767]
constexpr double StickDeadzone = 0.10;      // ignore small jitter around center
constexpr short TriggerThreshold = 16384;   // ~50% of the analog trigger range

double applyDeadzone(double value)
{
    return std::fabs(value) < StickDeadzone ? 0.0 : value;
}

} // namespace

InputManager::InputManager(QObject *parent)
    : QObject(parent)
{
    if (SDL_Init(SDL_INIT_GAMECONTROLLER) != 0)
    {
        qWarning("SDL_Init(SDL_INIT_GAMECONTROLLER) failed: %s", SDL_GetError());
        return;
    }

    for (int i = 0; i < SDL_NumJoysticks(); i++)
    {
        if (SDL_IsGameController(i))
            openController(i);
    }

    timer = new QTimer(this);
    connect(timer, &QTimer::timeout, this, &InputManager::pumpEvents);
    timer->start(16); // ~60 Hz event pump
}

InputManager::~InputManager()
{
    for (SDL_GameController *controller : std::as_const(controllers))
        SDL_GameControllerClose(controller);
    controllers.clear();

    SDL_Quit();
}

void InputManager::openController(int deviceIndex)
{
    SDL_GameController *controller = SDL_GameControllerOpen(deviceIndex);
    if (!controller)
    {
        qWarning("SDL_GameControllerOpen(%d) failed: %s", deviceIndex, SDL_GetError());
        return;
    }

    controllers.insert(SDL_JoystickInstanceID(SDL_GameControllerGetJoystick(controller)), controller);
    qDebug() << "Controller connected:" << SDL_GameControllerName(controller);
}

void InputManager::pumpEvents()
{
    SDL_Event event;

    while (SDL_PollEvent(&event))
    {
        switch (event.type)
        {
        case SDL_CONTROLLERDEVICEADDED:
            if (SDL_IsGameController(event.cdevice.which))
                openController(event.cdevice.which);
            break;

        case SDL_CONTROLLERDEVICEREMOVED: {
            // A removed controller is no longer attached; sweep to catch it
            // regardless of how cdevice.which is interpreted.
            bool changed = false;

            for (auto it = controllers.begin(); it != controllers.end();)
            {
                if (!SDL_JoystickGetAttached(SDL_GameControllerGetJoystick(it.value())))
                {
                    SDL_GameControllerClose(it.value());
                    deviceButtons.remove(it.key());
                    it = controllers.erase(it);
                    changed = true;
                }
                else
                {
                    ++it;
                }
            }

            if (changed)
            {
                recomputeButtons();
                sendFrame();
            }
            break;
        }

        case SDL_CONTROLLERBUTTONDOWN:
        case SDL_CONTROLLERBUTTONUP:
            handleButtonEvent(event.cbutton.which, event.cbutton.button,
                              event.type == SDL_CONTROLLERBUTTONDOWN);
            break;

        case SDL_CONTROLLERAXISMOTION:
            handleAxisEvent(event.caxis.which, event.caxis.axis, event.caxis.value);
            break;

        default:
            break;
        }
    }
}

void InputManager::handleButtonEvent(qint64 instanceId, int sdlButton, bool pressed)
{
    if (!controllers.contains(instanceId))
        return;

    const uint64_t mask = buttonMask(sdlButton);

    uint64_t &pressedButtons = deviceButtons[instanceId];
    if (pressed)
        pressedButtons |= mask;
    else
        pressedButtons &= ~mask;
    recomputeButtons();

    // System buttons (interface state, sent in the last packet field).
    if (sdlButton == homeButton)
    {
        if (pressed)
            interfaceButtons |= 1;
        else
            interfaceButtons &= ~1;
    }
    if (sdlButton == powerButton)
    {
        if (pressed)
            interfaceButtons |= 2;
        else
            interfaceButtons &= ~2;
    }
    if (sdlButton == powerLongButton)
    {
        if (pressed)
            interfaceButtons |= 4;
        else
            interfaceButtons &= ~4;
    }

    // Touch screen shortcuts.
    if (sdlButton == touchButton1)
    {
        touchScreenPressed = pressed;
        if (pressed)
            touchScreenPosition = QPoint(touchButton1X, touchButton1Y);
    }
    if (sdlButton == touchButton2)
    {
        touchScreenPressed = pressed;
        if (pressed)
            touchScreenPosition = QPoint(touchButton2X, touchButton2Y);
    }

    sendFrame();
}

void InputManager::handleAxisEvent(qint64 instanceId, int sdlAxis, short value)
{
    if (!controllers.contains(instanceId))
        return;

    bool sendNow = true;

    switch (sdlAxis)
    {
    case SDL_CONTROLLER_AXIS_LEFTX:
        lx = applyDeadzone(value * AxisScale);
        break;

    case SDL_CONTROLLER_AXIS_LEFTY:
        // The old QtGamepad backend reported an inverted Y axis; the same
        // negation is kept here. If the stick direction is wrong on real
        // hardware, use the "Invert Y axis" option.
        ly = yAxisMultiplier * applyDeadzone(-value * AxisScale);
        break;

    case SDL_CONTROLLER_AXIS_RIGHTX:
        rx = applyDeadzone(value * AxisScale);
        break;

    case SDL_CONTROLLER_AXIS_RIGHTY:
        ry = yAxisMultiplier * applyDeadzone(-value * AxisScale);
        break;

    case SDL_CONTROLLER_AXIS_TRIGGERLEFT:
    case SDL_CONTROLLER_AXIS_TRIGGERRIGHT: {
        // SDL exposes the analog triggers as axes; the 3DS ZL/ZR are digital,
        // so threshold them into pseudo-buttons. Only act on crossings to
        // avoid flooding the network while a trigger is held.
        const int virtualButton = sdlAxis == SDL_CONTROLLER_AXIS_TRIGGERLEFT
            ? VirtualButton::TriggerLeft
            : VirtualButton::TriggerRight;
        const uint64_t mask = buttonMask(virtualButton);

        uint64_t &pressedButtons = deviceButtons[instanceId];
        const bool nowPressed = value > TriggerThreshold;
        const bool wasPressed = (pressedButtons & mask) != 0;

        if (nowPressed == wasPressed)
        {
            sendNow = false;
            break;
        }

        if (nowPressed)
            pressedButtons |= mask;
        else
            pressedButtons &= ~mask;
        recomputeButtons();
        break;
    }

    default:
        sendNow = false;
        break;
    }

    if (sendNow)
        sendFrame();
}