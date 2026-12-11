#include <Geode/Geode.hpp>
#include <Geode/modify/MenuLayer.hpp>

#include <Geode/ui/Popup.hpp>
#include <Geode/utils/web.hpp>
#include <Geode/utils/async.hpp>
#include <Geode/utils/NodeIDs.hpp>

#include <Geode/cocos/layers_scenes_transitions_nodes/CCLayer.h>
#include <Geode/binding/CCMenuItemSpriteExtra.hpp>

#include <sstream>
#include <algorithm>

using namespace geode::prelude;

// =====================================================
// CONFIGURATION
// =====================================================

static constexpr char CHANGELOG_URL[] =
    "https://raw.githubusercontent.com/Omax64MXG4ming/geodeLoader/main/CHANGELOG.md";

// =====================================================
// CHANGELOG POPUP
// =====================================================

class NeoChangelogPopup : public geode::Popup {

protected:

    ScrollLayer* m_scroll = nullptr;
    CCLabelBMFont* m_status = nullptr;

    async::TaskHolder<web::WebResponse> m_request;

    bool init() {

        if (!Popup::init(360.f, 270.f))
            return false;

        this->setTitle("Neo Loader Changelog");

        // Loading label
        m_status = CCLabelBMFont::create(
            "Obtaining changelog...",
            "bigFont.fnt"
        );

        if (m_status) {
            m_status->setScale(0.45f);
            m_status->setColor({120, 190, 255});

            m_status->setPosition({180.f, 130.f});

            m_mainLayer->addChild(m_status);
        }

        // Scroll area
        m_scroll = ScrollLayer::create({320.f, 195.f});

        if (!m_scroll)
            return false;

        m_scroll->setPosition({20.f, 35.f});

        m_scroll->setVisible(false);

        m_mainLayer->addChild(m_scroll);

        return true;
    }

    void startRequest() {

        auto weak = WeakRef<NeoChangelogPopup>(this);

        m_request.spawn(
            web::WebRequest()
                .timeout(std::chrono::seconds(20))
                .get(CHANGELOG_URL),

            [weak](web::WebResponse response) {

                auto self = weak.lock();

                if (!self)
                    return;

                if (!response.ok()) {

                    self->showError(
                        fmt::format(
                            "GitHub returned HTTP {}",
                            response.code()
                        )
                    );

                    return;
                }

                auto result = response.string();

                if (!result) {
                    self->showError(
                        "Unable to read changelog."
                    );
                    return;
                }

                auto content = result.unwrap();

                if (content.empty()) {
                    self->showError(
                        "Changelog is empty."
                    );
                    return;
                }

                self->displayChangelog(content);
            }
        );
    }

    void showError(std::string const& message) {

        if (m_status) {
            m_status->setString(message.c_str());
            m_status->setColor({255, 110, 110});
            m_status->setPosition({180.f, 130.f});
        }

        if (m_scroll)
            m_scroll->setVisible(false);
    }

    void displayChangelog(std::string const& content) {

        if (!m_scroll || !m_scroll->m_contentLayer)
            return;

        // Limit maximum downloaded text displayed
        std::string text = content.substr(0, 30000);

        // Wrap long lines to keep the content readable
        std::istringstream input(text);
        std::string line;
        std::string formatted;

        while (std::getline(input, line)) {

            while (line.size() > 65) {

                auto split = line.rfind(' ', 65);

                if (split == std::string::npos || split == 0)
                    split = 65;

                formatted += line.substr(0, split);
                formatted += '\n';

                line.erase(0, split);

                while (!line.empty() && line.front() == ' ')
                    line.erase(0, 1);
            }

            formatted += line;
            formatted += '\n';
        }

        // Calculate approximate content height
        float contentHeight = std::max(
            195.f,
            20.f + std::count(
                formatted.begin(),
                formatted.end(),
                '\n'
            ) * 12.f
        );

        auto contentLayer = m_scroll->m_contentLayer;

        contentLayer->removeAllChildrenWithCleanup(true);

        contentLayer->setContentSize({
            320.f,
            contentHeight
        });

        auto label = CCLabelBMFont::create(
            formatted.c_str(),
            "chatFont.fnt",
            305.f,
            kCCTextAlignmentLeft
        );

        if (!label) {
            this->showError("Unable to display text.");
            return;
        }

        label->setAnchorPoint({0.f, 1.f});

        label->setPosition({
            8.f,
            contentHeight - 8.f
        });

        label->setScale(0.55f);

        label->setColor({
            230,
            230,
            230
        });

        contentLayer->addChild(label);

        // Hide loading message
        if (m_status)
            m_status->setVisible(false);

        m_scroll->setVisible(true);
    }

public:

    static NeoChangelogPopup* create() {
        auto ret = new NeoChangelogPopup();
        if (ret && ret->init()) {
            ret->autorelease();
            ret->startRequest();
            return ret;
        }
        CC_SAFE_DELETE(ret);
        return nullptr;
    }
};

// =====================================================
// MENU LAYER HOOK
// =====================================================

class $modify(NeoChangelogMenu, MenuLayer) {
    bool init() {
        if (!MenuLayer::init())
            return false;
        // Register Geometry Dash node IDs
        NodeIDs::provideFor(this);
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
        // Prevent duplicate button
        if (rightMenu->getChildByID("neo-changelog-button"))
            return true;
        // Original Geometry Dash info icon
        auto sprite = CCSprite::createWithSpriteFrameName(
            "GJ_infoIcon_001.png"
        );

        if (!sprite)
            return true;

        auto button = CCMenuItemSpriteExtra::create(
            sprite,
            this,
            menu_selector(
                NeoChangelogMenu::onNeoChangelog
            )
        );
        if (!button)
            return true;

        button->setID("neo-changelog-button");

        // Below Daily Chest
        button->setPosition(
            dailyChest->getPosition() + ccp(0.f, -45.f)
        );
        rightMenu->addChild(button);
        return true;
    }

    void onNeoChangelog(CCObject*) {

        auto popup = NeoChangelogPopup::create();

        if (!popup)
            return;

        popup->show();
    }
};
