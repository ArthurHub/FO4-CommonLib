#pragma once

#include "RE/Bethesda/BSFixedString.h"
#include "RE/Bethesda/BSResource/Stream.h"
#include "RE/Bethesda/BSTArray.h"
#include "RE/Bethesda/BSTEvent.h"
#include "RE/Bethesda/BSTList.h"
#include "RE/Bethesda/BSTSingleton.h"
#include "RE/Bethesda/BSTSmartPointer.h"
#include "RE/Bethesda/TESFile.h"
#include "RE/Bethesda/TESForms.h"
#include "RE/NetImmerse/NiTArray.h"
#include "RE/NetImmerse/NiTList.h"

namespace RE
{
	class BSSystemFileStorage;

	class TESRegionDataManager;

	struct BGSHotloadCompletedEvent;
	struct TESObjectList;
	struct TESRegionList;

	class __declspec(novtable) NEW_REFR_DATA
	{
	public:
		static constexpr auto RTTI{ RTTI::NEW_REFR_DATA };
		static constexpr auto VTABLE{ VTABLE::NEW_REFR_DATA };

		NEW_REFR_DATA()
		{
			stl::emplace_vtable(this);
		}

		virtual void HandlePre3D(TESObjectREFR*) { return; }

		// members
		NiPoint3                       location;                        // 08
		NiPoint3                       direction;                       // 14
		TESBoundObject*                object{ nullptr };               // 20
		TESObjectCELL*                 interior{ nullptr };             // 28
		TESWorldSpace*                 world{ nullptr };                // 30
		TESObjectREFR*                 reference{ nullptr };            // 38
		BGSPrimitive*                  addPrimitive{ nullptr };         // 40
		void*                          additionalData{ nullptr };       // 48
		BSTSmartPointer<ExtraDataList> extra{ nullptr };                // 50
		INSTANCE_FILTER*               instanceFilter{ nullptr };       // 58
		BGSObjectInstanceExtra*        modExtra{ nullptr };             // 60
		std::uint16_t                  maxLevel{ 0 };                   // 68
		bool                           forcePersist{ false };           // 6A
		bool                           clearStillLoadingFlag{ false };  // 6B
		bool                           initializeScripts{ true };       // 6C
		bool                           initiallyDisabled{ false };      // 6D
	};
	static_assert(sizeof(NEW_REFR_DATA) == 0x70);

	/**
	 * The forms each loaded file makes, which the data load fills in. Not laid out: it is here for the IDs of its two
	 * AddReference overloads, which FalloutVRESL hooks. Both run only during the data load.
	 */
	class BGSConstructFormsInAllFilesMap
	{
	public:
		/**
		 * A form that was made, and how. 0x10 bytes, the form first.
		 */
		struct ConstructFormData;

		// Address Library IDs of the two AddReference overloads (VR 0x17F4D0 and 0x17F700), for hooking.
		static constexpr REL::RelocationID AddReferenceID{ 706698, 2193595 };
		static constexpr REL::RelocationID AddReferenceOtherID{ 505969, 2193596 };

		// members
		std::uint8_t                fileMaps[0x30];       // 00 - a hash map by the file
		BSTArray<ConstructFormData> constructedForms[3];  // 30 - set up one after the other
		std::uint32_t               count;                // 78
	};

	struct TESFileCollection
	{
	public:
		// members
		BSTArray<TESFile*> files;       // 00
		BSTArray<TESFile*> smallFiles;  // 18
	};
	static_assert(sizeof(TESFileCollection) == 0x30);

	class TESDataHandler :
		public BSTEventSource<BGSHotloadCompletedEvent>,  // 0000
		public BSTSingletonSDM<TESDataHandler>            // 0058
	{
	public:
		struct ArchiveRegistrationListener;
		struct PSGRegistrationListener;
		struct RUNTIME_DATA
		{
#define RUNTIME_DATA_CONTENT                                           \
	BSTArray<std::uint32_t> releasedFormIDArray;   /* 0FF0, VR 17C0 */ \
	bool                    masterSave;            /* 1008, VR 17D8 */ \
	bool                    blockSave;             /* 1009, VR 17D9 */ \
	bool                    saveLoadGame;          /* 100A, VR 17DA */ \
	bool                    autoSaving;            /* 100B, VR 17DB */ \
	bool                    exportingPlugin;       /* 100C, VR 17DC */ \
	bool                    clearingData;          /* 100D, VR 17DD */ \
	bool                    hasDesiredFiles;       /* 100E, VR 17DE */ \
	bool                    checkingModels;        /* 100F, VR 17DF */ \
	bool                    loadingFiles;          /* 1010, VR 17E0 */ \
	bool                    dontRemoveIDs;         /* 1011, VR 17E1 */ \
	char                    gameSettingsLoadState; /* 1012, VR 17E2 */
            RUNTIME_DATA_CONTENT
		};

		struct VR_MOD_DATA
		{
#define VR_MOD_DATA_CONTENT                    \
	std::uint32_t loadedModCount;   /* 0FC0 */ \
	std::uint32_t pad14;            /* 0FC4 */ \
	TESFile*      loadedMods[0xFF]; /* 0FC8 */
            VR_MOD_DATA_CONTENT
		};

		inline static RE::TESFileCollection* VRcompiledFileCollection = nullptr;  // used by FalloutVRESL to store pointer to VR version

		[[nodiscard]] static TESDataHandler* GetSingleton(bool a_VRESL = true)
		{
			static REL::Relocation<TESDataHandler**> singleton{ REL::RelocationID(711558, 2688883, 711558, 4796135) };
			if (REL::Module::IsVR() && a_VRESL && !VRcompiledFileCollection) {
				const auto VRhandle = REX::W32::GetModuleHandleW(L"falloutvresl");
				if (VRhandle != NULL) {
					const auto GetCompiledFileCollection = reinterpret_cast<const RE::TESFileCollection* (*)()>(REX::W32::GetProcAddress(VRhandle, "GetCompiledFileCollectionExtern"));
					if (GetCompiledFileCollection != nullptr) {
						TESDataHandler::VRcompiledFileCollection = const_cast<RE::TESFileCollection*>(GetCompiledFileCollection());
					}
				}
				// Construct compiledFileCollection for non-falloutvresl envirnment
				else if (*singleton) {
					static RE::TESFileCollection vrCompiledFileCollection;
					vrCompiledFileCollection.files.clear();
					vrCompiledFileCollection.smallFiles.clear();
					for (auto& file : (*singleton)->files) {
						if (!file)
							continue;
						if (0xFF == file->compileIndex)  // is inactive file
							continue;

						if (file->IsLight())
							vrCompiledFileCollection.smallFiles.push_back(file);
						else
							vrCompiledFileCollection.files.push_back(file);
					}
					VRcompiledFileCollection = &vrCompiledFileCollection;
				}
			}
			return *singleton;
		}

		/**
		 * The number of forms the loaded plugins declare in their headers. CompileFiles zeroes it and adds each file's
		 * formCount as it opens it, which happens only while the game loads its plugins: a mod that opens files of its
		 * own there (light plugins on VR) adds theirs.
		 */
		[[nodiscard]] static std::uint32_t& GetTotalFormCount()
		{
			static REL::Relocation<std::uint32_t*> count{ REL::VariantID(1117101, 2689124, 0x5935170, 4796410) };  // VR: checked
			return *count;
		}

		[[nodiscard]] bool AddFormToDataHandler(TESForm* a_form)
		{
			using func_t = decltype(&TESDataHandler::AddFormToDataHandler);
			static REL::Relocation<func_t> func{ REL::RelocationID(350112, 2192271) };
			return func(this, a_form);
		}

		[[nodiscard]] bool CheckModsLoaded(bool a_everModded)
		{
			using func_t = decltype(&TESDataHandler::CheckModsLoaded);
			static REL::Relocation<func_t> func{ REL::RelocationID(1432894, 2192323) };
			return func(this, a_everModded);
		}

		[[nodiscard]] ObjectRefHandle CreateReferenceAtLocation(NEW_REFR_DATA& a_data)
		{
			using func_t = decltype(&TESDataHandler::CreateReferenceAtLocation);
			static REL::Relocation<func_t> func{ REL::RelocationID(500304, 2192301) };
			return func(this, a_data);
		}

		/**
		 * The form at an index of one type's form array (formArrays), or null past its end.
		 */
		[[nodiscard]] TESForm* GetFormOfTypeAtIndex(ENUM_FORM_ID a_type, std::uint32_t a_index)
		{
			using func_t = decltype(&TESDataHandler::GetFormOfTypeAtIndex);
			static REL::Relocation<func_t> func{ REL::RelocationID(18347, 2192280) };  // VR: tested
			return func(this, a_type, a_index);
		}

		/**
		 * The loaded file of a compile index, or null past the end: flat reads its compiled file list, VR its loadedMods
		 * (the full plugins; VR has no light ones). FalloutVRESL replaces it on VR to add its light files.
		 */
		[[nodiscard]] TESFile* GetCompiledFile(std::int32_t a_index)
		{
			using func_t = decltype(&TESDataHandler::GetCompiledFile);
			static REL::Relocation<func_t> func{ REL::RelocationID(827983, 2192340) };  // VR: tested
			return func(this, a_index);
		}

		/**
		 * The cell at a grid place of a world (exterior cells; a cell is 4096 units), null when the world's cellMap has none.
		 * With a_create an empty cell is made then (not while the engine loads a save), even where a plugin has a cell. It
		 * counts as loaded, so the plugin's isn't read later: TESWorldSpace::LoadCell reads it, so ask that first.
		 */
		[[nodiscard]] TESObjectCELL* GetCellFromCellCoord(std::int32_t a_x, std::int32_t a_y, TESWorldSpace* a_world, bool a_create)
		{
			using func_t = decltype(&TESDataHandler::GetCellFromCellCoord);
			static REL::Relocation<func_t> func{ REL::RelocationID(385617, 2192295) };  // VR: tested
			return func(this, a_x, a_y, a_world, a_create);
		}

		/**
		 * The exterior cell of a world that holds a point, as GetCellFromCellCoord.
		 */
		[[nodiscard]] TESObjectCELL* GetCellFromWorldCoord(float a_x, float a_y, TESWorldSpace* a_world, bool a_create)
		{
			using func_t = decltype(&TESDataHandler::GetCellFromWorldCoord);
			static REL::Relocation<func_t> func{ REL::RelocationID(917641, 2192294) };  // VR: tested
			return func(this, a_x, a_y, a_world, a_create);
		}

		// The data load's own functions, which FalloutVRESL and RobCo PALM hook. Each runs only while the game loads
		// its plugins: calling one after the load breaks the loaded data. The <Name>ID constants are their Address
		// Library IDs, for hooking.
		static constexpr REL::RelocationID CompileFilesID{ 57137, 2192321 };
		static constexpr REL::RelocationID ConstructObjectID{ 1333622, 2192328 };
		static constexpr REL::RelocationID RegisterBaseArchivesForFileID{ 1279060, 2192347 };
		static constexpr REL::RelocationID SortAndLoadPluginsFromPluginsFileID{ 196618, 2192324, 196618, 4476763 };
		static constexpr REL::RelocationID GetExtCellDataFromFileByEditorIDID{ 1411233, 2192293 };
		static constexpr REL::RelocationID ClearDataID{ 440700, 2192322 };
		static constexpr REL::RelocationID AddCompiledFileID{ 118217, 2192312 };
		static constexpr REL::RelocationID FindAndInsertFilesID{ 1258854, 2192315 };
		static constexpr REL::RelocationID ConstructObjectListID{ 1043280, 2192326 };
		static constexpr REL::RelocationID RegisterAdditionalArchivesForFileID{ 280736, 2192348 };

		/**
		 * Data load only (see CompileFilesID): opens and compiles the plugin files in load order, then constructs their
		 * forms. Both of the engine's callers pass false; false also clears one of TES's pointers (+0xD8).
		 */
		bool CompileFiles(bool a_downloadedContentOnly)
		{
			using func_t = decltype(&TESDataHandler::CompileFiles);
			static REL::Relocation<func_t> func{ REL::RelocationID(57137, 2192321) };  // VR: checked
			return func(this, a_downloadedContentOnly);
		}

		/**
		 * Data load only (see CompileFilesID): makes or loads the form of a_file's current record. a_form is the form
		 * to load into; null finds or makes it by the record's ID. False when the record is skipped.
		 */
		bool ConstructObject(TESFile* a_file, bool a_noExistingForms, TESForm* a_form, bool a_ignoreMissingLastLoadedCell)
		{
			using func_t = decltype(&TESDataHandler::ConstructObject);
			static REL::Relocation<func_t> func{ REL::RelocationID(1333622, 2192328) };  // VR: checked
			return func(this, a_file, a_noExistingForms, a_form, a_ignoreMissingLastLoadedCell);
		}

		/**
		 * Data load only (see CompileFilesID): opens the archives (BA2) that belong to a plugin, by its file name.
		 */
		static void RegisterBaseArchivesForFile(const char* a_fileName)
		{
			using func_t = decltype(&TESDataHandler::RegisterBaseArchivesForFile);
			static REL::Relocation<func_t> func{ REL::RelocationID(1279060, 2192347) };  // VR: checked
			return func(a_fileName);
		}

		/**
		 * Data load only (see CompileFilesID): reads the plugins file and orders the plugin files by it. With a_sortOnly false, as
		 * the start-up passes, it also marks the listed ones to load and returns whether there was one; the start-up marks
		 * the game's own master when there wasn't.
		 */
		bool SortAndLoadPluginsFromPluginsFile(bool a_sortOnly)
		{
			using func_t = decltype(&TESDataHandler::SortAndLoadPluginsFromPluginsFile);
			static REL::Relocation<func_t> func{ REL::RelocationID(196618, 2192324, 196618, 4476763) };  // VR: checked
			return func(this, a_sortOnly);
		}

		/**
		 * Finds an exterior cell by editor ID in the plugin files, gives its grid place in a_cellX / a_cellY and returns
		 * its world, or null. Not data load only: VR's console coc calls it in play (1.11.240's coc takes another path).
		 */
		TESWorldSpace* GetExtCellDataFromFileByEditorID(const char* a_editorID, std::int32_t& a_cellX, std::int32_t& a_cellY)
		{
			using func_t = decltype(&TESDataHandler::GetExtCellDataFromFileByEditorID);
			static REL::Relocation<func_t> func{ REL::RelocationID(1411233, 2192293) };  // VR: checked
			return func(this, a_editorID, a_cellX, a_cellY);
		}

		/**
		 * Data load only (see CompileFilesID): frees every loaded form, before the data loads again. Returns true.
		 */
		bool ClearData()
		{
			using func_t = decltype(&TESDataHandler::ClearData);
			static REL::Relocation<func_t> func{ REL::RelocationID(440700, 2192322) };  // VR: checked
			return func(this);
		}

		/**
		 * Data load only (see CompileFilesID): adds a file to the compiled files and gives it its compile index (VR:
		 * to loadedMods). A file already there is left alone. On VR an ESL loader replaces it: FalloutVRESL
		 * branches from its start, Daytripper4's SmallFileLoader rewrites it past the first 6 bytes.
		 */
		void AddCompiledFile(TESFile* a_file)
		{
			using func_t = decltype(&TESDataHandler::AddCompiledFile);
			static REL::Relocation<func_t> func{ REL::RelocationID(118217, 2192312) };  // VR: checked
			return func(this, a_file);
		}

		/**
		 * Data load only (see CompileFilesID): adds the plugin files of a folder to the file list.
		 */
		void FindAndInsertFiles(const char* a_folder)
		{
			using func_t = decltype(&TESDataHandler::FindAndInsertFiles);
			static REL::Relocation<func_t> func{ REL::RelocationID(1258854, 2192315) };  // VR: checked
			return func(this, a_folder);
		}

		/**
		 * Data load only (see CompileFilesID): constructs the forms of every record of a_file (its string tables first,
		 * when it is localized). a_firstFile is true for the first file of the load. False when the file can't be read.
		 */
		bool ConstructObjectList(TESFile* a_file, bool a_firstFile)
		{
			using func_t = decltype(&TESDataHandler::ConstructObjectList);
			static REL::Relocation<func_t> func{ REL::RelocationID(1043280, 2192326) };  // VR: checked
			return func(this, a_file, a_firstFile);
		}

		/**
		 * Data load only (see CompileFilesID): registers the extra archives of the .esp or .esm a_fileName, the file
		 * of compile index a_compileIndex; index 0 (the game's master) does nothing.
		 */
		static void RegisterAdditionalArchivesForFile(const char* a_fileName, std::uint32_t a_compileIndex)
		{
			using func_t = decltype(&TESDataHandler::RegisterAdditionalArchivesForFile);
			static REL::Relocation<func_t> func{ REL::RelocationID(280736, 2192348) };  // VR: checked
			return func(a_fileName, a_compileIndex);
		}

		/**
		 * Loads a plugin (a_filename, as "MyMod.esp") into the running game: the work of the console command
		 * HotLoadPlugin, which then closes the data files again (CloseTES on each of files).
		 */
		void HotLoadPlugin(const char* a_filename)
		{
			using func_t = decltype(&TESDataHandler::HotLoadPlugin);
			static REL::Relocation<func_t> func{ REL::VariantID(1581792, 2192345, 0x123490) };  // VR: tested
			return func(this, a_filename);
		}

		template <class T>
		[[nodiscard]] BSTArray<T*>& GetFormArray() noexcept  //
			requires(std::derived_from<T, TESForm> &&
					 !std::is_pointer_v<T> &&
					 !std::is_reference_v<T>)
		{
			assert(T::FORM_ID < ENUM_FORM_ID::kTotal);
			return reinterpret_cast<BSTArray<T*>&>(formArrays[std::to_underlying(T::FORM_ID)]);
		}

		TESFormID LookupFormID(TESFormID a_rawFormID, std::string_view a_modName)
		{
			auto file = LookupModByName(a_modName);
			if (!file || file->compileIndex == 0xFF) {
				return 0;
			}

			if (REL::Module::IsVR() && !VRcompiledFileCollection) {
				// Use FalloutVR lookup logic, ignore light plugin index which doesn't exist in VR
				return (a_rawFormID & 0xFFFFFF) | (file->compileIndex << 24);
			} else {
				TESFormID formID = file->compileIndex << 24;
				formID += file->smallFileCompileIndex << 12;
				formID += a_rawFormID;
				return formID;
			}
		}

		TESForm* LookupForm(TESFormID a_rawFormID, std::string_view a_modName)
		{
			auto file = LookupLoadedFile(a_modName);
			if (!file.first) {
				return nullptr;
			}

			uint32_t formID = 0;
			if (file.second) {
				formID = file.first->compileIndex << 24;
				formID += (a_rawFormID & 0x00FFFFFF);
			} else {
				formID = 0xFE000000;
				formID += file.first->smallFileCompileIndex << 12;
				formID += (a_rawFormID & 0x00000FFF);
			}

			return TESForm::GetFormByID(formID);
		}

		template <class T>
		T* LookupForm(TESFormID a_rawFormID, std::string_view a_modName)
		{
			auto form = LookupForm(a_rawFormID, a_modName);
			if (!form) {
				return nullptr;
			}

			return form->Is(T::FORM_ID) ? form->As<T>() : nullptr;
		}

		const std::pair<TESFile*, bool> LookupLoadedFile(std::string_view a_fileName)
		{
			if (auto fullFile = LookupLoadedModByName(a_fileName))
				return { const_cast<TESFile*>(fullFile), true };
			if (auto smallFile = LookupLoadedLightModByName(a_fileName))
				return { const_cast<TESFile*>(smallFile), false };
			return { nullptr, false };
		}

		const TESFile* LookupModByName(std::string_view a_modName)
		{
			for (auto& file : files) {
				if (a_modName.size() == strlen(file->filename) &&
					_strnicmp(file->filename, a_modName.data(), a_modName.size()) == 0) {
					return file;
				}
			}
			return nullptr;
		}

		std::optional<std::uint8_t> GetModIndex(std::string_view a_modName)
		{
			auto mod = LookupModByName(a_modName);
			return mod ? std::make_optional(mod->compileIndex) : std::nullopt;
		}

		const TESFile* LookupLoadedModByName(std::string_view a_modName)
		{
			auto pCompiledFileCollection = GetCompiledFileCollection();
			if (pCompiledFileCollection) {
				for (auto& file : pCompiledFileCollection->files) {
					if (a_modName.size() == strlen(file->filename) &&
						_strnicmp(file->filename, a_modName.data(), a_modName.size()) == 0) {
						return file;
					}
				}
			} else if (auto pLoadedMods = GetVRModData()) {  // In VR so only have files loadedMods
				for (uint32_t i = 0; i < pLoadedMods->loadedModCount; i++) {
					auto& file = pLoadedMods->loadedMods[i];
					if (a_modName.size() == strlen(file->filename) &&
						_strnicmp(file->filename, a_modName.data(), a_modName.size()) == 0) {
						return file;
					}
				}
			}
			return nullptr;
		}

		const TESFile* LookupLoadedModByIndex(std::uint8_t a_index)
		{
			auto pCompiledFileCollection = GetCompiledFileCollection();
			if (pCompiledFileCollection) {
				for (auto& file : pCompiledFileCollection->files) {
					if (file->compileIndex == a_index) {
						return file;
					}
				}
			} else if (auto pLoadedMods = GetVRModData()) {  // In VR so only have files loadedMods
				for (uint32_t i = 0; i < pLoadedMods->loadedModCount; i++) {
					auto& file = pLoadedMods->loadedMods[i];
					if (file->compileIndex == a_index) {
						return file;
					}
				}
			}
			return nullptr;
		}

		std::optional<std::uint8_t> GetLoadedModIndex(std::string_view a_modName)
		{
			auto mod = LookupLoadedModByName(a_modName);
			return mod ? std::make_optional(mod->compileIndex) : std::nullopt;
		}

		const TESFile* LookupLoadedLightModByName(std::string_view a_modName)
		{
			auto pCompiledFileCollection = GetCompiledFileCollection();
			if (pCompiledFileCollection) {
				for (auto& smallFile : pCompiledFileCollection->smallFiles) {
					if (a_modName.size() == strlen(smallFile->filename) &&
						_strnicmp(smallFile->filename, a_modName.data(), a_modName.size()) == 0) {
						return smallFile;
					}
				}
			}
			return nullptr;
		}

		const TESFile* LookupLoadedLightModByIndex(std::uint16_t a_index)
		{
			auto pCompiledFileCollection = GetCompiledFileCollection();
			if (pCompiledFileCollection) {
				for (auto& smallFile : pCompiledFileCollection->smallFiles) {
					if (smallFile->smallFileCompileIndex == a_index) {
						return smallFile;
					}
				}
			}
			return nullptr;
		}

		std::optional<std::uint16_t> GetLoadedLightModIndex(std::string_view a_modName)
		{
			auto mod = LookupLoadedLightModByName(a_modName);
			return mod ? std::make_optional(mod->smallFileCompileIndex) : std::nullopt;
		}

		/**
		 * The cell of a_world (the loaded world when null) that holds a_point, made with NewCell when there is none;
		 * a_created, when not null, is set when it was made. a_point then becomes the cell's corner, at height 0.
		 */
		TESObjectCELL* SelectCell(NiPoint3& a_point, bool* a_created, TESWorldSpace* a_world)
		{
			using func_t = decltype(&TESDataHandler::SelectCell);
			static REL::Relocation<func_t> func{ REL::RelocationID(376601, 2192302) };  // VR: tested
			return func(this, a_point, a_created, a_world);
		}

		/**
		 * Makes a new exterior cell at a_x, a_y of a_world, with its data and a temporary form ID, and adds it to the
		 * world; null when a_world is null or the world refuses it.
		 */
		TESObjectCELL* NewCell(char* a_name, std::int32_t a_x, std::int32_t a_y, TESWorldSpace* a_world)
		{
			using func_t = decltype(&TESDataHandler::NewCell);
			static REL::Relocation<func_t> func{ REL::RelocationID(1386786, 2192287) };  // VR: tested
			return func(this, a_name, a_x, a_y, a_world);
		}

		/**
		 * Takes a_form out of the data handler's lists for its type (a cell out of its world too). The form itself
		 * is not freed.
		 */
		void ReleaseForm(TESForm* a_form)
		{
			using func_t = decltype(&TESDataHandler::ReleaseForm);
			static REL::Relocation<func_t> func{ REL::RelocationID(654802, 2192272) };  // VR: tested
			return func(this, a_form);
		}

		/**
		 * Adds a_formID to the data handler's list of removed form IDs, under its lock.
		 */
		void RemoveIDFromDataHandler(std::uint32_t a_formID)
		{
			using func_t = decltype(&TESDataHandler::RemoveIDFromDataHandler);
			static REL::Relocation<func_t> func{ REL::RelocationID(1023157, 2192310) };  // VR: tested
			return func(this, a_formID);
		}

		bool IsFormIDInUse(std::uint32_t a_formID)
		{
			using func_t = decltype(&TESDataHandler::IsFormIDInUse);
			static REL::Relocation<func_t> func{ REL::VariantID(1448838, 2192351, 0x1253A0) };
			return func(this, a_formID);
		}

		// VR: tested, after loadedMods: the binary reaches each field 0x7D0 past flat's, and the game shows it there.
		// 1.10.984 and 1.11.x keep them 8 bytes further on (the destructor, NG/AE 2192267, empties +0xFF8)
		[[nodiscard]] inline RUNTIME_DATA& GetRuntimeData() noexcept
		{
			return REL::RelocateMember<RUNTIME_DATA>(this, REL::Module::IsNG() ? 0x0FF8 : 0x0FF0, 0x17C0);
		}

		[[nodiscard]] inline const RUNTIME_DATA& GetRuntimeData() const noexcept
		{
			return REL::RelocateMember<RUNTIME_DATA>(this, REL::Module::IsNG() ? 0x0FF8 : 0x0FF0, 0x17C0);
		}

		[[nodiscard]] inline VR_MOD_DATA* GetVRModData() noexcept
		{
			if FALLOUT_REL_CONSTEXPR (REL::Module::IsVR()) {
				return &REL::RelocateMember<VR_MOD_DATA>(this, 0, 0xFC0);
			}
			return nullptr;
		}

		[[nodiscard]] inline const VR_MOD_DATA* GetVRModData() const noexcept
		{
			if FALLOUT_REL_CONSTEXPR (REL::Module::IsVR()) {
				return &REL::RelocateMember<VR_MOD_DATA>(this, 0, 0xFC0);
			}
			return nullptr;
		}
		[[nodiscard]] inline TESFileCollection* GetCompiledFileCollection() noexcept
		{
			if FALLOUT_REL_CONSTEXPR (REL::Module::IsVR()) {
				return VRcompiledFileCollection;
			} else {
				return &REL::RelocateMember<TESFileCollection>(this, 0xFC0, 0);
			}
		}

		[[nodiscard]] inline const TESFileCollection* GetCompiledFileCollection() const noexcept
		{
			if FALLOUT_REL_CONSTEXPR (REL::Module::IsVR()) {
				return VRcompiledFileCollection;
			} else {
				return &REL::RelocateMember<TESFileCollection>(this, 0xFC0, 0);
			}
		}

		// 1.10.984 and 1.11.x: +0x1020 (the destructor, NG/AE 2192267, releases it there)
		[[nodiscard]] inline TESRegionDataManager* GetRegionDataManager() noexcept
		{
			return REL::RelocateMember<TESRegionDataManager*>(this, REL::Module::IsNG() ? 0x1020 : 0x1018, 0x17E8);
		}

		[[nodiscard]] inline const TESRegionDataManager* GetRegionDataManager() const noexcept
		{
			return REL::RelocateMember<TESRegionDataManager*>(this, REL::Module::IsNG() ? 0x1020 : 0x1018, 0x17E8);
		}

		/**
		 * Takes a free form ID for a form made at run time (0xFF......): a released one, else the next new one.
		 */
		[[nodiscard]] std::uint32_t GetNextID()
		{
			using func_t = decltype(&TESDataHandler::GetNextID);
			static REL::Relocation<func_t> func{ REL::RelocationID(664265, 2192311) };  // VR: verified
			return func(this);
		}

		/**
		 * The plugin of a file name (any case) from every one in Data, loaded or not; null without one.
		 */
		[[nodiscard]] TESFile* GetListFile(const char* a_fileName)
		{
			using func_t = decltype(&TESDataHandler::GetListFile);
			static REL::Relocation<func_t> func{ REL::RelocationID(93802, 2192308, 93802, 4476758) };  // VR: tested
			return func(this, a_fileName);
		}

		/**
		 * The temporary container barter shows a_vendor's goods from, filled again from its merchant container.
		 */
		[[nodiscard]] ObjectRefHandle CreateBarterContainer(TESObjectREFR* a_vendor)
		{
			using func_t = decltype(&TESDataHandler::CreateBarterContainer);
			static REL::Relocation<func_t> func{ REL::RelocationID(1006600, 2192332) };  // VR: tested
			return func(this, a_vendor);
		}

		/**
		 * The constructor, once at the start of the game.
		 */
		[[nodiscard]] TESDataHandler* ctor()
		{
			using func_t = decltype(&TESDataHandler::ctor);
			static REL::Relocation<func_t> func{ REL::RelocationID(1403410, 2192266) };  // VR: checked
			return func(this);
		}

		/**
		 * Calls InitItem of every form, once the plugins are loaded: some forms first, the rest in jobs.
		 */
		void InitAllForms()
		{
			using func_t = decltype(&TESDataHandler::InitAllForms);
			static REL::Relocation<func_t> func{ REL::RelocationID(189223, 2192344) };  // VR: checked
			return func(this);
		}

		// members
		TESObjectList*                    objectList;                                            // 0060
		BSTArray<TESForm*>                formArrays[std::to_underlying(ENUM_FORM_ID::kTotal)];  // 0068
		TESRegionList*                    regionList;                                            // 0F50
		NiTPrimitiveArray<TESObjectCELL*> interiorCells;                                         // 0F58
		NiTPrimitiveArray<BGSAddonNode*>  addonNodes;                                            // 0F70
		NiTList<TESForm*>                 badForms;                                              // 0F88
		std::uint32_t                     nextID;                                                // 0FA0
		TESFile*                          activeFile;                                            // 0FA8
		BSSimpleList<TESFile*>            files;                                                 // 0FB0
#if !defined(ENABLE_FALLOUT_VR)
		TESFileCollection compiledFileCollection;  // 0FC0
		// 1.10.163's offsets: 1.10.984 and later keep the runtime data and regionDataManager 8 bytes further on, read
		// them through GetRuntimeData() and GetRegionDataManager()
		RUNTIME_DATA_CONTENT
		TESRegionDataManager* regionDataManager;  // 1018, VR 17E8
#elif !defined(ENABLE_FALLOUT_NG) && !defined(ENABLE_FALLOUT_F4)
		VR_MOD_DATA_CONTENT
		RUNTIME_DATA_CONTENT
		TESRegionDataManager* regionDataManager;  // 1018, VR 17E8
#endif
	};
#if !defined(ENABLE_FALLOUT_VR)
	static_assert(sizeof(TESDataHandler) == 0x1020);
	static_assert(offsetof(TESDataHandler, regionDataManager) == 0x1018);
	static_assert(offsetof(TESDataHandler, compiledFileCollection) == 0xFC0);
#elif !defined(ENABLE_FALLOUT_NG) && !defined(ENABLE_FALLOUT_F4)
	static_assert(sizeof(TESDataHandler) == 0x17F0);
	static_assert(offsetof(TESDataHandler, regionDataManager) == 0x17E8);
	static_assert(offsetof(TESDataHandler, loadedModCount) == 0xFC0);
	static_assert(offsetof(TESDataHandler, loadedMods) == 0xFC8);
	static_assert(offsetof(TESDataHandler, releasedFormIDArray) == 0x17C0);
#else
	static_assert(sizeof(TESDataHandler) == 0xFC0);
#endif

	namespace BSStaticTriShapeDB
	{
		struct PSGRegisteredEvent;

		inline void RegisterPSGRegisteredEvent(BSTEventSink<PSGRegisteredEvent>* a_sink)
		{
			using func_t = decltype(&RegisterPSGRegisteredEvent);
			static REL::Relocation<func_t> func{ REL::VariantID(1156048, 2275303, 0x1D02270) };  // VR: tested
			return func(a_sink);
		}

		inline void UnregisterPSGRegisteredEvent(BSTEventSink<PSGRegisteredEvent>* a_sink)
		{
			using func_t = decltype(&UnregisterPSGRegisteredEvent);
			static REL::Relocation<func_t> func{ REL::VariantID(451026, 2275304, 0x1D02290) };  // VR: tested
			return func(a_sink);
		}
	}

	/**
	 * A BSTEventSink of the engine's. It adds no fields to BSTEventSink<BSStaticTriShapeDB::PSGRegisteredEvent>.
	 */
	struct __declspec(novtable) TESDataHandler::PSGRegistrationListener :
		public BSTEventSink<BSStaticTriShapeDB::PSGRegisteredEvent>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::TESDataHandler__PSGRegistrationListener };
		static constexpr auto VTABLE{ VTABLE::TESDataHandler__PSGRegistrationListener };
	};
	static_assert(sizeof(TESDataHandler::PSGRegistrationListener) == 0x8);

	namespace BSResource::Archive2
	{
		class RegisteredEvent;
	}

	/**
	 * A BSTEventSink of the engine's. It adds no fields to BSTEventSink<BSResource::Archive2::RegisteredEvent>.
	 */
	struct __declspec(novtable) TESDataHandler::ArchiveRegistrationListener :
		public BSTEventSink<BSResource::Archive2::RegisteredEvent>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::TESDataHandler__ArchiveRegistrationListener };
		static constexpr auto VTABLE{ VTABLE::TESDataHandler__ArchiveRegistrationListener };

		/**
		 * The streams of the plugins' archives by their names, with or without the Data folder in front, so one can be there twice. The
		 * archives the INI files name aren't in it. Read it under GetArchivesLock.
		 */
		[[nodiscard]] static BSTHashMap<BSFixedString, BSTSmartPointer<BSResource::Stream>>& GetArchives()
		{
			// the game's code points 8 bytes into it
			static REL::Relocation<std::uintptr_t> data{ REL::VariantID(21567, 2661344, 0x36FB8E8), -0x8 };  // VR: checked
			return *reinterpret_cast<BSTHashMap<BSFixedString, BSTSmartPointer<BSResource::Stream>>*>(data.address());
		}

		/**
		 * The lock of GetArchives. It isn't reentrant.
		 */
		[[nodiscard]] static BSNonReentrantSpinLock& GetArchivesLock()
		{
			static REL::Relocation<BSNonReentrantSpinLock*> data{ REL::VariantID(827927, 2689123, 0x59351C4, 4796409) };  // VR: checked
			return *data;
		}

		/**
		 * Notes an archive's stream under its name in the table of the registered archives, in place of an older one.
		 * ProcessEvent does it under the table's lock. The name is ours. 1.10.163 has it inlined.
		 */
		[[nodiscard]] static bool AddArchive(void* a_table, const BSFixedString& a_name, const BSTSmartPointer<BSResource::Stream>& a_stream)
		{
			using func_t = decltype(&ArchiveRegistrationListener::AddArchive);
			static REL::Relocation<func_t> func{ REL::VariantID(0, 2192371, 0) };  // VR: broken (VR has none)
			return func(a_table, a_name, a_stream);
		}
	};
	static_assert(sizeof(TESDataHandler::ArchiveRegistrationListener) == 0x8);

	// Plugins.txt in the player's local application data.
	namespace PluginsFile
	{

		/**
		 * Adds the file names Plugins.txt lists to a_names, without the asterisk that marks an active one; with a_activeOnly only
		 * those.
		 */
		inline void CollectFiles(BSTArray<BSFixedString>& a_names, bool a_activeOnly)
		{
			using func_t = decltype(&CollectFiles);
			static REL::Relocation<func_t> func{ REL::RelocationID(33174, 2189108) };  // VR: tested
			return func(a_names, a_activeOnly);
		}

		/**
		 * Writes Plugins.txt anew from a_files, in their order, without those that have no master and those the game loads by itself (its
		 * DLCs; 1.10.984 and later also Fallout4.ccc's). False when the file can't be replaced. With an empty a_files the
		 * old file is deleted and no new one written: that is true.
		 */
		inline bool WriteOut(const BSTArray<TESFile*>& a_files)
		{
			using func_t = decltype(&WriteOut);
			static REL::Relocation<func_t> func{ REL::RelocationID(420121, 2189106) };  // VR: verified
			return func(a_files);
		}
	}

	namespace BSStaticTriShapeDB
	{
		/**
		 * A file of precombined meshes was opened.
		 */
		struct PSGRegisteredEvent
		{
		public:
			// members
			BSTSmartPointer<BSResource::Stream> stream;  // 00
			void*                               unk08;   // 08
		};
		static_assert(sizeof(PSGRegisteredEvent) == 0x10);
	}

	/**
	 * What the game's own mod menu knows of the plugins it has installed.
	 */
	namespace ModManagerPluginUtility
	{
		/**
		 * The plugins the mod menu has installed, from its manifest.
		 */
		inline void GetPluginFilesFromManifest(BSSystemFileStorage& a_storage, BSScrapArray<BSFixedString>& a_plugins)
		{
			using func_t = decltype(&GetPluginFilesFromManifest);
			static REL::Relocation<func_t> func{ REL::RelocationID(72534, 2227429, 72534, 4483729) };  // VR: checked
			return func(a_storage, a_plugins);
		}
	}
}
#undef RUNTIME_DATA_CONTENT
#undef VR_MOD_DATA_CONTENT
