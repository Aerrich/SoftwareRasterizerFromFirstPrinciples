//
// Created by erikz on 06.12.2026.
//

#include "Input.hh"


namespace SR {

    Input::Input()
    :keys()
    {
    }

    void Input::keyDown(std::uint8_t wParam) {

        keys[wParam] = true;

    }

    void Input::keyUp(std::uint8_t wParam) {

        keys[wParam] = false;

    }

    std::uint8_t Input::isKeyDown(Key key) {

        return keys[static_cast<std::uint8_t>(key)];

    }

    void Input::addMouseDelta(long x, long y)
    {
        mouseDelta.x += x;
        mouseDelta.y += y;
    }

    Vec2<long> Input::resetMouseDelta()
    {
        Vec2<long> delta{mouseDelta.x, mouseDelta.y};

        mouseDelta.x = 0;
        mouseDelta.y = 0;

        return delta;

    }

    bool Input::isCaptureActive()
    {
        return captureActive;
    }

    void Input::setCaptureActive(bool active)
    {
        captureActive = active;
    }
}
