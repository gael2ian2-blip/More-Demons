#include <Geode/Geode.hpp>
#include <Geode/modify/DemonFilterSelectLayer.hpp>
#include <algorithm>
#include <cctype>
#include <vector>

using namespace geode::prelude;

struct CustomDemonInfo {
    std::string name;
    std::string sprite;
    std::vector<std::string> keywords;
};

static const std::vector<CustomDemonInfo> kCustomDemons = {
    { "Supreme Demon",   "supreme_demon.png"_spr,   { "supreme", "supremo", "dorado", "gold", "amarillo", "yellow" } },
    { "Ultimate Demon",  "ultimate_demon.png"_spr,  { "ultimate", "definitivo", "rosa", "pink", "magenta" } },
    { "Legendary Demon", "legendary_demon.png"_spr, { "legendary", "legendario", "morado", "purple", "fuego", "fire" } },
    { "Mythical Demon",  "mythical_demon.png"_spr,  { "mythical", "mitico", "oscuro", "dark", "rojo", "red" } },
    { "Infinite Demon",  "infinite_demon.png"_spr,  { "infinite", "infinito", "negro", "black", "abuelo", "grandpa" } },
    { "Tu Suegra Demon", "tu_suegra_demon.png"_spr, { "suegra", "tu suegra", "vieja", "bruja", "esposa", "mother in law" } },
    { "Tu Suegro Demon", "tu_suegro_demon.png"_spr, { "suegro", "tu suegro", "papa", "blanco", "cuernos", "father in law" } },
    { "Tu Mama Demon",   "tu_mama_demon.png"_spr,   { "mama", "tu mama", "madre", "mom", "chancla", "rojo" } },
    { "Glitch Demon",    "glitch_demon.png"_spr,    { "glitch", "bug", "error", "roto", "textura", "rosa y negro", "fallo" } },
    { "Cyber Demon",     "cyber_demon.png"_spr,     { "cyber", "robot", "mecha", "maquina", "metal", "laser", "cyborg" } },
    { "Alien Demon",     "alien_demon.png"_spr,     { "alien", "ovni", "extraterrestre", "verde", "green", "espacio", "ufo" } },
    { "Noob Demon",      "noob_demon.png"_spr,      { "noob", "novato", "facil", "easy", "amarillo", "tonto", "principiante" } },
    { "Baby Demon",      "baby_demon.png"_spr,      { "baby", "bebe", "chupete", "chupon", "niño", "pequeño", "rosa" } }
};

class DemonSearchPopup : public geode::Popup<> {
protected:
    TextInput* m_input = nullptr;
    CCLabelBMFont* m_statusLabel = nullptr;
    CCMenu* m_resultsMenu = nullptr;

    bool isSpanish() {
        return Mod::get()->getSettingValue<std::string>("language") == "Español";
    }

    std::string toLower(std::string s) {
        std::transform(s.begin(), s.end(), s.begin(), [](unsigned char c) {
            return std::tolower(c);
        });
        return s;
    }

    bool setup() override {
        bool es = isSpanish();
        this->setTitle(es ? "Buscar Demons" : "Search Demons");

        auto winSize = m_mainLayer->getContentSize();

        m_input = TextInput::create(240.f, es ? "Ej: cyber demon, robot, alien..." : "Ex: cyber demon, robot, alien...");
        m_input->setPosition({ winSize.width / 2.f - 35.f, winSize.height / 2.f + 42.f });
        m_mainLayer->addChild(m_input);

        auto searchSpr = ButtonSprite::create(es ? "Buscar" : "Search", "goldFont.fnt", "GJ_button_01.png", 0.75f);
        auto searchBtn = CCMenuItemSpriteExtra::create(
            searchSpr,
            this,
            menu_selector(DemonSearchPopup::onDoSearch)
        );
        searchBtn->setPosition({ winSize.width / 2.f + 125.f, winSize.height / 2.f + 42.f });

        auto topMenu = CCMenu::create();
        topMenu->setPosition({ 0.f, 0.f });
        topMenu->addChild(searchBtn);
        m_mainLayer->addChild(topMenu);

        m_statusLabel = CCLabelBMFont::create(
            es ? "Escribe el nombre o algo parecido y dale a Buscar" : "Type a name or similar word and press Search",
            "bigFont.fnt"
        );
        m_statusLabel->setScale(0.35f);
        m_statusLabel->setPosition({ winSize.width / 2.f, winSize.height / 2.f + 8.f });
        m_mainLayer->addChild(m_statusLabel);

        m_resultsMenu = CCMenu::create();
        m_resultsMenu->setPosition({ winSize.width / 2.f, winSize.height / 2.f - 42.f });
        m_mainLayer->addChild(m_resultsMenu);

        return true;
    }

    void onDoSearch(CCObject*) {
        bool es = isSpanish();
        std::string query = toLower(m_input->getString());
        m_resultsMenu->removeAllChildren();

        if (query.empty()) {
            m_statusLabel->setString(es ? "Escribe algo primero." : "Type something first.");
            return;
        }

        std::vector<int> matches;
        bool exactMatch = false;

        for (int i = 0; i < (int)kCustomDemons.size(); i++) {
            std::string lowerName = toLower(kCustomDemons[i].name);
            if (lowerName == query) {
                matches.clear();
                matches.push_back(i);
                exactMatch = true;
                break;
            }
            bool matched = (lowerName.find(query) != std::string::npos);
            if (!matched) {
                for (const auto& kw : kCustomDemons[i].keywords) {
                    if (kw.find(query) != std::string::npos || query.find(kw) != std::string::npos) {
                        matched = true;
                        break;
                    }
                }
            }
            if (matched) matches.push_back(i);
        }

        if (matches.empty()) {
            m_statusLabel->setString(
                es ? "No se encontraron Demons parecidos." : "No similar Demons found."
            );
            return;
        }

        if (exactMatch || matches.size() == 1) {
            m_statusLabel->setString(
                es ? "Demon encontrado:" : "Demon found:"
            );
        } else {
            m_statusLabel->setString(
                es ? "Buscando Demons... Estos son los Demons parecidos:"
                   : "Searching Demons... These are similar Demons:"
            );
        }

        int count = std::min((int)matches.size(), 5);
        for (int j = 0; j < count; j++) {
            int idx = matches[j];
            auto spr = CCSprite::create(kCustomDemons[idx].sprite.c_str());
            if (spr) {
                float maxDim = std::max(spr->getContentWidth(), spr->getContentHeight());
                if (maxDim > 0) spr->setScale(44.f / maxDim);

                auto btn = CCMenuItemSpriteExtra::create(
                    spr,
                    this,
                    menu_selector(DemonSearchPopup::onSelectResult)
                );
                btn->setTag(idx);
                btn->setPosition({ (j - (count - 1) / 2.f) * 65.f, 0.f });
                m_resultsMenu->addChild(btn);
            }
        }
    }

    void onSelectResult(CCObject* sender) {
        int id = sender->getTag();
        bool es = isSpanish();
        geode::createQuickPopup(
            kCustomDemons[id].name.c_str(),
            es ? "Dificultad personalizada seleccionada.\n¿Buscar niveles Extreme Demon?"
               : "Custom difficulty selected.\nSearch Extreme Demon levels?",
            es ? "Cerrar" : "Close",
            es ? "Buscar" : "Search",
            [](auto*, bool btn2) {
                if (btn2) {
                    auto searchObj = GJSearchObject::create(SearchType::Search);
                    searchObj->m_demonFilter = 5;
                    auto scene = LevelBrowserLayer::scene(searchObj);
                    CCDirector::sharedDirector()->replaceScene(CCTransitionFade::create(0.5f, scene));
                }
            }
        );
    }

public:
    static DemonSearchPopup* create() {
        auto ret = new DemonSearchPopup();
        if (ret && ret->initAnchored(360.f, 200.f)) {
            ret->autorelease();
            return ret;
        }
        CC_SAFE_DELETE(ret);
        return nullptr;
    }
};

class $modify(MoreDemonsFilterLayer, DemonFilterSelectLayer) {
    struct Fields {
        int m_page = 0;
        CCMenu* m_page1Menu = nullptr;
        CCMenu* m_page2Menu = nullptr;
        CCLabelBMFont* m_customTitle = nullptr;
        CCMenuItemSpriteExtra* m_searchBtn = nullptr;
    };

    bool isSpanish() {
        return Mod::get()->getSettingValue<std::string>("language") == "Español";
    }

    bool init() {
        if (!DemonFilterSelectLayer::init()) return false;

        auto winSize = CCDirector::sharedDirector()->getWinSize();

        auto title = CCLabelBMFont::create(
            isSpanish() ? "MAS DEMONS" : "MORE DEMONS",
            "goldFont.fnt"
        );
        title->setPosition({ winSize.width / 2.f - 18.f, winSize.height / 2.f + 72.f });
        title->setScale(0.72f);
        title->setVisible(false);
        this->addChild(title, 15);
        m_fields->m_customTitle = title;

        auto menu1 = CCMenu::create();
        menu1->setPosition({ winSize.width / 2.f, winSize.height / 2.f - 10.f });
        menu1->setVisible(false);
        this->addChild(menu1, 15);
        m_fields->m_page1Menu = menu1;

        auto menu2 = CCMenu::create();
        menu2->setPosition({ winSize.width / 2.f, winSize.height / 2.f - 10.f });
        menu2->setVisible(false);
        this->addChild(menu2, 15);
        m_fields->m_page2Menu = menu2;

        for (int i = 0; i < (int)kCustomDemons.size(); i++) {
            auto spr = CCSprite::create(kCustomDemons[i].sprite.c_str());
            if (spr) {
                float maxDim = std::max(spr->getContentWidth(), spr->getContentHeight());
                if (maxDim > 0) spr->setScale(50.f / maxDim);

                auto btn = CCMenuItemSpriteExtra::create(
                    spr,
                    this,
                    menu_selector(MoreDemonsFilterLayer::onDemonClick)
                );
                btn->setTag(i);

                if (i < 8) {
                    float x = ((i % 4) - 1.5f) * 80.f;
                    float y = (i < 4) ? 28.f : -32.f;
                    btn->setPosition({ x, y });
                    menu1->addChild(btn);
                } else {
                    int idx = i - 8;
                    float x = ((idx % 3) - 1.0f) * 90.f;
                    float y = (idx < 3) ? 28.f : -32.f;
                    btn->setPosition({ x, y });
