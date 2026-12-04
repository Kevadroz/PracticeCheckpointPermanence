#pragma once
#include <Geode/modify/LevelBrowserLayer.hpp>

using namespace geode::prelude;

class $modify(ModLevelBrowserLayer, LevelBrowserLayer) {
	bool init(GJSearchObject* searchObject);
};
