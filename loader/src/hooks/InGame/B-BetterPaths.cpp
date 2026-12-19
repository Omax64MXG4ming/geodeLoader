#include <Geode/Geode.hpp>
#include <Geode/modify/GJPathsLayer.hpp>
#include "B-SetupUI.hpp"

using namespace geode::prelude;

class $modify(GJPathsLayer) {
    void anchorInSprite(CCNode* targetNode, std::string const& anchorType, float offsetX, float offsetY) {

        PositionHelper::hitungPosisiAnchor(anchorType, [targetNode, offsetX, offsetY](CCPoint pos, CCPoint anchor) {
            targetNode->setPosition({
                (targetNode->getContentSize().width / 2) + offsetX,
                (targetNode->getContentSize().height / 2) + offsetY,
            });
            //targetNode->setPosition(pos + ccp(offsetX, offsetY));
        });
    }
    void applyCustomPosition(CCNode* targetNode, std::string const& anchorType, float offsetX, float offsetY) {
        PositionHelper::hitungPosisiAnchor(anchorType, [targetNode, offsetX, offsetY](CCPoint pos, CCPoint anchor) {
            targetNode->setPosition(pos + ccp(offsetX, offsetY));
        });
    }
    bool init() {
        if (!GJPathsLayer::init()) {
            return false;
        }
        log::debug("Hello from my GJPathsLayer::init hook!");

        auto winSize = CCDirector::sharedDirector()->getWinSize();

        auto enableuser = "enable-user-interface" ;

        std::string modID = Mod::get()->getID();

        auto hookClass = getChildByType<cocos2d::CCLayer>(0);
        auto circle = hookClass->getChildByType<cocos2d::CCSprite>(0);
        circle->setVisible(false);

        auto pathsIC = hookClass->getChildByType<cocos2d::CCSprite>(1);
        applyCustomPosition(pathsIC, "top-center", -80.0f, -30.0f);

        auto ofIC = hookClass->getChildByType<cocos2d::CCSprite>(2);
        ofIC->setScale(1);
        applyCustomPosition(ofIC, "top-center", 0.0f, -25.0f);

        auto powerIC = hookClass->getChildByType<cocos2d::CCSprite>(3);
        applyCustomPosition(powerIC, "top-center", 80.0f, -30.0f);

        auto orbsCount = hookClass->getChildByID("ml5.improved-paths/orbs-cost");
        if (orbsCount) {
            orbsCount->setScale(0.475);
        }

        auto improvePathArrow = hookClass->getChildByID("ml5.improved-paths/active-path-arrow");
        if (improvePathArrow) {
            improvePathArrow->setVisible(false); // sorry to hide this ml500
        }

        auto hookMenu = hookClass->getChildByType<cocos2d::CCMenu>(0);
        hookMenu->ignoreAnchorPointForPosition(false);
        applyCustomPosition(hookMenu, "center", 0.0f, 0.0f);
        auto exit = hookMenu->getChildByType<CCMenuItemSpriteExtra>(0);
        exit->setID("exit-button");
        applyCustomPosition(exit, "top-left", 24.3f, -23.3f);

        auto fire = hookMenu->getChildByType<CCMenuItemSpriteExtra>(1);
        fire->setScale(0.65);
        fire->m_baseScale = 0.65;
        fire->setContentSize({280.925, 76.3});
        applyCustomPosition(fire, "center", -120.0f, 83.0f);
        auto firepath_button = fire->getChildByType<GJPathSprite>(0);
        anchorInSprite(firepath_button, "center-left", 15.0f, 0.0f);

        auto ice = hookMenu->getChildByType<CCMenuItemSpriteExtra>(2);
        ice->setScale(0.65);
        ice->m_baseScale = 0.65;
        ice->setContentSize({280.925, 76.3});
        applyCustomPosition(ice, "center", -120.0f, 31.0f);
        auto icepath_button = ice->getChildByType<GJPathSprite>(0);
        anchorInSprite(icepath_button, "center-left", 15.0f, 10.0f);

        auto poison = hookMenu->getChildByType<CCMenuItemSpriteExtra>(3);
        poison->setScale(0.65);
        poison->m_baseScale = 0.65;
        poison->setContentSize({280.925, 76.3});
        applyCustomPosition(poison, "center", -120.0f, -21.0f);
        auto poisonpath_button = poison->getChildByType<GJPathSprite>(0);
        anchorInSprite(poisonpath_button, "center-left", 15.0f, 10.0f);

        auto shadow = hookMenu->getChildByType<CCMenuItemSpriteExtra>(4);
        shadow->setScale(0.65);
        shadow->m_baseScale = 0.65;
        shadow->setContentSize({280.925, 76.3});
        applyCustomPosition(shadow, "center", -120.0f, -73.0f);
        auto shadowpath_button = shadow->getChildByType<GJPathSprite>(0);
        anchorInSprite(shadowpath_button, "center-left", 15.0f, 10.0f);

        auto lava = hookMenu->getChildByType<CCMenuItemSpriteExtra>(5);
        lava->setScale(0.65);
        lava->m_baseScale = 0.65;
        lava->setContentSize({280.925, 76.3});
        applyCustomPosition(lava, "center", -120.0f, -125.0f);
        auto lavapath_button = lava->getChildByType<GJPathSprite>(0);
        anchorInSprite(lavapath_button, "center-left", 15.0f, 10.0f);

        auto earth = hookMenu->getChildByType<CCMenuItemSpriteExtra>(6);
        earth->setScale(0.65);
        earth->m_baseScale = 0.65;
        earth->setContentSize({280.925, 76.3});
        applyCustomPosition(earth, "center", 120.0f, 83.0f);
        auto earthpath_button = earth->getChildByType<GJPathSprite>(0);
        anchorInSprite(earthpath_button, "center-left", 15.0f, 10.0f);

        auto blood = hookMenu->getChildByType<CCMenuItemSpriteExtra>(7);
        blood->setScale(0.65);
        blood->m_baseScale = 0.65;
        blood->setContentSize({280.925, 76.3});
        applyCustomPosition(blood, "center", 120.0f, 31.0f);
        auto bloodpath_button = blood->getChildByType<GJPathSprite>(0);
        anchorInSprite(bloodpath_button, "center-left", 15.0f, 10.0f);
        
        auto metal = hookMenu->getChildByType<CCMenuItemSpriteExtra>(8);
        metal->setScale(0.65);
        metal->m_baseScale = 0.65;
        metal->setContentSize({280.925, 76.3});
        applyCustomPosition(metal, "center", 120.0f, -21.0f);
        auto metalpath_button = metal->getChildByType<GJPathSprite>(0);
        anchorInSprite(metalpath_button, "center-left", 15.0f, 10.0f);

        auto light = hookMenu->getChildByType<CCMenuItemSpriteExtra>(9);
        light->setScale(0.65);
        light->m_baseScale = 0.65;
        light->setContentSize({280.925, 76.3});
        applyCustomPosition(light, "center", 120.0f, -73.0f);
        auto lightpath_button = light->getChildByType<GJPathSprite>(0);
        anchorInSprite(lightpath_button, "center-left", 15.0f, 10.0f);

        auto souls = hookMenu->getChildByType<CCMenuItemSpriteExtra>(10);
        souls->setScale(0.65);
        souls->m_baseScale = 0.65;
        souls->setContentSize({280.925, 76.3});
        applyCustomPosition(souls, "center", 120.0f, -125.0f);
        auto soulspath_button = souls->getChildByType<GJPathSprite>(0);
        anchorInSprite(soulspath_button, "center-left", 15.0f, 10.0f);

        auto BGButton = [&](float scaleX = 0.85, float scaleY = 0.7, float zOrder = -1, float anchorX = 0, float anchorY = 0) {

            auto bg_button = CCSprite::createWithSpriteFrameName("pathInnerBG_001.png");
            bg_button->setID(fmt::format("{}/{}", modID, "inner-sprite"));
            bg_button->setScaleX(scaleX);
            bg_button->setScaleY(scaleY);
            bg_button->setZOrder(zOrder);
            bg_button->setAnchorPoint({anchorX, anchorY});
            return bg_button;
        };

        auto spritePath = [&](const char* pathSpr, CCSprite* parentBg, float posX = -100, float posY = -15.775) {
            auto spr = CCSprite::createWithSpriteFrameName(pathSpr);
                spr->setAnchorPoint({0.0f, 0.5f});
                spr->setID(fmt::format("{}/{}", modID, "path-name"));
                spr->setPosition({
                    (parentBg->getContentSize().width / 2.0f) + posX,
                    (parentBg->getContentSize().height / 2.0f) + posY
                });
                return spr;
            };
			
        auto bgForFire = BGButton();
        auto pathSprFire = spritePath("pathLabel_01_001.png", bgForFire);

        auto bgForIce = BGButton();
        auto pathSprIce = spritePath("pathLabel_02_001.png", bgForIce);

        auto bgForPoison = BGButton();
        auto pathSprPoison = spritePath("pathLabel_03_001.png", bgForPoison);

        auto bgForShadow = BGButton();
        auto pathSprShadow = spritePath("pathLabel_04_001.png", bgForShadow);

        auto bgForLava = BGButton();
        auto pathSprLava = spritePath("pathLabel_05_001.png", bgForLava);

        auto bgForEarth = BGButton();
        auto pathSprEarth = spritePath("pathLabel_06_001.png", bgForEarth);

        auto bgForBlood = BGButton();
        auto pathSprBlood = spritePath("pathLabel_07_001.png", bgForBlood);

        auto bgForMetal= BGButton();
        auto pathSprMetal = spritePath("pathLabel_08_001.png", bgForMetal);

        auto bgForLight = BGButton();
        auto pathSprLight = spritePath("pathLabel_09_001.png", bgForLight);

        auto bgForSouls = BGButton();
        auto pathSprSouls = spritePath("pathLabel_10_001.png", bgForSouls);

        bgForFire->setColor({255,130,74});
        bgForIce->setColor({59,133,207});
        bgForPoison->setColor({73,160,56});
        bgForShadow->setColor({143,79,194});
        bgForLava->setColor({196,74,61});
        bgForEarth->setColor({165,84,51});
        bgForBlood->setColor({230,34,34});
        bgForMetal->setColor({204,204,204});
        bgForLight->setColor({255,178,79});
        bgForSouls->setColor({194,69,153});

        fire->addChild(bgForFire);
        fire->addChild(pathSprFire);

        ice->addChild(bgForIce);
        ice->addChild(pathSprIce);

        poison->addChild(bgForPoison);
        poison->addChild(pathSprPoison);

        shadow->addChild(bgForShadow);
        shadow->addChild(pathSprShadow);

        lava->addChild(bgForLava);
        lava->addChild(pathSprLava);

        earth->addChild(bgForEarth);
        earth->addChild(pathSprEarth);

        blood->addChild(bgForBlood);
        blood->addChild(pathSprBlood);

        metal->addChild(bgForMetal);
        metal->addChild(pathSprMetal);

        light->addChild(bgForLight);
        light->addChild(pathSprLight);

        souls->addChild(bgForSouls);
        souls->addChild(pathSprSouls);
        return true;
    }
};
