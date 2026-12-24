#include "settings.h"
#include "state.h"

#include <SDL_gamecontroller.h>

QSettings settings("TuxSH", "InputRedirectionClient-Qt");

namespace {

// Bumping this invalidates stored values whose format changed.
// Version 2: button mappings switched from QtGamepad enums to SDL2.
constexpr int CurrentSettingsVersion = 2;

const char *const ButtonKeys[] = {
    "ButtonA", "ButtonB", "ButtonX", "ButtonY",
    "ButtonSelect", "ButtonStart", "ButtonRight", "ButtonLeft",
    "ButtonUp", "ButtonDown", "ButtonR", "ButtonL",
    "ButtonZR", "ButtonZL",
    "ButtonHome", "ButtonPower", "ButtonPowerLong",
    "ButtonT1", "ButtonT2",
};

bool s_mappingsReset = false;

int loadButton(const char *key, int fallback)
{
    return settings.value(key, fallback).toInt();
}

} // namespace

void loadSettings()
{
    if (settings.value("settingsVersion").toInt() != CurrentSettingsVersion)
    {
        for (const char *key : ButtonKeys)
            settings.remove(key);

        settings.setValue("settingsVersion", CurrentSettingsVersion);
        s_mappingsReset = true;
    }

    // Defaults mirror the old QtGamepad mapping (positional equivalents); the
    // triggers now default to the DS4/Xbox analog triggers.
    hidButtonsAB[0] = loadButton("ButtonA", SDL_CONTROLLER_BUTTON_A);
    hidButtonsAB[1] = loadButton("ButtonB", SDL_CONTROLLER_BUTTON_B);

    hidButtonsMiddle[0] = loadButton("ButtonSelect", SDL_CONTROLLER_BUTTON_BACK);
    hidButtonsMiddle[1] = loadButton("ButtonStart", SDL_CONTROLLER_BUTTON_START);
    hidButtonsMiddle[2] = loadButton("ButtonRight", SDL_CONTROLLER_BUTTON_DPAD_RIGHT);
    hidButtonsMiddle[3] = loadButton("ButtonLeft", SDL_CONTROLLER_BUTTON_DPAD_LEFT);
    hidButtonsMiddle[4] = loadButton("ButtonUp", SDL_CONTROLLER_BUTTON_DPAD_UP);
    hidButtonsMiddle[5] = loadButton("ButtonDown", SDL_CONTROLLER_BUTTON_DPAD_DOWN);
    hidButtonsMiddle[6] = loadButton("ButtonR", SDL_CONTROLLER_BUTTON_RIGHTSHOULDER);
    hidButtonsMiddle[7] = loadButton("ButtonL", SDL_CONTROLLER_BUTTON_LEFTSHOULDER);

    hidButtonsXY[0] = loadButton("ButtonX", SDL_CONTROLLER_BUTTON_X);
    hidButtonsXY[1] = loadButton("ButtonY", SDL_CONTROLLER_BUTTON_Y);

    irButtons[0] = loadButton("ButtonZR", VirtualButton::TriggerRight);
    irButtons[1] = loadButton("ButtonZL", VirtualButton::TriggerLeft);

    homeButton = loadButton("ButtonHome", VirtualButton::None);
    powerButton = loadButton("ButtonPower", VirtualButton::None);
    powerLongButton = loadButton("ButtonPowerLong", VirtualButton::None);
    touchButton1 = loadButton("ButtonT1", VirtualButton::None);
    touchButton2 = loadButton("ButtonT2", VirtualButton::None);

    touchButton1X = settings.value("touchButton1X", 0).toInt();
    touchButton1Y = settings.value("touchButton1Y", 0).toInt();
    touchButton2X = settings.value("touchButton2X", 0).toInt();
    touchButton2Y = settings.value("touchButton2Y", 0).toInt();
}

void saveButtonMappings()
{
    settings.setValue("ButtonA", hidButtonsAB[0]);
    settings.setValue("ButtonB", hidButtonsAB[1]);

    settings.setValue("ButtonSelect", hidButtonsMiddle[0]);
    settings.setValue("ButtonStart", hidButtonsMiddle[1]);
    settings.setValue("ButtonRight", hidButtonsMiddle[2]);
    settings.setValue("ButtonLeft", hidButtonsMiddle[3]);
    settings.setValue("ButtonUp", hidButtonsMiddle[4]);
    settings.setValue("ButtonDown", hidButtonsMiddle[5]);
    settings.setValue("ButtonR", hidButtonsMiddle[6]);
    settings.setValue("ButtonL", hidButtonsMiddle[7]);

    settings.setValue("ButtonX", hidButtonsXY[0]);
    settings.setValue("ButtonY", hidButtonsXY[1]);

    settings.setValue("ButtonZR", irButtons[0]);
    settings.setValue("ButtonZL", irButtons[1]);

    settings.setValue("ButtonHome", homeButton);
    settings.setValue("ButtonPower", powerButton);
    settings.setValue("ButtonPowerLong", powerLongButton);
    settings.setValue("ButtonT1", touchButton1);
    settings.setValue("ButtonT2", touchButton2);
}

bool buttonMappingsWereReset()
{
    return s_mappingsReset;
}