#include <Geode/Geode.hpp>
#include <Geode/modify/OptionsLayer.hpp>

using namespace geode::prelude;
// frist hook, Modify Layer For Add Graphics Menu
class $modify(NeoOptionsLayer, OptionsLayer) {

    void customSetup() {
        OptionsLayer::customSetup();

        auto menu = this->m_mainLayer
            ? this->m_mainLayer->getChildByID("options-menu")
            : nullptr;

        if (!menu) {
            log::warn("Neo Graphics: options-menu not found");
            return;
        }

        // Avoid creating the button twice.
        if (menu->getChildByID("graphics-button")) {
            return;
        }

        auto accountButton = menu->getChildByID("account-button");
        auto optionsButton = menu->getChildByID("options-button");

        if (accountButton && optionsButton) {
            optionsButton->setPositionX(
                accountButton->getPositionX()
            );
        }

        // Hide the songs button to make room.
        if (auto songsButton = menu->getChildByID("songs-button")) {
            songsButton->setVisible(false);
        }

        // Create Graphics button.
        auto graphicsButton = CCMenuItemSpriteExtra::create(
            ButtonSprite::create(
                "Graphics",
                130,
                0,
                1.0f,
                true,
                "goldFont.fnt",
                "GJ_button_01.png",
                0.0f
            ),
            this,
            menu_selector(NeoOptionsLayer::onGraphics)
        );

        graphicsButton->setID("graphics-button");
        menu->addChild(graphicsButton);

        // Arrange menu buttons.
        auto setOrder = [&](const char* id, int order) {
            if (auto node = menu->getChildByID(id)) {
                node->setZOrder(0);
                node->setOrderOfArrival(order);
            }
        };

        setOrder("account-button", 0);
        setOrder("how-to-play-button", 1);
        setOrder("options-button", 2);

        graphicsButton->setZOrder(0);
        graphicsButton->setOrderOfArrival(3);

        setOrder("rate-button", 4);
        setOrder("parental-button", 5);
        setOrder("help-button", 6);

        menu->sortAllChildren();
        menu->updateLayout();
    }

    void onGraphics(CCObject*) {
        VideoOptionsLayer::create()->show();
    }
};
