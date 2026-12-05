#pragma once
#include "SaveParser.hpp"

struct SaveLayerInfo {
	SaveHeader header;
	asp::fs::Path filePath;
	uintmax_t fileSize;
};

struct LevelSaveInfo {
	int levelID;
	std::string levelName;
	bool isEditor;
	std::vector<SaveLayerInfo> standardLayers = std::vector<SaveLayerInfo>();
	std::vector<SaveLayerInfo> ldmLayers = std::vector<SaveLayerInfo>();
};

namespace SaveUtils {
void exportLayers(LevelSaveInfo info);
void importLayers();
void transferLdm(LevelSaveInfo info, bool ldm);
std::string byteSizeAsFormattedString(uintmax_t size);
} // namespace SaveUtils
