#pragma once
#include <Geode/modify/GJBaseGameLayer.hpp>

using namespace geode::prelude;

class $modify(ModGJBaseGameLayer, GJBaseGameLayer) {
	void loadStartPosObject(StartPosObject* spObject);
};
