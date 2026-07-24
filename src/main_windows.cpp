#include <windows.h>
#include <include/cef_app.h>
#include <include/cef_sandbox_win.h>
#include "platform/windows/CefAppImpl.h"

int APIENTRY wWinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPTSTR lpCmdLine, int nCmdShow) {
    UNREFERENCED_PARAMETER(hPrevInstance);
    UNREFERENCED_PARAMETER(lpCmdLine);
    UNREFERENCED_PARAMETER(nCmdShow);

    void* sandbox_info = NULL;
    CefScopedSandboxInfo scoped_sandbox;
    sandbox_info = scoped_sandbox.sandbox_info();

    CefMainArgs main_args(hInstance);

    int exit_code = CefExecuteProcess(main_args, nullptr, sandbox_info);
    if (exit_code >= 0) {
        return exit_code; 
    }

    CefSettings settings;
    settings.no_sandbox = false; 
    settings.multi_threaded_message_loop = true; 

    CefRefPtr<browser::platform::CefAppImpl> app(new browser::platform::CefAppImpl);

    if (!CefInitialize(main_args, settings, app.get(), sandbox_info)) {
        return -1;
    }

    MSG msg;
    while (GetMessage(&msg, NULL, 0, 0)) {
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }

    CefShutdown();
    return 0;
}
