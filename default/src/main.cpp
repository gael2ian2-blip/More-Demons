#include <Geode/Geode.hpp>
#include <Geode/modify/LevelSearchLayer.hpp>

using namespace geode::prelude;

class $modify(MoreDemonsSearchLayer, LevelSearchLayer) {
    bool init(int p0) {
        if (!LevelSearchLayer::init(p0)) return false;

        auto menu = CCMenu::create();
        menu->setPosition({ 284.f, 295.f });
        this->addChild(menu);

        const char* sprites[8] = {
            "supreme_demon.png"_spr,
            "ultimate_demon.png"_spr,
            "legendary_demon.png"_spr,
            "mythical_demon.png"_spr,
            "infinite_demon.png"_spr,
            "tu_suegra_demon.png"_spr,
            "tu_suegro_demon.png"_spr,
            "tu_mama_demon.png"_spr
        };

        for (int i = 0; i < 8; i++) {
            auto spr = CCSprite::create(sprites[i]);
            if (spr) {
                spr->setScale(0.35f);
                auto btn = CCMenuItemSpriteExtra::create(
                    spr,
                    this,
                    menu_selector(MoreDemonsSearchLayer::onDemonClick)
                );
                btn->setTag(i);
                btn->setPosition({ (i - 3.5f) * 26.f, 0.f });
                menu->addChild(btn);
            }
        }

        return true;
    }

    void onDemonClick(CCObject* sender) {
        int id = sender->getTag();
        const char* names[8] = {
            "Supreme Demon",
            "Ultimate Demon",
            "Legendary Demon",
            "Mythical Demon",
            "Infinite Demon",
            "Tu Suegra Demon",
            "Tu Suegro Demon",
            "Tu Mama Demon"
        };
        FLAlertLayer::create(
            names[id],
            "Custom difficulty activated in More Demons!",
            "OK"
        )->show();
    }
};
