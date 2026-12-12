#include <Geode/Geode.hpp>
using namespace geode::prelude;

#include <Geode/modify/LocalLevelManager.hpp>
class $modify(MLE_LocalLevelManager, LocalLevelManager) {
    std::string getMainLevelString(int id) {
        //log::debug("{}({})", __FUNCTION__, id);
    // If is in Local Path
auto filename = utils::numToString(id) + ".txt";
auto localPath =
    Mod::get()->getConfigDir() / "levels" / filename;
auto read = file::readString(localPath);
if (read) {
    return read.unwrap();
}
        auto filename = "levels/" + utils::numToString(id) + ".txt";
        CCFileUtils::get()->m_fullPathCache.erase(filename.c_str());
           if (!CCFileUtils::get()->isFileExist(filename)) {
            auto newfp = Mod::get()->getConfigDir() / filename;
            file::createDirectoryAll(newfp.parent().value_or("")).err();
            if (auto err = file::writeString(
                newfp, LocalLevelManager::getMainLevelString(id).c_str()
            ).err()) log::error("{}.writeString: {}", __FUNCTION__, err);
        }

        auto path = CCFileUtils::get()->fullPathForFilename(filename.c_str(), !"why");
        auto read = file::readString(path.c_str());
        if (auto err = read.err()) {
            //yea
            log::error("{}.readString: {}", __FUNCTION__, err);
            //whyyy the fuuuuck i done that
            std::string errlevel = R"(kS38,1_110_2_110_3_112_6_1000_7_1_15_0_18_0_8_1|1_0_2_0_3_0_6_1001_7_1_15_0_18_0_8_1|1_0_2_102_3_255_11_255_12_255_13_255_4_-1_6_1009_7_1_15_1_18_0_8_1|1_255_2_255_3_255_6_1002_5_1_7_1_15_0_18_0_8_1|1_40_2_125_3_255_11_255_12_255_13_255_4_-1_6_1013_7_1_15_1_18_0_8_1|1_40_2_125_3_255_11_255_12_255_13_255_4_-1_6_1014_7_1_15_1_18_0_8_1|1_255_2_255_3_255_6_1004_7_1_15_0_18_0_8_1|1_255_2_255_3_255_6_1003_7_1_15_0_18_0_8_1|1_125_2_255_3_0_11_255_12_255_13_255_4_-1_6_1005_5_1_7_1_15_1_18_0_8_1|1_0_2_255_3_255_11_255_12_255_13_255_4_-1_6_1006_5_1_7_1_15_1_18_0_8_1|,kA13,0,kA15,0,kA16,0,kA14,,kA6,0,kA7,0,kA25,0,kA17,0,kA18,0,kS39,0,kA2,1,kA3,0,kA8,0,kA4,0,kA9,0,kA10,0,kA22,1,kA23,0,kA24,0,kA27,0,kA40,0,kA48,0,kA41,0,kA42,0,kA28,0,kA29,0,kA31,0,kA32,0,kA36,0,kA43,0,kA44,0,kA45,0,kA46,0,kA47,0,kA33,0,kA34,0,kA35,0,kA37,0,kA38,0,kA39,0,kA19,0,kA26,0,kA20,0,kA21,0,kA11,0;
1,2925,2,-45,3,135,155,1,36,1,111,1,112,1,113,20,114,1;
1,1934,2,-45,3,105,155,1,13,1,36,1,406,1,421,1,422,0.5,10,0.5;
1,914,2,495,3,135,155,2,128,0.5,129,0.5,31,YXNk;
1,2899,2,-45,3,165,155,1,36,1,532,1;)";
            errlevel = string::replace(errlevel, "YXNk", ZipUtils::base64URLEncode(
                "Failed to load " + filename + "!\n" + err.value().toString()
            ).c_str());
            return errlevel;
        }

        return read.unwrapOr(LocalLevelManager::getMainLevelString(id));
    };
};
