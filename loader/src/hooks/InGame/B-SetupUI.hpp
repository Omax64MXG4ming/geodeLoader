#pragma once
#include <Geode/Geode.hpp>
#include <functional>

class PositionHelper {
public:
    using PositionCallback = std::function<void(cocos2d::CCPoint, cocos2d::CCPoint)>;
    
    static void hitungPosisiAnchor(std::string tipeLayout, PositionCallback callback);
};   
