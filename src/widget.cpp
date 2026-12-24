#include "widget.h"

#include "protocol.h"
#include "remapconfig.h"
#include "settings.h"
#include "state.h"
#include "touchscreen.h"

#include <QCheckBox>
#include <QCloseEvent>
#include <QFormLayout>
#include <QHostAddress>
#include <QLineEdit>
#include <QMessageBox>
#include <QPushButton>
#include <QVBoxLayout>

Widget::Widget(QWidget *parent)
    : QWidget(parent)
{
    layout = new QVBoxLayout(this);

    addrLineEdit = new QLineEdit(this);
    addrLineEdit->setClearButtonEnabled(true);

    invertYCheckbox = new QCheckBox(this);
    invertABCheckbox = new QCheckBox(this);
    invertXYCheckbox = new QCheckBox(this);
    formLayout = new QFormLayout;

    formLayout->addRow(tr("IP &address"), addrLineEdit);
    formLayout->addRow(tr("&Invert Y axis"), invertYCheckbox);
    formLayout->addRow(tr("Invert A<->&B"), invertABCheckbox);
    formLayout->addRow(tr("Invert X<->&Y"), invertXYCheckbox);
    remapConfigButton = new QPushButton(tr("BUTTON &CONFIG"), this);

    homeButton = new QPushButton(tr("&HOME"), this);
    powerButton = new QPushButton(tr("&POWER"), this);
    longPowerButton = new QPushButton(tr("POWER (&long)"), this);

    layout->addLayout(formLayout);
    layout->addWidget(homeButton);
    layout->addWidget(powerButton);
    layout->addWidget(longPowerButton);
    layout->addWidget(remapConfigButton);

    connect(addrLineEdit, &QLineEdit::textChanged, this,
            [this](const QString &text)
    {
        QHostAddress address;

        if (address.setAddress(text))
        {
            targetAddress = address;
            addrLineEdit->setStyleSheet(QString());
        }
        else
        {
            targetAddress = QHostAddress();
            addrLineEdit->setStyleSheet(QStringLiteral("QLineEdit { border: 1px solid red; }"));
        }

        settings.setValue("ipAddress", text);
    });

    connect(invertYCheckbox, &QCheckBox::checkStateChanged, this,
            [](Qt::CheckState state)
    {
        switch (state)
        {
            case Qt::Unchecked:
                yAxisMultiplier = 1;
                settings.setValue("invertY", false);
                break;
            case Qt::Checked:
                yAxisMultiplier = -1;
                settings.setValue("invertY", true);
                break;
            default:
                break;
        }
    });

    connect(invertABCheckbox, &QCheckBox::checkStateChanged, this,
            [](Qt::CheckState state)
    {
        switch (state)
        {
            case Qt::Unchecked:
                abInverse = false;
                settings.setValue("invertAB", false);
                break;
            case Qt::Checked:
                abInverse = true;
                settings.setValue("invertAB", true);
                break;
            default:
                break;
        }
    });

    connect(invertXYCheckbox, &QCheckBox::checkStateChanged, this,
            [](Qt::CheckState state)
    {
        switch (state)
        {
            case Qt::Unchecked:
                xyInverse = false;
                settings.setValue("invertXY", false);
                break;
            case Qt::Checked:
                xyInverse = true;
                settings.setValue("invertXY", true);
                break;
            default:
                break;
        }
    });

    connect(homeButton, &QPushButton::pressed, this,
            [](void)
    {
        interfaceButtons |= 1;
        sendFrame();
    });

    connect(homeButton, &QPushButton::released, this,
            [](void)
    {
        interfaceButtons &= ~1;
        sendFrame();
    });

    connect(powerButton, &QPushButton::pressed, this,
            [](void)
    {
        interfaceButtons |= 2;
        sendFrame();
    });

    connect(powerButton, &QPushButton::released, this,
            [](void)
    {
        interfaceButtons &= ~2;
        sendFrame();
    });

    connect(longPowerButton, &QPushButton::pressed, this,
            [](void)
    {
        interfaceButtons |= 4;
        sendFrame();
    });

    connect(longPowerButton, &QPushButton::released, this,
            [](void)
    {
        interfaceButtons &= ~4;
        sendFrame();
    });

    connect(remapConfigButton, &QPushButton::released, this,
            [this](void)
    {
        remapConfig->show();
    });

    touchScreen = new TouchScreen(nullptr);
    remapConfig = new RemapConfig(nullptr, touchScreen);
    setWindowTitle(tr("InputRedirectionClient-Qt"));

    addrLineEdit->setText(settings.value("ipAddress", "").toString());
    invertYCheckbox->setChecked(settings.value("invertY", false).toBool());
    invertABCheckbox->setChecked(settings.value("invertAB", false).toBool());
    invertXYCheckbox->setChecked(settings.value("invertXY", false).toBool());
}

Widget::~Widget()
{
    lx = ly = rx = ry = 0.0;
    buttons = 0;
    interfaceButtons = 0;
    touchScreenPressed = false;
    sendFrame();
    delete touchScreen;
    delete remapConfig;
}

void Widget::show()
{
    QWidget::show();

    showResetNotice();

    touchScreen->show();
    remapConfig->hide();
}

void Widget::showResetNotice()
{
    if (resetNoticeShown || !buttonMappingsWereReset())
        return;

    resetNoticeShown = true;

    QMessageBox::information(this, tr("Button mappings reset"),
                             tr("Button mappings were reset after the SDL2 migration.\n"
                                "Please reconfigure them in BUTTON CONFIG."));
}

void Widget::closeEvent(QCloseEvent *ev)
{
    touchScreen->close();
    remapConfig->close();
    ev->accept();
}