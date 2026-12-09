#include "UI/SaveManager.hpp"

#include <Geode/Geode.hpp>
#include <asp/fs/fs.hpp>

using namespace geode::prelude;

$execute {
	asp::fs::Path dataDir = Mod::get()->getSaveDir();
	asp::fs::createDirAll(dataDir.append("saves/editor"))
		.inspectErr([](asp::fs::Error err) {
			log::warn("Cannot create save directories: {}", err);
		});

	ButtonSettingPressedEventV3(Mod::get(), "shortcuts")
		.listen([](auto buttonKey) {
			if (buttonKey == "open-save-manager")
				SaveManager::create()->show();
		})
		.leak();
}
