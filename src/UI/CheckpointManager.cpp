#include "CheckpointManager.hpp"
#include "../Hooks/PlayLayer.hpp"
#include "ListMenu.hpp"

#include <Geode/ui/GeodeUI.hpp>
#include <Geode/ui/Toggler.hpp>

#include <cvolton.level-id-api/EditorIDs.hpp>

#include <asp/fs/fs.hpp>

CheckpointManager* CheckpointManager::create() {
	auto ret = new CheckpointManager;
	if (ret->init()) {
		ret->autorelease();
		return ret;
	}

	delete ret;
	return nullptr;
}

bool CheckpointManager::init() {
	if (!Popup::init(m_popupWidth, 280.f, "GJ_square02.png"))
		return false;

	ModPlayLayer* playLayer = static_cast<ModPlayLayer*>(PlayLayer::get());
	bool hasCheckpoints =
		playLayer->m_fields->m_persistentCheckpointArray->count() > 0;
	LoadError loadError = playLayer->m_fields->m_loadError;

	m_noElasticity = true;

	setTitle("Persistent Checkpoints");

	CCSprite* optionsSpr =
		CCSprite::createWithSpriteFrameName("GJ_optionsBtn_001.png");
	CCMenuItemSpriteExtra* optionsButton =
		CCMenuItemExt::createSpriteExtra(optionsSpr, [](CCNode* sender) {
			openSettingsPopup(Mod::get(), true);
		});
	optionsButton->setID("options");
	optionsButton->m_baseScale = .6;
	optionsButton->setScale(.6);

	CCSprite* deleteSprite =
		CCSprite::createWithSpriteFrameName("GJ_deleteBtn_001.png");
	m_deleteButton = CCMenuItemExt::createSpriteExtra(
		deleteSprite, [this, playLayer](CCMenuItemSpriteExtra* deleteButton) {
			if (
				playLayer->m_fields->m_persistentCheckpointArray->count() > 0 ||
				playLayer->m_fields->m_loadError != LoadError::None
			)
				createQuickPopup(
					"Delete All",
					"Delete all saved checkpoints for this layer?\n"
					"This action cannot be undone.",
					"Cancel", "Delete", [this, playLayer](auto, bool confirmed) {
						if (confirmed) {
							playLayer->removeCurrentSaveLayer();
							updateUIElements(true);
						}
					}
				);
			else
				createQuickPopup(
					"No checkpoints", "Can't delete what doesn't exist!", "Ok"
				);
		}
	);
	m_deleteButton->setID("delete");
	m_deleteButton->m_baseScale = .6;
	m_deleteButton->setScale(.6);

	CCSprite* ldmTransferSprite = CircleButtonSprite::createWithSpriteFrameName(
		"ldmLayerTransfer.png"_spr, 1.f / .65f, CircleBaseColor::Green,
		CircleBaseSize::Tiny
	);
	m_ldmTransferButton = CCMenuItemExt::createSpriteExtra(
		ldmTransferSprite,
		[this, playLayer](CCMenuItemSpriteExtra* layersButton) {
			SaveUtils::transferLdm(getLevelSaveInfo(), playLayer->m_lowDetailMode);
		}
	);
	m_ldmTransferButton->setID("ldm-transfer-layers");
	m_ldmTransferButton->m_baseScale = .9;
	m_ldmTransferButton->setScale(.9);
	if (
		playLayer->getSaveLayerCount(
			playLayer->m_level, !playLayer->m_lowDetailMode
		) <= 0
	) {
		m_ldmTransferButton->m_animationEnabled = false;
		m_ldmTransferButton->setColor(ccc3(90, 90, 90));
		m_ldmTransferButton->setOpacity(200);
		m_ldmTransferButton->setEnabled(false);
	}

	CCSprite* importSprite =
		CCSprite::createWithSpriteFrameName("GJ_importBtn_001.png");
	m_importButton = CCMenuItemExt::createSpriteExtra(
		importSprite,
		[](CCMenuItemSpriteExtra* layersButton) { SaveUtils::importLayers(); }
	);
	m_importButton->setID("import-layers");
	m_importButton->m_baseScale = .9;
	m_importButton->setScale(.9);

	CCSprite* exportSprite =
		CCSprite::createWithSpriteFrameName("GJ_exportBtn_001.png");
	m_exportButton = CCMenuItemExt::createSpriteExtra(
		exportSprite, [this](CCMenuItemSpriteExtra* layersButton) {
			ModPlayLayer* playLayer = static_cast<ModPlayLayer*>(PlayLayer::get());
			SaveUtils::exportLayers(getLevelSaveInfo());
		}
	);
	m_exportButton->setID("export-layers");
	m_exportButton->m_baseScale = .9;
	m_exportButton->setScale(.9);

	if (!hasCheckpoints) {
		m_deleteButton->setColor(ccc3(90, 90, 90));
		m_deleteButton->setOpacity(205);
	}

	m_saveLayerLabel = Label::create("", "bigFont.fnt");
	m_saveLayerLabel->setID("layer-label");
	m_saveLayerLabel->setScale(.6);

	CCSprite* previousLayerSpr =
		CCSprite::createWithSpriteFrameName("GJ_arrow_01_001.png");
	CCSprite* nextLayerSpr =
		CCSprite::createWithSpriteFrameName("GJ_arrow_01_001.png");
	nextLayerSpr->setFlipX(true);

	m_previousLayerBtn = CCMenuItemExt::createSpriteExtra(
		previousLayerSpr, [this, playLayer](CCMenuItemSpriteExtra* sender) {
			playLayer->previousSaveLayer();
			updateUIElements(true);
		}
	);
	m_nextLayerBtn = CCMenuItemExt::createSpriteExtra(
		nextLayerSpr, [this, playLayer](CCMenuItemSpriteExtra* sender) {
			playLayer->nextSaveLayer();
			updateUIElements(true);
		}
	);
	m_previousLayerBtn->setID("previous-layer");
	m_nextLayerBtn->setID("next-layer");
	m_previousLayerBtn->m_baseScale = .6;
	m_nextLayerBtn->m_baseScale = .6;
	m_previousLayerBtn->setScale(.6);
	m_nextLayerBtn->setScale(.6);

	CCSprite* moveLayerBackSpr =
		CCSprite::createWithSpriteFrameName("navArrowBtn_001.png");
	CCSprite* moveLayerForwardSpr =
		CCSprite::createWithSpriteFrameName("navArrowBtn_001.png");
	moveLayerBackSpr->setFlipX(true);

	m_moveLayerBackBtn = CCMenuItemExt::createSpriteExtra(
		moveLayerBackSpr, [this, playLayer](CCMenuItemSpriteExtra* sender) {
			playLayer->updateSaveLayerCount();
			unsigned int saveLayer = playLayer->m_fields->m_activeSaveLayer;
			if (
				saveLayer > 0 && saveLayer < playLayer->m_fields->m_saveLayerCount
			) {
				playLayer->swapSaveLayers(saveLayer, saveLayer - 1);
				playLayer->m_fields->m_activeSaveLayer--;

				updateUIElements(true);
			}
		}
	);
	m_moveLayerForwardBtn = CCMenuItemExt::createSpriteExtra(
		moveLayerForwardSpr, [this, playLayer](CCMenuItemSpriteExtra* sender) {
			playLayer->updateSaveLayerCount();
			unsigned int saveLayer = playLayer->m_fields->m_activeSaveLayer;
			if (saveLayer + 1 < playLayer->m_fields->m_saveLayerCount) {
				playLayer->swapSaveLayers(saveLayer, saveLayer + 1);
				playLayer->m_fields->m_activeSaveLayer++;

				updateUIElements(true);
			}
		}
	);
	m_moveLayerBackBtn->setID("move-layer-back");
	m_moveLayerForwardBtn->setID("move-layer-forward");
	m_moveLayerBackBtn->m_baseScale = .4;
	m_moveLayerForwardBtn->m_baseScale = .4;
	m_moveLayerBackBtn->setScale(.4);
	m_moveLayerForwardBtn->setScale(.4);

	m_listContainer = CCLayerColor::create();
	m_listContainer->setID("checkpoint-list");
	m_listContainer->setContentSize(ccp(m_popupWidth - 30.0f, 190));
	m_listContainer->setAnchorPoint(ccp(.5, 1));
	m_listContainer->setColor(ccc3(74, 97, 225));
	m_listContainer->setOpacity(255);
	m_listContainer->setZOrder(5);

	m_buttonMenu->addChildAtPosition(
		optionsButton, Anchor::BottomLeft, ccp(3, 3)
	);
	m_buttonMenu->addChildAtPosition(
		m_deleteButton, Anchor::BottomRight, ccp(-3, 3)
	);
	m_buttonMenu->addChildAtPosition(
		m_ldmTransferButton, Anchor::BottomRight, ccp(-3, 95)
	);
	m_buttonMenu->addChildAtPosition(
		m_importButton, Anchor::BottomRight, ccp(-3, 65)
	);
	m_buttonMenu->addChildAtPosition(
		m_exportButton, Anchor::BottomRight, ccp(-3, 35)
	);
	m_buttonMenu->addChildAtPosition(
		m_previousLayerBtn, Anchor::Top, ccp(0, -45)
	);
	m_buttonMenu->addChildAtPosition(m_nextLayerBtn, Anchor::Top, ccp(0, -45));
	m_buttonMenu->addChildAtPosition(
		m_moveLayerBackBtn, Anchor::TopLeft, ccp(15, -45)
	);
	m_buttonMenu->addChildAtPosition(
		m_moveLayerForwardBtn, Anchor::TopRight, ccp(-15, -45)
	);
	m_mainLayer->addChildAtPosition(m_saveLayerLabel, Anchor::Top, ccp(0, -45));
	m_mainLayer->addChildAtPosition(m_listContainer, Anchor::Top, ccp(0, -65));

	m_emptyListLabel = Label::create("", "bigFont.fnt");
	m_emptyListLabel->setID("empty-list-label");
	m_emptyListLabel->setScale(.7);
	m_emptyListLabel->setOpacity(150);
	m_emptyListLabel->setMaxWidth(215.f);
	m_emptyListLabel->setAlignment(Label::Alignment::Center);
	m_emptyListLabel->setVisible(!hasCheckpoints);

	CCSprite* errorBtnSpr =
		CCSprite::createWithSpriteFrameName("GJ_reportBtn_001.png");
	m_errorButton = CCMenuItemExt::createSpriteExtra(
		errorBtnSpr, [playLayer](CCMenuItemSpriteExtra* errorButton) {
			const char* text = getErrorMessage(playLayer->m_fields->m_loadError);

			createQuickPopup("Load Error", text, "Ok");
		}
	);
	m_errorButton->setID("error-info");
	m_errorButton->m_baseScale = .6;
	m_errorButton->setScale(.6);
	m_errorButton->setVisible(loadError != LoadError::None);

	ButtonSprite* saveMenuButtonSprite = ButtonSprite::create("");
	m_forceLoadButton = CCMenuItemExt::createSpriteExtra(
		saveMenuButtonSprite,
		[this](CCMenuItemSpriteExtra* forceButton) { forceLoadPopup(); }
	);
	m_forceLoadButton->setID("force-load");
	bool forceLoadButtonActive = playLayer->isUnloadableError();
	m_forceLoadButton->setVisible(forceLoadButtonActive);
	m_forceLoadButton->setEnabled(forceLoadButtonActive);
	m_forceLoadButton->m_baseScale = 0.7;
	m_forceLoadButton->setScale(0.7);

	updateUIElements();

	ListBorders* borders = ListBorders::create();
	borders->setID("borders");
	borders->setContentSize(m_listView->getContentSize() + ccp(7, 7));
	borders->setZOrder(15);
	borders->setSpriteFrames(
		"GJ_commentTop2_001.png", "GJ_commentSide2_001.png"
	);

	m_listContainer->addChildAtPosition(borders, Anchor::Center);
	m_listContainer->addChildAtPosition(m_emptyListLabel, Anchor::Center);
	m_buttonMenu->addChildAtPosition(m_forceLoadButton, Anchor::Bottom);
	m_buttonMenu->addChildAtPosition(m_errorButton, Anchor::TopRight);

	return true;
}

void CheckpointManager::createList(bool resetPosition) {
	ModPlayLayer* playLayer = static_cast<ModPlayLayer*>(PlayLayer::get());
	if (playLayer == nullptr)
		return;

	bool recreated = m_listView != nullptr;
	bool carryPosition =
		!resetPosition && recreated &&
		m_listView->getChildByIndex(0)->getChildByIndex(0)->getChildrenCount() >
			0;
	float contentPosition;

	if (recreated) {
		if (carryPosition)
			contentPosition =
				m_listView->getChildByIndex(0)->getChildByIndex(0)->getPositionY();

		m_cellsArray->removeAllObjects();
		m_listView->removeFromParent();
	}

	CCArray* checkpointArray = playLayer->m_fields->m_persistentCheckpointArray;
	for (PersistentCheckpoint* checkpoint :
		  CCArrayExt<PersistentCheckpoint*>(checkpointArray)) {
		unsigned int index = checkpointArray->indexOfObject(checkpoint);

		std::function<void(CCMenuItemSpriteExtra*)> moveUpCallback = nullptr;
		std::function<void(CCMenuItemSpriteExtra*)> moveDownCallback = nullptr;

		if (index != 0)
			moveUpCallback = [this, index,
									playLayer](CCMenuItemSpriteExtra* sender) {
				playLayer->swapPersistentCheckpoints(index, index - 1);
				createList();
			};
		if (index != checkpointArray->count() - 1)
			moveDownCallback = [this, index,
									  playLayer](CCMenuItemSpriteExtra* sender) {
				playLayer->swapPersistentCheckpoints(index, index + 1);
				createList();
			};

		m_cellsArray->addObject(createCheckpointCell(
			checkpoint, moveUpCallback, moveDownCallback,
			[this, checkpoint, playLayer](CCMenuItemSpriteExtra* sender) {
				unsigned int index =
					playLayer->m_fields->m_persistentCheckpointArray->indexOfObject(
						checkpoint
					) +
					1;

				if (playLayer->m_fields->m_activeCheckpoint == index)
					index = 0;

				playLayer->switchCurrentCheckpoint(index);
				createList();
			},
			[this, checkpoint, playLayer](CCMenuItemSpriteExtra* sender) {
				bool updateLabel =
					playLayer->m_fields->m_persistentCheckpointArray->count() == 1;
				playLayer->removePersistentCheckpoint(checkpoint);

				if (updateLabel)
					updateUIElements();
				else
					createList();
			}
		));
	}

	m_listView = ListView::create(
		m_cellsArray, 40, m_listContainer->getContentWidth(),
		m_listContainer->getContentHeight()
	);
	m_listView->setID("view");
	m_listView->setPrimaryCellColor(ccc3(76, 105, 250));
	m_listView->setSecondaryCellColor(ccc3(68, 91, 210));
	m_listView->setZOrder(10);

	if (carryPosition && checkpointArray->count() >= 5) {
		CCNode* listContent = m_listView->getChildByIndex(0)->getChildByIndex(0);
		listContent->setPositionY(contentPosition);
		if (listContent->getPositionY() > 0)
			listContent->setPositionY(0);
	}

	m_listContainer->addChildAtPosition(m_listView, Anchor::BottomLeft);
}

void CheckpointManager::updateUIElements(bool resetListPosition) {
	ModPlayLayer* playLayer = static_cast<ModPlayLayer*>(PlayLayer::get());
	if (playLayer == nullptr)
		return;

	unsigned int saveLayer = playLayer->m_fields->m_activeSaveLayer;

	m_saveLayerLabel->setString(
		fmt::format(
			"Layer: {}/{}", saveLayer + 1, playLayer->m_fields->m_saveLayerCount
		)
			.c_str()
	);

	createList(resetListPosition);

	if (playLayer->m_fields->m_persistentCheckpointArray->count() == 0) {
		const char* text;
		if (playLayer->m_fields->m_loadError == LoadError::None) {
			if (saveLayer == 0)
				text = "No checkpoints saved in this level.";
			else
				text = "No checkpoints saved in the current layer.";
		} else
			text = "There was an error, check the '!' button to see the error.";

		bool hasLoadError = playLayer->m_fields->m_loadError != LoadError::None;

		m_emptyListLabel->setString(text);
		m_emptyListLabel->setVisible(true);
		m_emptyListLabel->setColor(hasLoadError ? ccc3(224, 111, 111) : ccWHITE);

		if (hasLoadError) {
			m_deleteButton->setColor(ccc3(255, 255, 255));
			m_deleteButton->setOpacity(255);
		} else {
			m_deleteButton->setColor(ccc3(90, 90, 90));
			m_deleteButton->setOpacity(200);
		}
	} else {
		m_emptyListLabel->setVisible(false);

		m_deleteButton->setColor(ccc3(255, 255, 255));
		m_deleteButton->setOpacity(255);
	}

	m_errorButton->setVisible(
		playLayer->m_fields->m_loadError != LoadError::None
	);

	const char* saveMenuString = "Save / Load";
	if (
		playLayer->m_fields->m_loadError != LoadError::None &&
		!playLayer->isDegradedCheckpoint()
	)
		saveMenuString = "Force Load";
	typeinfo_cast<ButtonSprite*>(m_forceLoadButton->getChildByIndex(0))
		->setString(saveMenuString);
	bool forceLoadButtonActive = playLayer->isUnloadableError();
	m_forceLoadButton->updateSprite();
	m_forceLoadButton->setVisible(forceLoadButtonActive);
	m_forceLoadButton->setEnabled(forceLoadButtonActive);

	float layerSwitchOffset =
		m_saveLayerLabel->getScaledContentWidth() / 2.f + 15.f;
	if (
		AnchorLayoutOptions* options = typeinfo_cast<AnchorLayoutOptions*>(
			m_previousLayerBtn->getLayoutOptions()
		)
	)
		options->setOffset(ccp(-layerSwitchOffset, options->getOffset().y));
	if (
		AnchorLayoutOptions* options =
			typeinfo_cast<AnchorLayoutOptions*>(m_nextLayerBtn->getLayoutOptions())
	)
		options->setOffset(ccp(layerSwitchOffset, options->getOffset().y));

	if (playLayer->m_fields->m_saveLayerCount > 0) {
		m_previousLayerBtn->m_animationEnabled = true;
		m_previousLayerBtn->setColor(ccc3(255, 255, 255));
		m_previousLayerBtn->setOpacity(255);
		m_nextLayerBtn->m_animationEnabled = true;
		m_nextLayerBtn->setColor(ccc3(255, 255, 255));
		m_nextLayerBtn->setOpacity(255);
		m_exportButton->m_animationEnabled = true;
		m_exportButton->setColor(ccc3(255, 255, 255));
		m_exportButton->setOpacity(255);
		m_exportButton->setEnabled(true);
	} else {
		m_previousLayerBtn->m_animationEnabled = false;
		m_previousLayerBtn->setColor(ccc3(90, 90, 90));
		m_previousLayerBtn->setOpacity(200);
		m_nextLayerBtn->m_animationEnabled = false;
		m_nextLayerBtn->setColor(ccc3(90, 90, 90));
		m_nextLayerBtn->setOpacity(200);
		m_exportButton->m_animationEnabled = false;
		m_exportButton->setColor(ccc3(90, 90, 90));
		m_exportButton->setOpacity(200);
		m_exportButton->setEnabled(false);
	}
	if (saveLayer > 0 && saveLayer < playLayer->m_fields->m_saveLayerCount) {
		m_moveLayerBackBtn->m_animationEnabled = true;
		m_moveLayerBackBtn->setColor(ccc3(255, 255, 255));
		m_moveLayerBackBtn->setOpacity(255);
	} else {
		m_moveLayerBackBtn->m_animationEnabled = false;
		m_moveLayerBackBtn->setColor(ccc3(90, 90, 90));
		m_moveLayerBackBtn->setOpacity(200);
	}
	if (saveLayer + 1 < playLayer->m_fields->m_saveLayerCount) {
		m_moveLayerForwardBtn->m_animationEnabled = true;
		m_moveLayerForwardBtn->setColor(ccc3(255, 255, 255));
		m_moveLayerForwardBtn->setOpacity(255);
	} else {
		m_moveLayerForwardBtn->m_animationEnabled = false;
		m_moveLayerForwardBtn->setColor(ccc3(90, 90, 90));
		m_moveLayerForwardBtn->setOpacity(200);
	}

	m_buttonMenu->updateLayout(false);
}

CCNode* CheckpointManager::createCheckpointCell(
	PersistentCheckpoint* checkpoint,
	std::function<void(CCMenuItemSpriteExtra*)> moveUpCallback,
	std::function<void(CCMenuItemSpriteExtra*)> moveDownCallback,
	std::function<void(CCMenuItemSpriteExtra*)> selectCallback,
	std::function<void(CCMenuItemSpriteExtra*)> removeCallback
) {
	ModPlayLayer* playLayer = static_cast<ModPlayLayer*>(PlayLayer::get());

	CCMenu* menu = ListMenu::create(m_listContainer);
	menu->setContentSize(ccp(m_popupWidth - 30.0f, 40));

	CCSprite* moveUpSpr =
		CCSprite::createWithSpriteFrameName("navArrowBtn_001.png");
	CCSprite* moveDownSpr =
		CCSprite::createWithSpriteFrameName("navArrowBtn_001.png");
	moveUpSpr->setFlipX(true);

	CCNode* moveUpBtn;
	CCNode* moveDownBtn;
	if (moveUpCallback != nullptr) {
		CCMenuItemSpriteExtra* button =
			CCMenuItemExt::createSpriteExtra(moveUpSpr, moveUpCallback);
		button->m_baseScale = .3;
		moveUpBtn = button;
	} else {
		moveUpSpr->setColor(ccc3(90, 90, 90));
		moveUpSpr->setOpacity(200);
		moveUpBtn = moveUpSpr;
	}
	if (moveDownCallback != nullptr) {
		CCMenuItemSpriteExtra* button =
			CCMenuItemExt::createSpriteExtra(moveDownSpr, moveDownCallback);
		button->m_baseScale = .3;
		moveDownBtn = button;
	} else {
		moveDownSpr->setColor(ccc3(90, 90, 90));
		moveDownSpr->setOpacity(200);
		moveDownBtn = moveDownSpr;
	}
	moveUpBtn->setID("move-up");
	moveDownBtn->setID("move-down");
	moveUpBtn->setScale(.3);
	moveDownBtn->setScale(.3);
	moveUpBtn->setRotation(90);
	moveDownBtn->setRotation(90);

	std::string nameString = checkpoint->m_checkpointName;
	if (nameString.empty())
		nameString = checkpoint->getDefaultLabel(playLayer->m_isPlatformer);

	CCSprite* checkpointSpriteBase = CCSprite::createWithSpriteFrame(
		checkpoint->m_physicalObject->displayFrame()
	);
	CCSprite* checkpointSpriteColor = CCSprite::createWithSpriteFrame(
		checkpoint->m_physicalObjectColor->displayFrame()
	);
	checkpointSpriteColor->setID("color");
	checkpointSpriteColor->ignoreAnchorPointForPosition(true);
	checkpointSpriteColor->setColor(
		checkpoint->m_physicalObjectColor->getColor()
	);
	checkpointSpriteBase->addChild(checkpointSpriteColor);
	CCMenuItemSpriteExtra* selectBtn =
		CCMenuItemExt::createSpriteExtra(checkpointSpriteBase, selectCallback);
	selectBtn->setID("select");

	Label* label = Label::create(nameString.c_str(), "goldFont.fnt");
	label->setID("name");
	label->setMaxWidth(m_popupWidth - 80.f);
	label->setBreakWords(true);
	label->setAnchorPoint(ccp(0, .5));
	label->setScale(.65);

	CCSprite* renameSprite =
		CCSprite::createWithSpriteFrameName("accountBtn_settings_001.png");
	CCMenuItemSpriteExtra* renameBtn = CCMenuItemExt::createSpriteExtra(
		renameSprite,
		[this, checkpoint, playLayer](CCMenuItemSpriteExtra* sender) {
			RenamePopup::create(
				[this, playLayer, checkpoint]() -> void {
					playLayer->serializeCheckpoints();
					unsigned int activeCheckpoint =
						playLayer->m_fields->m_activeCheckpoint;
					checkpoint->refreshStyle(
						activeCheckpoint > 0 &&
						playLayer->m_fields->m_persistentCheckpointArray
								->objectAtIndex(activeCheckpoint - 1) == checkpoint
					);
					playLayer->updateModUI();
					updateUIElements();
				},
				checkpoint
			)
				->show();
		}
	);
	renameBtn->setID("style");
	renameBtn->m_baseScale = .75;
	renameBtn->setScale(.75);

	CCSprite* removeSprite =
		CCSprite::createWithSpriteFrameName("GJ_trashBtn_001.png");
	CCMenuItemSpriteExtra* removeBtn =
		CCMenuItemExt::createSpriteExtra(removeSprite, removeCallback);
	removeBtn->setID("remove");
	removeBtn->m_baseScale = .75;
	removeBtn->setScale(.75);

	menu->addChildAtPosition(moveUpBtn, Anchor::Left, ccp(15, 10));
	menu->addChildAtPosition(moveDownBtn, Anchor::Left, ccp(15, -10));
	menu->addChildAtPosition(selectBtn, Anchor::Left, ccp(35, 0));
	menu->addChildAtPosition(label, Anchor::Left, ccp(50, 0));
	menu->addChildAtPosition(renameBtn, Anchor::Right, ccp(-55, 0));
	menu->addChildAtPosition(removeBtn, Anchor::Right, ccp(-20, 0));

	return menu;
}
void CheckpointManager::forceLoadPopup() {
	createQuickPopup(
		"Force Load",
		"This will force load and resave this layer.\n"
		"When switching to a checkpoint <cr>the game will likely crash or the "
		"level will break</c>."
		"The game may also crash in the middle of this process.\n"
		"If things go very wrong you can try opening the checkpoint "
		"manager outside of practice mode to remove all checkpoints or using the "
		"save manager in the GD saved levels menu.\n"
		"Are you sure about this?",
		"No", "YOLO", [this](auto, bool confirmed) {
			if (!confirmed)
				return;

			ModPlayLayer* playLayer = static_cast<ModPlayLayer*>(PlayLayer::get());

			playLayer->deserializeCheckpoints(true);
			playLayer->serializeCheckpoints();

			updateUIElements();
			playLayer->updateModUI();
		}
	);
}

LevelSaveInfo CheckpointManager::getLevelSaveInfo() {
	ModPlayLayer* playLayer = static_cast<ModPlayLayer*>(PlayLayer::get());
	if (playLayer == nullptr)
		return LevelSaveInfo{INT_MIN, ""};
	GJGameLevel* level = playLayer->m_level;

	bool isEditor = level->m_levelType == GJLevelType::Editor;
	int levelID;
	if (isEditor)
		levelID = EditorIDs::getID(level);
	else
		levelID = level->m_levelID;

	LevelSaveInfo levelInfo =
		LevelSaveInfo{levelID, level->m_levelName, isEditor};

	for (auto [ldm, list] :
		  {std::make_pair(false, &levelInfo.standardLayers),
			std::make_pair(true, &levelInfo.ldmLayers)}) {
		unsigned int layerCount = playLayer->getSaveLayerCount(level, ldm);

		for (unsigned int i = 0; i < layerCount; ++i) {
			asp::fs::Path path = playLayer->getSavePath(level, ldm, i);

			std::optional<SaveHeader> optionalHeader =
				SaveParser::fromPath(path, level);
			if (!optionalHeader.has_value())
				continue;
			auto header = optionalHeader.value();

			SaveLayerInfo layerInfo = {
				header, path, asp::fs::fileSize(path).unwrapOr(0)
			};

			list->push_back(layerInfo);
		}
	}

	return levelInfo;
}

RenamePopup* RenamePopup::create(
	std::function<void()> updateCallback, PersistentCheckpoint* checkpoint
) {
	auto ret = new RenamePopup();
	if (ret->init(updateCallback, checkpoint)) {
		ret->autorelease();
		return ret;
	}
	delete ret;
	return nullptr;
}

bool RenamePopup::init(
	std::function<void()> updateCallback, PersistentCheckpoint* checkpoint
) {
	float width = 200.0f;

	if (!Popup::init(width, 180.0f))
		return false;

	ModPlayLayer* playLayer = static_cast<ModPlayLayer*>(PlayLayer::get());

	m_name = checkpoint->m_checkpointName;
	m_checkpointColorEnabled = !std::isnan(checkpoint->m_color);
	m_checkpointColor = m_checkpointColorEnabled ? checkpoint->m_color : 180.f;

	Label* nameLabel = Label::create("Name", "goldFont.fnt");
	nameLabel->setID("name-label");
	nameLabel->setAnchorPoint(ccp(0.0f, 0.5f));

	TextInput* nameInput = TextInput::create(
		width - 36.0f, checkpoint->getDefaultLabel(playLayer->m_isPlatformer)
	);
	nameInput->setID("name-input");
	nameInput->setString(m_name);
	nameInput->setCommonFilter(CommonFilter::Any);
	nameInput->setMaxCharCount(22);
	nameInput->setCallback([this](const std::string name) { m_name = name; });

	Label* colorLabel = Label::create("Color", "goldFont.fnt");
	colorLabel->setID("color-label");
	colorLabel->setAnchorPoint(ccp(0.0f, 0.5f));

	SliderNode* colorSlider = SliderNode::createCustom(
		CCSprite::createWithSpriteFrameName("colorThumb.png"_spr),
		CCSprite::createWithSpriteFrameName("colorThumbSel.png"_spr),
		NineSlice::create("slidergroove.png"), "",
		[this](SliderNode* slider, float value) {
			m_checkpointColor = value;

			RGBA rgba = CCControlUtils::RGBfromHSV(HSV(value, 1, 1));
			slider->getThumb()->setColor(
				ccColor3B(rgba.r * 255, rgba.g * 255, rgba.b * 255)
			);
		}
	);
	colorSlider->setID("color-slider");
	colorSlider->applyScale(.5f);
	colorSlider->setContentHeight(16.f);
	colorSlider->getBar()->setVisible(false);
	colorSlider->setMin(0.f);
	colorSlider->setMax(360.f);
	colorSlider->setReadOnly(!m_checkpointColorEnabled);
	colorSlider->setValue(m_checkpointColor);

	CCSprite* colorBackground = CCSprite::create("rgbBar.png"_spr);
	colorBackground->setZOrder(-1);
	colorBackground->setPosition(CCPoint(3, 7.9f));
	colorBackground->setScaleY(4);
	colorBackground->setAnchorPoint(CCPoint(0, .5f));
	colorBackground->setContentSize(CCSize(195, 1.5f));
	colorBackground->setTextureRect(CCRect(0, 0, 195, 1.5f));

	colorSlider->addChild(colorBackground);

	Toggler* colorToggler = Toggler::createWithStandardSprites(
		[this, colorSlider](Toggler* sender, bool enabled) {
			m_checkpointColorEnabled = enabled;
			colorSlider->setReadOnly(!enabled);
		}
	);
	colorToggler->setID("color-toggler");
	colorToggler->applyScale(.8f);
	colorToggler->setToggled(m_checkpointColorEnabled);

	CCSprite* confirmBtnSprite = ButtonSprite::create("Confirm");
	CCMenuItemSpriteExtra* confirmBtn = CCMenuItemExt::createSpriteExtra(
		confirmBtnSprite, [this, checkpoint, updateCallback](CCObject* sender) {
			checkpoint->m_checkpointName = m_name;
			checkpoint->m_color =
				m_checkpointColorEnabled ? m_checkpointColor : NAN;
			onClose(sender);
			updateCallback();
		}
	);
	confirmBtn->setID("confirm");

	m_mainLayer->addChildAtPosition(
		nameLabel, Anchor::TopLeft, ccp(20.0f, -20.0f)
	);
	m_mainLayer->addChildAtPosition(nameInput, Anchor::Top, ccp(0.0f, -50.0f));
	m_mainLayer->addChildAtPosition(
		colorLabel, Anchor::TopLeft, ccp(20.0f, -85.0f)
	);
	m_mainLayer->addChildAtPosition(
		colorToggler, Anchor::Top, ccp(-55.0f, -117.0f)
	);
	m_mainLayer->addChildAtPosition(
		colorSlider, Anchor::Top, ccp(25.0f, -117.0f)
	);
	m_buttonMenu->addChildAtPosition(
		confirmBtn, Anchor::Bottom, ccp(0.0f, 25.0f)
	);

	return true;
}

const char* CheckpointManager::getErrorMessage(LoadError error) {
	switch (error) {
	case LoadError::None:
		return "There was no error.";
	case LoadError::Crash:
		return "Error while loading saved checkpoints.";
	case LoadError::GameVersionMismatch:
		return "The version of the game has changed.";
	case LoadError::OutdatedData:
		return "The version of the mod the checkpoints were saved in is no "
				 "longer supported.";
	case LoadError::NewData:
		return "The checkpoints were saved with a newer version of the mod.";
	case LoadError::OtherPlatform:
		return "The checkpoints were saved in another platform or device.";
	case LoadError::LevelVersionMismatch:
		return "The level version has changed.";
	case LoadError::BadFile:
		return "The save file is corrupt or is not a save file.";
	case LoadError::ForcedFallback:
		return "Fallback mode is forcibly enabled. You can disable it in the mod "
				 "settings";
	case LoadError::LevelIDMismatch:
		return "The save file is for another level.";
	case LoadError::LDMMismatch:
		return "The save file is for the opposite detail mode.";
	}
}
