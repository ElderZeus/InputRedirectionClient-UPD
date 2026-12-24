#include "remapconfig.h"

#include "settings.h"
#include "state.h"
#include "touchscreen.h"

#include <SDL_gamecontroller.h>

#include <QComboBox>
#include <QFormLayout>
#include <QLineEdit>
#include <QPushButton>
#include <QScrollArea>
#include <QVBoxLayout>

RemapConfig::RemapConfig(QWidget *parent, TouchScreen *ts)
    : QDialog(parent)
    , touchScreen(ts)
{
    // Resizable with a scrolling form (see below) so the buttons stay
    // reachable on any screen size; the standard title bar provides the
    // usual close button (the old restrictive flags removed it).
    setMinimumSize(320, 320);
    resize(420, 640);
    setWindowTitle(tr(APP_NAME " - Button Config"));

    layout = new QVBoxLayout(this);

    comboBoxA = populateItems(hidButtonsAB[0]);
    comboBoxB = populateItems(hidButtonsAB[1]);
    comboBoxX = populateItems(hidButtonsXY[0]);
    comboBoxY = populateItems(hidButtonsXY[1]);
    comboBoxUp = populateItems(hidButtonsMiddle[4]);
    comboBoxDown = populateItems(hidButtonsMiddle[5]);
    comboBoxLeft = populateItems(hidButtonsMiddle[3]);
    comboBoxRight = populateItems(hidButtonsMiddle[2]);
    comboBoxL = populateItems(hidButtonsMiddle[7]);
    comboBoxR = populateItems(hidButtonsMiddle[6]);
    comboBoxSelect = populateItems(hidButtonsMiddle[0]);
    comboBoxStart = populateItems(hidButtonsMiddle[1]);
    comboBoxZL = populateItems(irButtons[1]);
    comboBoxZR = populateItems(irButtons[0]);
    comboBoxHome = populateItems(homeButton);
    comboBoxPower = populateItems(powerButton);
    comboBoxPowerLong = populateItems(powerLongButton);
    comboBoxTouch1 = populateItems(touchButton1);
    comboBoxTouch2 = populateItems(touchButton2);

    touchButton1XEdit = new QLineEdit(this);
    touchButton1XEdit->setClearButtonEnabled(true);
    touchButton1XEdit->setText(QString::number(touchButton1X));
    touchButton1YEdit = new QLineEdit(this);
    touchButton1YEdit->setClearButtonEnabled(true);
    touchButton1YEdit->setText(QString::number(touchButton1Y));

    touchButton2XEdit = new QLineEdit(this);
    touchButton2XEdit->setClearButtonEnabled(true);
    touchButton2XEdit->setText(QString::number(touchButton2X));
    touchButton2YEdit = new QLineEdit(this);
    touchButton2YEdit->setClearButtonEnabled(true);
    touchButton2YEdit->setText(QString::number(touchButton2Y));

    formLayout = new QFormLayout;

    formLayout->addRow(tr("A Button"), comboBoxA);
    formLayout->addRow(tr("B Button"), comboBoxB);
    formLayout->addRow(tr("X Button"), comboBoxX);
    formLayout->addRow(tr("Y Button"), comboBoxY);
    formLayout->addRow(tr("DPad-Up"), comboBoxUp);
    formLayout->addRow(tr("DPad-Down"), comboBoxDown);
    formLayout->addRow(tr("DPad-Left"), comboBoxLeft);
    formLayout->addRow(tr("DPad-Right"), comboBoxRight);
    formLayout->addRow(tr("L Button"), comboBoxL);
    formLayout->addRow(tr("R Button"), comboBoxR);
    formLayout->addRow(tr("Select"), comboBoxSelect);
    formLayout->addRow(tr("Start"), comboBoxStart);
    formLayout->addRow(tr("Home"), comboBoxHome);
    formLayout->addRow(tr("Power"), comboBoxPower);
    formLayout->addRow(tr("Power-Long"), comboBoxPowerLong);
    formLayout->addRow(tr("ZL Button"), comboBoxZL);
    formLayout->addRow(tr("ZR Button"), comboBoxZR);
    formLayout->addRow(tr("Touch Button 1"), comboBoxTouch1);
    formLayout->addRow(tr("Touch Button 1 X"), touchButton1XEdit);
    formLayout->addRow(tr("Touch Button 1 Y"), touchButton1YEdit);
    formLayout->addRow(tr("Touch Button 2"), comboBoxTouch2);
    formLayout->addRow(tr("Touch Button 2 X"), touchButton2XEdit);
    formLayout->addRow(tr("Touch Button 2 Y"), touchButton2YEdit);

    saveButton = new QPushButton(tr("&SAVE"), this);
    closeButton = new QPushButton(tr("&CANCEL"), this);

    // The form lives in a scroll area so SAVE/CANCEL remain reachable on any
    // screen size or DPI scaling; the buttons are pinned below it.
    QScrollArea *scrollArea = new QScrollArea(this);
    scrollArea->setWidgetResizable(true);
    scrollArea->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    scrollArea->setFrameShape(QFrame::NoFrame);

    QWidget *scrollContent = new QWidget;
    scrollContent->setLayout(formLayout);
    scrollArea->setWidget(scrollContent);

    layout->addWidget(scrollArea, 1);
    layout->addWidget(saveButton);
    layout->addWidget(closeButton);

    // Touch shortcut coordinates are applied live (also updates the touch
    // screen preview).
    connect(touchButton1XEdit, &QLineEdit::textChanged, this,
            [this](const QString &text)
    {
        touchButton1X = text.toUInt();
        touchScreen->update();
        settings.setValue("touchButton1X", text);
    });
    connect(touchButton1YEdit, &QLineEdit::textChanged, this,
            [this](const QString &text)
    {
        touchButton1Y = text.toUInt();
        touchScreen->update();
        settings.setValue("touchButton1Y", text);
    });
    connect(touchButton2XEdit, &QLineEdit::textChanged, this,
            [this](const QString &text)
    {
        touchButton2X = text.toUInt();
        touchScreen->update();
        settings.setValue("touchButton2X", text);
    });
    connect(touchButton2YEdit, &QLineEdit::textChanged, this,
            [this](const QString &text)
    {
        touchButton2Y = text.toUInt();
        touchScreen->update();
        settings.setValue("touchButton2Y", text);
    });

    connect(saveButton, &QPushButton::pressed, this,
            [this](void)
    {
        hidButtonsAB[0] = currentData(comboBoxA);
        hidButtonsAB[1] = currentData(comboBoxB);

        hidButtonsMiddle[0] = currentData(comboBoxSelect);
        hidButtonsMiddle[1] = currentData(comboBoxStart);
        hidButtonsMiddle[2] = currentData(comboBoxRight);
        hidButtonsMiddle[3] = currentData(comboBoxLeft);
        hidButtonsMiddle[4] = currentData(comboBoxUp);
        hidButtonsMiddle[5] = currentData(comboBoxDown);
        hidButtonsMiddle[6] = currentData(comboBoxR);
        hidButtonsMiddle[7] = currentData(comboBoxL);

        hidButtonsXY[0] = currentData(comboBoxX);
        hidButtonsXY[1] = currentData(comboBoxY);

        irButtons[0] = currentData(comboBoxZR);
        irButtons[1] = currentData(comboBoxZL);

        powerButton = currentData(comboBoxPower);
        powerLongButton = currentData(comboBoxPowerLong);
        homeButton = currentData(comboBoxHome);

        touchButton1 = currentData(comboBoxTouch1);
        touchButton2 = currentData(comboBoxTouch2);

        saveButtonMappings();
        touchScreen->update();
    });

    connect(closeButton, &QPushButton::pressed, this,
            [this](void)
    {
        this->hide();
    });
}

QComboBox *RemapConfig::populateItems(int currentButton)
{
    QComboBox *comboBox = new QComboBox();

    // SDL standardizes controller layouts, so the positional labels stay
    // accurate across Xbox/PlayStation/Switch pads ("A" is always the bottom
    // face button, etc.).
    comboBox->addItem("A (bottom)", SDL_CONTROLLER_BUTTON_A);
    comboBox->addItem("B (right)", SDL_CONTROLLER_BUTTON_B);
    comboBox->addItem("X (left)", SDL_CONTROLLER_BUTTON_X);
    comboBox->addItem("Y (top)", SDL_CONTROLLER_BUTTON_Y);
    comboBox->addItem("Right", SDL_CONTROLLER_BUTTON_DPAD_RIGHT);
    comboBox->addItem("Left", SDL_CONTROLLER_BUTTON_DPAD_LEFT);
    comboBox->addItem("Up", SDL_CONTROLLER_BUTTON_DPAD_UP);
    comboBox->addItem("Down", SDL_CONTROLLER_BUTTON_DPAD_DOWN);
    comboBox->addItem("RB", SDL_CONTROLLER_BUTTON_RIGHTSHOULDER);
    comboBox->addItem("LB", SDL_CONTROLLER_BUTTON_LEFTSHOULDER);
    comboBox->addItem("Select", SDL_CONTROLLER_BUTTON_BACK);
    comboBox->addItem("Start", SDL_CONTROLLER_BUTTON_START);
    comboBox->addItem("RT (trigger)", VirtualButton::TriggerRight);
    comboBox->addItem("LT (trigger)", VirtualButton::TriggerLeft);
    comboBox->addItem("L3", SDL_CONTROLLER_BUTTON_LEFTSTICK);
    comboBox->addItem("R3", SDL_CONTROLLER_BUTTON_RIGHTSTICK);
    comboBox->addItem("Guide", SDL_CONTROLLER_BUTTON_GUIDE);
    comboBox->addItem("Share/Misc", SDL_CONTROLLER_BUTTON_MISC1);
    comboBox->addItem("Touchpad click", SDL_CONTROLLER_BUTTON_TOUCHPAD);
    comboBox->addItem("None", VirtualButton::None);

    int index = comboBox->findData(currentButton);
    if (index < 0)
        index = comboBox->findData(VirtualButton::None);
    comboBox->setCurrentIndex(index);

    return comboBox;
}

int RemapConfig::currentData(QComboBox *comboBox)
{
    return comboBox->itemData(comboBox->currentIndex()).toInt();
}