#pragma once

#include <QDialog>

class QComboBox;
class QFormLayout;
class QLineEdit;
class QPushButton;
class QVBoxLayout;
class TouchScreen;

// Button remapping dialog: maps each 3DS input to an SDL2 controller button
// (or trigger). Changes are persisted with the SAVE button.
class RemapConfig : public QDialog
{
public:
    explicit RemapConfig(QWidget *parent = nullptr, TouchScreen *touchScreen = nullptr);

private:
    QComboBox *populateItems(int currentButton);
    static int currentData(QComboBox *comboBox);

    QVBoxLayout *layout;
    QFormLayout *formLayout;
    QComboBox *comboBoxA, *comboBoxB, *comboBoxX, *comboBoxY, *comboBoxL, *comboBoxR,
        *comboBoxUp, *comboBoxDown, *comboBoxLeft, *comboBoxRight, *comboBoxStart, *comboBoxSelect,
        *comboBoxZL, *comboBoxZR, *comboBoxHome, *comboBoxPower, *comboBoxPowerLong,
        *comboBoxTouch1, *comboBoxTouch2;
    QLineEdit *touchButton1XEdit, *touchButton1YEdit,
        *touchButton2XEdit, *touchButton2YEdit;
    QPushButton *saveButton, *closeButton;
    TouchScreen *touchScreen;
};