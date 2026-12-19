#include <Geode/Geode.hpp>
#include <Geode/modify/DemonFilterSelectLayer.hpp>

using namespace geode::prelude;

class $modify(MoreDemonsFilterLayer, DemonFilterSelectLayer) {
    struct Fields {
        bool m_customPage = false;
        CCMenu* m_customMenu = nullptr;
    };

    bool init() {
        if (!DemonFilterSelectLayer::init()) return false;

        auto winSize = CCDirector::sharedDirector()->getWinSize();

        // Creamos el menú con tus 8 Demons (oculto al inicio)
        auto menu = CCMenu::create();
        menu->setPosition({ winSize.width / 2.f, winSize.height / 2.f - 5.f });
        menu->setVisible(false);
        this->addChild(menu, 10);
        m_fields->m_customMenu = menu;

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
                spr->setScale(0.45f);
                auto btn = CCMenuItemSpriteExtra::create(
                    spr,
                    this,
                    menu_selector(MoreDemonsFilterLayer::onDemonClick)
                );
                btn->setTag(i);
                // 4 arriba y 4 abajo para que quepan súper bien
                float x = ((i % 4) - 1.5f) * 85.f;
                float y = (i < 4) ? 28.f : -32.f;
                btn->setPosition({ x, y });
                menu->addChild(btn);
            }
        }

        // Creamos la flecha de siguiente página a la derecha
        auto arrowSpr = CCSprite::createWithSpriteFrameName("GJ_arrow_03_001.png");
        arrowSpr->setFlipX(true);
        arrowSpr->setScale(0.8f);
        auto arrowBtn = CCMenuItemSpriteExtra::create(
            arrowSpr,
            this,
            menu_selector(MoreDemonsFilterLayer::onTogglePage)
        );

        auto navMenu = CCMenu::create();
        navMenu->setPosition({ winSize.width / 2.f + 195.f, winSize.height / 2.f - 5.f });
        navMenu->addChild(arrowBtn);
        this->addChild(navMenu, 10);

        return true;
    }

    void onTogglePage(CCObject* sender) {
        m_fields->m_customPage = !m_fields->m_customPage;
        m_fields->m_customMenu->setVisible(m_fields->m_customPage);

        // Oculta los Demons normales cuando pasas a tu página
        if (m_mainLayer) {
            for (auto* child : CCArrayExt<CCNode*>(m_mainLayer->getChildren())) {
                if (typeinfo_cast<CCMenu*>(child) || typeinfo_cast<CCLabelBMFont*>(child)) {
                    child->setVisible(!m_fields->m_customPage);
                }
            }
        }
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
            "Custom Demon selected in More Demons!",
            "OK"
        )->show();
    }
};

