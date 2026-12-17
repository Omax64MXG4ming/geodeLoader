#include <Geode/Geode.hpp>
#include <Geode/modify/LevelTools.hpp>
#include <Geode/binding/GJGameLevel.hpp>
#include <Geode/binding/LocalLevelManager.hpp>

#include "NeoLevelResources.hpp"
#include "LevelManager.hpp"

using namespace geode::prelude;

class $modify(NeoLevelTools, LevelTools) {

    static GJGameLevel* getLevel(int pLevelID, bool pLoaded) {

        bool isAdditional =
            pLevelID == 23 ||
            (pLevelID >= 1001 && pLevelID <= 1003) ||
            (pLevelID >= 4001 && pLevelID <= 4003);

        bool isBreeze =
            pLevelID >= 6001 && pLevelID <= 6012;

        if (isAdditional || isBreeze) {
            NeoLevelResources::sync();
        }

auto createLevel = [](LevelManager::LevelInfo const& info) -> GJGameLevel* {

            auto level = GJGameLevel::create();

            if (!level)
                return nullptr;

            level->m_levelID = info.id;
            level->m_levelName = info.name;
            level->m_songID = info.song;
            level->m_audioTrack = -1;
            level->m_stars = info.stars;
            level->m_difficulty = info.difficulty;
            level->m_coins = 3;
            level->m_levelType = GJLevelType::Main;

            level->m_levelString =
                LocalLevelManager::get()->getMainLevelString(info.id);

            return level;
        };

        // Buscar niveles adicionales.
        for (auto const& info : LevelManager::additionalLevels) {
            if (info.id == pLevelID)
                return createLevel(info);
        }

        // Buscar Breeze Levels.
        for (auto const& info : LevelManager::breezeLevels) {
            if (info.id == pLevelID)
                return createLevel(info);
        }

        // Comportamiento original.
        return LevelTools::getLevel(pLevelID, pLoaded);
    }
};
