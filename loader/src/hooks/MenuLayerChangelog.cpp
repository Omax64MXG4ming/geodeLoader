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

namespace NeoChangelog {

    // =================================================
    // CONFIGURATION
    // =================================================

    constexpr char URL[] =
        "https://raw.githubusercontent.com/Omax64MXG4ming/geodeLoader/main/CHANGELOG.md";

    constexpr float POPUP_WIDTH = 360.f;
    constexpr float POPUP_HEIGHT = 270.f;

    constexpr float VIEW_WIDTH = 320.f;
    constexpr float VIEW_HEIGHT = 185.f;

    constexpr size_t MAX_CHANGELOG_SIZE = 8000;

    // =================================================
    // CHANGELOG POPUP
    // =================================================

    class Popup : public geode::Popup {
    protected:
        CCLabelBMFont* m_status = nullptr;

        cocos2d::extension::CCScrollView* m_scroll = nullptr;

        async::TaskHolder<web::WebResponse> m_request;

        bool init() {
            if (!geode::Popup::init(POPUP_WIDTH, POPUP_HEIGHT))
                return false;

            this->setTitle("Neo Loader Changelog");

            this->createLoadingMessage();

            return true;
        }

        // ---------------------------------------------
        // Loading message
        // ---------------------------------------------

        void createLoadingMessage() {
            m_status = CCLabelBMFont::create(
                "Connecting to GitHub...",
                "bigFont.fnt"
            );

            if (!m_status)
                return;

            m_status->setScale(0.45f);
            m_status->setColor({120, 190, 255});
            m_status->setPosition({
                POPUP_WIDTH / 2.f,
                POPUP_HEIGHT / 2.f
            });

            m_mainLayer->addChild(m_status);
        }

        // ---------------------------------------------
        // Start download after popup is displayed
        // ---------------------------------------------

        void beginDownload(float) {
            this->startDownload();
        }

        // ---------------------------------------------
        // HTTP request
        // ---------------------------------------------

        void startDownload() {
            auto weak = WeakRef<NeoChangelogPopup>(this);

            m_request.spawn(
                "Neo Changelog Download",

                web::WebRequest()
                    .timeout(asp::Duration(20, 0))
                    .get(URL),

                [weak](web::WebResponse response) {
                    auto self = weak.lock();

                    if (!self)
                        return;

                    self->onDownloadFinished(
                        std::move(response)
                    );
                }
            );
        }

        // ---------------------------------------------
        // Download response
        // ---------------------------------------------

        void onDownloadFinished(web::WebResponse response) {
            if (!response.ok()) {
                this->showError(
                    fmt::format(
                        "Download failed (HTTP {})",
                        response.code()
                    )
                );

                return;
            }

            auto result = response.string();

            if (!result) {
                this->showError(
                    "Unable to read GitHub response."
                );

                return;
            }

            std::string content = result.unwrap();

            if (content.empty()) {
                this->showError(
                    "The changelog is empty."
                );

                return;
            }

            this->displayChangelog(content);
        }

        // ---------------------------------------------
        // Error message
        // ---------------------------------------------

        void showError(std::string const& message) {
            if (m_scroll) {
                m_scroll->setVisible(false);
            }

            if (!m_status)
                return;

            m_status->setString(message.c_str());
            m_status->setColor({255, 100, 100});
            m_status->setVisible(true);
        }

        // ---------------------------------------------
        // Format changelog text
        // ---------------------------------------------

        std::string formatText(std::string const& content) {
            std::string text = content.substr(
                0,
                MAX_CHANGELOG_SIZE
            );

            std::istringstream stream(text);

            std::string line;
            std::string output;

            while (std::getline(stream, line)) {
                while (line.size() > 65) {
                    size_t split = line.rfind(' ', 65);

                    if (split == std::string::npos || split == 0)
                        split = 65;

                    output += line.substr(0, split);
                    output += '\n';

                    line.erase(0, split);

                    while (!line.empty() && line.front() == ' ') {
                        line.erase(0, 1);
                    }
                }

                output += line;
                output += '\n';
            }

            if (content.size() > MAX_CHANGELOG_SIZE) {
                output += "\n[Changelog truncated]";
            }

            return output;
        }

        // ---------------------------------------------
        // Display changelog
        // ---------------------------------------------

        void displayChangelog(std::string const& content) {
            std::string formatted = this->formatText(content);

            auto label = CCLabelBMFont::create(
                formatted.c_str(),
                "chatFont.fnt",
                660.f,
                kCCTextAlignmentLeft
            );

            if (!label) {
                this->showError(
                    "Unable to create changelog text."
                );

                return;
            }

            label->setAnchorPoint({0.f, 1.f});
            label->setScale(0.45f);
            label->setColor({230, 230, 230});

            float labelHeight =
                label->getContentSize().height * label->getScale();

            float contentHeight = std::max(
                VIEW_HEIGHT,
                labelHeight + 20.f
            );

            // Create scroll content
            auto container = CCLayer::create();

            if (!container) {
                this->showError(
                    "Unable to create scroll container."
                );

                return;
            }

            container->setContentSize({
                VIEW_WIDTH,
                contentHeight
            });

            label->setPosition({
                8.f,
                contentHeight - 8.f
            });

            container->addChild(label);

            // Create scroll view
            m_scroll = cocos2d::extension::CCScrollView::create(
                CCSize{VIEW_WIDTH, VIEW_HEIGHT},
                container
            );

            if (!m_scroll) {
                this->showError(
                    "Unable to create scroll view."
                );

                return;
            }

            m_scroll->setDirection(
                cocos2d::extension::kCCScrollViewDirectionVertical
            );

            m_scroll->setBounceable(true);

            m_scroll->setPosition({
                20.f,
                35.f
            });

            m_mainLayer->addChild(m_scroll);

            if (m_status) {
                m_status->setVisible(false);
            }
        }

    public:

        // ---------------------------------------------
        // Popup factory
        // ---------------------------------------------

        static NeoChangelogPopup* create() {
            auto ret = new NeoChangelogPopup();

            if (ret && ret->init()) {
                ret->autorelease();
                return ret;
            }

            CC_SAFE_DELETE(ret);
            return nullptr;
        }

        // ---------------------------------------------
        // Begin download after popup opens
        // ---------------------------------------------

        void scheduleDownload() {
            this->scheduleOnce(
                schedule_selector(NeoChangelogPopup::beginDownload),
                0.2f
            );
        }
    };

} // namespace NeoChangelog

// =====================================================
// MENU LAYER HOOK
// =====================================================

class $modify(NeoChangelogMenu, MenuLayer) {

    bool init() {
        if (!MenuLayer::init())
            return false;

        NodeIDs::provideFor(this);

        // Find right-side menu
        auto rightMenu = typeinfo_cast<CCMenu*>(
            this->getChildByID("right-side-menu")
        );

        if (!rightMenu)
            return true;

        // Find Daily Chest
        auto dailyChest = rightMenu->getChildByID(
            "daily-chest-button"
        );

        if (!dailyChest)
            return true;

        // Prevent duplicate button
        if (rightMenu->getChildByID("neo-changelog-button"))
            return true;

        // Create info icon
        auto sprite = CCSprite::createWithSpriteFrameName(
            "GJ_infoIcon_001.png"
        );

        if (!sprite)
            return true;

        // Create menu button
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

    // ---------------------------------------------
    // Open changelog
    // ---------------------------------------------

    void onNeoChangelog(CCObject*) {
        auto popup = NeoChangelog::Popup::create();

        if (!popup)
            return;

        // Display window first
        popup->show();

        // Start download after opening
        popup->scheduleDownload();
    }
};
