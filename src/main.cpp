#include "Manager.hpp"
#include <Geode/Geode.hpp>
#include <Geode/modify/MenuLayer.hpp>

using namespace geode::prelude;

class $modify(RealMenuLayer, MenuLayer) {
    bool init() {
        if (!MenuLayer::init())
            return false;

        this->addChangelogButton();

        this->runAction(CCSequence::create(
			CCDelayTime::create(0.35f),
			CCCallFunc::create(this, callfunc_selector(RealMenuLayer::maybeShowStartupChangelog)),
			nullptr
		));

		return true;
    }

    void addChangelogButton() {
        auto menu = this->getChildByID("top-right-menu");
        if (!menu)
            return;

        if (menu->getChildByID("definitely-real-changelogs-button"_spr))
            return;

        CCNode* sprite = CCSprite::createWithSpriteFrameName("GJ_infoIcon_001.png");
        if (!sprite)
            sprite = CCLabelBMFont::create("2.3", "bigFont.fnt");
        sprite->setScale(0.85f);

        auto btn = CCMenuItemSpriteExtra::create(
			sprite,
			this,
			menu_selector(RealMenuLayer::onOpenChangelog)
		);
        btn->setID("definitely-real-changelogs-button"_spr);

        menu->addChild(btn);
        menu->updateLayout();
    }

    void maybeShowStartupChangelog() {
        def_real::ChangelogManager::maybeShowStartup();
    }

    void onOpenChangelog(CCObject*) {
        def_real::ChangelogManager::show("manual");
    }
};