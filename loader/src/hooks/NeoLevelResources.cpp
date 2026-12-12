#include <Geode/Geode.hpp>
#include <Geode/utils/file.hpp>

#include "NeoLevelResources.hpp"

using namespace geode::prelude;

#include <string>

namespace NeoLevelResources {

    static bool synced = false;

    void sync() {
        if (synced)
            return;

        synced = true;

        auto mod = Mod::get();

        if (!mod)
            return;

        // Resources unpacked by Geode
        auto sourceDir =
            mod->getResourcesDir() / "levels";

        // Persistent local level directory
        auto targetDir =
            mod->getConfigDir() / "levels";

        // Previous versions managed by Neo PS
        auto managedDir =
            targetDir / ".neo-managed";

        if (auto err = file::createDirectoryAll(targetDir).err()) {
            log::error("NeoLevels: {}", err);
            return;
        }

        if (auto err = file::createDirectoryAll(managedDir).err()) {
            log::error("NeoLevels: {}", err);
            return;
        }

        auto entries = file::readDirectory(sourceDir);

        if (auto err = entries.err()) {
            log::warn("NeoLevels: No packaged levels found: {}", err);
            return;
        }

        for (auto const& entry : entries.unwrap()) {
            auto fullName = entry.string();

            auto separator = fullName.find_last_of("/\\");
            auto name = fullName.substr(
                separator == std::string::npos
                    ? 0
                    : separator + 1
            );

            // Only install level TXT files
            if (name.size() < 5 ||
                name.substr(name.size() - 4) != ".txt")
                continue;

            auto source = file::readString(entry);

            if (auto err = source.err()) {
                log::warn("NeoLevels: Cannot read {}: {}", name, err);
                continue;
            }

            auto destination = targetDir / name;
            auto previous = managedDir / name;

            auto installed = file::readString(destination);
            auto baseline = file::readString(previous);

            // New level: install it.
            if (!installed.isOk()) {
                auto content = source.unwrap();

                if (auto err = file::writeStringSafe(
                    previous, content
                ).err()) {
                    log::error("NeoLevels: {}", err);
                    continue;
                }

                if (auto err = file::writeStringSafe(
                    destination, content
                ).err()) {
                    log::error("NeoLevels: {}", err);
                }

                continue;
            }

            // Existing file without a Neo PS baseline:
            // treat it as manually installed.
            if (!baseline.isOk()) {
                log::debug("NeoLevels: Preserving manual {}", name);
                continue;
            }

            // User modified an installed level.
            if (installed.unwrap() != baseline.unwrap()) {
                log::debug("NeoLevels: Preserving edited {}", name);
                continue;
            }

            // Update only when the packaged version changed.
            if (installed.unwrap() != source.unwrap()) {
                if (auto err = file::writeStringSafe(
                    destination, source.unwrap()
                ).err()) {
                    log::error("NeoLevels: {}", err);
                    continue;
                }

                if (auto err = file::writeStringSafe(
                    previous, source.unwrap()
                ).err()) {
                    log::error("NeoLevels baseline: {}", err);
                }

                log::info("NeoLevels: Updated {}", name);
            }
        }

        log::info("NeoLevels: Synchronization completed");
    }
}
