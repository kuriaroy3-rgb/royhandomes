#pragma once
#include <memory>
#include <vector>
#include <string>
#include <mutex>

namespace browser::core {
class IBrowserTab {
public:
    virtual ~IBrowserTab() = default;
    virtual void NavigateTo(const std::string& url) = 0;
    virtual std::string GetCurrentUrl() const = 0;
    virtual std::string GetTitle() const = 0;
};

class TabManager {
public:
    TabManager() = default;
    ~TabManager() = default;
    TabManager(const TabManager&) = delete;
    TabManager& operator=(const TabManager&) = delete;

    std::shared_ptr<IBrowserTab> CreateNewTab(const std::string& initialUrl = "about:blank");
    bool CloseTab(size_t index);
    size_t GetTabCount() const;
private:
    mutable std::mutex m_tabMutex;
    std::vector<std::shared_ptr<IBrowserTab>> m_tabs;
};
}
