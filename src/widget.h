#pragma once

#include <QWidget>

class QCheckBox;
class QFormLayout;
class QLineEdit;
class QPushButton;
class QVBoxLayout;
class RemapConfig;
class TouchScreen;

// Main window: target address, axis/button inversion options, system-button
// shortcuts, and launchers for the touch screen and remap dialogs.
class Widget : public QWidget
{
public:
    explicit Widget(QWidget *parent = nullptr);
    ~Widget();

    // Shows the main window plus the touch screen dialog.
    void show();

protected:
    void closeEvent(QCloseEvent *ev) override;

private:
    void showResetNotice();

    QVBoxLayout *layout;
    QFormLayout *formLayout;
    QLineEdit *addrLineEdit;
    QCheckBox *invertYCheckbox, *invertABCheckbox, *invertXYCheckbox;
    QPushButton *homeButton, *powerButton, *longPowerButton, *remapConfigButton;
    TouchScreen *touchScreen;
    RemapConfig *remapConfig;
    bool resetNoticeShown = false;
};