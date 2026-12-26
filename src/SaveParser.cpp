#include "SaveParser.hpp"

const std::hash<std::string> c_stringHasher;

SaveHeader SaveParser::fromStream(
	InStream& stream, GJGameLevel* level, bool isEditor, bool ignoreVerification
) {
	char loadedHeader[sizeof(SAVE_HEADER)];
	LoadError loadError = LoadError::None;
	unsigned int saveVersion;
	std::string gameVersion;
	char platform;
	unsigned int checkpointCount;
	int levelID = 0;
	std::string levelName;
	int levelVersion = 0;
	size_t levelStringHash = 0;
	bool ldm = false;

	stream.read(loadedHeader, sizeof(loadedHeader));
	if (strcmp(loadedHeader, SAVE_HEADER) != 0 && !ignoreVerification)
		return SaveHeader{LoadError::BadFile, 0, "Unknown", PLATFORM, 0, 0,
								"Unknown",			  0, 0,			 false};

	stream >> saveVersion;

	if (saveVersion < 3)
		loadError = LoadError::OutdatedData;
	else if (saveVersion > CURRENT_VERSION)
		loadError = LoadError::NewData;

	if (loadError != LoadError::None && !ignoreVerification)
		return SaveHeader{loadError, saveVersion, "Unknown", PLATFORM, 0,
								0,			  "Unknown",	0,			  0,			false};

	bool isEditorLevel =
		level ? level->m_levelType == GJLevelType::Editor : isEditor;

	stream >> gameVersion;
	stream >> platform;
	if (!isEditorLevel)
		stream >> levelVersion;
	else
		stream >> levelStringHash;
	stream >> levelName;
	stream >> checkpointCount;

	if (saveVersion >= 5) {
		stream >> levelID;
		stream >> ldm;
	}

	if (gameVersion != Loader::get()->getGameVersion())
		loadError = LoadError::GameVersionMismatch;

	if (platform != PLATFORM)
		loadError = LoadError::OtherPlatform;

	if (level) {
		if (!isEditorLevel) {
			if (levelVersion != level->m_levelVersion)
				loadError = LoadError::LevelVersionMismatch;
		} else {
			size_t currentHash = c_stringHasher(level->m_levelString);
			if (levelStringHash != currentHash)
				loadError = LoadError::LevelVersionMismatch;
		}

		if (saveVersion >= 5) {
			if (ldm != level->m_lowDetailModeToggled)
				loadError = LoadError::LDMMismatch;

			if (levelID != level->m_levelID)
				loadError = LoadError::LevelIDMismatch;
		} else {
			levelID = level->m_levelID;
			ldm = level->m_lowDetailModeToggled;
		}
	}

	if (ignoreVerification)
		loadError = LoadError::None;

	return SaveHeader{loadError,		  saveVersion, gameVersion, platform,
							checkpointCount, levelID,		levelName,	 levelVersion,
							levelStringHash, ldm};
}

std::optional<SaveHeader>
SaveParser::fromPath(asp::fs::Path path, GJGameLevel* level, bool isEditor) {
	if (!path.exists())
		return std::nullopt;

	InStream stream(path.string());

	return fromStream(stream, level, isEditor);
}

void SaveParser::intoStream(OutStream& stream, SaveHeader header) {
	char saveHeader[] = SAVE_HEADER;
	stream.write(saveHeader, sizeof(saveHeader));
	stream << header.saveVersion;
	stream << header.gameVersion;
	stream << header.savedPlatform;
	if (header.levelHash == 0)
		stream << header.levelVersion;
	else
		stream << header.levelHash;
	stream << header.levelName;
	stream << header.checkpointCount;
	stream << header.levelID;
	stream << header.ldm;
}

LoadError SaveParser::getErrorFromHeader(SaveHeader header) {
	if (header.saveVersion < 3)
		return LoadError::OutdatedData;
	if (header.saveVersion > CURRENT_VERSION)
		return LoadError::NewData;
	if (header.gameVersion != Loader::get()->getGameVersion())
		return LoadError::GameVersionMismatch;
	if (header.savedPlatform != PLATFORM)
		return LoadError::OtherPlatform;
	return LoadError::None;
}

bool SaveParser::isErrorFallbackCapable(LoadError error) {
	switch (error) {
	case LoadError::GameVersionMismatch:
	case LoadError::LevelVersionMismatch:
	case LoadError::OtherPlatform:
	case LoadError::LevelIDMismatch:
	case LoadError::LDMMismatch:
	case LoadError::ForcedFallback:
		return true;
	default:
		return false;
	}
}
