#include "PlayLayer.hpp"
#include <cvolton.level-id-api/EditorIDs.hpp>

const std::hash<std::string> c_stringHasher;

void ModPlayLayer::serializeCheckpoints() {
	if (isUnloadableError())
		return;

	unsigned int checkpointCount =
		m_fields->m_persistentCheckpointArray->count();

	if (checkpointCount == 0) {
		removeCurrentSaveLayer();
		return;
	}

	OutStream stream(getSavePath().string());

	size_t editorHash = 0;
	if (m_level->m_levelType == GJLevelType::Editor) {
		if (!m_fields->m_levelStringHash.has_value())
			m_fields->m_levelStringHash = c_stringHasher(m_level->m_levelString);
		editorHash = m_fields->m_levelStringHash.value();
	}
	SaveParser::intoStream(
		stream,
		{LoadError::None, CURRENT_VERSION, Loader::get()->getGameVersion(),
		 PLATFORM, checkpointCount, m_level->m_levelID, m_level->m_levelName,
		 m_level->m_levelVersion, editorHash, m_lowDetailMode}
	);

	for (PersistentCheckpoint* checkpoint : CCArrayExt<PersistentCheckpoint*>(
			  m_fields->m_persistentCheckpointArray
		  ))
		checkpoint->serializeExternal(stream);

	for (PersistentCheckpoint* checkpoint : CCArrayExt<PersistentCheckpoint*>(
			  m_fields->m_persistentCheckpointArray
		  ))
		checkpoint->serialize(stream);
}

void ModPlayLayer::deserializeCheckpoints(bool ignoreVerification) {
	unloadPersistentCheckpoints();
	m_fields->m_loadError = LoadError::None;

	asp::fs::Path savePath = getSavePath();
	if (!savePath.exists())
		return;

	removeAllCheckpoints();

	InStream stream(savePath);

	SaveHeader header =
		SaveParser::fromStream(stream, m_level, false, ignoreVerification);

	if (
		Mod::get()->getSettingValue<bool>("debug-force-fallback") &&
		!ignoreVerification
	)
		header.loadError = LoadError::ForcedFallback;

	m_fields->m_loadError = header.loadError;

	if (
		header.loadError != LoadError::None &&
		!SaveParser::isErrorFallbackCapable(header.loadError)
	)
		return;

	std::vector<PersistentCheckpoint*> checkpoints;

	for (unsigned int i = header.checkpointCount; i > 0; i--) {
		PersistentCheckpoint* checkpoint = PersistentCheckpoint::create();

		checkpoint->deserializeExternal(stream, header);

		checkpoints.push_back(checkpoint);
	}

	if (header.loadError != LoadError::None) {
		if (SaveParser::isErrorFallbackCapable(header.loadError))
			for (PersistentCheckpoint* checkpoint : checkpoints) {
				checkpoint->m_isDegraded = true;
				checkpoint->setupPhysicalObject();
				storePersistentCheckpoint(checkpoint, false);
			}

		return;
	}

	for (PersistentCheckpoint* checkpoint : checkpoints) {
		checkpoint->deserialize(stream, header, this);

		checkpoint->setupPhysicalObject();
		storePersistentCheckpoint(checkpoint, false);
	}

	deserializePostprocess();
}

void ModPlayLayer::unloadPersistentCheckpoints() {
	switchGhostCheckpoint(0);

	bool isFallback = isDegradedCheckpoint();

	for (PersistentCheckpoint* checkpoint : CCArrayExt<PersistentCheckpoint*>(
			  m_fields->m_persistentCheckpointArray
		  )) {
		checkpoint->m_physicalObject->removeFromParent();
	}
	m_fields->m_activeCheckpoint = 0;

	if (isFallback)
		setActiveStartPosObject(nullptr);

	m_fields->m_persistentCheckpointArray->removeAllObjects();
}

void ModPlayLayer::deserializePostprocess() {
	GameManager* gm = GameManager::get();
	bool defaultMiniIcon = gm->getGameVariable("0060");
	bool swapColors = gm->getGameVariable("0061");
	bool switchDashFireColor = gm->getGameVariable("0062");

	for (PersistentCheckpoint* pCheckpoint : CCArrayExt<PersistentCheckpoint>(
			  m_fields->m_persistentCheckpointArray
		  )) {
		if (pCheckpoint->m_isDegraded)
			continue;

		CheckpointObject* checkpoint = pCheckpoint->m_checkpoint;
		PlayerCheckpoint* p1 = checkpoint->m_player1Checkpoint;
		PlayerCheckpoint* p2 = checkpoint->m_player2Checkpoint;

		p1->m_defaultMiniIcon = defaultMiniIcon;
		p1->m_swapColors = swapColors;
		p1->m_switchDashFireColor = switchDashFireColor;
		if (checkpoint->m_gameState.m_isDualMode && p2 != nullptr) {
			p2->m_defaultMiniIcon = defaultMiniIcon;
			p2->m_swapColors = swapColors;
			p2->m_switchDashFireColor = switchDashFireColor;
		}
	}
}

void ModPlayLayer::recreateCheckpointColors(PersistentCheckpoint* pCheckpoint) {
	loadStartPosObject(pCheckpoint->m_fallbackData.startPos);
	CheckpointObject* checkpoint = createCheckpoint();
	pCheckpoint->m_checkpoint->m_effectManagerState.m_colorActions =
		checkpoint->m_effectManagerState.m_colorActions;
	pCheckpoint->m_checkpoint->m_effectManagerState.m_pulseActions =
		checkpoint->m_effectManagerState.m_pulseActions;
	pCheckpoint->m_checkpoint->m_effectManagerState
		.m_unorderedMapInt_vectorPulseEffectAction =
		checkpoint->m_effectManagerState
			.m_unorderedMapInt_vectorPulseEffectAction;
	serializeCheckpoints();
}

asp::fs::Path ModPlayLayer::getSavePath() {
	return getSavePath(m_level, m_lowDetailMode, m_fields->m_activeSaveLayer);
}

asp::fs::Path ModPlayLayer::getSavePath(
	GJGameLevel* level, bool lowDetail, unsigned int saveLayer, bool noID
) {
	bool isEditor = level->m_levelType == GJLevelType::Editor;

	return getSavePath(
		isEditor ? EditorIDs::getID(level) : level->m_levelID, isEditor,
		lowDetail, saveLayer, noID
	);
}

asp::fs::Path ModPlayLayer::getSavePath(
	int levelID, bool isEditor, bool lowDetail, unsigned int saveLayer, bool noID
) {
	std::string savePath =
		fmt::format("{}/saves/", Mod::get()->getSaveDir().string());

	if (!noID)
		savePath.append(fmt::format("{}{}", isEditor ? "editor/" : "", levelID));

	if (lowDetail)
		savePath.append("-lowDetail");

	savePath.append(fmt::format("_{}.pcp", saveLayer));

	return asp::fs::Path(savePath);
}
