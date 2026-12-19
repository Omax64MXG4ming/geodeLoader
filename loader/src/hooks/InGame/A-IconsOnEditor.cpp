#include <Geode/Geode.hpp>
#include <Geode/ui/TextInput.hpp>
#include <Geode/modify/EditorUI.hpp>
#include <Geode/modify/GJBaseGameLayer.hpp>
#include <Geode/modify/LevelEditorLayer.hpp>
#include <Geode/modify/PlayLayer.hpp>
#include <Geode/modify/TextGameObject.hpp>
#include <unordered_map>
#include <unordered_set>
#include <cmath>
#include <algorithm>
#include <cstdint>

using namespace geode::prelude;

static std::string encodeVal(int val) {
    uint16_t shifted = static_cast<uint16_t>(std::clamp(val + 100, 0, 65535));
    return fmt::format("{:04x}", shifted);
}

static int decodeVal(std::string_view s, size_t offset) {
    if (offset + 4 > s.size()) return 0;
    auto parsed = numFromString<uint16_t>(s.substr(offset, 4), 16);
    if (!parsed) return 0;
    return static_cast<int>(parsed.unwrap()) - 100;
}

static std::string serializeIcon(IconType type, int iconID, int col1, int col2, int glowCol, int riderCubeID) {
    return fmt::format("gdicon{}{}{}{}{}{}",
        encodeVal(static_cast<int>(type)),
        encodeVal(iconID),
        encodeVal(col1),
        encodeVal(col2),
        encodeVal(glowCol),
        encodeVal(riderCubeID)
    );
}

static bool deserializeIcon(std::string const& str, IconType& type, int& iconID, int& col1, int& col2, int& glowCol, int& riderCubeID) {
    if (str.size() < 30 || str.rfind("gdicon", 0) != 0) return false;
    type        = static_cast<IconType>(decodeVal(str, 6));
    iconID      = decodeVal(str, 10);
    col1        = decodeVal(str, 14);
    col2        = decodeVal(str, 18);
    glowCol     = decodeVal(str, 22);
    riderCubeID = decodeVal(str, 26);
    return true;
}

static void applyColorsToPlayer(SimplePlayer* player, int col1, int col2, int glowCol) {
    if (!player) return;
    auto gm = GameManager::sharedState();
    player->setColor(gm->colorForIdx(std::max(0, col1)));
    player->setSecondColor(gm->colorForIdx(std::max(0, col2)));
    if (glowCol >= 0) {
        player->setGlowOutline(gm->colorForIdx(glowCol));
    } else {
        player->disableGlowOutline();
    }
    player->updateColors();
}

static CCNode* buildIconNode(IconType type, int iconID, int col1, int col2, int glowCol, int riderCubeID) {
    auto gm = GameManager::sharedState();
    auto container = CCNode::create();

    if ((type == IconType::Ship || type == IconType::Ufo) && riderCubeID > 0) {
        gm->loadIcon(riderCubeID, static_cast<int>(IconType::Cube), -1);
        auto rider = SimplePlayer::create(riderCubeID);
        rider->updatePlayerFrame(riderCubeID, IconType::Cube);
        applyColorsToPlayer(rider, col1, col2, glowCol);
        rider->setScale(0.55f);
        rider->setPosition({ 0.f, (type == IconType::Ship) ? 10.f : 7.f });
        container->addChild(rider, 1);
    }

    gm->loadIcon(iconID, static_cast<int>(type), -1);
    auto mainPlayer = SimplePlayer::create(iconID);
    mainPlayer->updatePlayerFrame(iconID, type);
    applyColorsToPlayer(mainPlayer, col1, col2, glowCol);
    mainPlayer->setPosition({ 0.f, 0.f });
    container->addChild(mainPlayer, 2);

    return container;
}

class $modify(IconBaseGameLayer, GJBaseGameLayer) {
    struct Fields {
        std::unordered_map<GameObject*, Ref<CCNode>> trackedIcons;
    };

    void tryAttachIcon(GameObject* obj) {
        if (!obj || obj->m_objectID != 914 || !m_objectLayer) return;
        if (m_fields->trackedIcons.count(obj)) return;

        auto textObj = static_cast<TextGameObject*>(obj);
        IconType type;
        int iconID, col1, col2, glowCol, riderCubeID;
        if (!deserializeIcon(textObj->m_text, type, iconID, col1, col2, glowCol, riderCubeID)) return;

        obj->setOpacity(0);
        obj->setContentSize({ 30.f, 30.f });
        obj->m_width = 30.f;
        obj->m_height = 30.f;
        obj->updateOrientedBox();
        for (auto* child : CCArrayExt<CCNode*>(obj->getChildren())) {
            child->setVisible(false);
        }

        auto node = buildIconNode(type, iconID, col1, col2, glowCol, riderCubeID);
        node->setPosition(obj->getPosition());
        m_objectLayer->addChild(node, 50);

        m_fields->trackedIcons[obj] = node;
    }

    void detachIcon(GameObject* obj) {
        auto it = m_fields->trackedIcons.find(obj);
        if (it != m_fields->trackedIcons.end()) {
            if (it->second) it->second->removeFromParent();
            m_fields->trackedIcons.erase(it);
        }
    }

    void syncIcons() {
        for (auto it = m_fields->trackedIcons.begin(); it != m_fields->trackedIcons.end(); ) {
            auto* anchor = it->first;
            auto& container = it->second;
            if (!anchor || !container || !m_objects || !m_objects->containsObject(anchor) || !anchor->getParent()) {
                if (container) container->removeFromParent();
                it = m_fields->trackedIcons.erase(it);
                continue;
            }
            anchor->setOpacity(0);
            for (auto* child : CCArrayExt<CCNode*>(anchor->getChildren())) {
                child->setVisible(false);
            }
            bool visible = !anchor->m_isGroupDisabled && !anchor->m_isHide;
            container->setVisible(visible);
            container->setPosition(anchor->getPosition());
            container->setRotation(anchor->getRotation());
            container->setScaleX(anchor->getScaleX() * 1.2f * (anchor->isFlipX() ? -1.f : 1.f));
            container->setScaleY(anchor->getScaleY() * 1.2f * (anchor->isFlipY() ? -1.f : 1.f));
            ++it;
        }
    }
};

class IconPickerPopup : public FLAlertLayer {
protected:
    CCNode* m_previewHolder = nullptr;
    CCLabelBMFont* m_idLabel = nullptr;
    CCLabelBMFont* m_channelLabel = nullptr;
    CCLabelBMFont* m_riderStatusLabel = nullptr;
    geode::TextInput* m_idInput = nullptr;

    IconType m_type = IconType::Cube;
    int m_iconID = 1;
    int m_riderCubeID = 0;
    bool m_editingRider = false;
    int m_col1 = 0;
    int m_col2 = 3;
    int m_glowCol = -1;
    int m_activeChannel = 0;

    bool hasRiderSupport() const {
        return m_type == IconType::Ship || m_type == IconType::Ufo;
    }

    bool init() {
        if (!FLAlertLayer::init(150)) return false;

        auto winSize = CCDirector::sharedDirector()->getWinSize();
        auto gm = GameManager::sharedState();
        m_col1 = gm->getPlayerColor();
        m_col2 = gm->getPlayerColor2();
        m_glowCol = gm->getPlayerGlow() ? gm->getPlayerGlowColor() : -1;

        auto bg = CCScale9Sprite::create("GJ_square01.png");
        bg->setContentSize({ 420.f, 290.f });
        bg->setPosition(winSize / 2.f);
        m_mainLayer->addChild(bg);

        auto title = CCLabelBMFont::create("Select Player Icon", "goldFont.fnt");
        title->setScale(0.75f);
        title->setPosition({ winSize.width / 2.f, winSize.height / 2.f + 125.f });
        m_mainLayer->addChild(title);

        m_previewHolder = CCNode::create();
        m_previewHolder->setPosition({ winSize.width / 2.f, winSize.height / 2.f + 50.f });
        m_previewHolder->setScale(1.6f);
        m_mainLayer->addChild(m_previewHolder);

        m_idLabel = CCLabelBMFont::create("Icon #1", "goldFont.fnt");
        m_idLabel->setScale(0.52f);
        m_idLabel->setPosition({ winSize.width / 2.f, winSize.height / 2.f + 12.f });
        m_mainLayer->addChild(m_idLabel);

        struct ModeTab { IconType type; const char* sprite; };
        std::vector<ModeTab> modes = {
            { IconType::Cube, "gj_iconBtn_on_001.png" },
            { IconType::Ship, "gj_shipBtn_on_001.png" },
            { IconType::Ball, "gj_ballBtn_on_001.png" },
            { IconType::Ufo, "gj_birdBtn_on_001.png" },
            { IconType::Wave, "gj_dartBtn_on_001.png" },
            { IconType::Robot, "gj_robotBtn_on_001.png" },
            { IconType::Spider, "gj_spiderBtn_on_001.png" },
            { IconType::Swing, "gj_swingBtn_on_001.png" }
        };

        auto modeMenu = CCMenu::create();
        modeMenu->setPosition({ winSize.width / 2.f, winSize.height / 2.f + 95.f });
        modeMenu->setContentSize({ 340.f, 28.f });
        modeMenu->setLayout(RowLayout::create()->setGap(4.f));

        for (auto& m : modes) {
            auto spr = CCSprite::createWithSpriteFrameName(m.sprite);
            if (!spr) spr = CCSprite::createWithSpriteFrameName("GJ_plusBtn_001.png");
            spr->setScale(0.68f);
            auto tabBtn = CCMenuItemExt::createSpriteExtra(spr, [this, type = m.type](CCObject*) {
                m_type = type;
                m_iconID = 1;
                m_riderCubeID = 0;
                m_editingRider = false;
                updatePreview();
            });
            modeMenu->addChild(tabBtn);
        }
        modeMenu->updateLayout();
        m_mainLayer->addChild(modeMenu);

        m_buttonMenu = CCMenu::create();
        m_buttonMenu->setPosition({ 0.f, 0.f });
        m_mainLayer->addChild(m_buttonMenu);

        auto comboSpr = ButtonSprite::create("+ Cube", "goldFont.fnt", "GJ_button_05.png", 0.48f);
        comboSpr->setScale(0.85f);
        auto comboBtn = CCMenuItemExt::createSpriteExtra(comboSpr, [this](CCObject*) {
            if (!hasRiderSupport()) {
                m_type = IconType::Ship;
                m_iconID = 1;
                m_riderCubeID = 1;
                m_editingRider = false;
            } else if (m_riderCubeID == 0) {
                m_riderCubeID = 1;
                m_editingRider = true;
            } else {
                m_editingRider = !m_editingRider;
            }
            updatePreview();
        });
        comboBtn->setPosition({ winSize.width / 2.f - 158.f, winSize.height / 2.f + 56.f });
        m_buttonMenu->addChild(comboBtn);

        m_riderStatusLabel = CCLabelBMFont::create("", "bigFont.fnt");
        m_riderStatusLabel->setScale(0.28f);
        m_riderStatusLabel->setPosition({ winSize.width / 2.f - 158.f, winSize.height / 2.f + 34.f });
        m_mainLayer->addChild(m_riderStatusLabel);

        auto closeSpr = CCSprite::createWithSpriteFrameName("GJ_closeBtn_001.png");
        closeSpr->setScale(0.75f);
        auto closeBtn = CCMenuItemExt::createSpriteExtra(closeSpr, [this](CCObject*) { this->keyBackClicked(); });
        closeBtn->setPosition({ winSize.width / 2.f - 185.f, winSize.height / 2.f + 125.f });
        m_buttonMenu->addChild(closeBtn);

        auto stepIcon = [this](int delta) {
            bool editCube = hasRiderSupport() && m_riderCubeID > 0 && m_editingRider;
            IconType targetType = editCube ? IconType::Cube : m_type;
            int maxIcons = std::max(1, GameManager::sharedState()->countForType(targetType));
            int& targetID = editCube ? m_riderCubeID : m_iconID;
            targetID = ((targetID - 1 + delta) % maxIcons + maxIcons) % maxIcons + 1;
            updatePreview();
        };

        auto leftSpr = CCSprite::createWithSpriteFrameName("GJ_arrow_01_001.png");
        leftSpr->setScale(0.7f);
        auto leftBtn = CCMenuItemExt::createSpriteExtra(leftSpr, [stepIcon](CCObject*) { stepIcon(-1); });
        leftBtn->setPosition({ winSize.width / 2.f - 65.f, winSize.height / 2.f + 50.f });
        m_buttonMenu->addChild(leftBtn);

        auto fastLeftSpr = CCSprite::createWithSpriteFrameName("GJ_arrow_02_001.png");
        fastLeftSpr->setScale(0.6f);
        auto fastLeftBtn = CCMenuItemExt::createSpriteExtra(fastLeftSpr, [stepIcon](CCObject*) { stepIcon(-10); });
        fastLeftBtn->setPosition({ winSize.width / 2.f - 105.f, winSize.height / 2.f + 50.f });
        m_buttonMenu->addChild(fastLeftBtn);

        auto rightSpr = CCSprite::createWithSpriteFrameName("GJ_arrow_01_001.png");
        rightSpr->setFlipX(true);
        rightSpr->setScale(0.7f);
        auto rightBtn = CCMenuItemExt::createSpriteExtra(rightSpr, [stepIcon](CCObject*) { stepIcon(1); });
        rightBtn->setPosition({ winSize.width / 2.f + 65.f, winSize.height / 2.f + 50.f });
        m_buttonMenu->addChild(rightBtn);

        auto fastRightSpr = CCSprite::createWithSpriteFrameName("GJ_arrow_02_001.png");
        fastRightSpr->setFlipX(true);
        fastRightSpr->setScale(0.6f);
        auto fastRightBtn = CCMenuItemExt::createSpriteExtra(fastRightSpr, [stepIcon](CCObject*) { stepIcon(10); });
        fastRightBtn->setPosition({ winSize.width / 2.f + 105.f, winSize.height / 2.f + 50.f });
        m_buttonMenu->addChild(fastRightBtn);

        m_idInput = geode::TextInput::create(55.f, "ID", "bigFont.fnt");
        m_idInput->setCommonFilter(geode::CommonFilter::Uint);
        m_idInput->setScale(0.65f);
        m_idInput->setString("1");
        m_idInput->setPosition({ winSize.width / 2.f + 158.f, winSize.height / 2.f + 50.f });
        m_idInput->setCallback([this](std::string const& str) {
            bool editCube = hasRiderSupport() && m_riderCubeID > 0 && m_editingRider;
            IconType targetType = editCube ? IconType::Cube : m_type;
            int maxIcons = std::max(1, GameManager::sharedState()->countForType(targetType));
            int val = std::clamp(numFromString<int>(str).unwrapOr(1), 1, maxIcons);
            if (editCube) m_riderCubeID = val;
            else m_iconID = val;
            refreshPreviewVisualOnly();
        });
        m_mainLayer->addChild(m_idInput);

        m_channelLabel = CCLabelBMFont::create("Editing: Col 1", "bigFont.fnt");
        m_channelLabel->setScale(0.35f);
        m_channelLabel->setPosition({ winSize.width / 2.f - 145.f, winSize.height / 2.f - 8.f });
        m_mainLayer->addChild(m_channelLabel);

        static constexpr const char* chNames[] = { "Col 1", "Col 2", "Glow" };
        for (int c = 0; c < 3; c++) {
            auto chSpr = ButtonSprite::create(chNames[c], "goldFont.fnt", "GJ_button_04.png", 0.45f);
            chSpr->setScale(0.85f);
            auto chBtn = CCMenuItemExt::createSpriteExtra(chSpr, [this, c](CCObject*) {
                m_activeChannel = c;
                m_channelLabel->setString(fmt::format("Editing: {}", chNames[c]).c_str());
            });
            chBtn->setPosition({ winSize.width / 2.f - 45.f + c * 58.f, winSize.height / 2.f - 8.f });
            m_buttonMenu->addChild(chBtn);
        }

        auto noGlowSpr = ButtonSprite::create("No Glow", "goldFont.fnt", "GJ_button_06.png", 0.45f);
        noGlowSpr->setScale(0.85f);
        auto noGlowBtn = CCMenuItemExt::createSpriteExtra(noGlowSpr, [this](CCObject*) {
            m_glowCol = -1;
            updatePreview();
        });
        noGlowBtn->setPosition({ winSize.width / 2.f + 142.f, winSize.height / 2.f - 8.f });
        m_buttonMenu->addChild(noGlowBtn);

        int totalColors = 107;
        int colsPerRow = 22;
        float startX = winSize.width / 2.f - (colsPerRow - 1) * 8.5f;
        float startY = winSize.height / 2.f - 30.f;

        for (int idx = 0; idx < totalColors; idx++) {
            int row = idx / colsPerRow;
            int col = idx % colsPerRow;
            auto swatch = CCSprite::createWithSpriteFrameName("player_special_01_001.png");
            if (!swatch) swatch = CCSprite::create("square.png");
            swatch->setColor(gm->colorForIdx(idx));
            swatch->setScale(0.42f);

            auto swatchBtn = CCMenuItemExt::createSpriteExtra(swatch, [this, idx](CCObject*) {
                if (m_activeChannel == 0) m_col1 = idx;
                else if (m_activeChannel == 1) m_col2 = idx;
                else m_glowCol = idx;
                updatePreview();
            });
            swatchBtn->setPosition({ startX + col * 17.f, startY - row * 15.5f });
            m_buttonMenu->addChild(swatchBtn);
        }

        auto placeSpr = ButtonSprite::create("Place Mod Icon", "goldFont.fnt", "GJ_button_01.png", 0.65f);
        auto placeBtn = CCMenuItemExt::createSpriteExtra(placeSpr, [this](CCObject*) {
            placeIconInEditor();
            this->keyBackClicked();
        });
        placeBtn->setPosition({ winSize.width / 2.f - 85.f, winSize.height / 2.f - 128.f });
        m_buttonMenu->addChild(placeBtn);

        auto bakeSpr = ButtonSprite::create("Bake Vanilla", "goldFont.fnt", "GJ_button_02.png", 0.65f);
        auto bakeBtn = CCMenuItemExt::createSpriteExtra(bakeSpr, [this](CCObject*) {
            bakeVanillaIconInEditor();
            this->keyBackClicked();
        });
        bakeBtn->setPosition({ winSize.width / 2.f + 85.f, winSize.height / 2.f - 128.f });
        m_buttonMenu->addChild(bakeBtn);

        updatePreview();
        return true;
    }

    void refreshPreviewVisualOnly() {
        m_previewHolder->removeAllChildren();
        m_previewHolder->addChild(buildIconNode(m_type, m_iconID, m_col1, m_col2, m_glowCol, m_riderCubeID));

        if (hasRiderSupport() && m_riderCubeID > 0) {
            const char* modeName = (m_type == IconType::Ship) ? "Ship" : "UFO";
            m_idLabel->setString(fmt::format("{} #{} + Cube #{}", modeName, m_iconID, m_riderCubeID).c_str());
            m_riderStatusLabel->setString(m_editingRider ? "Arrows: Cube" : fmt::format("Arrows: {}", modeName).c_str());
        } else {
            m_idLabel->setString(fmt::format("Icon #{}", m_iconID).c_str());
            m_riderStatusLabel->setString("");
        }
    }

    void updatePreview() {
        refreshPreviewVisualOnly();
        if (m_idInput) {
            bool editCube = hasRiderSupport() && m_riderCubeID > 0 && m_editingRider;
            int activeID = editCube ? m_riderCubeID : m_iconID;
            m_idInput->setString(fmt::format("{}", activeID));
        }
    }

    void placeIconInEditor() {
        auto lel = LevelEditorLayer::get();
        if (!lel || !lel->m_editorUI) return;

        auto winSize = CCDirector::sharedDirector()->getWinSize();
        auto centerPos = lel->m_objectLayer->convertToNodeSpace(winSize / 2.f);
        centerPos.x = std::floor(centerPos.x / 30.f) * 30.f + 15.f;
        centerPos.y = std::floor(centerPos.y / 30.f) * 30.f + 15.f;

        auto obj = static_cast<TextGameObject*>(lel->createObject(914, centerPos, false));
        if (!obj) return;

        obj->updateTextObject(serializeIcon(m_type, m_iconID, m_col1, m_col2, m_glowCol, m_riderCubeID), false);
        static_cast<IconBaseGameLayer*>(static_cast<GJBaseGameLayer*>(lel))->tryAttachIcon(obj);

        lel->m_editorUI->selectObject(obj, true);
        lel->m_editorUI->updateButtons();
    }

    void bakeVanillaIconInEditor() {
        auto lel = LevelEditorLayer::get();
        if (!lel || !lel->m_editorUI || !lel->m_levelSettings || !lel->m_levelSettings->m_effectManager) return;

        const int res = 64;
        auto rt = CCRenderTexture::create(res, res, kCCTexture2DPixelFormat_RGBA8888);
        if (!rt) return;

        auto node = buildIconNode(m_type, m_iconID, m_col1, m_col2, m_glowCol, m_riderCubeID);
        node->setPosition({ res * 0.5f, res * 0.5f });
        node->setScale(1.3f);

        node->onEnter();
        rt->beginWithClear(0.f, 0.f, 0.f, 0.f);
        node->visit();
        rt->end();
        node->onExit();

        auto img = rt->newCCImage();
        if (!img) return;

        unsigned char* data = img->getData();
        int w = img->getWidth();
        int h = img->getHeight();

        int minX = w, maxX = -1, minY = h, maxY = -1;
        for (int y = 0; y < h; y++) {
            for (int x = 0; x < w; x++) {
                int idx = ((h - 1 - y) * w + x) * 4;
                if (data[idx + 3] >= 140) {
                    minX = std::min(minX, x);
                    maxX = std::max(maxX, x);
                    minY = std::min(minY, y);
                    maxY = std::max(maxY, y);
                }
            }
        }
        if (maxX < minX || maxY < minY) {
            img->release();
            return;
        }

        int bw = maxX - minX + 1;
        int bh = maxY - minY + 1;
        struct Pixel { bool solid = false; uint8_t r = 0, g = 0, b = 0; bool visited = false; };
        std::vector<Pixel> grid(bw * bh);

        for (int y = 0; y < bh; y++) {
            for (int x = 0; x < bw; x++) {
                int idx = ((h - 1 - (minY + y)) * w + (minX + x)) * 4;
                unsigned char a = data[idx + 3];
                if (a < 140) continue;

                int r = std::min(255, (int(data[idx + 0]) * 255) / a);
                int g = std::min(255, (int(data[idx + 1]) * 255) / a);
                int b = std::min(255, (int(data[idx + 2]) * 255) / a);

                uint8_t qr = static_cast<uint8_t>(std::min(255, ((r + 16) / 32) * 32));
                uint8_t qg = static_cast<uint8_t>(std::min(255, ((g + 16) / 32) * 32));
                uint8_t qb = static_cast<uint8_t>(std::min(255, ((b + 16) / 32) * 32));

                grid[y * bw + x] = { true, qr, qg, qb, false };
            }
        }
        img->release();

        auto winSize = CCDirector::sharedDirector()->getWinSize();
        auto centerPos = lel->m_objectLayer->convertToNodeSpace(winSize / 2.f);
        centerPos.x = std::floor(centerPos.x / 30.f) * 30.f + 15.f;
        centerPos.y = std::floor(centerPos.y / 30.f) * 30.f + 15.f;

        const float targetBlockSize = 30.f;
        const float pixelSize = targetBlockSize / static_cast<float>(std::max(bw, bh));
        const float baseScale = pixelSize / 30.f;

        auto em = lel->m_levelSettings->m_effectManager;
        std::unordered_map<uint32_t, int> paletteToChannel;
        std::unordered_set<int> usedChannels;

        if (lel->m_objects) {
            for (auto* obj : CCArrayExt<GameObject*>(lel->m_objects)) {
                if (obj->m_baseColor && obj->m_baseColor->m_colorID > 0 && obj->m_baseColor->m_colorID < 1000) {
                    usedChannels.insert(obj->m_baseColor->m_colorID);
                }
            }
        }

        int nextFreeChannel = 50;
        auto getChannelForRGB = [&](uint8_t r, uint8_t g, uint8_t b) -> int {
            uint32_t key = (static_cast<uint32_t>(r) << 16) | (static_cast<uint32_t>(g) << 8) | b;
            auto it = paletteToChannel.find(key);
            if (it != paletteToChannel.end()) return it->second;

            while (nextFreeChannel < 900 && usedChannels.count(nextFreeChannel)) {
                nextFreeChannel++;
            }
            int ch = std::min(900, nextFreeChannel++);
            usedChannels.insert(ch);

            if (auto action = em->getColorAction(ch)) {
                action->m_colorID = ch;
                action->m_fromColor = ccColor3B{ r, g, b };
                action->m_color = ccColor3B{ r, g, b };
                action->m_fromOpacity = 1.f;
                action->m_currentOpacity = 1.f;
                action->m_blending = false;
                action->m_playerColor = -1;
                action->m_copyID = 0;
            }
            paletteToChannel[key] = ch;
            return ch;
        };

        auto sameColor = [](Pixel const& a, Pixel const& b) {
            return b.solid && !b.visited && a.r == b.r && a.g == b.g && a.b == b.b;
        };

        auto createdObjs = CCArray::create();

        for (int y = 0; y < bh; y++) {
            for (int x = 0; x < bw; x++) {
                auto& start = grid[y * bw + x];
                if (!start.solid || start.visited) continue;

                int rectW = 1;
                while (x + rectW < bw && rectW < 32 && sameColor(start, grid[y * bw + (x + rectW)])) {
                    rectW++;
                }

                int rectH = 1;
                while (y + rectH < bh && rectH < 32) {
                    bool rowMatches = true;
                    for (int dx = 0; dx < rectW; dx++) {
                        if (!sameColor(start, grid[(y + rectH) * bw + (x + dx)])) {
                            rowMatches = false;
                            break;
                        }
                    }
                    if (!rowMatches) break;
                    rectH++;
                }

                for (int dy = 0; dy < rectH; dy++) {
                    for (int dx = 0; dx < rectW; dx++) {
                        grid[(y + dy) * bw + (x + dx)].visited = true;
                    }
                }

                float worldX = centerPos.x + ((x + rectW * 0.5f) - bw * 0.5f) * pixelSize;
                float worldY = centerPos.y + ((y + rectH * 0.5f) - bh * 0.5f) * pixelSize;

                auto block = lel->createObject(211, { worldX, worldY }, false);
                if (block) {
                    block->updateCustomScaleX(baseScale * rectW);
                    block->updateCustomScaleY(baseScale * rectH);
                    block->updateOrientedBox();
                    block->m_zLayer = ZLayer::T1;
                    block->m_zOrder = 10;

                    int ch = getChannelForRGB(start.r, start.g, start.b);
                    if (block->m_baseColor) {
                        block->m_baseColor->m_colorID = ch;
                        block->m_baseColor->m_usesHSV = false;
                    }
                    block->setObjectColor({ start.r, start.g, start.b });
                    createdObjs->addObject(block);
                }
            }
        }

        if (createdObjs->count() > 0) {
            lel->m_editorUI->selectObjects(createdObjs, true);
            lel->m_editorUI->updateButtons();
            Notification::create(
                fmt::format("Baked {} objects", createdObjs->count()),
                NotificationIcon::Success
            )->show();
        }
    }

public:
    static IconPickerPopup* create() {
        auto ret = new IconPickerPopup();
        if (ret->init()) {
            ret->autorelease();
            return ret;
        }
        delete ret;
        return nullptr;
    }
};

class $modify(MyLevelEditorLayer, LevelEditorLayer) {
    void onExit() {
        static_cast<IconBaseGameLayer*>(static_cast<GJBaseGameLayer*>(this))->m_fields->trackedIcons.clear();
        LevelEditorLayer::onExit();
    }

    void postUpdate(float dt) {
        LevelEditorLayer::postUpdate(dt);
        static_cast<IconBaseGameLayer*>(static_cast<GJBaseGameLayer*>(this))->syncIcons();
    }

    void addSpecial(GameObject* obj) {
        LevelEditorLayer::addSpecial(obj);
        static_cast<IconBaseGameLayer*>(static_cast<GJBaseGameLayer*>(this))->tryAttachIcon(obj);
    }

    void removeSpecial(GameObject* obj) {
        static_cast<IconBaseGameLayer*>(static_cast<GJBaseGameLayer*>(this))->detachIcon(obj);
        LevelEditorLayer::removeSpecial(obj);
    }

    bool init(GJGameLevel* level, bool noUI) {
        if (!LevelEditorLayer::init(level, noUI)) return false;
        if (m_objects) {
            auto base = static_cast<IconBaseGameLayer*>(static_cast<GJBaseGameLayer*>(this));
            for (auto* obj : CCArrayExt<GameObject*>(m_objects)) {
                base->tryAttachIcon(obj);
            }
        }
        return true;
    }
};

class $modify(MyPlayLayer, PlayLayer) {
    void onExit() {
        static_cast<IconBaseGameLayer*>(static_cast<GJBaseGameLayer*>(this))->m_fields->trackedIcons.clear();
        PlayLayer::onExit();
    }

    void postUpdate(float dt) {
        PlayLayer::postUpdate(dt);
        static_cast<IconBaseGameLayer*>(static_cast<GJBaseGameLayer*>(this))->syncIcons();
    }

    void setupHasCompleted() {
        PlayLayer::setupHasCompleted();
        if (m_objects) {
            auto base = static_cast<IconBaseGameLayer*>(static_cast<GJBaseGameLayer*>(this));
            for (auto* obj : CCArrayExt<GameObject*>(m_objects)) {
                base->tryAttachIcon(obj);
            }
        }
    }
};

class $modify(MyEditorUI, EditorUI) {
    CCArray* pasteObjects(std::string str, bool p1, bool p2) {
        auto objs = EditorUI::pasteObjects(str, p1, p2);
        if (objs && m_editorLayer) {
            auto base = static_cast<IconBaseGameLayer*>(static_cast<GJBaseGameLayer*>(m_editorLayer));
            for (auto* obj : CCArrayExt<GameObject*>(objs)) {
                base->tryAttachIcon(obj);
            }
        }
        return objs;
    }

    bool init(LevelEditorLayer* editorLayer) {
        if (!EditorUI::init(editorLayer)) return false;

        auto spr = ButtonSprite::create("ICONS", "goldFont.fnt", "GJ_button_01.png", 0.55f);
        auto btn = CCMenuItemExt::createSpriteExtra(spr, [](CCObject*) {
            if (auto popup = IconPickerPopup::create()) {
                popup->show();
            }
        });
        btn->setID("place-player-icon-btn"_spr);

        if (auto menu = this->getChildByID("editor-buttons-menu")) {
            menu->addChild(btn);
            menu->updateLayout();
        } else if (auto topMenu = this->getChildByID("settings-menu")) {
            topMenu->addChild(btn);
            topMenu->updateLayout();
        } else {
            auto winSize = CCDirector::sharedDirector()->getWinSize();
            auto fallbackMenu = CCMenu::create();
            fallbackMenu->setID("place-player-icon-menu"_spr);
            fallbackMenu->setPosition({ winSize.width - 185.f, winSize.height - 80.f });
            fallbackMenu->addChild(btn);
            this->addChild(fallbackMenu, 999);
        }

        return true;
    }
};
