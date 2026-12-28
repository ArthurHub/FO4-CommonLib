#pragma once

#include "RE/Bethesda/Atomic.h"
#include "RE/Bethesda/BSFixedString.h"
#include "RE/Bethesda/BSLock.h"
#include "RE/Bethesda/BSPointerHandle.h"
#include "RE/Bethesda/BSStringT.h"
#include "RE/Bethesda/BSTArray.h"
#include "RE/Bethesda/BSTHashMap.h"
#include "RE/Bethesda/BSThread.h"
#include "RE/Bethesda/Events.h"

namespace RE
{
	class BGSSaveFormBuffer;

	class BSFile;

	namespace BSSaveDataSystemUtility
	{
		enum class RESULT;
	}

	class Actor;
	class BGSLoadFormData;
	class BGSSaveLoadChangesMap;
	class BGSSaveLoadFile;
	class TESFile;
	class TESForm;
	class TESObjectREFR;

	/**
	 * The save's table of form IDs: each form ID a save refers to gets a running index (BGSNumericIDIndex stores it in
	 * three bytes).
	 */
	class BGSSaveLoadFormIDMap
	{
	public:
		static constexpr REL::VariantID LoadID{ 220073, 2227880, 0xD24DA0 };         // VR: checked
		static constexpr REL::VariantID DestructorID{ 1038153, 2227937, 0xD2BC10 };  // VR: checked

		/**
		 * The save's index for a_formID, added with the next free index when the map doesn't have it; a created ID
		 * (0xFF......) comes back as it is.
		 */
		[[nodiscard]] std::uint32_t AddFormID(std::uint32_t a_formID)
		{
			using func_t = decltype(&BGSSaveLoadFormIDMap::AddFormID);
			static REL::Relocation<func_t> func{ REL::RelocationID(1404634, 2227877) };  // VR: checked
			return func(this, a_formID);
		}

		/**
		 * The form ID the save's index a_formID stands for, 0 when the map doesn't have it.
		 */
		[[nodiscard]] std::uint32_t GetFormID(std::uint32_t a_formID)
		{
			using func_t = decltype(&BGSSaveLoadFormIDMap::GetFormID);
			static REL::Relocation<func_t> func{ REL::RelocationID(593231, 2227878) };  // VR: checked
			return func(this, a_formID);
		}

		// members
		BSTHashMap<std::uint32_t, std::uint32_t> formIDToIndex;  // 00
		BSTHashMap<std::uint32_t, std::uint32_t> indexToFormID;  // 30
		std::uint32_t                            currentIndex;   // 60 - the last index given out
	};
	static_assert(sizeof(BGSSaveLoadFormIDMap) == 0x68);

	/**
	 * An open save file. While the manager only measures a save (BGSSaveLoadManager::simulatedMode) nothing is written and only the two
	 * numbers move.
	 */
	class BGSSaveLoadFile
	{
	public:
		// members
		char          fileName[260];          // 000
		BSFile*       file;                   // 108
		std::uint32_t simulatedFileSize;      // 110
		std::uint32_t simulatedFilePosition;  // 114
	};
	static_assert(sizeof(BGSSaveLoadFile) == 0x118);

	/**
	 * What a save has to keep of one form.
	 */
	struct BGSFormChanges
	{
	public:
		// members
		std::uint32_t changeFlags;     // 00 - the bits TESForm::AddChange takes
		char*         unloadedBuffer;  // 08 - the form's data as saved, while the form itself isn't loaded (BGSUnloadedFormBuffer)
	};
	static_assert(sizeof(BGSFormChanges) == 0x10);

	/**
	 * The forms that changed since the plugins were loaded, by form ID.
	 */
	class BGSSaveLoadChangesMap :
		public BSTHashMap<std::uint32_t, BGSFormChanges>  // 00
	{
	public:
		// members
		BSReadWriteLock lock;  // 30
	};
	static_assert(sizeof(BGSSaveLoadChangesMap) == 0x38);

	/**
	 * Which references a save has moved or made in which cell, so that a cell gets them when it loads.
	 */
	class BGSSaveLoadReferencesMap
	{
	public:
		// a cell's form ID, or its place in the worldspace (TESWorldSpace::GetKeyForWorldCoord), to the references in it
		using CellMap_t = BSTHashMap<std::uint32_t, BSTArray<std::uint32_t>>;

		// members
		BSTHashMap<std::uint32_t, std::uint32_t> movedReferences;       // 00
		CellMap_t                                interiorReferences;    // 30
		BSTHashMap<std::uint32_t, CellMap_t*>    worldspaceReferences;  // 60 - by the worldspace's form ID
		BSSpinLock                               lock;                  // 90
	};
	static_assert(sizeof(BGSSaveLoadReferencesMap) == 0x98);

	/**
	 * The game's save and load of form changes, and the plugin list a save carries. The IDs are the hook targets of
	 * plugin-limit mods (Daytripper, FalloutVRESL). The save and load functions run inside a save or a load only.
	 */
	class BGSSaveLoadGame
	{
	public:
		[[nodiscard]] static BGSSaveLoadGame* GetSingleton()
		{
			static REL::Relocation<BGSSaveLoadGame**> singleton{ REL::RelocationID(177947, 2697789) };  // VR: checked
			return *singleton;
		}

		static constexpr REL::RelocationID ConstructorID{ 337678, 2227883 };                // VR: checked
		static constexpr REL::VariantID    DestructorID{ 230846, 2227884, 0xD25420 };       // VR: checked
		static constexpr REL::RelocationID SaveGameID{ 1037908, 2227919 };                  // VR: checked - (this, ?, bool): f4se's save hook
		static constexpr REL::VariantID    LoadGameID{ 1328347, 2227920, 0xD28280 };        // VR: checked - f4se's load hook
		static constexpr REL::VariantID    SavePluginListID{ 1363393, 2227921, 0xD28E70 };  // VR: checked
		static constexpr REL::VariantID    LoadPluginListID{ 1522958, 2227922, 0xD28F30 };  // VR: checked

		/**
		 * Forgets the changes recorded for the form a_formID, so the next save doesn't carry them.
		 */
		void ClearChanges(std::uint32_t a_formID)
		{
			using func_t = decltype(&BGSSaveLoadGame::ClearChanges);
			static REL::Relocation<func_t> func{ REL::RelocationID(1364817, 2227903) };  // VR: tested
			return func(this, a_formID);
		}

		/**
		 * Forgets every change recorded for a_form and takes it out of the change lists.
		 */
		void RemoveChanges(TESForm* a_form)
		{
			using func_t = decltype(&BGSSaveLoadGame::RemoveChanges);
			static REL::Relocation<func_t> func{ REL::RelocationID(1112868, 2227902) };  // VR: tested
			return func(this, a_form);
		}

		/**
		 * Whether a_form has all or some of the changes a_flags to save (the bits TESForm::AddChange takes).
		 */
		[[nodiscard]] bool GetChange(const TESForm* a_form, std::uint32_t a_flags)
		{
			using func_t = decltype(&BGSSaveLoadGame::GetChange);
			static REL::Relocation<func_t> func{ REL::RelocationID(688165, 2227898) };  // VR: tested
			return func(this, a_form, a_flags);
		}

		/**
		 * The change flags recorded for a_form (the bits TESForm::AddChange takes), 0 when it has none to save.
		 */
		[[nodiscard]] std::uint32_t GetChangeFlags(const TESForm* a_form)
		{
			using func_t = std::uint32_t* (*)(BGSSaveLoadGame*, std::uint32_t*, const TESForm*);
			static REL::Relocation<func_t> func{ REL::VariantID(1299339, 2227900, 0xD26890) };  // VR: tested
			std::uint32_t                  flags{ 0 };
			func(this, &flags, a_form);
			return flags;
		}

		/**
		 * Takes a form a save made out of the game, for a load that doesn't have it: created references are deleted,
		 * forms that can't be get a new form ID.
		 */
		void ClearForm(TESForm* a_form)
		{
			using func_t = decltype(&BGSSaveLoadGame::ClearForm);
			static REL::Relocation<func_t> func{ REL::RelocationID(401898, 2227907) };  // VR: checked
			return func(this, a_form);
		}

		/**
		 * Deletes a created form: a reference leaves its cell first.
		 */
		void DeleteForm(TESForm* a_form)
		{
			using func_t = decltype(&BGSSaveLoadGame::DeleteForm);
			static REL::Relocation<func_t> func{ REL::RelocationID(999620, 2227909) };  // VR: checked
			return func(this, a_form);
		}

		/**
		 * The save manager's pass over every form as a game is loaded or begun.
		 */
		void InitForms(bool a_load)
		{
			using func_t = decltype(&BGSSaveLoadGame::InitForms);
			static REL::Relocation<func_t> func{ REL::RelocationID(1370961, 2227888) };  // VR: checked
			return func(this, a_load);
		}

		/**
		 * Reads the first data of a changed form out of a save before the form itself: makes the created references,
		 * moves the moved ones. The result is the number of bytes read.
		 */
		[[nodiscard]] std::uint32_t CheckInitialData(BGSSaveLoadFile* a_file, BGSLoadFormData* a_data, BGSSaveLoadFormIDMap* a_oldFormIDs)
		{
			using func_t = decltype(&BGSSaveLoadGame::CheckInitialData);
			static REL::Relocation<func_t> func{ REL::VariantID(244754, 2227923, 0xD29120) };  // VR: checked
			return func(this, a_file, a_data, a_oldFormIDs);
		}

		// members
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
		std::byte savedFilesVR[0x200];  // VR 000 - the save's plugins, laid out in VR's own way
#else
		BSTArray<TESFile*> savedFiles;       // 000 - the save's plugins, in the save's load order
		BSTArray<TESFile*> savedSmallFiles;  // 018 - and its light plugins
#endif
		BGSSaveLoadFormIDMap                     worldspaceFormIDMap;         // 030, VR 200 (1D0 higher from here on)
		BSTHashMap<std::uint32_t, ActorHandle>   queuedInitPackageLocations;  // 098
		BSTArray<ObjectRefHandle>                queuedMoveToEditorLocation;  // 0C8
		BGSSaveLoadReferencesMap                 referencesMap;               // 0E0
		BSTHashMap<std::uint32_t, std::uint32_t> changedFormIDs;              // 178 - a form ID of the save to the one it has now
		std::byte                                reconstructForms[0x80];      // 1A8 - BGSReconstructFormsInAllFilesMap
		std::byte                                queuedSubBuffers[0x90];      // 228 - BGSSaveLoadQueuedSubBufferMap
		BGSSaveLoadFormIDMap                     formIDMap;                   // 2B8
		BSTArray<char*>                          history;                     // 320 - notes, one a save or load
		BSTArray<BGSLoadFormData*>               formData;                    // 338
		BGSSaveLoadChangesMap*                   changesMap;                  // 350
		BGSSaveLoadChangesMap*                   oldChangesMap;               // 358
		std::uint32_t                            globalFlags;                 // 360
		std::uint8_t                             currentMinorVersion;         // 364 - of the save being loaded, FF for none
		BSFixedString                            savedGameVersion;            // 368 - 1.11.x has one more byte behind it
	};
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
	static_assert(offsetof(BGSSaveLoadGame, formIDMap) == 0x488);
#else
	static_assert(offsetof(BGSSaveLoadGame, formIDMap) == 0x2B8);
#endif

	// The statistics a save carries. FalloutVRESL hooks BuildStatsMap.
	class BGSSaveLoadStatsMap
	{
	public:
		static constexpr REL::RelocationID BuildStatsMapID{ 830509, 2228213 };  // VR: checked
	};

	// What the game reads from a save's file name (the player, the save's number, the playtime), not from the file.
	class SavefileMetadata
	{
	public:
		void FillDataFromFileName(const char* a_saveName)
		{
			using func_t = decltype(&SavefileMetadata::FillDataFromFileName);
			static REL::Relocation<func_t> func{ REL::RelocationID(116131, 2228156) };  // VR: tested
			return func(this, a_saveName);
		}

		// members
		char               fileNameA[260];     // 000
		REX::W32::FILETIME creationTimeStamp;  // 104
		std::uint64_t      playerLevel;        // 110
		std::uint32_t      filenameVersion;    // 118
		std::uint32_t      saveGameNumber;     // 11C
		std::uint64_t      playerID;           // 120
		BSStringT<char>    playerName;         // 128
		BSStringT<char>    playerLocID;        // 138
		BSStringT<char>    playTime;           // 148
		bool               isValid;            // 158
		bool               hasSaveNumber;      // 159
		bool               needsSync;          // 15A
		bool               modded;             // 15B
		bool               survival;           // 15C
	};
	static_assert(sizeof(SavefileMetadata) == 0x160);

	class BGSSaveLoadFile;
	class BSEventFlag;
	class BSSaveDataSystemUtilityFile;

	struct BGSNumericIDIndex
	{
	public:
		~BGSNumericIDIndex() noexcept {}  // intentional

		enum class Flags : std::uint8_t
		{
			kDefault = 1u << 6,  // idx 0x00
			kCreated = 1u << 7,  // idx 0xFF
		};

		[[nodiscard]] bool IsCreated() const noexcept { return flags.all(Flags::kCreated); }
		[[nodiscard]] bool IsDefault() const noexcept { return flags.all(Flags::kDefault); }

		// The form ID. One that is neither of the base game nor created is looked up in the save's table.
		[[nodiscard]] std::uint32_t GetNumericID() const
		{
			using func_t = decltype(&BGSNumericIDIndex::GetNumericID);
			static REL::Relocation<func_t> func{ REL::RelocationID(915982, 2228199) };  // VR: verified
			return func(this);
		}

		// Puts an ID of another plugin into the save's table.
		void SetNumericID(std::uint32_t a_formID)
		{
			using func_t = decltype(&BGSNumericIDIndex::SetNumericID);
			static REL::Relocation<func_t> func{ REL::RelocationID(1527703, 2228200) };  // VR: verified
			return func(this, a_formID);
		}

		// members
		union
		{
			struct
			{
				union
				{
					std::uint8_t                      data1;
					REX::EnumSet<Flags, std::uint8_t> flags;
				};                   // 0
				std::uint8_t data2;  // 1
				std::uint8_t data3;  // 2
			};
			std::uint8_t data[3]{ 0 };
		};  // 0
	};
	static_assert(sizeof(BGSNumericIDIndex) == 0x3);

	// A save in the game's list of saves (BGSSaveLoadManager::saveGameList), the Load menu's rows. It is reached through
	// the list's pointers, never made.
	class BGSSaveLoadFileEntry
	{
	public:
		// Deletes the save as the Load menu's Delete does: BGSSaveLoadManager::DeleteSaveFile, then
		// BGSSaveLoadManager::RemoveSaveGame, which takes this entry out of the list, so the entry is not used after.
		void DeleteGame()
		{
			using func_t = decltype(&BGSSaveLoadFileEntry::DeleteGame);
			static REL::Relocation<func_t> func{ REL::RelocationID(91575, 2227855) };  // VR: tested
			return func(this);
		}

		// Reads the save's header (player, location, level, screenshot size) once; a save it can't open is marked
		// corrupt. The Load menu does this for the rows it shows.
		void LoadData()
		{
			using func_t = decltype(&BGSSaveLoadFileEntry::LoadData);
			static REL::Relocation<func_t> func{ REL::RelocationID(1100644, 2227871) };  // VR: verified
			return func(this);
		}

		// members
		char*              fileName;          // 00 the save's file name, no folder; ".fos" may be left off
		char*              playerName;        // 08
		char*              playerTitle;       // 10
		char*              location;          // 18
		char*              playTime;          // 20
		char*              raceName;          // 28
		std::int32_t       version;           // 30
		std::uint32_t      saveGameNumber;    // 34
		std::uint32_t      playerLevel;       // 38
		float              levelProgress;     // 3C
		float              levelThreshold;    // 40
		std::uint32_t      screenshotWidth;   // 44
		std::uint32_t      screenshotHeight;  // 48
		std::uint32_t      screenshotOffset;  // 4C
		REX::W32::FILETIME fileTime;          // 50
		REX::W32::FILETIME saveTime;          // 58
		std::int32_t       deviceID;          // 60 ignored on PC
		bool               loaded;            // 64 the header is read
		bool               corrupt;           // 65
		bool               needsSync;         // 66
	};
	static_assert(sizeof(BGSSaveLoadFileEntry) == 0x68);

	class alignas(0x80) BGSSaveLoadThread :
		public BSThread  // 00
	{
	public:
		struct AsyncRequest
		{
		public:
			using TaskFinishedCallback_t = void (*)(bool);

			// members
			std::uint32_t          taskTypeID;            // 00
			BGSSaveLoadFile*       savefile;              // 08
			TaskFinishedCallback_t taskFinishedCallback;  // 10
			BSFixedString          previousSaveToDelete;  // 18
		};
		static_assert(sizeof(AsyncRequest) == 0x20);

		virtual ~BGSSaveLoadThread();  // 00

		// members
		bool        running;   // 50
		bool        busy;      // 51
		BSEventFlag haveTask;  // 58
							   // BSTCommonStaticMessageQueue<AsyncRequest, 8> asyncSaveLoadOperationQueue;  // 80
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
		std::byte pad80[0x580 - 0x80];
#else
		std::byte pad80[0x780 - 0x80];
#endif
	};
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
	static_assert(sizeof(BGSSaveLoadThread) == 0x580);
#else
	static_assert(sizeof(BGSSaveLoadThread) == 0x780);
#endif

	class BSSaveDataSystemUtilityImage
	{
	public:
		// members
		std::uint32_t size;    // 00
		std::uint32_t width;   // 04
		std::uint32_t height;  // 08
		char*         buffer;  // 10
	};
	static_assert(sizeof(BSSaveDataSystemUtilityImage) == 0x18);

	class BGSSaveLoadManager :
		public BSTEventSink<SPECIALMenuEvent::NameChangedEvent>  // 00
	{
	public:
		using SaveCompleteCallback_t = void (*)(BSSaveDataSystemUtility::RESULT, BSSaveDataSystemUtilityFile**);
		using LoadCompleteCallback_t = void (*)(BSSaveDataSystemUtility::RESULT, BSSaveDataSystemUtilityFile**);

		enum class QUEUED_TASK : std::int32_t
		{
			kAutoSave = 0x1,
			kForceSave = 0x2,
			kLoadMostRecentSave = 0x4,
			kQuickSave = 0x8,
			kQuickLoad = 0x10,
			kQuickNewSave = 0x20,
			kLoadGame = 0x40,
			kSysUtilLoadGame = 0x80,
			kMissingContentLoad = 0x100,
			kAutoSaveCommit = 0x200,
			kQuickSaveCommit = 0x400,
			kCaptureFaceGen = 0x800,
			kBuildSaveGameList = 0x1000,
			kRefreshScreenshot = 0x2000,
			kSaveAndQuit = 0x4000,
			kConfirmModsLoad = 0x8000,
			kSaveAndQuitToDesktop = 0x10000,
		};

		// what a save file is opened for
		enum class SAVEFILE_TYPE : std::int32_t
		{
			kScreenshot = 0,
			kLoad = 1,
			kSave = 2
		};

		// the kind of save, which names its file: "Save", "Autosave", "Quicksave", "Exitsave"
		enum class SAVEFILE_CATEGORY : std::int32_t
		{
			kUser = 0,
			kAuto = 1,
			kQuick = 2,
			kExit = 3
		};

		virtual ~BGSSaveLoadManager();  // 00

		// override (BSTEventSink)
		BSEventNotifyControl ProcessEvent(const SPECIALMenuEvent::NameChangedEvent& a_event, BSTEventSource<SPECIALMenuEvent::NameChangedEvent>* a_source) override;  // 01

		[[nodiscard]] static BGSSaveLoadManager* GetSingleton()
		{
			static REL::Relocation<BGSSaveLoadManager**> singleton{ REL::RelocationID(1247320, 2697802) };
			return *singleton;
		}

		void QueueSaveLoadTask(QUEUED_TASK a_task)
		{
			using func_t = decltype(&BGSSaveLoadManager::QueueSaveLoadTask);
			static REL::Relocation<func_t> func{ REL::RelocationID(1487308, 2228080) };
			return func(this, a_task);
		}

		// Builds saveGameList: the saves of the player with this ID (the Load menu's choice), or of all players.
		/**
		 * The save format's major version, which the game writes into each save.
		 */
		[[nodiscard]] static std::uint32_t GetMajorVersion()
		{
			using func_t = decltype(&BGSSaveLoadManager::GetMajorVersion);
			static REL::Relocation<func_t> func{ REL::RelocationID(479357, 2228050) };  // VR: checked
			return func();
		}

		/**
		 * The save format's minor version, which the game writes into each save.
		 */
		[[nodiscard]] static std::uint32_t GetMinorVersion()
		{
			using func_t = decltype(&BGSSaveLoadManager::GetMinorVersion);
			static REL::Relocation<func_t> func{ REL::RelocationID(918120, 2228051) };  // VR: checked
			return func();
		}

		/**
		 * Writes a line of the game's and the save format's versions into a_buffer (a_size bytes).
		 */
		void GetVersionInfo(char* a_buffer, std::uint32_t a_size)
		{
			using func_t = decltype(&BGSSaveLoadManager::GetVersionInfo);
			static REL::Relocation<func_t> func{ REL::VariantID(1356646, 2228052, 0xD38160) };  // VR: tested
			return func(this, a_buffer, a_size);
		}

		/**
		 * True when the save folder holds a save.
		 */
		[[nodiscard]] static bool HasSaveGames()
		{
			using func_t = decltype(&BGSSaveLoadManager::HasSaveGames);
			static REL::Relocation<func_t> func{ REL::RelocationID(1433156, 2228055) };  // VR: checked
			return func();
		}

		/**
		 * True when the game can load a save now (no load running, not in a menu that forbids it).
		 */
		[[nodiscard]] bool IsLoadingAllowed()
		{
			using func_t = decltype(&BGSSaveLoadManager::IsLoadingAllowed);
			static REL::Relocation<func_t> func{ REL::RelocationID(361558, 2228047) };  // VR: checked
			return func(this);
		}

		/**
		 * True when the game can save now: savingAllowed is set and the player is in a state that may save
		 * (not in combat, not falling, not in dialogue...).
		 */
		[[nodiscard]] bool IsSavingAllowed()
		{
			using func_t = decltype(&BGSSaveLoadManager::IsSavingAllowed);
			static REL::Relocation<func_t> func{ REL::RelocationID(735045, 2228045) };  // VR: checked
			return func(this);
		}

		void BuildSaveGameList(std::uint64_t a_playerID)
		{
			using func_t = decltype(&BGSSaveLoadManager::BuildSaveGameList);
			static REL::Relocation<func_t> func{ REL::RelocationID(1342984, 2228053) };  // VR: tested
			return func(this, a_playerID);
		}

		// Writes the saves folder (My Games' folder and sLocalSavePath) into a_directoryPath, which holds 260 chars,
		// and makes the folder where it is missing.
		void GetSaveDirectoryPath(char* a_directoryPath)
		{
			using func_t = decltype(&BGSSaveLoadManager::GetSaveDirectoryPath);
			static REL::Relocation<func_t> func{ REL::VariantID(1569549, 2228028, 0xD36190) };  // VR: tested
			return func(this, a_directoryPath);
		}

		// Deletes <the saves folder>\<a_fileName>.fos (".fos" added where the name lacks it) and forgets it as the most
		// recent save; F4SE hooks it to delete the co-save as well. a_deviceID is ignored on PC. a_skipSaveDataCheck false
		// checks again whether any save is left (hasSaveData), as the game's callers do. The list of saves keeps its entry:
		// BGSSaveLoadFileEntry::DeleteGame, where the list has the save, takes it out too. On VR the list is built as the
		// Load menu opens and freed as it closes (DeleteSaveGameList), so with no menu open there is no entry to remove.
		void DeleteSaveFile(const char* a_fileName, std::int32_t a_deviceID = 0, bool a_skipSaveDataCheck = false)
		{
			using func_t = decltype(&BGSSaveLoadManager::DeleteSaveFile);
			static REL::Relocation<func_t> func{ REL::RelocationID(809711, 2228033) };  // VR: tested
			return func(this, a_fileName, a_deviceID, a_skipSaveDataCheck);
		}

		/**
		 * Builds the save list for a_playerID (BuildSaveGameList), so saveGameCount and the save numbers are counted,
		 * then frees the list again. No caller in the game.
		 */
		void CalculateSaveGameNumbers(std::uint64_t a_playerID)
		{
			using func_t = decltype(&BGSSaveLoadManager::CalculateSaveGameNumbers);
			static REL::Relocation<func_t> func{ REL::VariantID(117073, 2718126, 0xD38950) };  // VR: tested
			return func(this, a_playerID);
		}

		/**
		 * Always true on PC (`mov al, 1`); its one caller passes -1.
		 */
		[[nodiscard]] bool CanSave(std::int32_t a_unk) const
		{
			using func_t = decltype(&BGSSaveLoadManager::CanSave);
			static REL::Relocation<func_t> func{ REL::RelocationID(1505554, 2228046) };  // VR: verified
			return func(this, a_unk);
		}

		/**
		 * Converts each XBoxSaves\*.fos (relative to the process's current folder, the game's) into the saves folder (My
		 * Games plus sLocalSavePath), overwriting a save of the same name: it skips a 0xD000-byte header and copies chunks
		 * of 0xA9000 then 0xAA000 bytes, skipping the 0x4000 / 0x2000 gap after each; a file of any other layout never
		 * ends its loop (the game hangs). BuildSaveGameList runs it first; calling it touches the user's save files.
		 */
		void ConvertSaveGames()
		{
			using func_t = decltype(&BGSSaveLoadManager::ConvertSaveGames);
			static REL::Relocation<func_t> func{ REL::RelocationID(1318566, 2228049) };  // VR: tested
			return func(this);
		}

		/**
		 * Whether more than fAutosaveEveryXMins:SaveGame minutes (times 60000) of the tick count passed since lastSaveTime.
		 */
		[[nodiscard]] bool IsAutosaveTimerUp() const
		{
			using func_t = decltype(&BGSSaveLoadManager::IsAutosaveTimerUp);
			static REL::Relocation<func_t> func{ REL::VariantID(707655, 2228048, 0xD37D00) };  // VR: tested
			return func(this);
		}

		/**
		 * Makes an autosave on the calling thread, or shows the message that saving isn't possible now. QueueSaveLoadTask with
		 * kAutoSave is the safe way: it has the game make the save at its own time.
		 */
		void Autosave()
		{
			using func_t = decltype(&BGSSaveLoadManager::Autosave);
			static REL::Relocation<func_t> func{ REL::VariantID(1280471, 2228043, 0xD379A0) };  // VR: tested
			return func(this);
		}

		/**
		 * Saves the game as a_name (no folder), or under a name of its own when null. On the main thread it is written before this
		 * returns; from another one FO4VR queues it and gives false. False too when saving isn't allowed or the write failed.
		 * a_userSave: false marks it as one of the game's own (quick, auto and exit saves). Leave the device and the options as
		 * they are.
		 */
		bool SaveGame(const char* a_name, std::int32_t a_deviceID = -1, std::uint32_t a_options = 0, bool a_userSave = true)
		{
			if (REL::Module::IsVR()) {
				struct Callback  // the function to call after a queued save, by address; an empty one here
				{
					std::uint64_t data[4];
				};
				using func_t = bool (*)(BGSSaveLoadManager*, const char*, std::int32_t, std::uint32_t, bool, Callback*);
				static REL::Relocation<func_t> func{ REL::VariantID(954817, 2228036, 0xD36910) };  // VR: verified
				Callback                       none{};
				return func(this, a_name, a_deviceID, a_options, a_userSave, &none);
			}
			using func_t = decltype(&BGSSaveLoadManager::SaveGame);
			static REL::Relocation<func_t> func{ REL::VariantID(954817, 2228036, 0xD36910) };  // VR: verified
			return func(this, a_name, a_deviceID, a_options, a_userSave);
		}

		/**
		 * Loads a save by its file name and returns once the game is in it, with the window's messages handled meanwhile. Main thread
		 * only; QueueSaveLoadTask and queuedEntryToLoad have the game do it at its own time.
		 */
		bool LoadGame(const char* a_name, std::int32_t a_deviceID, std::uint32_t a_options, bool a_unk4, bool a_unk5)
		{
			using func_t = decltype(&BGSSaveLoadManager::LoadGame);
			static REL::Relocation<func_t> func{ REL::RelocationID(1257922, 2228039) };  // VR: checked
			return func(this, a_name, a_deviceID, a_options, a_unk4, a_unk5);
		}

		/**
		 * LoadGame for mostRecentSaveGame; false when there is none.
		 */
		bool LoadMostRecentSave()
		{
			using func_t = decltype(&BGSSaveLoadManager::LoadMostRecentSave);
			static REL::Relocation<func_t> func{ REL::VariantID(1427091, 2228073, 0xD39860) };  // VR: checked
			return func(this);
		}

		/**
		 * Makes a quicksave on the calling thread, or shows the message that saving isn't possible now. QueueSaveLoadTask with
		 * kQuickSave is the safe way: it has the game make the save at its own time.
		 */
		void QuickSave()
		{
			using func_t = decltype(&BGSSaveLoadManager::QuickSave);
			static REL::Relocation<func_t> func{ REL::VariantID(1055666, 2228041, 0xD37690) };  // VR: checked
			return func(this);
		}

		/**
		 * Takes the picture the next save gets, from the frame that is on the screen.
		 */
		void BufferScreenShot()
		{
			using func_t = decltype(&BGSSaveLoadManager::BufferScreenShot);
			static REL::Relocation<func_t> func{ REL::VariantID(1234898, 2228079, 0xD3A820) };  // VR: checked
			return func(this);
		}

		/**
		 * What the game does before it loads: it empties the Pip-Boy's data, the task queue and the model queue, stops the scripts and
		 * the sounds and closes the menus. A hook target: every load comes through here.
		 */
		void PrepareForLoad()
		{
			using func_t = decltype(&BGSSaveLoadManager::PrepareForLoad);
			static REL::Relocation<func_t> func{ REL::VariantID(257955, 2228096, 0xD3B760) };  // VR: checked
			return func(this);
		}

		// members
		BSTArray<BGSSaveLoadFileEntry*>          saveGameList;                  // 008
		bool                                     isSaveListBuilt;               // 020
		std::uint32_t                            saveGameCount;                 // 024
		std::uint32_t                            currentSaveGameNumber;         // 028
		std::uint64_t                            saveGameListBuildID;           // 030
		std::int32_t                             currentAutoSaveNumber;         // 038
		bool                                     simulatedMode;                 // 03C
		bool                                     autosaveDisabledForDiskspace;  // 03D
		std::uint32_t                            queuedTasks;                   // 040
		std::uint32_t                            saveOperationDelayCounter;     // 044
		BGSSaveLoadFileEntry*                    queuedEntryToLoad;             // 048
		std::uint64_t                            lastSaveTime;                  // 050
		bool                                     savingAllowed;                 // 058
		char*                                    mostRecentSaveGame;            // 060
		std::int32_t                             mostRecentSaveGameDeviceID;    // 068
		BSTHashMap<std::uint64_t, BSFixedString> playerIDNameMap;               // 070
		BSTHashMap<BSFixedString, BSFixedString> editorIdLocationMap;           // 0A0
		std::uint64_t                            currentPlayerID;               // 0D0
		std::uint64_t                            displayPlayerID;               // 0D8
		BSFixedString                            savefileNameToDelete;          // 0E0
		BSTHashMap<std::uint32_t, BSFixedString> autosaveFileNames;             // 0E8
		BSFixedString                            quicksaveFileName;             // 118
		BSFixedString                            exitsaveFileName;              // 120
		bool                                     hasSaveData;                   // 128
		BGSSaveLoadFile*                         saveLoadFile;                  // 130
		bool                                     returnedFromSysUtil;           // 138
		bool                                     sysUtilLoadDataComplete;       // 139
		SaveCompleteCallback_t                   sysUtilSaveCompleteCallback;   // 140
		LoadCompleteCallback_t                   sysUtilLoadCompleteCallback;   // 148
		BSSaveDataSystemUtilityImage             saveDataCreateImage;           // 150
		BSSaveDataSystemUtilityImage             saveDataBackgroundImage;       // 168
		BSSaveDataSystemUtilityImage             saveDataIconEncodedImage;      // 180
		NiPointer<NiTexture>                     screenshot[1];                 // 198
		BGSSaveLoadThread                        saveLoadTasksThread;           // 200
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
		// a load asked for on another thread than the main one: its arguments wait here for the main thread
		BSStringT<char>               queuedLoadFileName;   // 780
		std::uint32_t                 unk790;               // 790
		std::uint32_t                 unk794;               // 794
		bool                          unk798;               // 798
		std::byte                     pad799[0x7];          // 799
		std::byte                     unk7A0[0x20];         // 7A0 - the function to call after it
		BSSpinLock                    queuedLoadLock;       // 7C0
		bool                          queuedLoadIsWaiting;  // 7C8
		BSTAtomicValue<std::uint32_t> unk7CC;               // 7CC
#endif
	};
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
	static_assert(sizeof(BGSSaveLoadManager) == 0x800);
	static_assert(offsetof(BGSSaveLoadManager, queuedLoadLock) == 0x7C0);
#else
	static_assert(sizeof(BGSSaveLoadManager) == 0x980);  // 1.11.x has 0x80 more behind saveLoadTasksThread
#endif

	namespace BGSSaveLoadUtilities
	{
		/**
		 * Compresses a form's save data with zlib, as the save does for each changed form: the compressed size, or 0 when it is
		 * under 32 bytes or doesn't get smaller, for which the save keeps it as it is. A mod may replace it with a faster deflate.
		 */
		[[nodiscard]] inline std::uint32_t CompressBuffer(const void* a_source, std::uint32_t a_sourceSize, void* a_dest, std::uint32_t a_destSize)
		{
			using func_t = decltype(&CompressBuffer);
			static REL::Relocation<func_t> func{ REL::RelocationID(104318, 2228204) };  // VR: tested
			return func(a_source, a_sourceSize, a_dest, a_destSize);
		}
	}

	/**
	 * The parts of a save that belong to no form: weather, statistics, Papyrus and the like. Its fields are not
	 * mapped.
	 */
	class BGSSaveLoadGlobalData
	{
	public:
		/**
		 * Reads a number of pieces of global data out of a save, each by its type.
		 */
		static void LoadGlobalData(BGSSaveLoadFile* a_file, std::uint32_t a_count)
		{
			using func_t = decltype(&BGSSaveLoadGlobalData::LoadGlobalData);
			static REL::Relocation<func_t> func{ REL::VariantID(52259, 2227955, 0xD2E180) };  // VR: checked
			return func(a_file, a_count);
		}
	};

	/**
	 * Notes about what a load has done, for the engine's log.
	 */
	class BGSSaveLoadHistory
	{
	public:
		/**
		 * Adds a formatted note to the history.
		 */
		void AddNoteVarArgs(const char* a_note, std::va_list a_args)
		{
			using func_t = decltype(&BGSSaveLoadHistory::AddNoteVarArgs);
			static REL::Relocation<func_t> func{ REL::VariantID(1255812, 2227989, 0xD332D0) };  // VR: checked
			return func(this, a_note, a_args);
		}

		// members
		BSTArray<char*> notes;  // 00
	};

	/**
	 * The first data of a form a save made: what the game needs to make the form again.
	 */
	class BGSSaveLoadInitialData
	{
	public:
		/**
		 * Writes a form's first data into a save, which a load reads before the form itself. a_changes is the form's
		 * change flags. The result is the kind of the data, 0 for none.
		 */
		[[nodiscard]] static std::uint32_t SaveInitialData(BGSSaveFormBuffer* a_buffer, TESForm* a_form, std::uint32_t a_changes)
		{
			using func_t = decltype(&BGSSaveLoadInitialData::SaveInitialData);
			static REL::Relocation<func_t> func{ REL::RelocationID(662910, 2228015) };  // VR: checked
			return func(a_buffer, a_form, a_changes);
		}
	};

	/**
	 * Writes a formatted warning to the load's history: something in a save doesn't fit.
	 */
	template <class... Args>
	inline void SaveGameWarning(const char* a_format, Args... a_args)
	{
		using func_t = void (*)(const char*, ...);
		static REL::Relocation<func_t> func{ REL::RelocationID(415396, 2227826) };  // VR: checked
		return func(a_format, a_args...);
	}
}
