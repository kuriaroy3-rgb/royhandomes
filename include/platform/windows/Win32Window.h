#pragma once
#include <windows.h>
#include <string>

namespace NativeBrowser {
    class Win32Window {
    public:
        Win32Window();
        ~Win32Window();

        bool Create(HINSTANCE hInstance, int nCmdShow, const std::wstring& title);
        HWND GetBrowserContainerHandle() const { return m_hBrowserContainer; }
        HWND GetMainHandle() const { return m_hWnd; }

        void OnResize(int width, int height);

    private:
        static LRESULT CALLBACK WndProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam);
        void CreateNativeUIControls();

        HWND m_hWnd{ nullptr };
        HWND m_hAddressBar{ nullptr };
        HWND m_hBtnBack{ nullptr };
        HWND m_hBtnForward{ nullptr };
        HWND m_hBtnReload{ nullptr };
        HWND m_hBrowserContainer{ nullptr };
    };
}
