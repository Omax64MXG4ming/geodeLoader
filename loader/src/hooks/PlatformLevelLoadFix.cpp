#include <Geode/Geode.hpp>
using namespace geode::prelude;
#include <Geode/modify/LocalLevelManager.hpp>

#define fileExists fileExistsInSearchPaths

class $modify(MLE_LocalLevelManager, LocalLevelManager) {
    std::string getMainLevelString(int id) {
        auto filename = fmt::format(
            "levels/{}.string.txt", id
        );

        // Invalidar la ruta cacheada para detectar los assets.
        CCFileUtils::get()->m_fullPathCache.erase(
            filename.c_str()
        );

        // Si no existe un TXT personalizado,
        // conservar el comportamiento original del juego.
        if (!fileExists(filename.c_str())) {
            return LocalLevelManager::getMainLevelString(id);
        }

        auto path = CCFileUtils::get()->fullPathForFilename(
            filename.c_str(), false
        );

        if (!path || !*path) {
            return LocalLevelManager::getMainLevelString(id);
        }

        auto read = file::readString(path);

        if (auto err = read.err()) {
            log::error(
                "MainLevels: Failed to read {}: {}",
                filename, err.value()
            );

            return LocalLevelManager::getMainLevelString(id);
        }

        return read.unwrapOr(
            LocalLevelManager::getMainLevelString(id)
        );
    }
};
