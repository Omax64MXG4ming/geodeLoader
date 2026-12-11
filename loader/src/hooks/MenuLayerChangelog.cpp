#include <Geode/Geode.hpp>
#include <Geode/modify/MenuLayer.hpp>

#include <Geode/ui/Popup.hpp>
#include <Geode/utils/web.hpp>
#include <Geode/utils/async.hpp>
#include <Geode/utils/NodeIDs.hpp>

#include <Geode/binding/CCMenuItemSpriteExtra.hpp>
#include <Geode/cocos/extensions/GUI/CCScrollView/CCScrollView.h>

#include <algorithm>
#include <sstream>
#include <string>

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
    cocos2d::extension::CCScrollView* m_scroll = nullptr;
    CCLabelBMFont* m_status = nullptr;

    async::TaskHolder<web::WebResponse> m_request;

    bool init() {
        if (!Popup::init(360.f, 270.f))
            return false;

        this->setTitle("Neo Loader Changelog");

        // Loading message
        m_status = CCLabelBMFont::create(
            "Downloading changelog...",
            "bigFont.fnt"
        );

        if (m_status) {
            m_status->setScale(0.45f);
            m_status->setColor({120, 190, 255});
            m_status->setPosition({180.f, 130.f});
            m_mainLayer->addChild(m_status);
        }

        // Scroll container
        auto container = CCLayer::create();

        if (!container)
            return false;

        container->setAnchorPoint({0.f, 0.f});

        // Scroll view
        m_scroll = cocos2d::extension::CCScrollView::create(
            CCSize{320.f, 195.f},
            container
        );

        if (!m_scroll)
            return false;

        m_scroll->setDirection(
            cocos2d::extension::kCCScrollViewDirectionVertical
        );

        m_scroll->setBounceable(true);
        m_scroll->setPosition({20.f, 35.f});
        m_scroll->setVisible(false);

        m_mainLayer->addChild(m_scroll);

        return true;
    }

    void startRequest() {
        auto weak = WeakRef<NeoChangelogPopup>(this);

        m_request.spawn(
            web::WebRequest()
                .timeout(asp::Duration(20, 0))
                .get(CHANGELOG_URL),

            [weak](web::WebResponse response) {
                auto self = weak.lock();

                if (!self)
                    return;

                if (!response.ok()) {
                    self->showError(
                        fmt::format(
                            "GitHub HTTP error: {}",
                            response.code()
                        )
                    );
                    return;
                }

                auto result = response.string();

                if (!result) {
                    self->showError("Unable to read changelog.");
                    return;
                }

                auto content = result.unwrap();

                if (content.empty()) {
                    self->showError("Changelog is empty.");
                    return;
                }

                self->displayChangelog(content);
            }
        );
    }

    void showError(std::string const& message) {
        if (m_status) {
            m_status->setString(message.c_str());
            m_status->setColor({255, 100, 100});
            m_status->setVisible(true);
        }

        if (m_scroll)
            m_scroll->setVisible(false);
    }

    void displayChangelog(std::string const& content) {
        if (!m_scroll)
            return;

        auto container = m_scroll->getContainer();

        if (!container)
            return;

        // Limit downloaded content
        std::string text = content.substr(0, 30000);

        // Wrap long lines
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

        // Create text label
        auto label = CCLabelBMFont::create(
            formatted.c_str(),
            "chatFont.fnt",
            660.f,
            kCCTextAlignmentLeft
        );

        if (!label) {
            this->showError("Unable to display changelog.");
            return;
        }

        label->setAnchorPoint({0.f, 1.f});
        label->setScale(0.45f);
        label->setColor({230, 230, 230});

        // Calculate content height
        float labelHeight =
            label->getContentSize().height * label->getScale();

        float contentHeight = std::max(
            195.f,
            labelHeight + 24.f
        );

        // Configure scroll container
        container->removeAllChildrenWithCleanup(true);

        container->setAnchorPoint({0.f, 0.f});
        container->setContentSize({
            320.f,
            contentHeight
        });

        label->setPosition({
            8.f,
            contentHeight - 8.f
        });

        container->addChild(label);

        // Update scroll view
        m_scroll->setContainer(container);
        m_scroll->setViewSize({320.f, 195.f});
        m_scroll->setVisible(true);

        // Hide loading message
        if (m_status)
            m_status->setVisible(false);
    }

public:
    static NeoChangelogPopup* create() {
        auto ret = new NeoChangelogPopup();

        if (ret && ret->init()) {
        ret->autorelease();
        return ret;
       }

        CC_SAFE_DELETE(ret);
        return nullptr;
    }
void beginRequest(float) {
    this->startRequest();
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

        // Geometry Dash info icon
        auto sprite = CCSprite::createWithSpriteFrameName(
            "GJ_infoIcon_001.png"
        );

        if (!sprite)
            return true;

        auto button = CCMenuItemSpriteExtra::create(
            sprite,
            this,
            menu_selector(NeoChangelogMenu::onNeoChangelog)
        );

        if (!button)
            return true;

        button->setID("neo-changelog-button");

        // Position below Daily Chest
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
    // Start downloading after the popup has opened
    popup->scheduleOnce(
        schedule_selector(NeoChangelogPopup::beginRequest),
        0.15f
    );
  }
};
