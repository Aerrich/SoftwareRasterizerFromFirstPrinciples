//
// Created by erikz on 18.07.2026.
//

#pragma once

#include <cstdint>
#include <vector>
#include "Input.hh"
#if defined(_WIN32)
    #include <Windows.h>
#elif defined(__linux__)
    #include <X11/Xlib.h>
#endif
#include <string>

struct frameBuffer
{
    int width;
    int height;
    std::vector<std::uint32_t> pixels;
    std::vector<float> depth;
};

inline uint32_t getRGB(unsigned char r, unsigned char g, unsigned char b)
{
    return r << 16 | g << 8 | b;
}

namespace SR {
    class Window
    {
    public:
        Window(int width, int height, Input& input);

        int getWidth();
        int getHeight();
        void redraw();

        void setTitle(const std::string& title);

        inline void putPixel(int x, int y, unsigned char r, unsigned char g, unsigned char b) {
            buffer.pixels[y * buffer.width + x] = getRGB(r, g, b);
        }

        inline float getDepth(int x, int y) {
            return buffer.depth[y * buffer.width + x];
        }

        inline void setDepth(int x, int y, float depth) {
            buffer.depth[y * buffer.width + x] = depth;
        }

        void activateCapture();



        void deactivateCapture();

        float getAspectRatio();

        void close();

        bool processEvents();

    private:


        bool registerRawInput();


        int width;
        int height;

        Input& input;

        frameBuffer buffer;




#if defined(_WIN32)
        static LRESULT CALLBACK WindowProc(
        HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam);

        LRESULT HandleMessage(
            HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam);

        HWND handle;

#elif defined(__linux__)
        Display* display;
        ::Window handle;
        GC gc;
        XImage* image;
        int screen;
#endif

    };
}

