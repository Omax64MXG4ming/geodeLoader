#include <Geode/Geode.hpp>
#include <Geode/modify/GManager.hpp>
#include <Geode/modify/GameManager.hpp>
#include <Geode/Bindings.hpp>
using namespace geode::prelude;

class $modify(GameManager) {
public:
    bool isIconUnlocked(int pID, IconType pType) {
    	if (pType == IconType::Cube) {
            if (auto reward = rewardForIcon(pID)) {
            	return AchievementManager::sharedState()
                            ->isAchievementEarned(reward->achID);
            }
    	}
    
    	return true;
    }

    bool isColorUnlocked(int pID, UnlockType pType) { return true; }
};
