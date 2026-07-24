#pragma once
#include <include/cef_app.h>

namespace browser::platform {
class CefAppImpl : public CefApp, public CefBrowserProcessHandler {
public:
    CefAppImpl() = default;
    CefRefPtr<CefBrowserProcessHandler> GetBrowserProcessHandler() override { return this; }
    void OnBeforeCommandLineProcessing(const CefString& process_type, CefRefPtr<CefCommandLine> command_line) override;
    void OnContextInitialized() override;
private:
    IMPLEMENT_REFCOUNTING(CefAppImpl);
};
}
