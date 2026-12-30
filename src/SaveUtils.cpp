#include "SaveUtils.hpp"
#include "Hooks/PlayLayer.hpp"
#include "UI/LayerSelector.hpp"
#include "UI/SaveManager.hpp"

#include <cvolton.level-id-api/EditorIDs.hpp>

#include <asp/fs/fs.hpp>

#define FORMAT_VERSION 1

#define IMPORT_VALUE(M, N, T, K)                                               \
	Result<T> N##Res = M.get<T>(K);                                             \
	if (readKeyErrorHandler(N##Res, K))                                         \
		return false;                                                            \
	T N = N##Res.unwrap();

static auto exportErrorHandler = [](auto err) {
	log::error("Error exporting layer: {}", err);
	createQuickPopup(
		"Export error", "Couldn't export the save layers, check the logs", "Ok"
	);
};

static auto readKeyErrorHandler = [](auto err, const char* key) {
	if (err.isErr()) {
		log::error("Error reading key '{}': {}", key, err.unwrapErr());
		createQuickPopup(
			"Import error", "Couldn't read the bundle's metadata, check the logs",
			"Ok"
		);
	}

	return err.isErr();
};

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

	if (
		zip.add("metadata.json", metadata.dump())
			.inspectErr(exportErrorHandler)
			.isErr()
	)
		return false;

	for (auto [layers, ldm] :
		  {std::make_pair(standardLayers, false),
			std::make_pair(ldmLayers, true)}) {
		unsigned int zipIndex = 0;
		for (auto [index, info] : layers) {
			Result<std::vector<uint8_t>> dataResult = asp::fs::read(info.filePath);
			if (dataResult.inspectErr(exportErrorHandler).isErr())
				return false;
			std::vector<unsigned char> data = dataResult.unwrap();

			asp::fs::Path filename =
				fmt::format("{}{}.pcp", ldm ? "ldm-" : "", zipIndex);

			if (
				zip.add(filename.filename()->string(), data)
					.inspectErr(exportErrorHandler)
					.isErr()
			)
				return false;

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

	IMPORT_VALUE(metadata, bversion, unsigned int, "format-version");
	IMPORT_VALUE(metadata, isEditor, bool, "is-editor");

	int levelID = INT_MIN;
	if (!isEditor) {
		IMPORT_VALUE(metadata, levelID0, int, "level-id");
		levelID = levelID0;
	}

	IMPORT_VALUE(metadata, levelName, std::string, "level-name");

	if (isEditor && playLayer != nullptr)
		levelID = EditorIDs::getID(playLayer->m_level);

	std::vector<SaveLayerInfo> standardLayers;
	std::vector<SaveLayerInfo> ldmLayers;

	for (auto [list, ldm] :
		  {std::make_pair(&standardLayers, false),
			std::make_pair(&ldmLayers, true)}) {
		IMPORT_VALUE(
			metadata, layersJson, std::vector<matjson::Value>,
			ldm ? "ldm-layers" : "hdm-layers"
		);

		for (matjson::Value layerJson : layersJson) {
			IMPORT_VALUE(layerJson, saveVers, unsigned int, "save-version");
			IMPORT_VALUE(layerJson, gameVer, std::string, "game-version");
			IMPORT_VALUE(layerJson, platform, char, "platform");
			IMPORT_VALUE(
				layerJson, checkpointCount, unsigned int, "checkpoint-count"
			);
			IMPORT_VALUE(layerJson, fileSize, unsigned int, "file-size");

			SaveLayerInfo layerInfo = {
				{LoadError::None, saveVers, gameVer, platform, checkpointCount,
				 levelID, levelName, 0, 0, ldm},
				"",
				fileSize,
			};
			layerInfo.header.loadError =
				SaveParser::getErrorFromHeader(layerInfo.header);
			list->push_back(layerInfo);
		}
	}

	LevelSaveInfo levelInfo = {
		levelID, levelName, isEditor, standardLayers, ldmLayers
	};

	Ref<LayerSelector> selector = LayerSelector::create(
		levelInfo, "Import Save Layers", "Import",
		[levelInfo, unzip = std::move(unzip), isEditor](
			std::map<unsigned int, SaveLayerInfo> selected,
			std::map<unsigned int, SaveLayerInfo> selectedLdm, auto layerCallback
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

					unzip.extractTo(filename, path).inspectErr([](auto err) {
						log::error("Error importing layer: {}", err);
					});
				}
			}

			if (
				ModPlayLayer* playLayer =
					static_cast<ModPlayLayer*>(PlayLayer::get())
			) {
				playLayer->updateSaveLayerCount();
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
				"This bundle is for an editor level, it can only be imported "
				"from "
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
			std::map<unsigned int, SaveLayerInfo> selectedLdm, auto layerCallback
		) {
			async::spawn(
				[selected, selectedLdm, info] -> arc::Future<bool> {
					asp::fs::Path homeDir =
						asp::fs::Path::home().or_(asp::fs::Path::cwd()).unwrapOr("");

					file::FilePickOptions options = file::FilePickOptions{
						homeDir.append(info.levelName + ".pcpb"),
						{{"PCP Save Bundle", {"*.pcpb"}}}
					};

					file::PickResult result =
						co_await file::pick(file::PickMode::SaveFile, options);

					std::optional<asp::fs::Path> pick =
						result.unwrapOr(std::nullopt);

					if (!pick.has_value())
						co_return false;

					auto [tx, tr] = arc::oneshot::channel<bool>();

					queueInMainThread([pick = pick.value(), info, selected,
											 selectedLdm, tx = std::move(tx)] {
						bool result = internalExportLayers(
							pick, info.levelID, info.levelName, info.isEditor,
							selected, selectedLdm
						);

						tx.send(result).unwrap();
					});

					co_return (co_await tr.recv()).unwrapOr(false);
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
				asp::fs::Path::home().or_(asp::fs::Path::cwd()).ok(),
				{{"PCP Save Bundle", {"*.pcpb"}}}
			};

			file::PickResult result =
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

void SaveUtils::transferLdm(LevelSaveInfo info, bool ldm) {
	unsigned int layerCount =
		ldm ? info.ldmLayers.size() : info.standardLayers.size();
	(ldm ? info.ldmLayers : info.standardLayers).clear();
	LayerSelector::create(
		info, "Transfer Save Layers", "Transfer",
		[ldm, info, layerCount](
			std::map<unsigned int, SaveLayerInfo> selected,
			std::map<unsigned int, SaveLayerInfo> selectedLdm, auto layerCallback
		) {
			unsigned int currentLayerCount = layerCount;
			for (auto [index, layer] : ldm ? selected : selectedLdm) {
				InStream in(layer.filePath);
				SaveHeader header =
					SaveParser::fromStream(in, nullptr, info.isEditor);
				if (
					header.loadError != LoadError::None &&
					!SaveParser::isErrorFallbackCapable(header.loadError)
				)
					continue;

				OutStream out(
					ModPlayLayer::getSavePath(
						info.levelID, info.isEditor, ldm, currentLayerCount
					)
				);
				currentLayerCount++;

				SaveHeader newHeader = header;
				newHeader.saveVersion = CURRENT_VERSION;
				newHeader.gameVersion = Loader::get()->getGameVersion();
				if (header.saveVersion < 5)
					newHeader.levelID = info.levelID;
				newHeader.ldm = ldm;

				SaveParser::intoStream(out, newHeader);

				std::vector<PersistentCheckpoint*> checkpoints;
				for (unsigned int i = header.checkpointCount; i > 0; i--) {
					PersistentCheckpoint* checkpoint =
						PersistentCheckpoint::create();
					checkpoint->deserializeExternal(in, header);
					checkpoint->m_isDegraded = true;
					checkpoint->serializeExternal(out);
					checkpoints.push_back(checkpoint);
				}
				for (PersistentCheckpoint* checkpoint : checkpoints)
					checkpoint->serialize(out);
			}

			if (
				ModPlayLayer* playLayer =
					static_cast<ModPlayLayer*>(PlayLayer::get())
			) {
				playLayer->updateSaveLayerCount();
				playLayer->updateModUI();
				playLayer->updateCheckpointManager(true, false);
			}
			if (CCScene* scene = CCScene::get())
				for (CCNode* layer : scene->getChildrenExt())
					if (SaveManager* manager = typeinfo_cast<SaveManager*>(layer))
						manager->updateSaveList();

			layerCallback(true);
		}
	)->show();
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
