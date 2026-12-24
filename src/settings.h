#pragma once

#include <QSettings>

// Application settings, stored under QSettings("TuxSH", "InputRedirectionClient-Qt").
// The org/app names are kept from the original project so existing installations
// retain their saved IP address and invert options.
extern QSettings settings;

// Applies the settings-version migration, then loads the remap tables into the
// global state (see state.h). Call once at startup, before building the UI.
void loadSettings();

// Persists the current remap tables (called by the remap dialog's SAVE button).
void saveButtonMappings();

// True when this startup cleared stale (QtGamepad-era) button mappings.
bool buttonMappingsWereReset();