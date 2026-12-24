#pragma once

#include <QHash>
#include <QHostAddress>
#include <QPoint>

#include <cstdint>

// Application name used in window titles; matches the repository name.
#define APP_NAME "InputRedirectionClient-UPD"

// Touch screen dimensions (matches the 3DS top screen).
inline constexpr int TOUCH_SCREEN_WIDTH = 320;
inline constexpr int TOUCH_SCREEN_HEIGHT = 240;

// Internal virtual button IDs.
//
// Values 0..20 match SDL_GameControllerButton (see <SDL_gamecontroller.h>).
// The analog triggers are exposed by SDL as axes rather than buttons, so they
// get pseudo-IDs just above SDL_CONTROLLER_BUTTON_MAX. They must stay below
// 64: button IDs are stored as bits of a uint64_t mask (see buttonMask()),
// and shifting by the width or more is undefined behavior.
namespace VirtualButton {

constexpr int None = -1;         // "unmapped" (SDL_CONTROLLER_BUTTON_INVALID)
constexpr int TriggerLeft = 22;  // analog L2/LT trigger
constexpr int TriggerRight = 23; // analog R2/RT trigger

} // namespace VirtualButton

// --- Live input state (written by InputManager and the UI, read by protocol) ---

inline uint64_t buttons = 0;                  // union of buttons pressed on all devices
inline QHash<qint64, uint64_t> deviceButtons; // per-device sets, keyed by SDL joystick instance ID
inline double lx = 0.0, ly = 0.0;             // left stick, normalized to [-1, 1]
inline double rx = 0.0, ry = 0.0;             // right stick (C-stick), normalized to [-1, 1]
inline uint32_t interfaceButtons = 0;         // bit 0: Home, bit 1: Power, bit 2: Power (long press)
inline QHostAddress targetAddress;            // 3DS address; null when unset or invalid
inline int yAxisMultiplier = 1;               // -1 when "Invert Y axis" is checked
inline bool abInverse = false;
inline bool xyInverse = false;
inline bool touchScreenPressed = false;
inline QPoint touchScreenPosition;

// --- Remap tables (virtual button IDs; VirtualButton::None = unmapped) ---

inline int hidButtonsAB[2] = { VirtualButton::None, VirtualButton::None };
inline int hidButtonsMiddle[8] = { VirtualButton::None, VirtualButton::None, VirtualButton::None, VirtualButton::None,
                                   VirtualButton::None, VirtualButton::None, VirtualButton::None, VirtualButton::None };
inline int hidButtonsXY[2] = { VirtualButton::None, VirtualButton::None };
inline int irButtons[2] = { VirtualButton::None, VirtualButton::None }; // [0] = ZR, [1] = ZL

inline int homeButton = VirtualButton::None;
inline int powerButton = VirtualButton::None;
inline int powerLongButton = VirtualButton::None;
inline int touchButton1 = VirtualButton::None;
inline int touchButton2 = VirtualButton::None;
inline int touchButton1X = 0, touchButton1Y = 0;
inline int touchButton2X = 0, touchButton2Y = 0;

// Returns the bitmask for a virtual button ID, or 0 when unmapped.
inline uint64_t buttonMask(int button)
{
    if (button == VirtualButton::None)
        return 0;

    return uint64_t(1) << button;
}

// Recomputes the global `buttons` mask as the union of all per-device sets,
// so releasing a button on one controller does not clear it on another.
inline void recomputeButtons()
{
    uint64_t total = 0;

    for (uint64_t pressed : deviceButtons)
        total |= pressed;

    buttons = total;
}