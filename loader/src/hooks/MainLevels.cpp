#include <Geode/Geode.hpp>
using namespace geode::prelude;

#include <Geode/modify/BoomScrollLayer.hpp>

#include <vector>
#include <string>
#include <algorithm>

#define fileExists fileExistsInSearchPaths

static std::vector<int> parseListingIDs(const std::string& list) {
    std::vector<int> ids;

    for (auto entry : string::split(list, ",")) {
        if (entry.empty())
            continue;

        if (string::contains(entry.c_str(), ":")) {
            auto range = string::split(entry, ":");

            if (range.size() != 2)
                continue;

            auto start = utils::numFromString<int>(range[0])
                .unwrapOr(0);

            auto end = utils::numFromString<int>(range[1])
                .unwrapOr(0);

            // Evitar rangos inválidos o excesivamente grandes.
            if (start == 0 || end == 0 ||
                std::abs(static_cast<long long>(end) - start) > 10000) {
                continue;
            }

            int step = start <= end ? 1 : -1;

            for (int id = start;; id += step) {
                ids.push_back(id);

                if (id == end)
                    break;
            }
        }
        else {
            auto id = utils::numFromString<int>(entry)
                .unwrapOr(0);

            if (id != 0)
                ids.push_back(id);
        }
    }

    // Eliminar duplicados sin alterar el orden.
    std::vector<int> uniqueIDs;

    for (int id : ids) {
        if (std::find(uniqueIDs.begin(), uniqueIDs.end(), id)
            == uniqueIDs.end()) {
            uniqueIDs.push_back(id);
        }
    }

    return uniqueIDs;
}

#include <Geode/modify/BoomScrollLayer.hpp>

class $modify(BoomScrollLayerLevelSelectExt, BoomScrollLayer) {
    static BoomScrollLayer* create(
        cocos2d::CCArray* pages,
        int unk1,
        bool unk2,
        cocos2d::CCArray* levels,
        DynamicScrollDelegate* delegate
    ) {
        // Solo modificar el selector principal.
        if (delegate && levels &&
            exact_cast<LevelSelectLayer*>(delegate)) {

            const char* filename = "levels/_list.txt";

            CCFileUtils::get()->m_fullPathCache.erase(filename);

            if (fileExists(filename)) {
                auto path =
                    CCFileUtils::get()->fullPathForFilename(
                        filename, false
                    );

                if (path && *path) {
                    auto read = file::readString(path);

                    if (auto err = read.err()) {
                        log::error(
                            "MainLevels: Cannot read listing: {}",
                            err.value()
                        );
                    }
                    else {
                        auto ids = parseListingIDs(
                            read.unwrapOr("")
                        );

                        if (!ids.empty()) {
                            cocos2d::CCArray* customLevels =
                                cocos2d::CCArray::create();

                            for (int id : ids) {
                                auto level =
                                    GameLevelManager::get()
                                    ->getMainLevel(id, 0);

                                if (!level) {
                                    log::warn(
                                        "MainLevels: Level {} unavailable",
                                        id
                                    );
                                    continue;
                                }

                                customLevels->addObject(level);
                            }

                            if (customLevels->count() > 0) {
                                levels->removeAllObjects();

                                for (auto level :
                                     CCArrayExt<GJGameLevel*>(customLevels)) {
                                    levels->addObject(level);
                                }

                                log::info(
                                    "MainLevels: Loaded {} levels",
                                    levels->count()
                                );
                            }
                        }
                    }
                }
            }
        }

        return BoomScrollLayer::create(
            pages,
            unk1,
            unk2,
            levels,
            delegate
        );
    }
};
