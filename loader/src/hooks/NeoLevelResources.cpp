#include <Geode/Geode.hpp>
#include <Geode/utils/file.hpp>

#include "NeoLevelResources.hpp"

using namespace geode::prelude;

namespace NeoLevelResources {

bool sync() {
    auto mod = Mod::get();

    auto sourceDir = mod->getResourcesDir() / "levels";
    auto targetDir = mod->getConfigDir() / "levels";
    auto managedDir = targetDir / ".neo-managed";

    auto entries = file::readDirectory(sourceDir);

    if (!entries) {
        log::warn("NeoLevels: Resources directory unavailable");
        return false;
    }

    if (auto err = file::createDirectoryAll(targetDir).err()) {
        log::error("NeoLevels: {}", err);
        return false;
    }

    if (auto err = file::createDirectoryAll(managedDir).err()) {
        log::error("NeoLevels: {}", err);
        return false;
    }

    for (auto const& entry : entries.unwrap()) {
        auto name = entry.filename()->string();

        if (name.size() < 5 ||
            name.substr(name.size() - 4) != ".txt")
            continue;

        auto source = file::readString(entry);

        if (!source) {
            log::warn("NeoLevels: Cannot read {}", name);
            continue;
        }

        auto destination = targetDir / name;
        auto baseline = managedDir / name;

        auto current = file::readString(destination);
        auto previous = file::readString(baseline);

        // New managed level
        if (!current) {
            auto content = source.unwrap();

            if (auto err = file::writeStringSafe(
                destination, content
            ).err()) {
                log::error("NeoLevels: {}", err);
                continue;
            }

            file::writeStringSafe(baseline, content).err();
            continue;
        }

        // Preserve files not previously managed
        if (!previous) {
            log::debug("NeoLevels: Preserving {}", name);
            continue;
        }

        // Preserve user modifications
        if (current.unwrap() != previous.unwrap()) {
            log::debug("NeoLevels: User modification detected: {}", name);
            continue;
        }

        // Update unchanged managed files
        if (current.unwrap() != source.unwrap()) {
            auto content = source.unwrap();

            if (auto err = file::writeStringSafe(
                destination, content
            ).err()) {
                log::error("NeoLevels: {}", err);
                continue;
            }

            file::writeStringSafe(baseline, content).err();
        }
    }

    log::info("NeoLevels: Synchronization completed");
    return true;
}

}
