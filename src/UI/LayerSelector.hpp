#pragma once
#include "../SaveUtils.hpp"

#include <Geode/ui/Toggler.hpp>

#define LAYER_SELECTOR_ARGS                                                    \
	LevelSaveInfo levelInfo, std::string title,           \
		std::string confirmLabel,                                                \
		Function<void(                                                           \
			std::map<unsigned int, SaveLayerInfo>,                                \
			std::map<unsigned int, SaveLayerInfo>, Function<void(bool)>           \
		)>                                                                       \
			confirmCallback

using namespace geode::prelude;

class LayerSelector : public Popup {
public:
	static LayerSelector* create(LAYER_SELECTOR_ARGS);

private:
	bool init(LAYER_SELECTOR_ARGS);
	CCNode* createCell(SaveLayerInfo info, bool ldm, unsigned int index);

	CCLayerColor* m_listContainer = nullptr;
	ListView* m_listView = nullptr;

	Ref<CCArray> m_cellsArray = CCArray::create();

	std::vector<Toggler*> m_standardTogglers;
	std::vector<Toggler*> m_ldmTogglers;
};
