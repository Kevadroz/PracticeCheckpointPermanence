#include "LayerSelector.hpp"
#include "ListMenu.hpp"

#define POPUP_WIDTH 350.f
#define POPUP_HEIGHT 260.f

LayerSelector* LayerSelector::create(LAYER_SELECTOR_ARGS) {
	LayerSelector* ret = new LayerSelector;
	if (ret->init(levelInfo, title, confirmLabel, std::move(confirmCallback))) {
		ret->autorelease();
		return ret;
	}

	delete ret;
	return nullptr;
}

bool LayerSelector::init(LAYER_SELECTOR_ARGS) {
	if (!Popup::init(POPUP_WIDTH, POPUP_HEIGHT, "GJ_square06.png"))
		return false;

	m_noElasticity = true;

	setTitle(title);
	m_title->offsetPosition(0, 5);
	m_title->getLayoutOptions<AnchorLayoutOptions>()->setOffset(ccp(0, -15));

	Label* levelNameLabel = Label::create(levelInfo.levelName, "bigFont.fnt");
	levelNameLabel->setID("level-name");
	levelNameLabel->setScale(.5f);
	levelNameLabel->setZOrder(2);
	m_mainLayer->addChildAtPosition(levelNameLabel, Anchor::Top, ccp(0, -33));

	m_listContainer = CCLayerColor::create();
	m_listContainer->setID("layer-list");
	m_listContainer->setContentSize(
		ccp(POPUP_WIDTH - 30.f, POPUP_HEIGHT - 68.f)
	);
	m_listContainer->setAnchorPoint(ccp(.5, 1));
	m_listContainer->setColor(ccc3(159, 159, 159));
	m_listContainer->setOpacity(255);
	m_listContainer->setZOrder(1);

	for (auto [layers, ldm] :
		  {std::make_pair(levelInfo.standardLayers, false),
			std::make_pair(levelInfo.ldmLayers, true)}) {
		if (layers.size() <= 0)
			continue;

		CCNode* header = CCNode::create();
		header->setContentSize(ccp(m_listContainer->getContentWidth(), 40));
		header->setAnchorPoint(ccp(0, 0));

		CCLayerColor* bg = CCLayerColor::create();
		bg->setID("background");
		bg->setColor(ccc3(100, 100, 100));
		bg->setOpacity(255);
		bg->setContentSize(ccp(m_listContainer->getContentWidth(), 40));
		bg->setAnchorPoint(ccp(0, 0));
		bg->setZOrder(-1);

		Toggler* toggler =
			Toggler::createWithStandardSprites([this, ldm](auto, bool toggled) {
				for (Toggler* toggler : ldm ? m_ldmTogglers : m_standardTogglers)
					if (toggler->isEnabled())
						toggler->setToggled(toggled);
			});
		toggler->setID("group-toggle");
		toggler->setScale(.9f);

		Label* label =
			Label::create(ldm ? "Low Detail" : "Standard", "goldFont.fnt");
		label->setID("group-name");

		header->addChild(bg);
		header->addChildAtPosition(toggler, Anchor::Left, ccp(21, 0));
		header->addChildAtPosition(label, Anchor::Left, ccp(42, 0), ccp(0, .5f));
		header->updateLayout();

		m_cellsArray->addObject(header);

		for (int i = 0; i < layers.size(); ++i)
			m_cellsArray->addObject(createCell(layers.at(i), ldm, i));
	}

	m_listView = ListView::create(
		m_cellsArray, 40, m_listContainer->getContentWidth(),
		m_listContainer->getContentHeight()
	);
	m_listView->setID("view");
	m_listView->setPrimaryCellColor(ccc3(177, 177, 177));
	m_listView->setSecondaryCellColor(ccc3(141, 141, 141));
	m_listView->setZOrder(10);

	m_listContainer->addChildAtPosition(m_listView, Anchor::BottomLeft);
	m_mainLayer->addChildAtPosition(m_listContainer, Anchor::Top, ccp(0, -46));

	ListBorders* borders = ListBorders::create();
	borders->setID("borders");
	borders->setContentSize(m_listView->getContentSize() + ccp(7, 7));
	borders->setZOrder(15);
	borders->setSpriteFrames(
		"whiteBorderTop.png"_spr, "whiteBorderSide.png"_spr
	);

	m_listContainer->addChildAtPosition(borders, Anchor::Center);

	ButtonSprite* cancelSprite = ButtonSprite::create("Cancel");
	CCMenuItemSpriteExtra* cancelButton = CCMenuItemExt::createSpriteExtra(
		cancelSprite, [this](CCMenuItemSpriteExtra* button) { onClose(button); }
	);
	cancelButton->setID("cancel");

	ButtonSprite* confirmSprite = ButtonSprite::create(confirmLabel.c_str());

	CCMenuItemSpriteExtra* confirmButton = CCMenuItemExt::createSpriteExtra(
		confirmSprite, [this, levelInfo, callback = std::move(confirmCallback)](
								CCMenuItemSpriteExtra* button
							) mutable {
			std::map<unsigned int, SaveLayerInfo> standardExport;
			std::map<unsigned int, SaveLayerInfo> ldmExport;
			for (unsigned int i = 0; i < m_standardTogglers.size(); ++i)
				if (m_standardTogglers.at(i)->isToggled())
					standardExport[i] = levelInfo.standardLayers.at(i);
			for (unsigned int i = 0; i < m_ldmTogglers.size(); ++i)
				if (m_ldmTogglers.at(i)->isToggled())
					ldmExport[i] = levelInfo.ldmLayers.at(i);

			if (standardExport.size() + ldmExport.size() <= 0)
				return;

			setTouchEnabled(false);
			setKeyboardEnabled(false);
			callback(
				standardExport, ldmExport,
				[this, button](bool success) -> void const {
					if (success)
						onClose(nullptr);
					else {
						setTouchEnabled(true);
						setKeyboardEnabled(true);
					}
				}
			);
		}
	);
	confirmButton->setID("confirm");

	CCMenu* actionMenu = CCMenu::create();
	actionMenu->setID("actions");
	actionMenu->setContentSize(ccp(POPUP_WIDTH, 0));
	AxisLayout* actionMenuLayout = AxisLayout::create();
	actionMenuLayout->setAxis(Axis::Row);
	actionMenuLayout->setAxisAlignment(AxisAlignment::Even);
	actionMenuLayout->setAutoScale(false);
	actionMenuLayout->setGap(15.0F);
	actionMenu->setLayout(actionMenuLayout);

	actionMenu->addChild(cancelButton);
	actionMenu->addChild(confirmButton);

	m_buttonMenu->addChildAtPosition(actionMenu, Anchor::Bottom, ccp(0, 0));
	actionMenu->updateLayout();

	m_closeBtn->removeFromParent();

	return true;
}

CCNode*
LayerSelector::createCell(SaveLayerInfo info, bool ldm, unsigned int index) {
	LoadError loadError = info.header.loadError;
	bool isCriticalError = loadError != LoadError::None &&
								  !SaveParser::isErrorFallbackCapable(loadError);

	ListMenu* menu = ListMenu::create(m_listContainer);
	menu->setContentSize(ccp(POPUP_WIDTH - 30.0f, 40));

	Toggler* toggler = Toggler::createWithStandardSprites();
	toggler->setID("layer-toggle");
	toggler->setScale(.85f);
	if (ldm)
		m_ldmTogglers.push_back(toggler);
	else
		m_standardTogglers.push_back(toggler);

	if (isCriticalError) {
		toggler->setEnabled(false);
		toggler->setColor(ccc3(200, 200, 200));
	}

	std::string fileSizeString =
		SaveUtils::byteSizeAsFormattedString(info.fileSize);

	Label* name =
		Label::create(fmt::format("Layer {}", index + 1), "goldFont.fnt");
	name->setID("name");
	name->setScale(.7f);

	CCMenu* detailMenu = CCMenu::create();
	detailMenu->setID("details");
	detailMenu->setAnchorPoint(ccp(0.0, 0.5));
	RowLayout* detailMenuLayout = RowLayout::create();
	detailMenuLayout->setAutoScale(false);
	detailMenuLayout->setAutoGrowAxis(0.0F);
	detailMenuLayout->setGap(15.0F);
	detailMenu->setLayout(detailMenuLayout);

	RowLayout* detailItemLayout = RowLayout::create();
	detailItemLayout->setAutoScale(false);
	detailItemLayout->setAutoGrowAxis(0.0F);
	detailItemLayout->setGap(7.0F);

	Label* sizeLabel = Label::create(fileSizeString.c_str(), "bigFont.fnt");
	sizeLabel->setID("size");
	sizeLabel->setAnchorPoint(ccp(0, .5));
	sizeLabel->setScale(.55);
	detailMenu->addChild(sizeLabel);

	if (!isCriticalError) {
		CCMenu* checkpointsMenu = CCMenu::create();
		checkpointsMenu->setID("checkpoints");
		checkpointsMenu->setLayout(detailItemLayout);

		CCSprite* checkpointSprite =
			CCSprite::createWithSpriteFrameName("activeCheckpoint.png"_spr);
		checkpointSprite->setScale(.55);

		Label* checkpointCountLabel = Label::create(
			numToString(info.header.checkpointCount).c_str(), "bigFont.fnt"
		);
		checkpointCountLabel->setScale(.55);

		checkpointsMenu->addChild(checkpointSprite);
		checkpointsMenu->addChild(checkpointCountLabel);
		checkpointsMenu->updateLayout();

		detailMenu->addChild(checkpointsMenu);
	}

	if (loadError != LoadError::None) {
		CCMenu* errorMenu = CCMenu::create();
		errorMenu->setID("errors");

		RowLayout* errorMenuLayout = RowLayout::create();
		errorMenuLayout->setAutoScale(false);
		errorMenuLayout->setAutoGrowAxis(0.0F);
		errorMenuLayout->setGap(2.0F);
		errorMenu->setLayout(errorMenuLayout);

		if (isCriticalError) {
			Label* criticalIndicator = Label::create("!!", "bigFont.fnt");
			criticalIndicator->setColor(ccc3(224, 111, 111));
			criticalIndicator->setScale(.7);

			errorMenu->addChild(criticalIndicator);
		} else {
			Label* warningIndicator = Label::create("!", "bigFont.fnt");
			warningIndicator->setColor(ccc3(224, 166, 111));
			warningIndicator->setScale(.7);

			errorMenu->addChild(warningIndicator);
		}
		errorMenu->updateLayout();

		detailMenu->addChild(errorMenu);
	}

	menu->addChildAtPosition(toggler, Anchor::Left, ccp(21, 0));
	menu->addChildAtPosition(name, Anchor::Left, ccp(42, 12), ccp(0.f, .5f));
	menu->addChildAtPosition(detailMenu, Anchor::Left, ccp(42, -8));

	detailMenu->updateLayout();

	return menu;
}
