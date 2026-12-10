//
// Created by erikzygmanowski on 11/13/26.
//
#define UNICODE
#include "Window.hh"
#include <Windows.h>
#include <limits>

namespace SR {
    void OnSize(HWND hwnd, UINT flag, int newWidth, int newHeight, int& width, int& height)
    {
        // Handle resizing
        width = newWidth;
        height = newHeight;

        InvalidateRect(hwnd, nullptr, FALSE);
    }

    void Window::setTitle(const std::string& title) {
        SetWindowTextA(handle, title.c_str());
    }


    LRESULT CALLBACK Window::WindowProc(HWND hwnd, const UINT uMsg, WPARAM wParam, LPARAM lParam)
    {

        Window* window = nullptr;

        if (uMsg == WM_CREATE)
        {
            auto* create = reinterpret_cast<CREATESTRUCT*>(lParam);

            window = static_cast<Window*>(create->lpCreateParams);

            SetWindowLongPtrW(hwnd, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(window));
        }
        else
        {
            window = reinterpret_cast<Window*>(GetWindowLongPtrW(hwnd, GWLP_USERDATA));
        }

        if (window != nullptr)
            return window->HandleMessage(hwnd, uMsg, wParam, lParam);

        return DefWindowProc(hwnd, uMsg, wParam, lParam);

    }

    Window::Window(int width, int height, Input& input)
        :width(width), height(height), input(input)
    {

        HINSTANCE hInstance = GetModuleHandleW(nullptr);

        buffer.width = width;
        buffer.height = height;

        buffer.pixels.resize(width * height);
        buffer.depth.resize(width * height);

        for (float& depth : buffer.depth) {
            depth = std::numeric_limits<float>::max();
        }

        // Register the window class.
        const wchar_t CLASS_NAME[]  = L"Sample Window Class";

        WNDCLASS wc = { };

        wc.lpfnWndProc   = WindowProc;
        wc.hInstance     = hInstance;
        wc.lpszClassName = CLASS_NAME;

        RegisterClass(&wc);

        // Create the window.

        handle = CreateWindowEx(
            0,                              // Optional window styles.
            CLASS_NAME,                     // Window class
            L"Learn to Program Windows",    // Window text
            WS_OVERLAPPEDWINDOW,            // Window style

            // Size and position
            CW_USEDEFAULT, CW_USEDEFAULT, buffer.width, buffer.height,

            nullptr,       // Parent window
            nullptr,       // Menu
            hInstance,  // Instance handle
            this        // Additional application data
            );

        if (handle == nullptr)
        {

        }

        this->handle = handle;
        ShowWindow(handle, SW_SHOWNORMAL);
        UpdateWindow(handle);


    }




    LRESULT Window::HandleMessage(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam)
    {
        switch (uMsg)
        {
        case WM_CREATE:
            {
                registerRawInput();
            }

        case WM_INPUT:
            {
                if (input.isCaptureActive())
                {
                    UINT  bufferSize = sizeof(RAWINPUT);
                    RAWINPUT buffer;
                    if (GetRawInputData((HRAWINPUT)lParam, RID_INPUT, &buffer, &bufferSize, sizeof(RAWINPUTHEADER)) != (UINT)-1)
                    {
                        if (buffer.header.dwType == RIM_TYPEMOUSE)
                        {
                            const RAWMOUSE mouse = buffer.data.mouse;
                            long lastX = mouse.lLastX;
                            long lastY = mouse.lLastY;
                            input.addMouseDelta(lastX, lastY);
                        }
                    }
                }
                return 0;
            }

        case WM_SIZE:
            {
                int newWidth = LOWORD(lParam); // Macro to get the low-order word.
                int newHeight = HIWORD(lParam); // Macro to get the high-order word.

                // Respond to the message:
                OnSize(hwnd, static_cast<UINT>(wParam), newWidth, newHeight, width, height);
                return 0;
            }
            break;

        case WM_DESTROY:
            {
                PostQuitMessage(0);
                return 0;
            }

        case WM_PAINT:
            {
                PAINTSTRUCT ps;

                HDC hdc = BeginPaint(hwnd, &ps);

                // All painting occurs here, between BeginPaint and EndPaint.

                //FillRect(hdc, &ps.rcPaint, (HBRUSH) (COLOR_WINDOW+1));

                BITMAPINFO info{};
                info.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
                info.bmiHeader.biWidth = buffer.width;
                info.bmiHeader.biHeight = -buffer.height;
                info.bmiHeader.biCompression = BI_RGB;
                info.bmiHeader.biPlanes = 1;
                info.bmiHeader.biBitCount = 32;


                StretchDIBits(
                    hdc,
                    0,
                    0,
                    width,
                    height,
                    0,
                    0,
                    buffer.width,
                    buffer.height,
                    buffer.pixels.data(),
                    &info,
                    DIB_RGB_COLORS,
                    SRCCOPY
                );

                EndPaint(hwnd, &ps);
                return 0;
            }

        case WM_KEYDOWN:
            input.keyDown(wParam);
            return 0;

        case WM_KEYUP:
            input.keyUp(wParam);
            return 0;

        default:
            break;
        }

        return DefWindowProc(hwnd, uMsg, wParam, lParam);
    }

    void Window::redraw()
    {
        InvalidateRect(handle, nullptr, TRUE);
    }

    bool Window::processEvents() {
        MSG message{};

        while (PeekMessage(&message, nullptr, 0, 0, PM_REMOVE))
        {
            if (message.message == WM_QUIT)
                return false;

            TranslateMessage(&message);
            DispatchMessage(&message);
        }

        return true;
    }

    void Window::close()
    {
        if (handle != nullptr)
            DestroyWindow(handle);
    }

    bool Window::registerRawInput()
    {
        RAWINPUTDEVICE Rid[1];

        Rid[0].usUsagePage = 0x01;
        Rid[0].usUsage = 0x02;
        Rid[0].dwFlags = 0;
        Rid[0].hwndTarget = nullptr;

        return RegisterRawInputDevices(Rid, 1, sizeof(Rid[0]));

    }

    void Window::activateCapture()
    {

        RECT rect{};

        GetClientRect(handle, &rect);

        POINT point{};

        ClientToScreen(handle, &point);

        OffsetRect(&rect, point.x, point.y);

        ClipCursor(&rect);

        while (ShowCursor(false) >= 0){};

        input.setCaptureActive(true);

    }

    void Window::deactivateCapture()
    {
        while (ShowCursor(true) < 0){};
        ClipCursor(nullptr);
        input.setCaptureActive(false);
    }

}
