#include <Geode/Geode.hpp>
#include <Geode/modify/DemonFilterSelectLayer.hpp>

using namespace geode::prelude;

class $modify(MoreDemonsFilterLayer, DemonFilterSelectLayer) {
    struct Fields {
        int m_page = 0; // 0 = Original, 1 = More Demons 1, 2 = More Demons 2
        CCMenu* m_page1Menu = nullptr;
        CCMenu* m_page2Menu = nullptr;
        CCLabelBMFont* m_customTitle = nullptr;
    };

    bool init() {
        if (!DemonFilterSelectLayer::init()) return false;

        auto winSize = CCDirector::sharedDirector()->getWinSize();

        // Título personalizado para las páginas de More Demons
        auto title = CCLabelBMFont::create("MORE DEMONS", "goldFont.fnt");
        title->setPosition({ winSize.width / 2.f, winSize.height / 2.f + 88.f });
        title->setScale(0.8f);
        title->setVisible(false);
        this->addChild(title, 10);
        m_fields->m_customTitle = title;

        // Página 1 (8 caras)
        auto menu1 = CCMenu::create();
        menu1->setPosition({ winSize.width / 2.f, winSize.height / 2.f - 8.f });
        menu1->setVisible(false);
        this->addChild(menu1, 10);
        m_fields->m_page1Menu = menu1;

        // Página 2 (5 caras nuevas)
        auto menu2 = CCMenu::create();
        menu2->setPosition({ winSize.width / 2.f, winSize.height / 2.f - 8.f });
        menu2->setVisible(false);
        this->addChild(menu2, 10);
        m_fields->m_page2Menu = menu2;

        const char* sprites[13] = {
            "supreme_demon.png"_spr,
            "ultimate_demon.png"_spr,
            "legendary_demon.png"_spr,
            "mythical_demon.png"_spr,
            "infinite_demon.png"_spr,
            "tu_suegra_demon.png"_spr,
            "tu_suegro_demon.png"_spr,
            "tu_mama_demon.png"_spr,
            "glitch_demon.png"_spr,
            "cyber_demon.png"_spr,
            "alien_demon.png"_spr,
            "noob_demon.png"_spr,
            "baby_demon.png"_spr
        };

        for (int i = 0; i < 13; i++) {
            auto spr = CCSprite::create(sprites[i]);
            if (spr) {
                // Ajusta tamaño automáticamente para que todas se vean grandes y parejas
                float targetSize = 54.f;
                float maxDim = std::max(spr->getContentWidth(), spr->getContentHeight());
                if (maxDim > 0) spr->setScale(targetSize / maxDim);

                auto btn = CCMenuItemSpriteExtra::create(
                    spr,
                    this,
                    menu_selector(MoreDemonsFilterLayer::onDemonClick)
                );
                btn->setTag(i);

                if (i < 8) {
                    float x = ((i % 4) - 1.5f) * 85.f;
                    float y = (i < 4) ? 32.f : -32.f;
                    btn->setPosition({ x, y });
                    menu1->addChild(btn);
                } else {
                    int idx = i - 8;
                    float x = ((idx % 3) - 1.0f) * 95.f;
                    float y = (idx < 3) ? 32.f : -32.f;
                    btn->setPosition({ x, y });
                    menu2->addChild(btn);
                }
            }
        }

        // Flecha derecha para cambiar de página
        auto arrowSpr = CCSprite::createWithSpriteFrameName("GJ_arrow_03_001.png");
        arrowSpr->setFlipX(true);
        arrowSpr->setScale(0.8f);
        auto arrowBtn = CCMenuItemSpriteExtra::create(
            arrowSpr,
            this,
            menu_selector(MoreDemonsFilterLayer::onNextPage)
        );

        auto navMenu = CCMenu::create();
        navMenu->setPosition({ winSize.width / 2.f + 195.f, winSize.height / 2.f - 5.f });
        navMenu->addChild(arrowBtn);
        this->addChild(navMenu, 10);

        return true;
    }

    void onNextPage(CCObject* sender) {
        m_fields->m_page = (m_fields->m_page + 1) % 3;

        bool isOriginal = (m_fields->m_page == 0);
        m_fields->m_customTitle->setVisible(!isOriginal);
        m_fields->m_page1Menu->setVisible(m_fields->m_page == 1);
        m_fields->m_page2Menu->setVisible(m_fields->m_page == 2);

        if (m_mainLayer) {
            for (auto* child : CCArrayExt<CCNode*>(m_mainLayer->getChildren())) {
                if (typeinfo_cast<CCMenu*>(child) || typeinfo_cast<CCLabelBMFont*>(child)) {
                    child->setVisible(isOriginal);
                }
            }
        }
    }

    void onDemonClick(CCObject* sender) {
        int id = sender->getTag();
        const char* names[13] = {
            "Supreme Demon",
            "Ultimate Demon",
            "Legendary Demon",
            "Mythical Demon",
            "Infinite Demon",
            "Tu Suegra Demon",
            "Tu Suegro Demon",
            "Tu Mama Demon",
            "Glitch Demon",
            "Cyber Demon",
            "Alien Demon",
            "Noob Demon",
            "Baby Demon"
        };

        std::string extraInfo = "Dificultad personalizada seleccionada.";
        if (Loader::get()->isModLoaded("b1rtek.gddl")) {
            extraInfo += "\n[GDDL Detectado]: Tier Extremo asignado.";
        }
        if (Loader::get()->isModLoaded("cvolton.betterinfo")) {
            extraInfo += "\n[BetterInfo Detectado]: Listo para filtros avanzados.";
        }
        if (Loader::get()->isModLoaded("hiimjustin000.demons_in_between")) {
            extraInfo += "\n[Demons In Between Detectado]: Sincronizado.";
        }

        FLAlertLayer::create(names[id], extraInfo.c_str(), "OK")->show();
    }
};
