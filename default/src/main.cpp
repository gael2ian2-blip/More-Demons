#include <Geode/Geode.hpp>
#include <Geode/modify/DemonFilterSelectLayer.hpp>
#include <Geode/ui/TextInput.hpp>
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
    { "Baby Demon",      "baby_demon.png"_spr,      { "baby", "bebe", "chupete", "chupon", "nino", "pequeno", "rosa" } }
};

class DemonSearchPopup : public geode::Popup {
protected:
    TextInput* m_input = nullptr;
    CCLabelBMFont* m_statusLabel = nullptr;
    CCMenu* m_resultsMenu = nullptr;

    bool isSpanish() {
        return Mod::get()->getSettingValue<std::string>("language") == "Espanol";
    }

    std::string toLower(std::string s) {
        std::transform(s.begin(), s.end(), s.begin(), [](unsigned char c) {
            return std::tolower(c);
        });
        return s;
    }

    bool init() override {
        if (!Popup::init(360.f, 200.f)) return false;

        bool es = isSpanish();
        this->setTitle(es ? "Buscar Demons" : "Search Demons");

        auto winSize = m_mainLayer->getContentSize();

        m_input = TextInput::create(230.f, es ? "Ej: cyber demon, robot, alien..." : "Ex: cyber demon, robot, alien...");
        m_input->setPosition({ winSize.width / 2.f - 40.f, winSize.height / 2.f + 38.f });
        m_mainLayer->addChild(m_input);

        auto searchSpr = ButtonSprite::create(es ? "Buscar" : "Search", "goldFont.fnt", "GJ_button_01.png", 0.72f);
        auto searchBtn = CCMenuItemSpriteExtra::create(
            searchSpr,
            this,
            menu_selector(DemonSearchPopup::onDoSearch)
        );
        searchBtn->setPosition({ winSize.width / 2.f + 122.f, winSize.height / 2.f + 38.f });

        auto topMenu = CCMenu::create();
        topMenu->setPosition({ 0.f, 0.f });
        topMenu->addChild(searchBtn);
        m_mainLayer->addChild(topMenu);

        m_statusLabel = CCLabelBMFont::create(
            es ? "Escribe el nombre o algo parecido y dale a Buscar" : "Type a name or similar word and press Search",
            "bigFont.fnt"
        );
        m_statusLabel->setScale(0.34f);
        m_statusLabel->setPosition({ winSize.width / 2.f, winSize.height / 2.f + 4.f });
        m_mainLayer->addChild(m_statusLabel);

        m_resultsMenu = CCMenu::create();
        m_resultsMenu->setPosition({ winSize.width / 2.f, winSize.height / 2.f - 44.f });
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
            m_statusLabel->setString(es ? "Demon encontrado:" : "Demon found:");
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
                    searchObj->m_difficulty = "-2";
                    searchObj->m_demonFilter = GJDifficulty::DemonExtreme;
                    auto scene = LevelBrowserLayer::scene(searchObj);
                    CCDirector::sharedDirector()->replaceScene(CCTransitionFade::create(0.5f, scene));
                }
            }
        );
    }

public:
    static DemonSearchPopup* create() {
        auto ret = new DemonSearchPopup();
        if (ret->init()) {
            ret->autorelease();
            return ret;
        }
        delete ret;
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
        return Mod::get()->getSettingValue<std::string>("language") == "Espanol";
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
menu2->addChild(btn);
}
}
}
auto navMenu = CCMenu::create();
navMenu->setPosition({ winSize.width / 2.f, winSize.height / 2.f + 72.f });
this->addChild(navMenu, 15);
auto prevSpr = CCSprite::createWithSpriteFrameName("GJ_arrow_03_001.png");
prevSpr->setScale(0.6f);
auto prevBtn = CCMenuItemSpriteExtra::create(
prevSpr,
this,
menu_selector(MoreDemonsFilterLayer::onPrevPage)
);
prevBtn->setPosition({ -175.f, 0.f });
navMenu->addChild(prevBtn);
auto nextSpr = CCSprite::createWithSpriteFrameName("GJ_arrow_03_001.png");
nextSpr->setFlipX(true);
nextSpr->setScale(0.6f);
auto nextBtn = CCMenuItemSpriteExtra::create(
nextSpr,
this,
menu_selector(MoreDemonsFilterLayer::onNextPage)
);
nextBtn->setPosition({ 175.f, 0.f });
navMenu->addChild(nextBtn);
auto searchIcon = CCSprite::createWithSpriteFrameName("gj_findBtn_001.png");
searchIcon->setScale(0.75f);
auto searchBtn = CCMenuItemSpriteExtra::create(
searchIcon,
this,
menu_selector(MoreDemonsFilterLayer::onOpenSearch)
);
searchBtn->setPosition({ 115.f, 0.f });
searchBtn->setVisible(false);
navMenu->addChild(searchBtn);
m_fields->m_searchBtn = searchBtn;
return true;
}
void updatePageVisibility() {
bool isOriginal = (m_fields->m_page == 0);
m_fields->m_customTitle->setVisible(!isOriginal);
m_fields->m_searchBtn->setVisible(!isOriginal);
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
void onOpenSearch(CCObject*) {
DemonSearchPopup::create()->show();
}
void onNextPage(CCObject*) {
m_fields->m_page = (m_fields->m_page + 1) % 3;
updatePageVisibility();
}
void onPrevPage(CCObject*) {
m_fields->m_page = (m_fields->m_page + 2) % 3;
updatePageVisibility();
}
void onDemonClick(CCObject* sender) {
int id = sender->getTag();
bool es = isSpanish();
std::string msg = es
? "Dificultad personalizada activada.\n¿Quieres buscar niveles Extreme Demon ahora?"
: "Custom difficulty activated.\nSearch Extreme Demon levels now?";
if (Loader::get()->isModLoaded("b1rtek.gddlintegration")) {
msg += es ? "\n[GDDL]: Sincronizado." : "\n[GDDL]: Synced.";
}
if (Loader::get()->isModLoaded("cvolton.betterinfo")) {
msg += es ? "\n[BetterInfo]: Filtros listos." : "\n[BetterInfo]: Filters ready.";
}
if (Loader::get()->isModLoaded("hiimjustin000.demons_in_between")) {
msg += es ? "\n[Demons In Between]: Activo." : "\n[Demons In Between]: Active.";
}
geode::createQuickPopup(
kCustomDemons[id].name.c_str(),
msg,
es ? "Cerrar" : "Close",
es ? "Buscar Niveles" : "Search Levels",
[](auto*, bool btn2) {
if (btn2) {
auto searchObj = GJSearchObject::create(SearchType::Search);
searchObj->m_difficulty = "-2";
searchObj->m_demonFilter = GJDifficulty::DemonExtreme;
auto scene = LevelBrowserLayer::scene(searchObj);
CCDirector::sharedDirector()->replaceScene(CCTransitionFade::create(0.5f, scene));
}
}
);
}
};
