//
// Created by erikz on 06.12.2026.
//

#pragma once
#include <array>
#include <cstdint>
#include "Keys.hh"
#include "Math.hh"
namespace SR {
    class Input {

    public:

        Input();

        void keyDown(std::uint8_t wParam);
        void keyUp(std::uint8_t wParam);

        unsigned char isKeyDown(Key key);

        void addMouseDelta(long x, long y);

    private:

        std::array<bool, 256> keys;
        Vec2<long> mouseDelta;

    };
}