#pragma once
#include "../SaveUtils.hpp"

#define LEVELS_PER_PAGE 10

using namespace geode::prelude;

class SaveManager : public Popup {
public:
	static SaveManager* create();
	bool init();

	void previousPage();
	void nextPage();

	void updateSaveList();
private:
	unsigned int m_page = 0;
	Label* m_pageLabel = nullptr;
	CCMenuItemSpriteExtra* m_previousPageBtn = nullptr;
	CCMenuItemSpriteExtra* m_nextPageBtn = nullptr;

	Label* m_levelCountLabel = nullptr;
	Label* m_totalSizeLabel = nullptr;

	CCLayerColor* m_listContainer = nullptr;
	ListView* m_listView = nullptr;
	Label* m_emptyListLabel = nullptr;

	Ref<CCArray> m_cellsArray = CCArray::create();

	std::vector<LevelSaveInfo> m_saveList;

	void createList(bool resetPosition = false);
	CCNode* createLevelCell(LevelSaveInfo info);

	void updatePageUI();
	void updateGeneralInfoUI();

	unsigned int getMaxPages();

	static std::vector<LevelSaveInfo> getSaveList();
	static SaveHeader parseSaveFile(std::string path);
};
