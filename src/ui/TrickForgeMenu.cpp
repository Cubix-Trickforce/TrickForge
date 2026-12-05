#include "TrickForgeMenu.hpp"
#include "../settings/Config.hpp"

TrickForgeMenu* TrickForgeMenu::create() {
    auto ret = new TrickForgeMenu();
    if (ret && ret->init()) {
        ret->autorelease();
        return ret;
    }
    CC_SAFE_DELETE(ret);
    return nullptr;
}

bool TrickForgeMenu::init() {
    if (!FLAlertLayer::init(nullptr, "TRICKFORGE", "", "Close", nullptr, 360.f, false, 240.f, 1.f)) {
        return false;
    }

    m_contentLayer = CCLayer::create();
    m_mainLayer->addChild(m_contentLayer);

    auto tabMenu = CCMenu::create();
    tabMenu->setPosition({0.f, 0.f});

    const char* tabNames[3] = { "General", "RNG", "Overlay" };
    for (int i = 0; i < 3; i++) {
        auto label = CCLabelBMFont::create(tabNames[i], "bigFont.fnt");
        label->setScale(0.55f);

        auto btn = CCMenuItemSpriteExtra::create(
            label,
            this,
            menu_selector(TrickForgeMenu::switchTab)
        );
        btn->setTag(i);
        btn->setPosition({130.f + i * 110.f, 232.f});
        tabMenu->addChild(btn);
    }

    m_mainLayer->addChild(tabMenu);
    rebuildContent();
    return true;
}

void TrickForgeMenu::switchTab(CCObject* sender) {
    m_currentTab = sender->getTag();
    rebuildContent();
}

void TrickForgeMenu::rebuildContent() {
    m_contentLayer->removeAllChildren();

    auto menu = CCMenu::create();
    menu->setPosition({0.f, 0.f});
    m_contentLayer->addChild(menu);

    auto winSize = CCDirector::sharedDirector()->getWinSize();
    float centerX = winSize.width / 2.f;
    float centerY = winSize.height / 2.f;

    if (m_currentTab == 0) {
        auto title = CCLabelBMFont::create("General Settings", "goldFont.fnt");
        title->setScale(0.65f);
        title->setPosition({centerX, centerY + 35.f});
        m_contentLayer->addChild(title);

        auto toggle = CCMenuItemToggler::createWithStandardSprites(
            this,
            menu_selector(TrickForgeMenu::onToggleEnabled),
            0.7f
        );
        toggle->toggle(g_tfConfig.enabled);
        toggle->setPosition({centerX - 85.f, centerY});
        menu->addChild(toggle);

        auto lbl = CCLabelBMFont::create("Enable TrickForge", "bigFont.fnt");
        lbl->setScale(0.45f);
        lbl->setAnchorPoint({0.f, 0.5f});
        lbl->setPosition({centerX - 60.f, centerY});
        m_contentLayer->addChild(lbl);
    }
    else if (m_currentTab == 1) {
        auto title = CCLabelBMFont::create("RNG & Triggers", "goldFont.fnt");
        title->setScale(0.65f);
        title->setPosition({centerX, centerY + 35.f});
        m_contentLayer->addChild(title);

        auto info = CCLabelBMFont::create("Mode: Normal (Ready for v1.1)", "chatFont.fnt");
        info->setPosition({centerX, centerY});
        m_contentLayer->addChild(info);
    }
    else if (m_currentTab == 2) {
        auto title = CCLabelBMFont::create("Overlay & UI", "goldFont.fnt");
        title->setScale(0.65f);
        title->setPosition({centerX, centerY + 35.f});
        m_contentLayer->addChild(title);

        auto toggle = CCMenuItemToggler::createWithStandardSprites(
            this,
            menu_selector(TrickForgeMenu::onToggleHideInLevel),
            0.7f
        );
        toggle->toggle(g_tfConfig.hideInLevel);
        toggle->setPosition({centerX - 85.f, centerY});
        menu->addChild(toggle);

        auto lbl = CCLabelBMFont::create("Hide TF Button in Level", "bigFont.fnt");
        lbl->setScale(0.45f);
        lbl->setAnchorPoint({0.f, 0.5f});
        lbl->setPosition({centerX - 60.f, centerY});
        m_contentLayer->addChild(lbl);
    }
}

void TrickForgeMenu::onToggleEnabled(CCObject* sender) {
    auto toggler = static_cast<CCMenuItemToggler*>(sender);
    g_tfConfig.enabled = !toggler->isToggled();
}

void TrickForgeMenu::onToggleHideInLevel(CCObject* sender) {
    auto toggler = static_cast<CCMenuItemToggler*>(sender);
    g_tfConfig.hideInLevel = !toggler->isToggled();
}

void TrickForgeMenu::onClose(CCObject* sender) {
    this->removeFromParentAndCleanup(true);
}
