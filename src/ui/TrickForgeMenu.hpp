#pragma once
#include <Geode/Geode.hpp>

using namespace geode::prelude;

class TrickForgeMenu : public FLAlertLayer {
protected:
    int m_currentTab = 0;
    CCLayer* m_contentLayer = nullptr;

    bool init() override;
    void switchTab(CCObject* sender);
    void rebuildContent();
    void onClose(CCObject* sender);
void onToggleHideInLevel(CCObject* sender);

public:
    static TrickForgeMenu* create();
};
