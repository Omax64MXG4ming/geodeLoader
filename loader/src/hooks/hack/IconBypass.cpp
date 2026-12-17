#include <Geode/Geode.hpp>
#include <Geode/Bindings.hpp>
using namespace geode::prelude;

#include <Geode/modify/GameManager.hpp>

// Icon Bypass
class $modify(GameManager) {
    bool isIconUnlocked(int _id, IconType _type) {
        if (GameManager::isIconUnlocked(_id, _type)) return true;
        if (_id <= 0) return false;
        //if (_id >= GameManager::countForType(_type)) return false;
    return Mod::get()->getSettingValue<bool>("icon-bypass");
    }
    bool isColorUnlocked(int _id, UnlockType _type) {
        if (GameManager::isColorUnlocked(_id, _type)) return true;
    return Mod::get()->getSettingValue<bool>("icon-bypass");
    }
};
