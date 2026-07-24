#include "platform/windows/CefAppImpl.h"

namespace browser::platform {
void CefAppImpl::OnBeforeCommandLineProcessing(const CefString& process_type, CefRefPtr<CefCommandLine> command_line) {
    command_line->AppendSwitch("enable-gpu");
}
void CefAppImpl::OnContextInitialized() {
}
}
