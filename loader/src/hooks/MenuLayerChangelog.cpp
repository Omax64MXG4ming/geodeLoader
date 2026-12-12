#include <Geode/Geode.hpp>
#include <Geode/modify/MenuLayer.hpp>
#include <Geode/ui/MDPopup.hpp>
#include <Geode/utils/web.hpp>

#include <fstream>
#include <string>

using namespace geode::prelude;

namespace NeoChangelog {

    // URL del Fork 
    static constexpr const char* CHANGELOG_URL =
        "https://raw.githubusercontent.com/Omax64MXG4ming/geodeLoader/main/CHANGELOG.md";

    // Copia local
    static auto getCachePath() {
        return dirs::getGeodeDir() / "neo-loader-changelog.md";
    }

    static std::string readCache() {
        std::ifstream file(getCachePath().string());

        if (!file.is_open())
            return {};

        return std::string(
            std::istreambuf_iterator<char>(file),
            std::istreambuf_iterator<char>()
        );
    }

    static void saveCache(const std::string& content) {
        std::ofstream file(
            getCachePath().string(),
            std::ios::binary | std::ios::trunc
        );

        if (file.is_open())
            file.write(content.data(), content.size());
    }

    static void showMarkdown(const std::string& markdown) {
        if (markdown.empty()) {
            FLAlertLayer::create(
                "Loader Changelog",
                "No changelog is available.",
                "OK"
            )->show();

            return;
        }

        auto popup = MDPopup::create(
            "Loader Changelog",
            markdown
        );

        if (popup)
            popup->show();
    }

    static void open(CCObject*) {

        // Mostrar primero la copia local si existe.
        // La descarga remota se realiza después.
        auto cached = readCache();

        if (!cached.empty()) {
            showMarkdown(cached);
        }

        // Descargar contenido remoto
        web::WebRequest request;
        request.get(CHANGELOG_URL);

        request.fetch().listen(
            [cached](web::WebResponse* response) {

                if (!response || !response->ok()) {
                    if (cached.empty()) {
                        FLAlertLayer::create(
                            "Changelog",
                            "Unable to obtain the Loader changelog.",
                            "OK"
                        )->show();
                    }

                    return;
                }

                auto result = response->string();

                if (!result)
                    return;

                auto markdown = result.unwrap();

                if (markdown.empty())
                    return;

                // Guardar copia descargada
                saveCache(markdown);

                // Mostrar si no se había mostrado una copia local
                if (cached.empty())
                    showMarkdown(markdown);
            }
        );
    }
}

class $modify(NeoChangelogMenu, MenuLayer) {

    bool init() {

        if (!MenuLayer::init())
            return false;

        auto rightMenu = typeinfo_cast<CCMenu*>(
            getChildByID("right-side-menu")
        );

        if (!rightMenu)
            return true;

        auto daily = rightMenu->getChildByID(
            "daily-chest-button"
        );

        if (!daily)
            return true;

        if (rightMenu->getChildByID(
            "neo-loader-changelog-button"
        ))
            return true;

        // Sprite azul original
        auto sprite = CCSprite::createWithSpriteFrameName(
            "infoIcon_001.png"
        );

        if (!sprite)
            return true;

        auto button = CCMenuItemSpriteExtra::create(
            sprite,
            this,
            menu_selector(
                NeoChangelogMenu::onLoaderChangelog
            )
        );

        if (!button)
            return true;

        button->setID(
            "neo-loader-changelog-button"
        );

        // Debajo de Daily Chest
        button->setPosition(
            daily->getPosition() + ccp(0.f, -48.f)
        );

        rightMenu->addChild(button);

        return true;
    }

    void onLoaderChangelog(CCObject*) {
        NeoChangelog::open(nullptr);
    }
};
