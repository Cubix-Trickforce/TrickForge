#include <Geode/Geode.hpp>
#include <Geode/modify/MenuLayer.hpp>

using namespace geode::prelude;

class $modify(TFMenuLayer, MenuLayer) {
    bool init() {
        if (!MenuLayer::init()) return false;

        auto winSize = CCDirector::sharedDirector()->getWinSize();

        auto label = CCLabelBMFont::create("TF", "bigFont.fnt");
        label->setScale(0.55f);
        label->setColor({235, 235, 235});

        auto bg = CCSprite::create("GJ_button_04.png");
        bg->setColor({30, 30, 30});
        bg->setScale(0.75f);

        label->setPosition(bg->getContentSize() / 2.f);
        bg->addChild(label);

        auto btn = CCMenuItemSpriteExtra::create(
            bg, this, menu_selector(TFMenuLayer::onTrickForge)
        );
        btn->setID("trickforge-menu-button"_spr);

        auto menu = CCMenu::create();
        menu->setPosition({winSize.width - 28.f, winSize.height - 28.f});
        menu->addChild(btn);
        this->addChild(menu, 10);

        return true;
    }

    void onTrickForge(CCObject*) {
        FLAlertLayer::create(
            "TrickForge",
            "TrickForge v1.0.0 by Cubix loaded successfully!",
            "OK"
        )->show();
    }
};
