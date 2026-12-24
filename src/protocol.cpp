#ifdef _MSC_VER
#define _USE_MATH_DEFINES
#endif

#include "protocol.h"
#include "state.h"

#include <QtEndian>
#include <QUdpSocket>

#include <algorithm>
#include <cmath>

// Circle pad / C-pad bounds (3DS analog stick ranges).
#define CPAD_BOUND 0x5d0
#define CPP_BOUND  0x7f

namespace {

// Builds the 12-bit HID button mask (active low: 0xfff = all released).
uint32_t buildHidPad()
{
    uint32_t hidPad = 0xfff;

    for (uint32_t i = 0; i < 2; i++)
    {
        const int ab = abInverse ? hidButtonsAB[1 - i] : hidButtonsAB[i];
        if (buttons & buttonMask(ab))
            hidPad &= ~(1 << i);
    }

    for (uint32_t i = 2; i < 10; i++)
    {
        if (buttons & buttonMask(hidButtonsMiddle[i - 2]))
            hidPad &= ~(1 << i);
    }

    for (uint32_t i = 10; i < 12; i++)
    {
        const int xy = xyInverse ? hidButtonsXY[1 - (i - 10)] : hidButtonsXY[i - 10];
        if (buttons & buttonMask(xy))
            hidPad &= ~(1 << i);
    }

    return hidPad;
}

uint32_t buildIrButtonsState()
{
    uint32_t irButtonsState = 0;

    for (uint32_t i = 0; i < 2; i++)
    {
        if (buttons & buttonMask(irButtons[i]))
            irButtonsState |= 1 << (i + 1);
    }

    return irButtonsState;
}

} // namespace

void sendFrame()
{
    if (targetAddress.isNull())
        return;

    const uint32_t hidPad = buildHidPad();
    const uint32_t irButtonsState = buildIrButtonsState();

    uint32_t touchScreenState = 0x2000000;
    uint32_t circlePadState = 0x7ff7ff;
    uint32_t cppState = 0x80800081;

    if (lx != 0.0 || ly != 0.0)
    {
        uint32_t x = (uint32_t)(lx * CPAD_BOUND + 0x800);
        uint32_t y = (uint32_t)(ly * CPAD_BOUND + 0x800);
        x = x >= 0xfff ? (lx < 0.0 ? 0x000 : 0xfff) : x;
        y = y >= 0xfff ? (ly < 0.0 ? 0x000 : 0xfff) : y;

        circlePadState = (y << 12) | x;
    }

    if (rx != 0.0 || ry != 0.0 || irButtonsState != 0)
    {
        // We have to rotate the c-stick position 45°. Thanks, Nintendo.
        uint32_t x = (uint32_t)(M_SQRT1_2 * (rx + ry) * CPP_BOUND + 0x80);
        uint32_t y = (uint32_t)(M_SQRT1_2 * (ry - rx) * CPP_BOUND + 0x80);
        x = x >= 0xff ? (rx < 0.0 ? 0x00 : 0xff) : x;
        y = y >= 0xff ? (ry < 0.0 ? 0x00 : 0xff) : y;

        cppState = (y << 24) | (x << 16) | (irButtonsState << 8) | 0x81;
    }

    if (touchScreenPressed)
    {
        uint32_t x = (uint32_t)(0xfff * std::min(std::max(0, touchScreenPosition.x()), TOUCH_SCREEN_WIDTH)) / TOUCH_SCREEN_WIDTH;
        uint32_t y = (uint32_t)(0xfff * std::min(std::max(0, touchScreenPosition.y()), TOUCH_SCREEN_HEIGHT)) / TOUCH_SCREEN_HEIGHT;
        touchScreenState = (1 << 24) | (y << 12) | x;
    }

    QByteArray ba(20, 0);
    qToLittleEndian(hidPad, (uchar *)ba.data());
    qToLittleEndian(touchScreenState, (uchar *)ba.data() + 4);
    qToLittleEndian(circlePadState, (uchar *)ba.data() + 8);
    qToLittleEndian(cppState, (uchar *)ba.data() + 12);
    qToLittleEndian(interfaceButtons, (uchar *)ba.data() + 16);

    static QUdpSocket socket;
    socket.writeDatagram(ba, targetAddress, 4950);
}