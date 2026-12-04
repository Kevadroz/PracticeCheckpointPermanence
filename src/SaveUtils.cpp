#include "SaveUtils.hpp"
#include "Hooks/PlayLayer.hpp"
#include "UI/LayerSelector.hpp"
#include "UI/SaveManager.hpp"

#include <cvolton.level-id-api/EditorIDs.hpp>

#include <asp/fs/fs.hpp>

#define FORMAT_VERSION 1

bool internalExportLayers(
	asp::fs::PathView path, int levelID, std::string levelName, bool isEditor,
	std::map<unsigned int, SaveLayerInfo> standardLayers,
	std::map<unsigned int, SaveLayerInfo> ldmLayers
) {
	Result<file::Zip> zipResult = file::Zip::create(path);
	if (zipResult.isErr())
		return false;
	file::Zip zip = std::move(zipResult).unwrap();

	std::vector<std::map<std::string, matjson::Value>> standardLayersJson;
	std::vector<std::map<std::string, matjson::Value>> ldmLayersJson;

	for (auto [layers, layersJson] :
		  {std::make_pair(&standardLayers, &standardLayersJson),
			std::make_pair(&ldmLayers, &ldmLayersJson)})
		for (auto [index, layer] : *layers) {
			layersJson->push_back({
				{"save-version", layer.header.saveVersion},
				{"platform", layer.header.savedPlatform},
				{"game-version", layer.header.gameVersion},
				{"checkpoint-count", layer.header.checkpointCount},
				{"file-size", layer.fileSize},
			});
		}

	matjson::Value metadata = matjson::makeObject({
		{"format-version", FORMAT_VERSION},
		{"level-name", levelName},
		{"is-editor", isEditor},
		{"hdm-layers", standardLayersJson},
		{"ldm-layers", ldmLayersJson},
	});

	if (!isEditor)
		metadata.set("level-id", levelID);

	zip.add("metadata.json", metadata.dump()).unwrap();

	for (auto [layers, ldm] :
		  {std::make_pair(standardLayers, false),
			std::make_pair(ldmLayers, true)}) {
		unsigned int zipIndex = 0;
		for (auto [index, info] : layers) {
			std::vector<unsigned char> data =
				asp::fs::read(
					ModPlayLayer::getSavePath(levelID, isEditor, ldm, index)
				)
					.unwrap();

			asp::fs::Path filename =
				fmt::format("{}{}.pcp", ldm ? "ldm-" : "", zipIndex);

			zip.add(filename.filename()->string(), data).unwrap();

			zipIndex++;
		}
	}

	return true;
}

bool internalImportLayers(asp::fs::PathView path) {
	ModPlayLayer* playLayer = static_cast<ModPlayLayer*>(PlayLayer::get());

	Result<file::Unzip> unzipResult = file::Unzip::create(path);
	if (unzipResult.isErr())
		return false;
	file::Unzip unzip = std::move(unzipResult).unwrap();

	Result<ByteVector> metadataVecResult = unzip.extract("metadata.json");
	if (metadataVecResult.isErr())
		return false;
	ByteVector metadataVec = metadataVecResult.unwrap();
	std::string metadataRaw(metadataVec.begin(), metadataVec.end());

	geode::Result<matjson::Value, matjson::ParseError> metadataResult =
		matjson::parse(metadataRaw);
	if (metadataResult.isErr()) {
		log::error(
			"Cannot parse Save Bundle metadata: {}", metadataResult.err()->message
		);
		return false;
	}
	matjson::Value metadata = metadataResult.unwrap();

	LevelSaveInfo levelInfo;
	bool isEditor;
	try {
		unsigned int bversion =
			metadata.get<unsigned int>("format-version").unwrap();
		isEditor = metadata.get<bool>("is-editor").unwrap();
		int levelID =
			isEditor ? INT_MIN : metadata.get<unsigned int>("level-id").unwrap();
		std::string levelName = metadata.get<std::string>("level-name").unwrap();

		if (isEditor && playLayer != nullptr)
			levelID = EditorIDs::getID(playLayer->m_level);

		std::vector<SaveLayerInfo> standardLayers;
		std::vector<SaveLayerInfo> ldmLayers;

		for (auto [list, layerKey] :
			  {std::make_pair(&ldmLayers, "ldm-layers"),
				std::make_pair(&standardLayers, "hdm-layers")}) {
			std::vector<matjson::Value> layersJson =
				metadata.get<std::vector<matjson::Value>>(layerKey).unwrap();
			for (matjson::Value layerJson : layersJson) {
				SaveLayerInfo layerInfo = {
					{LoadError::None,
					 layerJson.get<unsigned int>("save-version").unwrap(),
					 layerJson.get<std::string>("game-version").unwrap(),
					 layerJson.get<char>("platform").unwrap(), 0,
					 layerJson.get<unsigned int>("checkpoint-count").unwrap(),
					 levelName},
					"",
					layerJson.get<uintmax_t>("file-size").unwrap(),
				};
				layerInfo.header.loadError =
					SaveParser::getErrorFromHeader(layerInfo.header);
				list->push_back(layerInfo);
			}
		}

		levelInfo = {levelID, levelName, isEditor, standardLayers, ldmLayers};
	} catch (UnwrapException e) {
		log::error("Error reading Save Bundle metadata: {}", e);
	}

	Ref<LayerSelector> selector = LayerSelector::create(
		levelInfo, "Import Save Layers", "Import",
		[levelInfo, unzip = std::move(unzip), isEditor](
			std::map<unsigned int, SaveLayerInfo> selected,
			std::map<unsigned int, SaveLayerInfo> selectedLdm,
			std::move_only_function<void(bool)> layerCallback
		) mutable {
			asp::fs::Path saveDir = Mod::get()->getSaveDir().append("saves/");

			for (auto [map, ldm] :
				  {std::make_pair(&selected, false),
					std::make_pair(&selectedLdm, true)}) {
				for (auto [index, info] : *map) {
					std::string filename =
						fmt::format("{}{}.pcp", ldm ? "ldm-" : "", index);

					unsigned int layerCount = ModPlayLayer::getSaveLayerCount(
						levelInfo.levelID, isEditor, ldm
					);
					asp::fs::Path path = ModPlayLayer::getSavePath(
						levelInfo.levelID, isEditor, ldm, layerCount
					);

					unzip.extractTo(filename, path).unwrap();
				}
			}

			if (
				ModPlayLayer* playLayer =
					static_cast<ModPlayLayer*>(PlayLayer::get())
			) {
				playLayer->updateModUI();
				playLayer->updateCheckpointManager(true, false);
			}
			if (CCScene* scene = CCScene::get())
				for (CCNode* layer : scene->getChildrenExt())
					if (SaveManager* manager = typeinfo_cast<SaveManager*>(layer))
						manager->updateSaveList();

			layerCallback(true);
		}
	);

	if (isEditor) {
		if (
			playLayer == nullptr ||
			playLayer->m_level->m_levelType != GJLevelType::Editor
		) {
			createQuickPopup(
				"Import Editor PCP Bundle",
				"This bundle is for an editor level, it can only be imported from "
				"the checkpoint manager with the level open.",
				"Ok"
			);
			return false;
		}

		createQuickPopup(
			"Import Editor PCP Bundle",
			"This bundle is for an editor level, the id cannot be verified so "
			"make sure to import it in the appropiate level.",
			"Cancel", "Continue", [selector](auto, bool confirmed) {
				if (confirmed)
					selector->show();
			}
		);

		return true;
	}

	selector->show();

	return true;
}

void SaveUtils::exportLayers(LevelSaveInfo info) {
	LayerSelector::create(
		info, "Export Save Layers", "Export",
		[info](
			std::map<unsigned int, SaveLayerInfo> selected,
			std::map<unsigned int, SaveLayerInfo> selectedLdm,
			std::move_only_function<void(bool)> layerCallback
		) {
			async::spawn(
				[selected, selectedLdm, info] -> arc::Future<bool> {
					file::FilePickOptions options = file::FilePickOptions{
						info.levelName, {{"PCP Save Bundle", {"*.pcpb"}}}
					};

					geode::Result<std::optional<asp::fs::Path>> result =
						co_await file::pick(file::PickMode::SaveFile, options);

					std::optional<asp::fs::Path> pick =
						result.unwrapOr(std::nullopt);

					if (!pick.has_value())
						co_return false;

					if (!internalExportLayers(
							 pick.value(), info.levelID, info.levelName, info.isEditor,
							 selected, selectedLdm
						 ))
						co_return false;

					co_return true;
				},
				std::move(layerCallback)
			);
		}
	)->show();
}

void SaveUtils::importLayers() {
	async::spawn(
		[] -> arc::Future<std::optional<asp::fs::Path>> {
			file::FilePickOptions options = file::FilePickOptions{
				std::nullopt, {{"PCP Save Bundle", {"*.pcpb"}}}
			};

			geode::Result<std::optional<asp::fs::Path>> result =
				co_await file::pick(file::PickMode::OpenFile, options);

			std::optional<asp::fs::Path> pick = result.unwrapOr(std::nullopt);

			if (!pick.has_value())
				co_return std::nullopt;

			co_return pick.value();
		},
		[](std::optional<asp::fs::Path> path) {
			if (path.has_value())
				internalImportLayers(path.value());
		}
	);
}

std::string SaveUtils::byteSizeAsFormattedString(uintmax_t size) {
	std::string sizeString;
	if (size < 1024)
		sizeString = fmt::format("{} B", size);
	else {
		double aproximatedFilesize = ((float)size) / 1024.0;
		if (aproximatedFilesize < 1024.0)
			sizeString = fmt::format("{:.2f} KiB", aproximatedFilesize);
		else {
			aproximatedFilesize /= 1024.0;
			if (aproximatedFilesize < 1024.0)
				sizeString = fmt::format("{:.2f} MiB", aproximatedFilesize);
			else
				sizeString =
					fmt::format("{:.2f} GiB", aproximatedFilesize / 1024.0);
		}
	}

	return sizeString;
}
