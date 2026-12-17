#include <Geode/Geode.hpp>
#include <Geode/loader/Event.hpp>
#include <Geode/modify/CCLayer.hpp>
#include <Geode/modify/LoadingLayer.hpp>
#include <Geode/ui/Label.hpp>
#include <Geode/utils/NodeIDs.hpp>
#include <Geode/utils/cocos.hpp>
#include <array>
#include <random>
#include <fmt/format.h>
#include <loader/LoaderImpl.hpp>
#include <loader/console.hpp>
#include <loader/updater.hpp>
#include <variant>

#include "neops/LoadingLines.hpp"
using namespace geode::prelude;

// Loading tips

static std::vector<std::string> getLines() {
    return {
        "Welcome to Neo PS!",
        "Que Quieres",
        "Modified by Omar Studios Inc",
        "Maxwell House is in The World",
        "Pebbles",
        "The SDK",
        "Minecraft",
        "itzkjohn :fire:",
        "More than 61 FPS on the game",
        "plus mod, i remember Plus GDPS...",
        "GTA VI is Out (Bugs)",
        "Hola Compa",
        "Aver,Aver,Aver, como esta eso?",
        "BEST FUTBOL GAME EVER :keydemon:",
        "I know you, you are that player",
        "Geode Inc",
        "There was a time when a cube saw a spike and jumped over it.",
        "you data has been Losed",
        "F",
        "Robert Has Been Renovated",
        "Emmanuel Was Here Fixing The Server",
        "Emmanuel",
        "Son Hermano",
        "Bruh",
        "Trying to Solve your IP",
        "Wdym",
        "F***, i dont see you",
        "MenuLayer has Crashed, Exiting The Game",
        "Nothing Here yet",
        "2.21 in middles of 2027",
        "Neo PS",
        "Ese,Viste el Pajarito ese en el Campo :eyes:",
        "No te dejo entrar",
        "Powered By PowerPoint",
        "Give and CP only for AFK",
        "Android TV",
        "Oye, que vas a hacer con lo que dijiste",
        "Ah?, espera, porque me despiertas",
        "Nada mas vine a jugar contigo",
        "Bro, I can't put it in Russian, sorry (⁠T⁠T⁠)",
        "Reading your Brain",
        "Wait, why am I here?",
        "What do you plan to do at the 2030 World Cup?",
        "Emmanuel Is Legend",
        "Hehe, I know where you are >:D",
        "Geometry Dash",
        "Happy Birthday",
        "Ese Pa, Dios Te Bendiga",
        "God is watching you... (real)",
        "oye, ya le dijiste?",
        "Hola y adios",
        "Quien es este tio (0_0)/--@",
        "Mo te Desveles"
    };
}

// LoadingLayer
class $modify(MyLoadingLayer, LoadingLayer) {
    bool init(bool refresh) {
        if (!LoadingLayer::init(refresh))
            return false;

        static std::mt19937 rng(std::random_device{}());

        auto lines = getLines();

        if (lines.empty())
            return true;

        std::uniform_int_dis1tribution<size_t> dist(0, lines.size() - 1);

        auto const& chosen = lines[dist(rng)];

        if (m_textArea) {
            m_textArea->setString(chosen.c_str());
        }

        return true;
    }
};


// end of Tips
struct CustomLoadingLayer : Modify<CustomLoadingLayer, LoadingLayer> {
    struct Fields {
        bool m_menuDisabled = false;
        Label* m_smallLabel = nullptr;
        Label* m_smallLabel2 = nullptr;
        int m_geodeLoadStep = 0;
        int m_totalMods = 0;
        ~Fields() {
            queueInMainThread([] {
                GameEvent(GameEventType::TexturesLoaded).send();
            });
        }
    };

    static void onModify(auto& self) {
        if (!self.setHookPriority("LoadingLayer::init", geode::node_ids::GEODE_ID_PRIORITY)) {
            log::warn("Failed to set LoadingLayer::init hook priority, node IDs may not work properly");
        }
        GEODE_FORWARD_COMPAT_DISABLE_HOOKS_INNER("Switching to fallback custom loading layer")
    }

    void updateLoadedModsLabel() {
        auto allMods = Loader::get()->getAllMods();
        auto count = std::count_if(allMods.begin(), allMods.end(), [&](auto& item) {
            return item->isLoaded();
        });
        auto str = fmt::format("Geode: Loaded {}/{} mods", count, m_fields->m_totalMods);
        this->setSmallText(str);
        auto currentMod = LoaderImpl::get()->m_currentlyLoadingMod;
        auto modName = currentMod ? currentMod->getName() : "Unknown";
        this->setSmallText2(modName);
    }

    void setSmallText(ZStringView text) {
        if (!m_fields->m_menuDisabled && m_fields->m_smallLabel) {
            m_fields->m_smallLabel->setString(text.c_str());
        }
    }

    void setSmallText2(ZStringView text) {
        if (!m_fields->m_menuDisabled && m_fields->m_smallLabel2) {
            m_fields->m_smallLabel2->setString(text.c_str());
        }
    }

    // hook
    bool init(bool fromReload) {
        CCFileUtils::get()->updatePaths();

        if (!LoadingLayer::init(fromReload)) return false;

        NodeIDs::provideFor(this);

        m_fields->m_totalMods = Loader::get()->getAllMods().size();
        m_fields->m_menuDisabled = Loader::get()->getLaunchFlag("disable-custom-menu");
        if (m_fields->m_menuDisabled) {
            return true;
        }

        auto winSize = CCDirector::sharedDirector()->getWinSize();

        m_fields->m_smallLabel = Label::create("", "goldFont.fnt");
        m_fields->m_smallLabel->setPosition(winSize.width / 2, 30.f);
        m_fields->m_smallLabel->setScale(.45f);
        m_fields->m_smallLabel->setID("geode-small-label");
        this->addChild(m_fields->m_smallLabel);

        m_fields->m_smallLabel2 = Label::create("", "goldFont.fnt");
        m_fields->m_smallLabel2->setPosition(winSize.width / 2, 15.f);
        m_fields->m_smallLabel2->setScale(.45f);
        m_fields->m_smallLabel2->setID("geode-small-label-2");
        this->addChild(m_fields->m_smallLabel2);

        return true;
    }

    void setupLoadingMods() {
        if (Loader::get()->getLoadingState() != Loader::LoadingState::Done) {
            this->updateLoadedModsLabel();
            this->waitLoadAssets();
        }
        else {
            this->continueLoadAssets();
            this->setSmallText2("");
        }
    }

    void setupLoaderResources() {
    log::debug("Verifying Loader Resources");
    this->setSmallText(
"Verifying Geode Resources\nVirus Scan :⁠0\n else can be corrupted texture"
    );
    Loader::get()->queueInMainThread([this]() {
        bool resourcesValid = updater::verifyLoaderResources();
        log::info(
            "Loader resources verification result: {}",
            resourcesValid ? "VALID" : "INVALID"
        );
        if (!resourcesValid) {
            log::warn(
                "Loader resources are missing or outdated. Downloading..."
            );
    this->setSmallText(
        "Downloading Geode Resources :)\nNoup, i deleted it hehe ;⁠-⁠)"
         );
            this->addEventListener(
                updater::ResourceDownloadEvent(),
                [this](updater::UpdateStatus const& status) {
                    this->updateResourcesProgress(status);
                }
            );
        }
        else {
    log::info("Loader resources are already installed.");
this->setSmallText(
"Loading GeodeLoader Resources\nLoader resources are already installed. >⁠.⁠<"
          );
            updater::updateSpecialFiles();
            this->continueLoadAssets();
        }
    });
}

    ListenerResult updateResourcesProgress(updater::UpdateStatus status) {
        std::visit(makeVisitor {
            [&](updater::UpdateProgress const& progress) {
                this->setSmallText(fmt::format(
                    "Downloading GeodeLoader Resources: {}%\nWhoa, Well Can Be Used For Some Mods :⁠-⁠|", progress.first
                ));
            },
            [&](updater::UpdateFinished) {
                log::debug("Downloaded GeodeLoader Resources");
                this->setSmallText("Downloaded GeodeLoader Resources\nYou can pass :D");
                this->continueLoadAssets();
            },
            [&](updater::UpdateFailed const& error) {
                log::debug("Failed to get Loader Resources");
                console::messageBox(
                    "Error updating resources",
                    error + ".\n"
                    "You will have to install resources manually by downloading resources.zip "
                    "from the latest release on GitHub: "
                    "https://github.com/omax64mxg4ming/geodeLoader/releases/latest.\n"
                    "The game will be loaded as normal, but please be aware "
                    "that it is very likely to crash. "
                );
                this->setSmallText("Failed to Download Geode Resources");
                this->continueLoadAssets();
            }
        }, status);

        return ListenerResult::Propagate;
    }

    void setupModResources() {
        log::debug("Loading mod resources");
        this->setSmallText(
"Loading mod resources\nreading binary folders from the same"
        );
        LoaderImpl::get()->updateResources(true);
        this->continueLoadAssets();
    }

    int getLoadedMods() {
        auto allMods = Loader::get()->getAllMods();
        return std::count_if(allMods.begin(), allMods.end(), [&](auto& item) {
            return item->isLoaded();
        });
    }

    int getEnabledMods() {
        auto allMods = Loader::get()->getAllMods();
        return std::count_if(allMods.begin(), allMods.end(), [&](auto& item) {
            return item->shouldLoad();
        });
    }

    int getCurrentStep() {
        return m_fields->m_geodeLoadStep + m_loadStep + getLoadedMods();
    }

    int getTotalStep() {
        return 3 + 14 + getEnabledMods();
    }

    void updateLoadingBar() {
        auto length = m_sliderGrooveXPos * this->getCurrentStep() / this->getTotalStep();
        m_sliderBar->setTextureRect({0, 0, length, m_sliderGrooveHeight});
    }

    void waitLoadAssets() {
        Loader::get()->queueInMainThread([this]() {
            this->loadAssets();
        });
    }

    void continueLoadAssets() {
        ++m_fields->m_geodeLoadStep;
        Loader::get()->queueInMainThread([this]() {
            this->loadAssets();
        });
    }

    bool skipOnRefresh() {
        if (m_fromRefresh) {
            this->continueLoadAssets();
        }
        return !m_fromRefresh;
    }

    // hook
    void loadAssets() {
        switch (m_fields->m_geodeLoadStep) {
        case 0:
            if (this->skipOnRefresh()) this->setupLoadingMods();
            break;
        case 1:
            if (this->skipOnRefresh()) this->setupLoaderResources();
            break;
        case 2:
            this->setupModResources();
            break;
        case 3:
        default:
            this->setSmallText("Loading game resources");
            LoadingLayer::loadAssets();
            break;
        }
        this->updateLoadingBar();
    }
};

struct FallbackCustomLoadingLayer : Modify<FallbackCustomLoadingLayer, CCLayer> {
    static void onModify(auto& self) {
        GEODE_FORWARD_COMPAT_ENABLE_HOOKS_INNER("")
        else if (!self.setHookPriority("CCLayer::init", geode::node_ids::GEODE_ID_PRIORITY)) {
            log::warn("Failed to set CCLayer::init hook priority, node IDs may not work properly");
        }
    }

    bool init() {
        if (!CCLayer::init())
            return false;
        auto* self = typeinfo_cast<LoadingLayer*>(this);
        if (!self)
            return true;

        NodeIDs::provideFor(self);

        auto winSize = CCDirector::sharedDirector()->getWinSize();

        auto label = CCLabelBMFont::create(
            "Loading Geode without UI, see console for details.",
            "goldFont.fnt"
        );
        // this code is weird but its to avoid any virtual calls,
        // which can change between versions. so instead, we force
        // it to use the symbol, so it would only break if the function signature
        // were to change.
        label->CCNode::setPosition(winSize.width / 2, 30.f);
        label->CCLabelBMFont::setScale(.45f);
        label->CCNode::setZOrder(99);
        this->CCNode::addChild(label);
        // label->setID("geode-small-label");

        // TODO: verify loader resources on fallback?

        LoaderImpl::get()->updateResources(true);

        return true;
    }
};
