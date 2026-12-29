#pragma once

#include "RE/Bethesda/BGSStoryEventManager.h"
#include "RE/Bethesda/BSFixedString.h"
#include "RE/Bethesda/BSLock.h"
#include "RE/Bethesda/BSPathing.h"
#include "RE/Bethesda/BSPointerHandle.h"
#include "RE/Bethesda/BSStringT.h"
#include "RE/Bethesda/BSTArray.h"
#include "RE/Bethesda/BSTEvent.h"
#include "RE/Bethesda/BSTHashMap.h"
#include "RE/Bethesda/BSTSmallIndexScatterTable.h"
#include "RE/Bethesda/BSTTuple.h"
#include "RE/Bethesda/FormComponents.h"
#include "RE/Bethesda/TESCondition.h"
#include "RE/Bethesda/TESForms.h"
#include "RE/NetImmerse/NiSmartPointer.h"

namespace RE
{
	class BGSLocAlias;

	class BGSRefCollectionAlias;

	class Actor;
	class BGSBaseAlias;
	class BGSKeyword;
	class BGSRefAlias;
	class BGSRegisteredStoryEvent;
	class BGSStoryEvent;
	class BGSStoryManagerTreeForm;
	class PeriodicUpdateTimer;
	class BGSStoryManagerQuestNode;
	class QueuedPromoteQuestTask;
	class TESFile;
	class TESQuest;

	struct TESQuestStageItemDoneEvent;

	class __declspec(novtable) BGSStoryManagerTreeVisitor
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSStoryManagerTreeVisitor };
		static constexpr auto VTABLE{ VTABLE::BGSStoryManagerTreeVisitor };

		enum class VisitControl;

		virtual ~BGSStoryManagerTreeVisitor();  // 00

		virtual VisitControl VisitBranchNode(BGSStoryManagerBranchNode& a_node) = 0;                 // 01
		virtual VisitControl VisitQuestNode(BGSStoryManagerQuestNode& a_node, bool a_canReset) = 0;  // 02
		virtual VisitControl VisitQuest(TESQuest& a_quest) = 0;                                      // 03
		virtual void         Revert() = 0;                                                           // 04

		// members
		PeriodicUpdateTimer*               timer;               // 08
		std::int32_t                       currentCursorDepth;  // 10
		BGSStoryManagerQuestNode*          lastQuestParent;     // 18
		BSTArray<BGSStoryManagerTreeForm*> cursorAncestry;      // 20
		std::uint32_t                      queryID;             // 38
	};
	static_assert(sizeof(BGSStoryManagerTreeVisitor) == 0x40);

	class __declspec(novtable) BGSStoryManagerTreeForm :
		public TESForm  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSStoryManagerTreeForm };
		static constexpr auto VTABLE{ VTABLE::BGSStoryManagerTreeForm };
		static constexpr auto FORM_ID{ ENUM_FORM_ID::kNONE };

		// add
		virtual std::uint32_t                            QChildCount() const { return 0; }                                           // 4A
		virtual BGSStoryManagerTreeForm*                 GetChild([[maybe_unused]] std::uint32_t a_index) const { return nullptr; }  // 4B
		virtual TESCondition*                            QConditions() = 0;                                                          // 4C
		virtual BGSStoryManagerTreeVisitor::VisitControl AcceptVisitor(BGSStoryManagerTreeVisitor& a_visitor) = 0;                   // 4D

		// members
		std::uint32_t lastVisitorID;  // 20
	};
	static_assert(sizeof(BGSStoryManagerTreeForm) == 0x28);

	// QUEST_DATA::flags
	enum class QuestFlag : std::uint16_t
	{
		kEnabled = 0x1,  // running; the console's stopquest clears it
		kCompleted = 0x2,
		kAddIdleToHello = 0x4,
		kAllowRepeatStages = 0x8,
		kStartsEnabled = 0x10,
		kDisplayedInHUD = 0x20,
		kFailed = 0x40,
		kStageWait = 0x80,
		kRunOnce = 0x100,
		kExcludedFromExport = 0x200,
		kWarnOnAliasFillFailure = 0x400,
		kActive = 0x800,
		kRepeatsConditions = 0x1000,
		kKeepInstance = 0x2000,
		kWantDormant = 0x4000,
		kHasDialogueData = 0x8000,

		// The flags a save doesn't carry: loading a quest keeps these and takes the others from the save.
		kNonSaveFlags = 0x970C
	};

	// QUEST_DATA::questType, the Pip-Boy's quest groups
	enum class QUEST_TYPE : std::int8_t
	{
		kNone = 0x0,
		kMainquest = 0x1,
		kBrotherhood = 0x2,
		kInstitute = 0x3,
		kMinutemen = 0x4,
		kRailroad = 0x5,
		kMiscellaneous = 0x6,
		kSidequests = 0x7,
		kDLC01 = 0x8,
		kDLC02 = 0x9,
		kDLC03 = 0xA
	};

	struct QUEST_DATA
	{
	public:
		// members
		float         questDelayTime;  // 00
		std::uint16_t flags;           // 04 QuestFlag
		std::int8_t   priority;        // 06
		std::int8_t   questType;       // 07 QUEST_TYPE
	};
	static_assert(sizeof(QUEST_DATA) == 0x8);

	// A stage's index and flags (QSDT), its stage's at 0x18.
	struct QUEST_STAGE_DATA
	{
	public:
		enum class Flag : std::uint8_t
		{
			kDone = 0x1,
			kStartUp = 0x2,
			kShutDown = 0x4,
			kKeepInstance = 0x8
		};
		using Flags = Flag;

		// members
		std::uint16_t index;  // 00
		std::uint8_t  flags;  // 02 Flag
	};
	static_assert(sizeof(QUEST_STAGE_DATA) == 0x4);

	class TESQuestStage;

	// An item of a stage (a log entry and its fragment). Only its first members are known, so it is reached through its
	// stage, never made.
	class TESQuestStageItem
	{
	public:
		/**
		 * The log entry of the item, read from the quest's plugin; empty without one. It stays valid until the next call for
		 * another item. For the main thread.
		 */
		[[nodiscard]] const char* GetLogEntry(TESQuest* a_quest)
		{
			using func_t = decltype(&TESQuestStageItem::GetLogEntry);
			static REL::Relocation<func_t> func{ REL::RelocationID(344567, 2208069) };  // VR: tested
			return func(this, a_quest);
		}

		/**
		 * Does what the stage's log entry says once the stage is set: completes or fails the quest, shows the entry,
		 * and tells the scripts. Its conditions aren't asked when a_alwaysPass is set.
		 */
		void Resolve(bool a_alwaysPass)
		{
			using func_t = decltype(&TESQuestStageItem::Resolve);
			static REL::Relocation<func_t> func{ REL::RelocationID(835423, 2208070) };  // VR: tested
			return func(this, a_alwaysPass);
		}

		// members
		TESCondition         conditions;   // 00
		TESQuest*            nextQuest;    // 08
		BGSLocalizedStringDL logEntry;     // 10
		std::uint8_t         flags;        // 14
		std::uint8_t         index;        // 15 GetStageItem's key, what GetJournalTextForStageItem takes
		bool                 hasLogEntry;  // 16 GetJournalTextForStageItem reads the log entry only where it is set
		TESQuest*            ownerQuest;   // 18
		TESQuestStage*       owningStage;  // 20
	};
	static_assert(sizeof(TESQuestStageItem) == 0x28);
	static_assert(offsetof(TESQuestStageItem, ownerQuest) == 0x18);

	// A quest's stage (TESQuest::stages). Only its first members are known, so it is reached through its quest, never made.
	class TESQuestStage
	{
	public:
		[[nodiscard]] bool IsDone() const noexcept { return (data.flags & static_cast<std::uint8_t>(QUEST_STAGE_DATA::Flag::kDone)) != 0; }

		/**
		 * Whether one of the stage's items has a log entry (TESQuestStageItem::hasLogEntry).
		 */
		[[nodiscard]] bool HasJournalEntry() const
		{
			using func_t = decltype(&TESQuestStage::HasJournalEntry);
			static REL::Relocation<func_t> func{ REL::RelocationID(1263502, 2208062) };  // VR: tested
			return func(this);
		}

		// members
		BSTArray<TESQuestStageItem*> items;  // 00
		QUEST_STAGE_DATA             data;   // 18
	};
	static_assert(sizeof(TESQuestStage) == 0x20);

	// An objective's state (BGSQuestObjective::state): Dormant until the quest shows it.
	enum class QUEST_OBJECTIVE_STATE : std::int32_t
	{
		kDormant = 0x0,
		kDisplayed = 0x1,
		kCompleted = 0x2,
		kCompletedDisplayed = 0x3,
		kFailed = 0x4,
		kFailedDisplayed = 0x5
	};

	// Where a quest's objective points the compass (QSTA): an alias's reference, filled into target as the game updates
	// the player's quest targets.
	class TESQuestTarget
	{
	public:
		class REF_DATA
		{
		public:
			// The reference the target points to, as the console's movetoqt reads it, which passes true; a null handle
			// where there is none. With a_arg, a deleted reference's container stands for it, when it has one.
			ObjectRefHandle* GetReference(ObjectRefHandle* a_result, bool a_arg)
			{
				using func_t = decltype(&REF_DATA::GetReference);
				static REL::Relocation<func_t> func{ REL::RelocationID(1237673, 2208083) };  // VR: tested
				return func(this, a_result, a_arg);
			}

			// members
			std::byte                                   teleportPath[0x50];  // 00 TeleportPath
			ObjectRefHandle                             reference;           // 50
			BSTSmartPointer<BSActorPathingMessageQueue> pathMessageQueue;    // 58 the answer of the path being built to it, null when none is
		};

		// members
		std::uint8_t        flags;        // 00
		TESCondition        conditions;   // 08
		std::uint32_t       targetAlias;  // 10
		BGSKeyword*         keyword;      // 18
		BSTArray<REF_DATA*> target;       // 20 movetoqt reads the first
	};
	static_assert(sizeof(TESQuestTarget) == 0x38);

	// The targets the compass shows for one quest (PlayerCharacter::GetQuestTargetArray).
	class QuestTargetArray :
		public BSTArray<TESQuestTarget*>  // 00
	{
	public:
		// members
		std::uint64_t nextRepath;  // 18
	};
	static_assert(sizeof(QuestTargetArray) == 0x20);

	class BGSQuestObjective
	{
	public:
		// Sets the state as the console's setobjectivecompleted and setobjectivedisplayed do. The game does nothing
		// unless the owner quest is enabled or waits on a stage (QuestFlag::kStageWait).
		void SetState(QUEST_OBJECTIVE_STATE a_state)
		{
			using func_t = decltype(&BGSQuestObjective::SetState);
			static REL::Relocation<func_t> func{ REL::RelocationID(140278, 2206662) };  // VR: tested
			return func(this, a_state);
		}

		// members
		BGSLocalizedString displayText;  // 00 with its aliases' tokens: BGSQuestInstanceText::ParseString fills them in
		TESQuest*          ownerQuest;   // 08
		TESQuestTarget**   targets;      // 10
		std::uint32_t      numTargets;   // 18
		std::uint16_t      index;        // 1C
		bool               initialized;  // 1E
		std::int8_t        state;        // 1F QUEST_OBJECTIVE_STATE
		std::uint32_t      flags;        // 20
	};
	static_assert(sizeof(BGSQuestObjective) == 0x28);

	class BGSQuestInstanceText
	{
	public:
		F4_HEAP_REDEFINE_NEW(BGSQuestInstanceText);

		struct StringData
		{
		public:
			// members
			std::uint32_t aliasID;         // 00
			std::uint32_t fullNameFormID;  // 04
		};
		static_assert(sizeof(StringData) == 0x8);

		struct GlobabValueData
		{
		public:
			// members
			const TESGlobal* global;  // 00
			float            value;   // 08
		};
		static_assert(sizeof(GlobabValueData) == 0x10);
		using GlobalValueData = GlobabValueData;

		static void ParseString(BSStringT<char>* a_inOutText, const TESQuest* a_quest, std::uint32_t a_instanceID)
		{
			using func_t = decltype(&BGSQuestInstanceText::ParseString);
			static REL::Relocation<func_t> func{ REL::RelocationID(141681, 2206630) };  // VR: tested
			return func(a_inOutText, a_quest, a_instanceID);
		}

		/**
		 * A new instance text for a_quest's instance a_instanceID, from the engine's heap: the names of its kStoreName
		 * aliases' references and its textGlobal values now. Null when the quest has none of those and no journal entry.
		 * The caller owns it: the engine adds it to the quest's instanceData.
		 */
		[[nodiscard]] static BGSQuestInstanceText* CreateInstanceData(TESQuest* a_quest, std::uint32_t a_instanceID)
		{
			using func_t = decltype(&BGSQuestInstanceText::CreateInstanceData);
			static REL::Relocation<func_t> func{ REL::RelocationID(331266, 2206621) };  // VR: tested
			return func(a_quest, a_instanceID);
		}

		/**
		 * The instance's journal text: the log entry of its journal stage item (TESQuest::GetJournalTextForStageItem) with
		 * its aliases' tokens filled in (ParseString). Leaves a_text as it is when a_quest is null.
		 */
		void GetJournalText(TESQuest* a_quest, BSStringT<char>& a_text) const
		{
			using func_t = decltype(&BGSQuestInstanceText::GetJournalText);
			static REL::Relocation<func_t> func{ REL::RelocationID(674050, 2206629) };  // VR: tested
			return func(this, a_quest, a_text);
		}

		/**
		 * Sets the stage and stage item whose log entry is the instance's journal text (journalStage, journalStageItem).
		 */
		void SetJournalText(std::uint16_t a_stage, std::uint8_t a_item)
		{
			using func_t = decltype(&BGSQuestInstanceText::SetJournalText);
			static REL::Relocation<func_t> func{ REL::RelocationID(235105, 2206628) };  // VR: tested
			return func(this, a_stage, a_item);
		}

		/**
		 * For an alias with BGSBaseAlias::FLAGS::kStoreName, stores the name its reference has now into the instance's
		 * stringData entry for that alias, adding the entry when there is none. Nothing for other aliases or a null quest.
		 */
		void UpdateValueForAlias(BGSBaseAlias* a_alias, TESQuest* a_quest)
		{
			using func_t = decltype(&BGSQuestInstanceText::UpdateValueForAlias);
			static REL::Relocation<func_t> func{ REL::RelocationID(1032857, 2206627) };  // VR: tested
			return func(this, a_alias, a_quest);
		}

		// Members
		std::uint32_t                                   id;                // 00
		BSTArray<BGSQuestInstanceText::StringData>      stringData;        // 08
		BSTArray<BGSQuestInstanceText::GlobabValueData> valueData;         // 20
		std::uint16_t                                   journalStage;      // 38
		std::uint8_t                                    journalStageItem;  // 3A
	};
	static_assert(sizeof(BGSQuestInstanceText) == 0x40);

	/**
	 * Says when a piece of work has used its share of the frame. Its fields are not mapped.
	 */
	class PeriodicUpdateTimer
	{
	public:
	};

	class __declspec(novtable) TESQuest :
		public BGSStoryManagerTreeForm,  // 000
		public TESFullName               // 028
	{
	public:
		static constexpr auto RTTI{ RTTI::TESQuest };
		static constexpr auto VTABLE{ VTABLE::TESQuest };
		static constexpr auto FORM_ID{ ENUM_FORM_ID::kQUST };

		struct AliasesAccess;
		struct ListObjectivesAccess;
		struct ListStagesAccess;

		[[nodiscard]] bool       HasFlag(QuestFlag a_flag) const noexcept { return (data.flags & static_cast<std::uint16_t>(a_flag)) != 0; }
		[[nodiscard]] QUEST_TYPE GetType() const noexcept { return static_cast<QUEST_TYPE>(data.questType); }

		// Starts the quest as the console's startquest does, which passes a_startNow true and leaves out a quest the story
		// manager starts on an event (eventID not -1): a quest already running answers true; one of kRunOnce that has run
		// answers false; else the story teller starts it up (BGSStoryTeller::BeginStartUpQuest) and it runs at once.
		// a_started is whether a start-up began or is under way.
		bool EnsureQuestStarted(bool& a_started, bool a_startNow)
		{
			using func_t = decltype(&TESQuest::EnsureQuestStarted);
			static REL::Relocation<func_t> func{ REL::RelocationID(966433, 2207742) };  // VR: tested
			return func(this, a_started, a_startNow);
		}

		// The objective of an index, or null.
		[[nodiscard]] BGSQuestObjective* GetObjective(std::uint32_t a_index)
		{
			using func_t = decltype(&TESQuest::GetObjective);
			static REL::Relocation<func_t> func{ REL::RelocationID(295135, 2207719) };  // VR: tested
			return func(this, a_index);
		}

		// Writes a stage item's log entry to a_text, emptied first; left empty where the stage, the item or its entry is
		// missing (TESQuestStageItem::hasLogEntry). The text is the plugin's, its aliases' tokens left in.
		void GetJournalTextForStageItem(BSStringT<char>& a_text, std::uint16_t a_stage, std::uint8_t a_item)
		{
			using func_t = decltype(&TESQuest::GetJournalTextForStageItem);
			static REL::Relocation<func_t> func{ REL::RelocationID(139753, 2207825) };  // VR: tested
			return func(this, a_text, a_stage, a_item);
		}

		[[nodiscard]] bool IsStageDone(std::uint16_t a_stage)
		{
			using func_t = decltype(&TESQuest::IsStageDone);
			static REL::Relocation<func_t> func{ REL::RelocationID(845755, 2207744) };  // VR: tested
			return func(this, a_stage);
		}

		// Puts the quest back to its start, as the console's resetquest does first: its stages and objectives undone and its
		// aliases cleared. The console then starts it up again where it starts enabled and is not running, or shuts it
		// down where it runs and does not (BGSStoryTeller).
		void ResetQuest()
		{
			using func_t = decltype(&TESQuest::ResetQuest);
			static REL::Relocation<func_t> func{ REL::RelocationID(1243411, 2207747) };  // VR: tested
			return func(this);
		}

		// Sets or clears kCompleted, as the console's completequest does (true): it neither stops the quest nor runs a stage.
		void SetCompleted(bool a_completed)
		{
			using func_t = decltype(&TESQuest::SetCompleted);
			static REL::Relocation<func_t> func{ REL::RelocationID(437285, 2207732) };  // VR: tested
			return func(this, a_completed);
		}

		// Sets or clears kEnabled and marks the quest changed for the save; the console's stopquest clears it on a running
		// quest, which stops it at once.
		void SetEnabled(bool a_enabled)
		{
			using func_t = decltype(&TESQuest::SetEnabled);
			static REL::Relocation<func_t> func{ REL::RelocationID(1276838, 2207727) };  // VR: tested
			return func(this, a_enabled);
		}

		/**
		 * Whether the quest is active, as the Pip-Boy's quest list marks it (QuestFlag::kActive).
		 */
		[[nodiscard]] bool GetActive()
		{
			using func_t = decltype(&TESQuest::GetActive);
			static REL::Relocation<func_t> func{ REL::RelocationID(690102, 2207733) };  // VR: tested
			return func(this);
		}

		bool SetStage(std::uint16_t a_stage)
		{
			using func_t = decltype(&TESQuest::SetStage);
			static REL::Relocation<func_t> func{ REL::RelocationID(952799, 2207743) };
			return func(this, a_stage);
		}

		// The handle of the reference a quest's alias holds, by the alias's ID, an empty handle where it holds none. Read
		// under the quest's alias lock (aliasAccessLock).
		BSPointerHandle<TESObjectREFR>* GetAliasedRef(BSPointerHandle<TESObjectREFR>* a_result, std::uint32_t a_aiAliasID)
		{
			using func_t = decltype(&TESQuest::GetAliasedRef);
			static REL::Relocation<func_t> func{ REL::RelocationID(688914, 2207810) };  // VR: tested
			return func(this, a_result, a_aiAliasID);
		}

		/**
		 * GetAliasedRef without taking aliasAccessLock, for a caller that holds it: the alias's first reference. ID
		 * 0xFFFFFFFE stands for the player and gives the player's handle.
		 */
		BSPointerHandle<TESObjectREFR>* DoGetAliasedRef(BSPointerHandle<TESObjectREFR>* a_result, std::uint32_t a_aliasID)
		{
			using func_t = decltype(&TESQuest::DoGetAliasedRef);
			static REL::Relocation<func_t> func{ REL::RelocationID(847223, 2207980) };  // VR: tested
			return func(this, a_result, a_aliasID);
		}

		/**
		 * The handle at a_index of a reference collection alias (by its ID); an empty handle past its end or when the
		 * quest has no such alias. Takes no lock: call it under aliasAccessLock.
		 */
		BSPointerHandle<TESObjectREFR>* GetAliasCollectionRef(BSPointerHandle<TESObjectREFR>* a_result, std::uint32_t a_aliasID, std::uint32_t a_index)
		{
			using func_t = decltype(&TESQuest::GetAliasCollectionRef);
			static REL::Relocation<func_t> func{ REL::RelocationID(436103, 2207808) };  // VR: tested
			return func(this, a_result, a_aliasID, a_index);
		}

		/**
		 * The index in aliases of the alias with an ID (BGSBaseAlias::aliasID), found through aliasesTable;
		 * 0xFFFFFFFF when the quest has none.
		 */
		[[nodiscard]] std::uint32_t GetAliasIndex(std::uint32_t a_aliasID) const
		{
			using func_t = decltype(&TESQuest::GetAliasIndex);
			static REL::Relocation<func_t> func{ REL::RelocationID(1142899, 2207854) };  // VR: tested
			return func(this, a_aliasID);
		}

		/**
		 * The alias with an ID, or null. 0xFFFFFFFE stands for the player and answers the engine's own player alias,
		 * not one of the quest's.
		 */
		[[nodiscard]] BGSBaseAlias* GetAlias(std::uint32_t a_aliasID) const
		{
			using func_t = decltype(&TESQuest::GetAlias);
			static REL::Relocation<func_t> func{ REL::RelocationID(1003151, 2207778) };  // VR: tested
			return func(this, a_aliasID);
		}

		/**
		 * The location a location alias (by its ID) holds, or null. Takes aliasAccessLock for reading.
		 */
		[[nodiscard]] BGSLocation* GetAliasedLoc(std::uint32_t a_aliasID)
		{
			using func_t = decltype(&TESQuest::GetAliasedLoc);
			static REL::Relocation<func_t> func{ REL::RelocationID(1552479, 2207812) };  // VR: tested
			return func(this, a_aliasID);
		}

		/**
		 * Whether a reference or collection alias (by its ID) holds a reference. Takes aliasAccessLock for reading.
		 */
		[[nodiscard]] bool IsAliasedRef(std::uint32_t a_aliasID, const BSPointerHandle<TESObjectREFR>& a_ref)
		{
			using func_t = decltype(&TESQuest::IsAliasedRef);
			static REL::Relocation<func_t> func{ REL::RelocationID(595565, 2207811) };  // VR: verified
			return func(this, a_aliasID, a_ref);
		}

		/**
		 * Forces a_ref into the reference alias a_aliasID, as Papyrus ReferenceAlias.ForceRefTo does for a running quest;
		 * does nothing when the quest has no alias of that ID. The name is FO4-CommonLib's (the address-library database's);
		 * F4SE calls it ForceRefTo.
		 */
		void ForceRefIntoAlias(std::uint32_t a_aliasID, TESObjectREFR* a_ref)
		{
			using func_t = decltype(&TESQuest::ForceRefIntoAlias);
			static REL::Relocation<func_t> func{ REL::RelocationID(448234, 2207791) };  // VR: tested
			return func(this, a_aliasID, a_ref);
		}

		/**
		 * The quest's topics of a dialogue type: for the first two types the branch's array in branchedDialogues
		 * (null when the branch isn't there or has no array yet, as AddBranch leaves it), for the others topics[type - 2].
		 */
		[[nodiscard]] BSTArray<TESTopic*>* GetTopicArray(DIALOGUE_TYPE a_type, BGSDialogueBranch* a_branch)
		{
			using func_t = decltype(&TESQuest::GetTopicArray);
			static REL::Relocation<func_t> func{ REL::RelocationID(1520647, 2207839) };  // VR: tested
			return func(this, a_type, a_branch);
		}

		/**
		 * Takes a reference out of one of the quest's reference aliases: ends the scene action it plays for that alias,
		 * takes the alias's data off it and, for an alias with FLAGS::kReserves, releases its reservation.
		 */
		void ClearAliasFromRef(BGSRefAlias& a_alias, TESObjectREFR& a_ref)
		{
			using func_t = decltype(&TESQuest::ClearAliasFromRef);
			static REL::Relocation<func_t> func{ REL::RelocationID(97125, 2207843) };  // VR: tested
			return func(this, a_alias, a_ref);
		}

		/**
		 * Whether quests hold a reservation on a form ID (a count above 0 in the engine's reserved-forms map), which keeps
		 * the reference from other aliases' fills (CanRefBeAlias asks it). Always false for the player (0x14).
		 */
		[[nodiscard]] static bool IsFormReserved(std::uint32_t a_formID)
		{
			using func_t = decltype(&TESQuest::IsFormReserved);
			static REL::Relocation<func_t> func{ REL::RelocationID(642907, 2207803) };  // VR: tested
			return func(a_formID);
		}

		/**
		 * The address of LoadAllChildDataForAllQuests, for a hook (FalloutVRESL hooks it on VR).
		 */
		static constexpr REL::RelocationID LoadAllChildDataForAllQuestsID{ 1214813, 2207829 };  // VR: checked

		/**
		 * Loads the child data (dialogue) of every quest from the plugins. The engine calls it while it loads the data;
		 * it is bound for hooking (LoadAllChildDataForAllQuestsID), not for a call afterwards.
		 */
		static void LoadAllChildDataForAllQuests()
		{
			using func_t = decltype(&TESQuest::LoadAllChildDataForAllQuests);
			static REL::Relocation<func_t> func{ LoadAllChildDataForAllQuestsID };  // VR: checked
			return func();
		}

		/**
		 * Puts a reference in one of the quest's reference aliases the way an alias fill does, all but storing its handle
		 * (StoreRefHandleInAlias): adds it to promotedRefsArray, applies the alias's data to it (BGSRefAlias::ApplyToRef),
		 * reserves it for FLAGS::kReserves, stores its name for kStoreName and tells the quest's running scenes.
		 */
		void AddAliasToRef(BGSRefAlias& a_alias, TESObjectREFR& a_ref)
		{
			using func_t = decltype(&TESQuest::AddAliasToRef);
			static REL::Relocation<func_t> func{ REL::RelocationID(414927, 2207844) };  // VR: tested
			return func(this, a_alias, a_ref);
		}

		/**
		 * Stores a reference's handle in an alias (by its ID): replaces the first handle of a reference alias (and, on
		 * 1.10.163 and VR, counts it in totalRefsAliased when it had none), adds it to a collection alias. Takes no lock.
		 */
		void StoreRefHandleInAlias(std::uint32_t a_aliasID, const BSPointerHandle<TESObjectREFR>& a_ref)
		{
			using func_t = decltype(&TESQuest::StoreRefHandleInAlias);
			static REL::Relocation<func_t> func{ REL::RelocationID(1073700, 2207790) };  // VR: tested
			return func(this, a_aliasID, a_ref);
		}

		/**
		 * Replaces a_old with a_new in the handles of the alias at a_aliasIndex (an index into aliases, not an ID); nothing
		 * when the alias doesn't hold a_old. Only the handle changes: no alias data is applied or taken off. Takes no lock.
		 */
		void SwapAliasedRefsAt(std::uint32_t a_aliasIndex, const BSPointerHandle<TESObjectREFR>& a_old, const BSPointerHandle<TESObjectREFR>& a_new)
		{
			using func_t = decltype(&TESQuest::SwapAliasedRefsAt);
			static REL::Relocation<func_t> func{ REL::RelocationID(126031, 2208039) };  // VR: tested
			return func(this, a_aliasIndex, a_old, a_new);
		}

		/**
		 * SwapAliasedRefsAt for one of the quest's aliases; nothing when the quest doesn't have it.
		 */
		void SwapAliasedRefs(BGSRefAlias& a_alias, const BSPointerHandle<TESObjectREFR>& a_old, const BSPointerHandle<TESObjectREFR>& a_new)
		{
			using func_t = decltype(&TESQuest::SwapAliasedRefs);
			static REL::Relocation<func_t> func{ REL::VariantID(1220863, 2207809, 0x5C79C0) };  // VR: tested
			return func(this, a_alias, a_old, a_new);
		}

		/**
		 * The ID of the alias that holds the reference with form ID a_formID (its first such alias); 0xFFFFFFFF when none
		 * does or the form isn't a reference. Takes no lock.
		 */
		[[nodiscard]] std::uint32_t GetFormIDAliasID(std::uint32_t a_formID)
		{
			using func_t = decltype(&TESQuest::GetFormIDAliasID);
			static REL::Relocation<func_t> func{ REL::RelocationID(488243, 2207813) };  // VR: tested
			return func(this, a_formID);
		}

		/**
		 * Whether one of the quest's stages has a log entry (TESQuestStage::HasJournalEntry).
		 */
		[[nodiscard]] bool HasJournalEntry() const
		{
			using func_t = decltype(&TESQuest::HasJournalEntry);
			static REL::Relocation<func_t> func{ REL::RelocationID(1483930, 2207821) };  // VR: tested
			return func(this);
		}

		/**
		 * Sets the journal stage and item of the current instance (currentInstanceID) through
		 * BGSQuestInstanceText::SetJournalText; nothing when instanceData has no such instance.
		 */
		void SetCurrentJournalText(std::uint16_t a_stage, std::uint8_t a_item)
		{
			using func_t = decltype(&TESQuest::SetCurrentJournalText);
			static REL::Relocation<func_t> func{ REL::RelocationID(1563363, 2207822) };  // VR: tested
			return func(this, a_stage, a_item);
		}

		/**
		 * The current instance's journal text (BGSQuestInstanceText::GetJournalText) into a_text; a_text is left as it
		 * is when instanceData has no such instance.
		 */
		void GetCurrentJournalText(BSStringT<char>& a_text)
		{
			using func_t = decltype(&TESQuest::GetCurrentJournalText);
			static REL::Relocation<func_t> func{ REL::RelocationID(326268, 2207823) };  // VR: tested
			return func(this, a_text);
		}

		/**
		 * GetCurrentJournalText for the instance with ID a_instanceID.
		 */
		void GetJournalTextForInstance(BSStringT<char>& a_text, std::uint32_t a_instanceID)
		{
			using func_t = decltype(&TESQuest::GetJournalTextForInstance);
			static REL::Relocation<func_t> func{ REL::RelocationID(233172, 2207824) };  // VR: tested
			return func(this, a_text, a_instanceID);
		}

		/**
		 * The XP completing the quest gives: questCompleteXPGlobal's value, 0 without one.
		 */
		[[nodiscard]] float QCompletionXP() const
		{
			using func_t = decltype(&TESQuest::QCompletionXP);
			static REL::Relocation<func_t> func{ REL::RelocationID(802088, 2207842) };  // VR: tested
			return func(this);
		}

		/**
		 * The quest's first topic of a subtype, in branchedDialogues then topics; with a_branch, only a topic of that
		 * branch (TESTopic::ownerBranch). Null when there is none.
		 */
		[[nodiscard]] TESTopic* GetContainsDialogueOfSubtype(DIALOGUE_SUBTYPE a_subtype, BGSDialogueBranch* a_branch)
		{
			using func_t = decltype(&TESQuest::GetContainsDialogueOfSubtype);
			static REL::Relocation<func_t> func{ REL::VariantID(456115, 2207840, 0x5CA9F0) };  // VR: tested
			return func(this, a_subtype, a_branch);
		}

		/**
		 * The quest's first kPlayerDialogue_Custom topic whose subtypeKeyword is a_keyword (with a null a_keyword, a
		 * kPlayerDialogue_Player_Rumor topic too), searched as GetContainsDialogueOfSubtype searches. Null when none is.
		 */
		[[nodiscard]] TESTopic* GetContainsKeywordDialogue(BGSKeyword* a_keyword, BGSDialogueBranch* a_branch)
		{
			using func_t = decltype(&TESQuest::GetContainsKeywordDialogue);
			static REL::Relocation<func_t> func{ REL::VariantID(629385, 2207841, 0x5CAA30) };  // VR: tested
			return func(this, a_keyword, a_branch);
		}

		/**
		 * Appends to a_infos the infos of the quest's topics of a type and subtype that a_speaker may say to a_target
		 * now (their conditions pass), narrowed by a_topic, a_branch and a_keyword where they aren't null.
		 */
		void GetAllMatchingInfos(DIALOGUE_TYPE a_type, DIALOGUE_SUBTYPE a_subtype, TESObjectREFR* a_speaker, TESObjectREFR* a_target, BSTArray<TESTopicInfo*>* a_infos, bool a_checkConditions, TESTopic* a_topic, BGSDialogueBranch* a_branch, BGSKeyword* a_keyword)
		{
			using func_t = decltype(&TESQuest::GetAllMatchingInfos);
			static REL::Relocation<func_t> func{ REL::VariantID(1255851, 2207827, 0x5C8540) };  // VR: tested
			return func(this, a_type, a_subtype, a_speaker, a_target, a_infos, a_checkConditions, a_topic, a_branch, a_keyword);
		}

		/**
		 * The instance in instanceData whose id is a_instanceID (the first such); null when there is none. Takes no lock.
		 */
		[[nodiscard]] BGSQuestInstanceText* GetInstanceData(std::uint32_t a_instanceID) const
		{
			using func_t = decltype(&TESQuest::GetInstanceData);
			static REL::Relocation<func_t> func{ REL::RelocationID(871932, 2207820) };  // VR: tested
			return func(this, a_instanceID);
		}

		/**
		 * The engine's scratch actor for alias condition tests: an Actor (Actor's constructor, not Character's, despite the
		 * name) it allocates and initializes on the first call, kept in a static and returned as it is after.
		 */
		[[nodiscard]] static Actor* GetAliasTestCharacter()
		{
			using func_t = decltype(&TESQuest::GetAliasTestCharacter);
			static REL::Relocation<func_t> func{ REL::RelocationID(394988, 2207814) };  // VR: tested
			return func();
		}

		/**
		 * The handle of GetAliasTestCharacter's actor, kept in a static; makes the actor first while the handle is the
		 * invalid one.
		 */
		[[nodiscard]] static ObjectRefHandle GetAliasTestCharacterHandle()
		{
			using func_t = decltype(&TESQuest::GetAliasTestCharacterHandle);
			static REL::Relocation<func_t> func{ REL::VariantID(899614, 2207816, 0x5C7E70) };  // VR: tested
			return func();
		}

		/**
		 * The engine's scratch reference for location alias tests (a plain TESObjectREFR, despite the name), made on the
		 * first call like GetAliasTestCharacter's and kept in a static.
		 */
		[[nodiscard]] static NiPointer<TESObjectREFR> GetGoodLocationsTestCharacter()
		{
			using func_t = decltype(&TESQuest::GetGoodLocationsTestCharacter);
			static REL::Relocation<func_t> func{ REL::RelocationID(913337, 2207815) };  // VR: tested
			return func();
		}

		/**
		 * Resets the two static blocks of state the conditional alias fills share (their arrays freed). The engine runs it
		 * from TESDataHandler::ClearData and, on 1.10.163 and VR, from TESQuest::ClearPartialQuestData as a save loads;
		 * 1.10.984 and later inline it into its callers (the load's among them), so a load doesn't call it.
		 */
		static void ClearConditionalAliasStateData()
		{
			using func_t = decltype(&TESQuest::ClearConditionalAliasStateData);
			static REL::Relocation<func_t> func{ REL::RelocationID(713533, 2207818) };  // VR: tested
			return func();
		}

		/**
		 * Puts a_branch in branchedDialogues[a_type] with no topic array yet (a null value; AddTopic makes the array), unless
		 * the map has it already, and sets QuestFlag::kHasDialogueData; nothing for a null a_branch. a_type indexes the two
		 * maps: kPlayerDialogue or kCommandDialogue.
		 */
		void AddBranch(DIALOGUE_TYPE a_type, BGSDialogueBranch* a_branch)
		{
			using func_t = decltype(&TESQuest::AddBranch);
			static REL::Relocation<func_t> func{ REL::RelocationID(1374912, 2207837) };  // VR: tested
			return func(this, a_type, a_branch);
		}

		/**
		 * Adds a_topic to the topic array of its type (GetTopicArray; for a branched type the array is made in
		 * branchedDialogues on first use) and makes the quest its ownerQuest; nothing for a null topic.
		 */
		void AddTopic(TESTopic* a_topic)
		{
			using func_t = decltype(&TESQuest::AddTopic);
			static REL::Relocation<func_t> func{ REL::RelocationID(712145, 2207835) };  // VR: tested
			return func(this, a_topic);
		}

		/**
		 * Takes a_topic out of the topic array of its type; a branched type's array that is left empty leaves
		 * branchedDialogues. The topic's ownerQuest stays as it is.
		 */
		void RemoveTopic(TESTopic* a_topic)
		{
			using func_t = decltype(&TESQuest::RemoveTopic);
			static REL::Relocation<func_t> func{ REL::RelocationID(1216420, 2207836) };  // VR: tested
			return func(this, a_topic);
		}

		/**
		* Takes a_branch out of branchedDialogues[a_type] and frees the topic array it held; nothing for a null
		* a_branch or a branch the map lacks.
		*/
		void RemoveBranch(DIALOGUE_TYPE a_type, BGSDialogueBranch* a_branch)
		{
			using func_t = decltype(&TESQuest::RemoveBranch);
			static REL::Relocation<func_t> func{ REL::RelocationID(217992, 2207838) };  // VR: tested
			return func(this, a_type, a_branch);
		}

		/**
		* Whether no actor in the high process list is speaking one of this quest's infos now, so the quest's topic
		* infos may be unloaded (FreeAllChildData).
		*/
		[[nodiscard]] bool IsSafeToFreeInfos()
		{
			using func_t = decltype(&TESQuest::IsSafeToFreeInfos);
			static REL::Relocation<func_t> func{ REL::RelocationID(1523655, 2207834) };  // VR: tested
			return func(this);
		}

		/**
		* Unloads the quest's dialogue (its topic infos and scenes go back to the save system's unloaded forms); the
		* engine does it to dormant quests. LoadAllChildData reads them back from the quest's files.
		*/
		void FreeAllChildData(bool a_force)
		{
			using func_t = decltype(&TESQuest::FreeAllChildData);
			static REL::Relocation<func_t> func{ REL::RelocationID(1024852, 2207832) };  // VR: tested
			return func(this, a_force);
		}

		/**
		* Reads the quest's dialogue (topic infos, scenes) back from each of its files with the IO manager paused, and
		* initializes the forms and their saved state.
		*/
		void LoadAllChildData()
		{
			using func_t = decltype(&TESQuest::LoadAllChildData);
			static REL::Relocation<func_t> func{ REL::RelocationID(109323, 2207830) };  // VR: tested
			return func(this);
		}

		/**
		* Reserves (a_reserve true) or releases the references the quest's aliases hold, as the engine's name says; it
		* walks them under the aliases' read lock.
		*/
		void ReserveAliasedForms(bool a_reserve)
		{
			using func_t = decltype(&TESQuest::ReserveAliasedForms);
			static REL::Relocation<func_t> func{ REL::RelocationID(974259, 2207805) };  // VR: tested
			return func(this, a_reserve);
		}

		/**
		* Destroys GetAliasTestCharacter's actor and the location test reference, if made; the next GetAliasTestCharacter
		* makes a new one. The engine runs it from TESDataHandler::ClearData.
		*/
		static void DestroyAliasTestCharacter()
		{
			using func_t = decltype(&TESQuest::DestroyAliasTestCharacter);
			static REL::Relocation<func_t> func{ REL::RelocationID(1072278, 2207817) };  // VR: tested
			return func();
		}

		/**
		 * Inserts a_objective into objectives in index order (a binary search on BGSQuestObjective::index; an equal index
		 * goes before) and makes the quest its ownerQuest.
		 */
		void AddObjectiveSorted(BGSQuestObjective* a_objective)
		{
			using func_t = decltype(&TESQuest::AddObjectiveSorted);
			static REL::Relocation<func_t> func{ REL::VariantID(80409, 2207850, 0x5CB320) };  // VR: tested
			return func(this, a_objective);
		}

		/**
		 * Builds stageTable, objectiveTable and aliasesTable from stages, objectives and aliases (the lookups GetObjective,
		 * IsStageDone and GetAlias read), then sizes aliasedHandles to the aliases.
		 */
		void InitSearchTables()
		{
			using func_t = decltype(&TESQuest::InitSearchTables);
			static REL::Relocation<func_t> func{ REL::RelocationID(1316993, 2207849) };  // VR: tested
			return func(this);
		}

		/**
		 * Destroys and frees every objective (engine heap), empties objectives and resets objectiveTable.
		 */
		void ClearObjectiveList()
		{
			using func_t = decltype(&TESQuest::ClearObjectiveList);
			static REL::Relocation<func_t> func{ REL::VariantID(201288, 2207846, 0x5CB070) };  // VR: tested
			return func(this);
		}

		/**
		 * Destroys and frees every stage (engine heap), empties stages and resets stageTable.
		 */
		void ClearStageList()
		{
			using func_t = decltype(&TESQuest::ClearStageList);
			static REL::Relocation<func_t> func{ REL::VariantID(733491, 2207845, 0x5CB010) };  // VR: tested
			return func(this);
		}

		/**
		 * Deletes every alias (slot 05 first unless the form is kInitialized, then the deleting destructor), empties
		 * aliases and resets aliasesTable. The engine runs it from TESQuest::ClearData.
		 */
		void ClearAliasArray()
		{
			using func_t = decltype(&TESQuest::ClearAliasArray);
			static REL::Relocation<func_t> func{ REL::RelocationID(1251549, 2207847) };  // VR: tested
			return func(this);
		}

		/**
		 * Appends a new BGSQuestInstanceText for currentInstanceID + 1 to instanceData (BGSQuestInstanceText::
		 * CreateInstanceData), makes that the current instance and marks the quest changed (AddChange 0x8000000). Does
		 * nothing when CreateInstanceData gives null: a quest with no kStoreName alias, no textGlobal and no journal entry.
		 */
		void CollectInstanceData()
		{
			using func_t = decltype(&TESQuest::CollectInstanceData);
			static REL::Relocation<func_t> func{ REL::VariantID(533002, 2207848, 0x5CB210) };  // VR: tested
			return func(this);
		}

		/**
		 * Fixes up the quest's alias references once its promote task (promoteTask) is done: nothing without one. The
		 * engine reaches it from the task's completion.
		 */
		void FinishedLoadingQuestReferences()
		{
			using func_t = decltype(&TESQuest::FinishedLoadingQuestReferences);
			static REL::Relocation<func_t> func{ REL::VariantID(811172, 2207833, 0x5C9420) };  // VR: checked
			return func(this);
		}

		/**
		 * Reads the quest's child records (dialogue) from a_file into a_forms, for LoadAllChildDataForAllQuests and
		 * LoadAllChildData; nothing when the quest has no record in a_file.
		 */
		void LoadAllChildDataFromFile(TESFile* a_file, BSScrapArray<TESForm*>& a_forms)
		{
			using func_t = decltype(&TESQuest::LoadAllChildDataFromFile);
			static REL::Relocation<func_t> func{ REL::RelocationID(520558, 2207831) };  // VR: checked
			return func(this, a_file, a_forms);
		}

		/**
		 * The alias fill's search for a_alias (under a_timer's budget): the reference it found, or the
		 * invalid handle. With a_refs it collects every match there (a collection alias); a_timedOut says the budget ran out.
		 * FillAliases runs it for every empty reference alias not taken from another alias, whatever its fill type.
		 */
		[[nodiscard]] ObjectRefHandle FindRefsForAlias(BGSRefAlias* a_alias, BSTSmallArray<ObjectRefHandle>* a_refs, BGSStoryEvent* a_event, PeriodicUpdateTimer* a_timer, bool& a_timedOut)
		{
			using func_t = decltype(&TESQuest::FindRefsForAlias);
			static REL::Relocation<func_t> func{ REL::RelocationID(771548, 2207851) };  // VR: checked
			return func(this, a_alias, a_refs, a_event, a_timer, a_timedOut);
		}

		/**
		* Whether the quest runs: started, not stopping and with no pending start.
		*/
		[[nodiscard]] bool IsRunning() const
		{
			using func_t = decltype(&TESQuest::IsRunning);
			static REL::Relocation<func_t> func{ REL::VariantID(217396, 2192471, 0x131EB0) };  // VR: tested
			return func(this);
		}

		/**
		 * Turns the player's tracking of the quest on or off, and tells the HUD and the Pip-Boy.
		 */
		void SetActive(bool a_active)
		{
			using func_t = decltype(&TESQuest::SetActive);
			static REL::Relocation<func_t> func{ REL::RelocationID(1567562, 2207734) };  // VR: verified
			return func(this, a_active);
		}

		/**
		 * Fails the quest, with the HUD's message when the quest shows one, and marks it as completed too; nothing for a
		 * quest that is completed or failed already. False clears only the failure: the quest stays completed.
		 */
		void SetFailed(bool a_failed)
		{
			using func_t = decltype(&TESQuest::SetFailed);
			static REL::Relocation<func_t> func{ REL::RelocationID(651761, 2207729) };  // VR: verified
			return func(this, a_failed);
		}

		/**
		 * How many references the collection alias holds.
		 */
		[[nodiscard]] std::uint32_t GetRefCollectionCount(BGSRefCollectionAlias& a_alias)
		{
			using func_t = decltype(&TESQuest::GetRefCollectionCount);
			static REL::Relocation<func_t> func{ REL::RelocationID(832205, 2207795) };  // VR: tested
			return func(this, a_alias);
		}

		/**
		 * Puts the collection's reference at a_index into a_ref, null past the end.
		 */
		void GetAtRefCollection(BGSRefCollectionAlias& a_alias, std::uint32_t a_index, NiPointer<TESObjectREFR>& a_ref)
		{
			using func_t = decltype(&TESQuest::GetAtRefCollection);
			static REL::Relocation<func_t> func{ REL::RelocationID(739302, 2207796) };  // VR: tested
			return func(this, a_alias, a_index, a_ref);
		}

		void AddRefToRefCollection(BGSRefCollectionAlias& a_alias, TESObjectREFR* a_ref)
		{
			using func_t = decltype(&TESQuest::AddRefToRefCollection);
			static REL::Relocation<func_t> func{ REL::VariantID(1377726, 2207793, 0x5C5E80) };  // VR: tested
			return func(this, a_alias, a_ref);
		}

		void ClearRefCollection(BGSRefCollectionAlias& a_alias)
		{
			using func_t = decltype(&TESQuest::ClearRefCollection);
			static REL::Relocation<func_t> func{ REL::VariantID(168926, 2207792, 0x5C5CC0) };  // VR: tested
			return func(this, a_alias);
		}

		/**
		 * The location the quest would fill a_alias with now, by the alias's fill type and conditions; a_event is the story event
		 * that starts the quest, null for none. It fills nothing. Null when no location fits.
		 */
		[[nodiscard]] BGSLocation* FindLocForAlias(const BGSLocAlias* a_alias, BGSStoryEvent* a_event)
		{
			using func_t = decltype(&TESQuest::FindLocForAlias);
			static REL::Relocation<func_t> func{ REL::RelocationID(853625, 2207806) };  // VR: tested
			return func(this, a_alias, a_event);
		}

		/**
		 * What GetAllMatchingInfos calls for each line it finds. Its fields are not mapped.
		 */
		class GetAllMatchingInfosFunctor;

		/**
		 * Forgets the names the quest's aliases have cached for the text. From 1.10.984 on the function takes the array
		 * of aliases, not the quest.
		 */
		void ClearCachedTextDataOnAliases()
		{
			using func_t = void (*)(void*);
			static REL::Relocation<func_t> func{ REL::RelocationID(1535486, 2207874) };  // VR: tested
			return func(REL::Module::IsNG() ? static_cast<void*>(std::addressof(aliases)) : this);
		}

		/**
		 * Empties the aliases a start that didn't succeed has filled.
		 */
		void ClearPartialAliasFill()
		{
			using func_t = decltype(&TESQuest::ClearPartialAliasFill);
			static REL::Relocation<func_t> func{ REL::RelocationID(835279, 2207788) };  // VR: tested
			return func(this);
		}

		/**
		 * Fills the quest's aliases. False when one that isn't optional can't be filled. With a_timer the work stops
		 * when the time is used up, which a_timedOut tells, and goes on with the next call.
		 */
		[[nodiscard]] bool FillAliases(BGSStoryEvent* a_event, PeriodicUpdateTimer* a_timer, bool* a_timedOut)
		{
			using func_t = decltype(&TESQuest::FillAliases);
			static REL::Relocation<func_t> func{ REL::RelocationID(1252688, 2207786) };  // VR: checked
			return func(this, a_event, a_timer, a_timedOut);
		}

		/**
		 * Hands the quest's topics to a functor that collects the lines which could be said now, by the dialogue type,
		 * the subtype and the branch it asks for. The engine's name is GetAllMatchingInfos too; this one is ours.
		 */
		[[nodiscard]] bool VisitMatchingInfos(GetAllMatchingInfosFunctor& a_functor)
		{
			using func_t = decltype(&TESQuest::VisitMatchingInfos);
			static REL::Relocation<func_t> func{ REL::RelocationID(1242216, 2207828) };  // VR: checked
			return func(this, a_functor);
		}

		/**
		 * Asks for the quest to rest, or to go on, and marks the form as changed.
		 */
		void SetWantDormant(bool a_dormant)
		{
			using func_t = decltype(&TESQuest::SetWantDormant);
			static REL::Relocation<func_t> func{ REL::RelocationID(1449641, 2207728) };  // VR: tested
			return func(this, a_dormant);
		}

		/**
		 * Ends the running quest: its scenes stop, and the event of its end is sent.
		 */
		void ShutDown()
		{
			using func_t = decltype(&TESQuest::ShutDown);
			static REL::Relocation<func_t> func{ REL::RelocationID(1438949, 2207785) };  // VR: tested
			return func(this);
		}

		/**
		 * Starts the quest once its aliases are filled: its first stage, its scripts and packages.
		 */
		void StartUp()
		{
			using func_t = decltype(&TESQuest::StartUp);
			static REL::Relocation<func_t> func{ REL::RelocationID(710337, 2207784) };  // VR: tested
			return func(this);
		}

		/**
		 * Puts a global's value of now into the text of the quest's running objectives, as Papyrus' UpdateCurrentInstanceGlobal does.
		 */
		bool UpdateCurrentInstanceGlobal(TESGlobal* a_global)
		{
			using func_t = decltype(&TESQuest::UpdateCurrentInstanceGlobal);
			static REL::Relocation<func_t> func{ REL::VariantID(326058, 2207776, 0x5C4180) };  // VR: checked
			return func(this, a_global);
		}

		// members
		BSTArray<BGSQuestInstanceText*>                                               instanceData;            // 038
		std::uint32_t                                                                 currentInstanceID;       // 050
		BSTArray<BSTTuple<TESFile*, std::uint32_t>>                                   fileOffsets;             // 058
		BSTArray<BGSBaseAlias*>                                                       aliases;                 // 070
		BSTHashMap<std::uint32_t, BGSLocation*>                                       aliasedLocMap;           // 088
		BSTArray<BSTSmallArray<ObjectRefHandle>>                                      aliasedHandles;          // 0B8
		BSReadWriteLock                                                               aliasAccessLock;         // 0D0
		BGSLocation*                                                                  nonDormantLocation;      // 0D8
		TESGlobal*                                                                    questCompleteXPGlobal;   // 0E0
		BSFixedString                                                                 swfFile;                 // 0E8
		QUEST_DATA                                                                    data;                    // 0F0
		std::uint32_t                                                                 eventID;                 // 0F8
		BSTArray<TESQuestStage*>                                                      stages;                  // 100
		BSTArray<BGSQuestObjective*>                                                  objectives;              // 118
		BSTSmallIndexScatterTable<BSTArray<TESQuestStage*>, ListStagesAccess>         stageTable;              // 130
		BSTSmallIndexScatterTable<BSTArray<BGSQuestObjective*>, ListObjectivesAccess> objectiveTable;          // 150
		BSTSmallIndexScatterTable<BSTArray<BGSBaseAlias*>, AliasesAccess>             aliasesTable;            // 170
		TESCondition                                                                  objConditions;           // 190
		TESCondition                                                                  storyManagerConditions;  // 198
		BSTHashMap<BGSDialogueBranch*, BSTArray<TESTopic*>*>                          branchedDialogues[2];    // 1A0
		BSTArray<TESTopic*>                                                           topics[6];               // 200
		BSTArray<BGSScene*>                                                           scenes;                  // 290
		BSTArray<TESGlobal*>*                                                         textGlobal;              // 2A8
		std::uint32_t                                                                 totalRefsAliased;        // 2B0
		std::uint16_t                                                                 currentStage;            // 2B4
		bool                                                                          alreadyRun;              // 2B6
		BSStringT<char>                                                               formEditorID;            // 2B8
		const BGSStoryEvent*                                                          startEventData;          // 2C8
		NiPointer<QueuedPromoteQuestTask>                                             promoteTask;             // 2D0
		BSTArray<ObjectRefHandle>                                                     promotedRefsArray;       // 2D8
	};
	static_assert(sizeof(TESQuest) == 0x2F0);

	class __declspec(novtable) BGSStoryManagerNodeBase :
		public BGSStoryManagerTreeForm  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSStoryManagerNodeBase };
		static constexpr auto VTABLE{ VTABLE::BGSStoryManagerNodeBase };
		static constexpr auto FORM_ID{ ENUM_FORM_ID::kNONE };

		// add
		virtual std::uint32_t GetQuestsStarted() const = 0;  // 4E

		// members
		BGSStoryManagerBranchNode* parent;       // 28
		BGSStoryManagerNodeBase*   prevSibling;  // 30
		std::uint32_t              maxQuests;    // 38
		std::uint32_t              flags;        // 3C
		TESCondition               conditions;   // 40
	};
	static_assert(sizeof(BGSStoryManagerNodeBase) == 0x48);

	class __declspec(novtable) BGSStoryManagerBranchNode :
		public BGSStoryManagerNodeBase  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSStoryManagerBranchNode };
		static constexpr auto VTABLE{ VTABLE::BGSStoryManagerBranchNode };
		static constexpr auto FORM_ID{ ENUM_FORM_ID::kSMBN };

		// members
		BSTArray<BGSStoryManagerNodeBase*> children;  // 48
	};
	static_assert(sizeof(BGSStoryManagerBranchNode) == 0x60);

	class __declspec(novtable) BGSStoryManagerQuestNode :
		public BGSStoryManagerNodeBase  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSStoryManagerQuestNode };
		static constexpr auto VTABLE{ VTABLE::BGSStoryManagerQuestNode };
		static constexpr auto FORM_ID{ ENUM_FORM_ID::kSMQN };

		// members
		BSTArray<TESQuest*>                  children;                 // 48
		BSTHashMap<TESQuest*, std::uint32_t> perQuestFlags;            // 60
		BSTHashMap<TESQuest*, float>         perQuestHoursUntilReset;  // 90
		std::uint32_t                        numQuestsToStart;         // C0
		BSTArray<float>                      childrenLastRun;          // C8
	};
	static_assert(sizeof(BGSStoryManagerQuestNode) == 0xE0);

	class __declspec(novtable) BGSStoryManagerEventNode :
		public BGSStoryManagerBranchNode  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSStoryManagerEventNode };
		static constexpr auto VTABLE{ VTABLE::BGSStoryManagerEventNode };
		static constexpr auto FORM_ID{ ENUM_FORM_ID::kSMEN };

		// members
		const BGSRegisteredStoryEvent* event;  // 60
	};
	static_assert(sizeof(BGSStoryManagerEventNode) == 0x68);

	// The story manager's quest starter (0x108 bytes; its fields aren't mapped). Reached through GetSingleton, never made.
	class BGSStoryTeller
	{
	public:
		[[nodiscard]] static BGSStoryTeller* GetSingleton()
		{
			// the pointer the console's resetquest reads
			static REL::Relocation<BGSStoryTeller**> singleton{ REL::RelocationID(562259, 2689008, 562259, 4796298) };  // VR: tested
			return *singleton;
		}

		// Starts a quest up: its aliases filled and its start-up stage run; it runs at once.
		void BeginStartUpQuest(TESQuest* a_quest)
		{
			using func_t = decltype(&BGSStoryTeller::BeginStartUpQuest);
			static REL::Relocation<func_t> func{ REL::RelocationID(648186, 2214209) };  // VR: tested
			return func(this, a_quest);
		}

		// Shuts a quest down: its shut-down stage set at once (kStageWait while it runs), and the quest stopped on a later
		// frame.
		void BeginShutDownQuest(TESQuest* a_quest)
		{
			using func_t = decltype(&BGSStoryTeller::BeginShutDownQuest);
			static REL::Relocation<func_t> func{ REL::RelocationID(900296, 2214210) };  // VR: tested
			return func(this, a_quest);
		}

		/**
		 * Whether the story teller lists the quest in any of its three quest arrays (the quests it runs or is starting
		 * up or shutting down).
		 */
		[[nodiscard]] bool GetIsQuestStarted(TESQuest* a_quest) const
		{
			using func_t = decltype(&BGSStoryTeller::GetIsQuestStarted);
			static REL::Relocation<func_t> func{ REL::RelocationID(174864, 2207986) };  // VR: verified
			return func(this, a_quest);
		}

		/**
		 * The story teller's TESQuestStageItemDoneEvent sink (slot 01 of its vtable at 000): hands the event's quest form
		 * ID, stage and unk06 to the story teller's handler. Always continues.
		 */
		BSEventNotifyControl ProcessEvent(const TESQuestStageItemDoneEvent& a_event, BSTEventSource<TESQuestStageItemDoneEvent>* a_source)
		{
			using func_t = decltype(&BGSStoryTeller::ProcessEvent);
			static REL::Relocation<func_t> func{ REL::VariantID(651290, 2214203, 0x7E94F0) };  // VR: tested
			return func(this, a_event, a_source);
		}

		/**
		 * Adds a running quest to the list of quests with hellos and to the one of quests with greetings, if it has
		 * any. Does nothing with a quest that isn't running.
		 */
		void AddQuestToTopicArrays(TESQuest& a_quest)
		{
			using func_t = decltype(&BGSStoryTeller::AddQuestToTopicArrays);
			static REL::Relocation<func_t> func{ REL::RelocationID(172929, 2214221) };  // VR: tested
			return func(this, a_quest);
		}

		// members
		void*                                                                        vtable;                // 000
		std::uint64_t                                                                unk008;                // 008
		BSTArray<BGSStoryEvent>                                                      immediateEvents;       // 010
		BSTArray<BGSStoryEvent>                                                      storyEventQueue;       // 028
		BSTArray<TESQuest*>                                                          queuedStartQuests;     // 040
		BSTArray<TESQuest*>                                                          runningQuests;         // 058
		BSTArray<TESQuest*>                                                          queuedStopQuests;      // 070
		BSTArray<TESQuest*>                                                          infoClearQuests;       // 088
		BSTArray<TESQuest*>                                                          helloTopicQuests;      // 0A0
		BSTArray<TESQuest*>                                                          greetingTopicQuests;   // 0B8
		bool                                                                         startUpQuestsInitted;  // 0D0
		BSTHashMap<std::uint32_t, BSTArray<BSTTuple<std::uint32_t, std::uint32_t>>*> questStageWaitMap;     // 0D8
	};
	static_assert(sizeof(BGSStoryTeller) == 0x108);

	/**
	 * A BGSStoryManagerTreeVisitor of the engine's.
	 */
	class __declspec(novtable) BGSStoryManagerQuestFinder :
		public BGSStoryManagerTreeVisitor  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSStoryManagerQuestFinder };
		static constexpr auto VTABLE{ VTABLE::BGSStoryManagerQuestFinder };

		// members
		std::uint32_t        eventID;       // 40
		const BGSStoryEvent* event;         // 48
		void*                foundQuests;   // 50 - a scrap array of quests
		bool                 sharedEvent;   // 58
		bool                 stillLooking;  // 59
		std::uint8_t         unk5A[0x66];   // 5A
	};
	static_assert(sizeof(BGSStoryManagerQuestFinder) == 0xC0);
}
