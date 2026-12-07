#include <NeoNative/HostAPI.h>

#include <loader/LoaderImpl.hpp>

#include <Geode/loader/Log.hpp>

#include <Geode/cocos/platform/android/jni/JniHelper.h>

#include <jni.h>

using namespace geode;

namespace {

NeoNativeHostV1 g_host = {
    .abiVersion = NEO_NATIVE_ABI_VERSION,
    .structSize = sizeof(NeoNativeHostV1),
    .context = nullptr,

    .log = [](void*, int level, const char* message) {
        if (!message)
            return;

        switch (level) {
            case 0:
                log::debug("[NeoNative] {}", message);
                break;

            case 1:
                log::info("[NeoNative] {}", message);
                break;

            case 2:
                log::warn("[NeoNative] {}", message);
                break;

            default:
                log::error("[NeoNative] {}", message);
                break;
        }
    },

    .runOnGameThread = [](
        void*,
        NeoNativeTask task,
        void* userdata
    ) {
        if (!task)
            return;

        LoaderImpl::get()->queueInMainThread(
            [task, userdata] {
                task(userdata);
            }
        );
    }
};

}

bool initializeNeoNativeBridge() {
    JniMethodInfo method;

    if (!JniHelper::getStaticMethodInfo(
        method,
        "com/geode/launcher/utils/GeodeUtils",
        "initializeNeoNativeMods",
        "(J)Z"
    )) {
        log::error(
            "NeoNativeMods: Java initialization method unavailable"
        );

        return false;
    }

    jboolean result =
        method.env->CallStaticBooleanMethod(
            method.classID,
            method.methodID,
            reinterpret_cast<jlong>(&g_host)
        );

    bool exception = method.env->ExceptionCheck();

    if (exception) {
        method.env->ExceptionDescribe();
        method.env->ExceptionClear();
    }

    method.env->DeleteLocalRef(method.classID);

    return !exception && result == JNI_TRUE;
}
