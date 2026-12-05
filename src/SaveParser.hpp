#pragma once
#include "SerialStream.hpp"

using namespace geode::prelude;

#if defined(GEODE_IS_WINDOWS)
#define PLATFORM 0
#elif defined(GEODE_IS_ANDROID64)
#define PLATFORM 1
#elif defined(GEODE_IS_ANDROID32)
#define PLATFORM 2
#elif defined(GEODE_IS_ARM_MAC)
#define PLATFORM 3
#elif defined(GEODE_IS_INTEL_MAC)
#define PLATFORM 4
#elif defined(GEODE_IS_IOS)
#define PLATFORM 5
#endif

#define SAVE_HEADER "PCP SAVE FILE"
#define CURRENT_VERSION 5

enum class LoadError : char {
	None,
	Crash,
	BadFile,

	OtherPlatform,
	GameVersionMismatch,
	OutdatedData,
	NewData,

	LevelVersionMismatch,
	LevelIDMismatch,
	LDMMismatch,

	ForcedFallback,
};

struct SaveHeader {
	LoadError loadError;

	unsigned int saveVersion;
	std::string gameVersion;
	char savedPlatform;
	unsigned int checkpointCount;

	int levelID;
	std::string levelName;
	int levelVersion;
	size_t levelHash;
	bool ldm;
};

namespace SaveParser {
SaveHeader fromStream(
	InStream& stream, GJGameLevel* level = nullptr, bool isEditor = false,
	bool ignoreVerification = false
);
std::optional<SaveHeader> fromPath(
	asp::fs::Path path, GJGameLevel* level = nullptr, bool isEditor = false
);

void intoStream(OutStream& stream, SaveHeader header);

LoadError getErrorFromHeader(SaveHeader header);

bool isErrorFallbackCapable(LoadError error);
}; // namespace SaveParser
