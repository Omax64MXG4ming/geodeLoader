#pragma once

#include <Geode/Geode.hpp>

using namespace geode::prelude;

namespace NeoLevelResources {

    struct LevelInfo {
        int id;
        const char* name;
        int song;
        int stars;
        GJDifficulty difficulty;
    };

    // Explorers + niveles adicionales.
    static constexpr LevelInfo additionalLevels[] = {
        {23, "Explorers", 23, 10, GJDifficulty::Demon},

        {1001, "The Seven Seas", 1001, 2, GJDifficulty::Easy},
        {1002, "Airbone Robots", 1002, 3, GJDifficulty::Normal},
        {1003, "Viking Arena", 1003, 4, GJDifficulty::Hard},

        {4001, "Press Start", 4001, 3, GJDifficulty::Normal},
        {4002, "Nock Em", 4002, 4, GJDifficulty::Hard},
        {4003, "Power Trip", 4003, 3, GJDifficulty::Normal}
    };

    // Breeze Levels.
    static constexpr LevelInfo breezeLevels[] = {
        {6001, "Over The Clouds", 1096146, 3, GJDifficulty::Normal},
        {6002, "into the zone", 1100206, 5, GJDifficulty::Hard},
        {6003, "Ghost Ship", 1097395, 6, GJDifficulty::Harder},
        {6004, "Bitsplosion", 1029200, 9, GJDifficulty::Insane},
        {6005, "Skittles", 408406, 6, GJDifficulty::Harder},
        {6006, "Hydra", 725417, 8, GJDifficulty::Insane},
        {6007, "Cloud Buster", 1154664, 7, GJDifficulty::Harder},
        {6008, "Level Up", 1213514, 7, GJDifficulty::Harder},
        {6009, "Prism", 894861, 8, GJDifficulty::Insane},
        {6010, "Peer Gynt", 724710, 9, GJDifficulty::Insane},
        {6011, "Ghost Retention", 750153, 6, GJDifficulty::Harder},
        {6012, "Anaconda", 10009134, 5, GJDifficulty::Hard}
    };

}
