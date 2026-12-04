#pragma once
#include <Geode/modify/PlayerObject.hpp>

using namespace geode::prelude;

class $modify(ModPlayerObject, PlayerObject) {
	void tryPlaceCheckpoint();
};
