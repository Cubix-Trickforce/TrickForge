#include <Geode/Geode.hpp>
#include <Geode/modify/MenuLayer.hpp>
#include "ui/TrickForgeMenu.hpp"
#include "settings/Config.hpp"

using namespace geode::prelude;

class $modify(TFMenuLayer, MenuLayer) {
    bool init() {
        if (!MenuLayer::init()) return false;

        auto sprite = CCSprite::createWithSpriteFrameName("GJ_plainBtn_001.png");
        sprite->setScale(0.7f);

        auto label = CCLabelBMFont::create("TF", "bigFont.fnt");
        label->setScale(0.55f);
        label->setPosition(sprite->getContentSize() / 2);
        sprite->addChild(label);

        auto btn = CCMenuItemSpriteExtra::create(
            sprite,
            this,
            menu_selector(TFMenuLayer::onTrickForgeBtn)
        );

        auto winSize = CCDirector::sharedDirector()->getWinSize();
        auto menu = CCMenu::createWithItem(btn);
        menu->setPosition({winSize.width - 32.f, winSize.height - 32.f});
        menu->setID("trickforge-button-menu"_spr);
        this->addChild(menu);

        return true;
    }

    void onTrickForgeBtn(CCObject*) {
        if (g_tfConfig.showLoadPopup) {
            FLAlertLayer::create(
                "TRICKFORGE",
                "TrickForge v1.1.0 menu opened!",
                "OK"
            )->show();
        }
        TrickForgeMenu::create()->show();
    }
};
