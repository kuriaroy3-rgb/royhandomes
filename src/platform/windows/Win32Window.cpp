#include "platform/windows/Win32Window.h"

#define IDC_ADDRESS_BAR 101
#define IDC_BTN_BACK    102
#define IDC_BTN_FORWARD 103
#define IDC_BTN_RELOAD  104

namespace NativeBrowser {

    Win32Window::Win32Window() = default;
    Win32Window::~Win32Window() {
        if (m_hWnd) DestroyWindow(m_hWnd);
    }

    bool Win32Window::Create(HINSTANCE hInstance, int nCmdShow, const std::wstring& title) {
        WNDCLASSEXW wcex = {};
        wcex.cbSize = sizeof(WNDCLASSEX);
        wcex.style = CS_HREDRAW | CS_VREDRAW;
        wcex.lpfnWndProc = Win32Window::WndProc;
        wcex.hInstance = hInstance;
        wcex.hCursor = LoadCursor(nullptr, IDC_ARROW);
        wcex.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
        wcex.lpszClassName = L"NativeBrowserWindowClass";

        RegisterClassExW(&wcex);

        m_hWnd = CreateWindowExW(
            0, L"NativeBrowserWindowClass", title.c_str(),
            WS_OVERLAPPEDWINDOW | WS_CLIPCHILDREN,
            CW_USEDEFAULT, CW_USEDEFAULT, 1280, 800,
            nullptr, nullptr, hInstance, this
        );

        if (!m_hWnd) return false;

        CreateNativeUIControls();
        ShowWindow(m_hWnd, nCmdShow);
        UpdateWindow(m_hWnd);

        return true;
    }

    void Win32Window::CreateNativeUIControls() {
        HINSTANCE hInstance = (HINSTANCE)GetWindowLongPtr(m_hWnd, GWLP_HINSTANCE);

        // Native Win32 UI elements
        m_hBtnBack = CreateWindowW(L"BUTTON", L"<-", WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON,
            10, 10, 40, 30, m_hWnd, (HMENU)IDC_BTN_BACK, hInstance, nullptr);

        m_hBtnForward = CreateWindowW(L"BUTTON", L"->", WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON,
            55, 10, 40, 30, m_hWnd, (HMENU)IDC_BTN_FORWARD, hInstance, nullptr);

        m_hBtnReload = CreateWindowW(L"BUTTON", L"R", WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON,
            100, 10, 40, 30, m_hWnd, (HMENU)IDC_BTN_RELOAD, hInstance, nullptr);

        m_hAddressBar = CreateWindowExW(WS_EX_CLIENTEDGE, L"EDIT", L"https://www.google.com",
            WS_CHILD | WS_VISIBLE | ES_AUTOHSCROLL,
            150, 10, 800, 30, m_hWnd, (HMENU)IDC_ADDRESS_BAR, hInstance, nullptr);

        // Child HWND area specifically reserved for rendering CEF
        m_hBrowserContainer = CreateWindowExW(0, L"STATIC", nullptr,
            WS_CHILD | WS_VISIBLE | WS_CLIPCHILDREN,
            0, 50, 1280, 750, m_hWnd, nullptr, hInstance, nullptr);
    }

    void Win32Window::OnResize(int width, int height) {
        if (!m_hWnd) return;

        int topBarHeight = 50;
        if (m_hAddressBar) {
            SetWindowPos(m_hAddressBar, nullptr, 150, 10, width - 170, 30, SWP_NOZORDER);
        }
        if (m_hBrowserContainer) {
            SetWindowPos(m_hBrowserContainer, nullptr, 0, topBarHeight, width, height - topBarHeight, SWP_NOZORDER);
        }
    }

    LRESULT CALLBACK Win32Window::WndProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam) {
        Win32Window* pThis = nullptr;

        if (message == WM_NCCREATE) {
            CREATESTRUCT* pCreate = (CREATESTRUCT*)lParam;
            pThis = (Win32Window*)pCreate->lpCreateParams;
            SetWindowLongPtr(hWnd, GWLP_USERDATA, (LONG_PTR)pThis);
        } else {
            pThis = (Win32Window*)GetWindowLongPtr(hWnd, GWLP_USERDATA);
        }

        switch (message) {
        case WM_SIZE:
            if (pThis) {
                pThis->OnResize(LOWORD(lParam), HIWORD(lParam));
            }
            break;
        case WM_DESTROY:
            PostQuitMessage(0);
            break;
        default:
            return DefWindowProc(hWnd, message, wParam, lParam);
        }
        return 0;
    }
}
