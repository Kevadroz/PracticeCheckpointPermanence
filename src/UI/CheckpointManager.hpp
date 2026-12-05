#pragma once
#include "../PersistentCheckpoint.hpp"
#include "../SaveUtils.hpp"

using namespace geode::prelude;

class CheckpointManager : public Popup {
public:
	bool init();
	static CheckpointManager* create();

	void createList(bool resetPosition = false);
	CCNode* createCheckpointCell(
		PersistentCheckpoint* checkpoint,
		std::function<void(CCMenuItemSpriteExtra*)> moveUpCallback,
		std::function<void(CCMenuItemSpriteExtra*)> moveDownCallback,
		std::function<void(CCMenuItemSpriteExtra*)> selectCallback,
		std::function<void(CCMenuItemSpriteExtra*)> removeCallback
	);

	void updateUIElements(bool resetListPosition = false);

private:
	float m_popupWidth = 300.0f;

	CCMenuItemSpriteExtra* m_deleteButton = nullptr;
	CCMenuItemSpriteExtra* m_ldmTransferButton = nullptr;
	CCMenuItemSpriteExtra* m_importButton = nullptr;
	CCMenuItemSpriteExtra* m_exportButton = nullptr;
	CCMenuItemSpriteExtra* m_forceLoadButton = nullptr;
	Label* m_saveLayerLabel = nullptr;
	CCMenuItemSpriteExtra* m_previousLayerBtn = nullptr;
	CCMenuItemSpriteExtra* m_nextLayerBtn = nullptr;
	CCMenuItemSpriteExtra* m_moveLayerBackBtn = nullptr;
	CCMenuItemSpriteExtra* m_moveLayerForwardBtn = nullptr;
	CCLayerColor* m_listContainer = nullptr;
	ListView* m_listView = nullptr;
	Label* m_emptyListLabel = nullptr;
	CCMenuItemSpriteExtra* m_errorButton = nullptr;

	Ref<CCArray> m_cellsArray = CCArray::create();

	void forceLoadPopup();

	LevelSaveInfo getLevelSaveInfo();

	static const char* getErrorMessage(LoadError error);
};

class RenamePopup : public Popup {
public:
	static RenamePopup* create(
		std::function<void()> updateCallback, PersistentCheckpoint* checkpoint
	);

private:
	std::string m_name;
	bool m_checkpointColorEnabled;
	float m_checkpointColor;

	bool
	init(std::function<void()> updateCallback, PersistentCheckpoint* checkpoint);
};
