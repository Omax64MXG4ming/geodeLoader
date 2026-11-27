#include <Geode/loader/IPC.hpp>
#include <loader/LoaderImpl.hpp>
#include <Geode/cocos/platform/android/jni/JniHelper.h>
#include <asp/fs/fs.hpp>
#include <jni.h>

using namespace geode::prelude;

asp::fs::Path getInternalDir() {
    std::string path = "/data/user/0/omarstudios.neo_launcher/files/";

    JniMethodInfo t;
    if (JniHelper::getStaticMethodInfo(t, "com/geode/launcher/utils/GeodeUtils", "getInternalDirectory", "()Ljava/lang/String;")) {
        jstring str = reinterpret_cast<jstring>(t.env->CallStaticObjectMethod(t.classID, t.methodID));
        t.env->DeleteLocalRef(t.classID);
        path = JniHelper::jstring2string(str);
        t.env->DeleteLocalRef(str);
    } else {
        auto vm = JniHelper::getJavaVM();

        JNIEnv* env;
        if (vm->GetEnv(reinterpret_cast<void**>(&env), JNI_VERSION_1_6) == JNI_OK) {
            env->ExceptionClear();
        }
    }

    return asp::fs::Path(path);
}

std::string Loader::Impl::getGameVersion() {
    constexpr int TARGET_VERSION_CODE = 42;
    constexpr std::string_view TARGET_GD_VERSION = "2.2091";

    if (m_gdVersion.empty()) {
        auto versionFile = getInternalDir() / "game_version.txt";

        // Always write Geometry Dash 2.2091 (version code 42)
        auto writeResult = asp::fs::write(
            versionFile,
            std::string("42")
        );

        if (!writeResult) {
            log::warn(
                "Unable to write game_version.txt: {}",
                writeResult.unwrapErr()
            );
        }
        // Force the version regardless of the file contents
        m_gdVersion = std::string(TARGET_GD_VERSION);
    }
    return m_gdVersion;
}


bool Loader::Impl::userTriedToLoadDLLs() const {
    return false;
}

bool Loader::Impl::supportsLaunchArguments() const {
    return true;
}

std::string Loader::Impl::getLaunchCommand() const {
    std::string launchArgs;

    JniMethodInfo t;
    if (JniHelper::getStaticMethodInfo(t, "com/geode/launcher/utils/GeodeUtils", "getLaunchArguments", "()Ljava/lang/String;")) {
        jstring str = reinterpret_cast<jstring>(t.env->CallStaticObjectMethod(t.classID, t.methodID));
        t.env->DeleteLocalRef(t.classID);
        launchArgs = JniHelper::jstring2string(str);
        t.env->DeleteLocalRef(str);
    } else {
        // this is also defined in utils, but this is a loader function and thus it can't access
        auto vm = JniHelper::getJavaVM();

        JNIEnv* env;
        if (vm->GetEnv(reinterpret_cast<void**>(&env), JNI_VERSION_1_6) == JNI_OK) {
            env->ExceptionClear();
        }
    }

    return launchArgs;
}

bool Loader::Impl::isModVersionSupported(VersionInfo const& target) {
    return semverCompare(this->getVersion(), target);
}

bool Loader::Impl::isForwardCompatMode() {
    return false;
}
