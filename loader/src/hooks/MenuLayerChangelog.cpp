#include <Geode/Geode.hpp>
#include <Geode/modify/MenuLayer.hpp>

#include <Geode/ui/Popup.hpp>
#include <Geode/utils/web.hpp>

using namespace geode::prelude;

// URL del changelog
static constexpr char CHANGELOG_URL[] =
"https://raw.githubusercontent.com/Omax64MXG4ming/geodeLoader/refs/heads/main/CHANGELOG.md";

// =====================================================
// CHANGELOG POPUP
// =====================================================

class NeoChangelogPopup : public Popup<> {

protected:
    ScrollLayer* m_scroll = nullptr;
    CCLabelBMFont* m_status = nullptr;
    CCLabelBMFont* m_content = nullptr;

    bool init() {
        if (!Popup::init(360.f, 260.f))
            return false;

        this->setTitle("Neo Loader Changelog");

        auto size = m_mainLayer->getContentSize();

        // Área desplazable
        m_scroll = ScrollLayer::create({330.f, 190.f});

        if (!m_scroll)
            return false;

        m_scroll->ignoreAnchorPointForPosition(false);
        m_scroll->setAnchorPoint({0.f, 0.f});
        m_scroll->setPosition({15.f, 20.f});

        m_mainLayer->addChild(m_scroll);

        // Contenido interno
        m_scroll->m_contentLayer->setContentSize({330.f, 190.f});

        // Estado de carga
        m_status = CCLabelBMFont::create(
            "Obtaining changelog...",
            "bigFont.fnt"
        );

        if (m_status) {
            m_status->setScale(0.45f);
            m_status->setPosition({165.f, 95.f});
            m_status->setColor({120, 190, 255});

            m_scroll->m_contentLayer->addChild(m_status);
        }

        // Solicitar changelog
        this->fetchChangelog();

        return true;
    }

    void fetchChangelog() {
        auto weak = WeakRef<NeoChangelogPopup>(this);

        web::WebRequest()
            .get(CHANGELOG_URL)
            .listen([weak](web::WebResponse* response) {
                auto self = weak.lock();

                if (!self)
                    return;

                if (!response) {
                    self->showError("No response from GitHub.");
                    return;
                }

                // Obtener texto descargado
                auto text = response->string();

                if (text.empty()) {
                    self->showError("Empty changelog.");
                    return;
                }

                self->showChangelog(text);
            });
    }

    void showError(std::string const& message) {
        if (!m_scroll || !m_scroll->m_contentLayer)
            return;

        m_scroll->m_contentLayer->removeAllChildrenWithCleanup(true);

        auto label = CCLabelBMFont::create(
            message.c_str(),
            "bigFont.fnt"
        );

        if (!label)
            return;

        label->setScale(0.42f);
        label->setColor({255, 120, 120});
        label->setPosition({165.f, 95.f});

        m_scroll->m_contentLayer->addChild(label);
    }

    void showChangelog(std::string const& text) {
        if (!m_scroll || !m_scroll->m_contentLayer)
            return;

        m_scroll->m_contentLayer->removeAllChildrenWithCleanup(true);

        // Limitar texto para evitar uso excesivo de memoria
        std::string content = text.substr(0, 30000);

        // Calcular altura aproximada
        float contentHeight = std::max(
            190.f,
            30.f + static_cast<float>(
                std::count(content.begin(), content.end(), '\n')
            ) * 13.f
        );

        m_scroll->m_contentLayer->setContentSize({
            330.f,
            contentHeight
        });

        m_content = CCLabelBMFont::create(
            content.c_str(),
            "chatFont.fnt",
            310.f,
            kCCTextAlignmentLeft
        );

        if (!m_content) {
            this->showError("Unable to display changelog.");
            return;
        }

        m_content->setAnchorPoint({0.f, 1.f});
        m_content->setPosition({
            10.f,
            contentHeight - 10.f
        });

        m_content->setScale(0.55f);
        m_content->setColor({230, 230, 230});

        m_scroll->m_contentLayer->addChild(m_content);

        m_scroll->moveToTop();
    }

public:
    static NeoChangelogPopup* create() {
        auto ret = new NeoChangelogPopup();

        if (ret && ret->init()) {
            ret->autorelease();
            return ret;
        }

        delete ret;
        return nullptr;
    }
};

// =====================================================
// MAIN MENU BUTTON
// =====================================================

class $modify(NeoChangelogMenu, MenuLayer) {

    bool init() {
        if (!MenuLayer::init())
            return false;

        auto rightMenu = typeinfo_cast<CCMenu*>(
            this->getChildByID("right-side-menu")
        );

        if (!rightMenu)
            return true;

        auto dailyChest = rightMenu->getChildByID(
            "daily-chest-button"
        );

        if (!dailyChest)
            return true;

        if (rightMenu->getChildByID("neo-changelog-button"))
            return true;

        // Sprite original azul de Geometry Dash
        auto infoSprite = CCSprite::createWithSpriteFrameName(
            "GJ_infoIcon_001.png"
        );

        if (!infoSprite)
            return true;

        infoSprite->setScale(0.8f);

        auto button = CCMenuItemSpriteExtra::create(
            infoSprite,
            this,
            menu_selector(NeoChangelogMenu::onChangelog)
        );

        if (!button)
            return true;

        button->setID("neo-changelog-button");

        // Debajo de Daily Chest
        button->setPosition(
            dailyChest->getPosition() + ccp(0.f, -45.f)
        );

        rightMenu->addChild(button);

        return true;
    }

    void onChangelog(CCObject*) {
        auto popup = NeoChangelogPopup::create();

        if (!popup)
            return;

        popup->show();
    }
};
