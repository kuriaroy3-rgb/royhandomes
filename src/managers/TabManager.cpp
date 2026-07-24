#include "managers/TabManager.h"

namespace browser::core {
class DummyTab : public IBrowserTab {
    std::string m_url;
public:
    DummyTab(const std::string& url) : m_url(url) {}
    void NavigateTo(const std::string& url) override { m_url = url; }
    std::string GetCurrentUrl() const override { return m_url; }
    std::string GetTitle() const override { return "New Tab"; }
};

std::shared_ptr<IBrowserTab> TabManager::CreateNewTab(const std::string& initialUrl) {
    std::lock_guard<std::mutex> lock(m_tabMutex);
    auto newTab = std::make_shared<DummyTab>(initialUrl);
    m_tabs.push_back(newTab);
    return newTab;
}

bool TabManager::CloseTab(size_t index) {
    std::lock_guard<std::mutex> lock(m_tabMutex);
    if (index >= m_tabs.size()) return false;
    m_tabs.erase(m_tabs.begin() + index);
    return true;
}

size_t GetTabCount() const {
    std::lock_guard<std::mutex> lock(m_tabMutex);
    return m_tabs.size();
}
}
