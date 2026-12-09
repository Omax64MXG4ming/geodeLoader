#include <Geode/Geode.hpp>
#include <Geode/modify/OptionsLayer.hpp>

using namespace geode::prelude;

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

        // Prevent duplicate buttons.
        if (menu->getChildByID("graphics-button")) {
            return;
        }

        auto accountButton = menu->getChildByID("account-button");
        auto optionsButton = menu->getChildByID("options-button");
        auto songsButton = menu->getChildByID("songs-button");

        // Save the original Songs button position.
        CCPoint graphicsPosition = CCPointZero;

        if (songsButton) {
            graphicsPosition = songsButton->getPosition();

            // Hide Songs.
            songsButton->setVisible(false);
            songsButton->setEnabled(false);
        }
        else if (optionsButton) {
            graphicsPosition = optionsButton->getPosition();
        }

        // Remove Parental Controls.
        if (auto parentalButton = menu->getChildByID("parental-button")) {
            menu->removeChild(parentalButton, true);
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

        graphicsButton->setZOrder(1);
        graphicsButton->setOrderOfArrival(3);

        setOrder("rate-button", 4);
        setOrder("help-button", 5);

        menu->sortAllChildren();
        menu->updateLayout();

        // Preserve the position previously occupied by Songs.
        graphicsButton->setPosition(graphicsPosition);

        log::info("Neo Graphics: button added successfully");
    }

    void onGraphics(CCObject*) {
        VideoOptionsLayer::create()->show();
    }
};
