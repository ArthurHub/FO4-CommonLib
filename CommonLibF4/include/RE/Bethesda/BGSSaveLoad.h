#pragma once

#include "RE/Bethesda/Atomic.h"
#include "RE/Bethesda/BSFixedString.h"
#include "RE/Bethesda/BSLock.h"
#include "RE/Bethesda/BSStringT.h"
#include "RE/Bethesda/BSTHashMap.h"
#include "RE/Bethesda/BSThread.h"
#include "RE/Bethesda/Events.h"

namespace RE
{
	namespace BSSaveDataSystemUtility
	{
		enum class RESULT;
	}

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
			static REL::Relocation<func_t> func{ REL::RelocationID(915982, 2228199) };  // VR: tested
			return func(this);
		}

		// Puts an ID of another plugin into the save's table.
		void SetNumericID(std::uint32_t a_formID)
		{
			using func_t = decltype(&BGSNumericIDIndex::SetNumericID);
			static REL::Relocation<func_t> func{ REL::RelocationID(1527703, 2228200) };  // VR: tested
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

	// A save in the game's list of saves (BGSSaveLoadManager::saveGameList), the Load menu's rows. Only its first members
	// are known, so it is reached through the list's pointers, never made.
	class BGSSaveLoadFileEntry
	{
	public:
		// Deletes the save as the Load menu's Delete does: BGSSaveLoadManager::DeleteSaveFile, then
		// BGSSaveLoadManager::RemoveSaveGame, which takes this entry out of the list, so the entry is not used after.
		// 1.10.984 and later first check that the file can go and return whether it did; that result is not kept here,
		// so a caller checks the file.
		void DeleteGame()
		{
			using func_t = decltype(&BGSSaveLoadFileEntry::DeleteGame);
			static REL::Relocation<func_t> func{ REL::RelocationID(91575, 2227853) };  // VR: checked
			return func(this);
		}

		// members
		char*        fileName;            // 00 the save's file name, no folder; ".fos" may be left off
		std::byte    pad08[0x60 - 0x08];  // 08
		std::int32_t deviceID;            // 60 ignored on PC
	};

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
		std::byte                     unk7A0[0x20];         // 7A0 - the function to call after it
		BSSpinLock                    queuedLoadLock;       // 7C0
		bool                          queuedLoadIsWaiting;  // 7C8
		BSTAtomicValue<std::uint32_t> unk7CC;               // 7CC
#endif
	};
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
	static_assert(sizeof(BGSSaveLoadManager) == 0x800);
#else
	static_assert(sizeof(BGSSaveLoadManager) == 0x980);  // 1.11.x has 0x80 more behind saveLoadTasksThread
#endif
}
