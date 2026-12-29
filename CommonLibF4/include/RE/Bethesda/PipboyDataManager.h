#pragma once

#include "RE/Bethesda/Actor.h"
#include "RE/Bethesda/BGSInventoryInterface.h"
#include "RE/Bethesda/BGSInventoryItem.h"
#include "RE/Bethesda/BSCullingProcess.h"
#include "RE/Bethesda/BSExtraData.h"
#include "RE/Bethesda/BSPointerHandle.h"
#include "RE/Bethesda/BSStringT.h"
#include "RE/Bethesda/BSTArray.h"
#include "RE/Bethesda/BSTEvent.h"
#include "RE/Bethesda/BSTHashMap.h"
#include "RE/Bethesda/BSTSingleton.h"
#include "RE/Bethesda/BSTSmartPointer.h"
#include "RE/Bethesda/Events.h"
#include "RE/Bethesda/FavoritesManager.h"
#include "RE/Bethesda/ImageSpaceEffect.h"
#include "RE/Bethesda/LocalMapCamera.h"
#include "RE/Bethesda/MiscStatManager.h"
#include "RE/Bethesda/PipboyDataGroup.h"
#include "RE/Bethesda/PipboyValue.h"
#include "RE/Bethesda/TESForms.h"
#include "RE/Bethesda/TESObjectREFRs.h"
#include "RE/Bethesda/VATS.h"
#include "RE/Bethesda/Workshop.h"
#include "RE/NetImmerse/NiPoint.h"
#include "RE/NetImmerse/NiSmartPointer.h"

namespace RE
{
	class BSShaderAccumulator;
	class NiNode;

	class LocalMapRenderer;
	class EffectItem;
	class PipboyArray;
	class BGSInstancedQuestObjective;
	class PipboyObject;
	class NiTexture;

	struct TeleportPath;

	class ActiveEffect;
	class BGSComponent;
	class BGSPerk;
	class MagicItem;

	class ConditionBoyEvent;
	struct PausedPlayerUpdateEvent;

	namespace RadioManager
	{
		struct PipboyFrequencyDetectionEvent;
		struct PipboyRadioTuningEvent;
	}

	namespace MapMarker
	{
		enum class MARKER_SCOPE
		{
			kWorld = 0,
			kLocal = 1
		};

		/**
		 * The reference a marker for a_target goes on: the target itself, or the door on a_path the player takes first when it is
		 * in another place. An empty handle when there is none on the map a_scope. Without a_path the target's own world or cell
		 * decides, but only when a_validatePath is false: with it, no path gives no reference.
		 */
		[[nodiscard]] inline ObjectRefHandle GetTrackingRef(const ObjectRefHandle& a_target, TeleportPath* a_path, MARKER_SCOPE a_scope, bool a_validatePath)
		{
			using func_t = decltype(&GetTrackingRef);
			static REL::Relocation<func_t> func{ REL::RelocationID(616987, 2222688) };  // VR: checked
			return func(a_target, a_path, a_scope, a_validatePath);
		}
	}

	class __declspec(novtable) IPipboyThrottledValue
	{
	public:
		static constexpr auto RTTI{ RTTI::IPipboyThrottledValue };
		static constexpr auto VTABLE{ VTABLE::IPipboyThrottledValue };

		// add
		virtual void Update() = 0;  // 00 - there is no virtual destructor
	};
	static_assert(sizeof(IPipboyThrottledValue) == 0x8);

	// The values that may change every frame, and are passed on at intervals only.
	class PipboyThrottleManager
	{
	public:
		// members
		BSTHashMap<std::uint32_t, IPipboyThrottledValue*> valueMap;  // 00 - by PipboyValue::id
	};
	static_assert(sizeof(PipboyThrottleManager) == 0x30);

	// The player's limbs and active effects (the Stat page).
	class __declspec(novtable) PipboyStatsData :
		public PipboyDataGroup,                                         // 000
		public BSTEventSink<ActorValueEvents::ActorValueChangedEvent>,  // 098
		public BSTEventSink<BGSInventoryListEvent::Event>,              // 0A0
		public BSTEventSink<PlayerActiveEffectChanged::Event>,          // 0A8
		public BSTEventSink<ConditionBoyEvent>,                         // 0B0
		public BSTEventSink<ActorItemEquipped::Event>,                  // 0B8
		public BSTEventSink<BGSInventoryItemEvent::Event>               // 0C0
	{
	public:
		static constexpr auto RTTI{ RTTI::PipboyStatsData };
		static constexpr auto VTABLE{ VTABLE::PipboyStatsData };

		virtual ~PipboyStatsData();  // 00

		// override (PipboyDataGroup)
		virtual void Populate(bool a_arg1) override;  // 01
		virtual void DoClearData() override;          // 02
		virtual void DoClearSink() override;          // 03

		// override (BSTEventSink), each in slot 01 of its own base
		virtual BSEventNotifyControl ProcessEvent(const ActorValueEvents::ActorValueChangedEvent& a_event, BSTEventSource<ActorValueEvents::ActorValueChangedEvent>* a_source) override;
		virtual BSEventNotifyControl ProcessEvent(const BGSInventoryListEvent::Event& a_event, BSTEventSource<BGSInventoryListEvent::Event>* a_source) override;
		virtual BSEventNotifyControl ProcessEvent(const PlayerActiveEffectChanged::Event& a_event, BSTEventSource<PlayerActiveEffectChanged::Event>* a_source) override;
		virtual BSEventNotifyControl ProcessEvent(const ConditionBoyEvent& a_event, BSTEventSource<ConditionBoyEvent>* a_source) override;
		virtual BSEventNotifyControl ProcessEvent(const ActorItemEquipped::Event& a_event, BSTEventSource<ActorItemEquipped::Event>* a_source) override;
		virtual BSEventNotifyControl ProcessEvent(const BGSInventoryItemEvent::Event& a_event, BSTEventSource<BGSInventoryItemEvent::Event>* a_source) override;

		// members
		PipboyObject*                                            playerStatsObject;       // 0C8
		PipboyArray*                                             activeEffectsArray;      // 0D0
		BSTHashMap<MagicItem*, PipboyObject*>                    activeEffectsMap;        // 0D8
		BSTHashMap<BSTSmartPointer<ActiveEffect>, PipboyObject*> activeEffectEntriesMap;  // 108
	};
	static_assert(sizeof(PipboyStatsData) == 0x138);

	class __declspec(novtable) PipboySpecialData :
		public PipboyDataGroup,                                        // 00
		public BSTEventSink<ActorValueEvents::ActorValueChangedEvent>  // 98
	{
	public:
		static constexpr auto RTTI{ RTTI::PipboySpecialData };
		static constexpr auto VTABLE{ VTABLE::PipboySpecialData };

		virtual ~PipboySpecialData();  // 00

		// override (PipboyDataGroup)
		virtual void Populate(bool a_arg1) override;  // 01
		virtual void DoClearData() override;          // 02
		virtual void DoClearSink() override;          // 03

		// override (BSTEventSink), each in slot 01 of its own base
		virtual BSEventNotifyControl ProcessEvent(const ActorValueEvents::ActorValueChangedEvent& a_event, BSTEventSource<ActorValueEvents::ActorValueChangedEvent>* a_source) override;

		// members
		PipboyArray* specialsArray;  // A0
	};
	static_assert(sizeof(PipboySpecialData) == 0xA8);

	class __declspec(novtable) PipboyPerksData :
		public PipboyDataGroup,                                      // 00
		public BSTEventSink<PerkValueEvents::PerkValueChangedEvent>  // 98
	{
	public:
		static constexpr auto RTTI{ RTTI::PipboyPerksData };
		static constexpr auto VTABLE{ VTABLE::PipboyPerksData };

		virtual ~PipboyPerksData();  // 00

		// override (PipboyDataGroup)
		virtual void Populate(bool a_arg1) override;  // 01
		virtual void DoClearData() override;          // 02
		virtual void DoClearSink() override;          // 03

		// override (BSTEventSink), each in slot 01 of its own base
		virtual BSEventNotifyControl ProcessEvent(const PerkValueEvents::PerkValueChangedEvent& a_event, BSTEventSource<PerkValueEvents::PerkValueChangedEvent>* a_source) override;

		// members
		PipboyArray*             perkChains;      // A0
		BSTArray<const BGSPerk*> perkChainRoots;  // A8
		BSTArray<PipboyObject*>  perksArray;      // C0
	};
	static_assert(sizeof(PipboyPerksData) == 0xD8);

	// The player's inventory as the Pip-Boy lists it: a row for each stack it tells apart.
	class __declspec(novtable) PipboyInventoryData :
		public PipboyDataGroup,                                           // 000
		public BSTEventSink<BGSInventoryListEvent::Event>,                // 098
		public BSTEventSink<ActorEquipManagerEvent::Event>,               // 0A0
		public BSTEventSink<ActorValueEvents::ActorValueChangedEvent>,    // 0A8
		public BSTEventSink<PerkValueEvents::PerkEntryUpdatedEvent>,      // 0B0
		public BSTEventSink<PerkValueEvents::PerkValueChangedEvent>,      // 0B8
		public BSTEventSink<InventoryInterface::FavoriteChangedEvent>,    // 0C0
		public BSTEventSink<HolotapeStateChanged::Event>,                 // 0C8
		public BSTEventSink<BGSInventoryItemEvent::Event>,                // 0D0
		public BSTEventSink<FavoriteMgr_Events::ComponentFavoriteEvent>,  // 0D8
		public BSTEventSink<PlayerDifficultySettingChanged::Event>        // 0E0
	{
	public:
		static constexpr auto RTTI{ RTTI::PipboyInventoryData };
		static constexpr auto VTABLE{ VTABLE::PipboyInventoryData };

		// What the value of an item card's entry is.
		enum class ENTRY_TYPE
		{
			kInt = 0,
			kFixedString = 1,
			kFloat = 2
		};

		enum class ITEM_ICON_ID
		{
			kNone = 1,
			kBasicPistol = 2,
			kLaserPistol = 3,
			kPlasmaPistol = 4,
			kShotgun = 5,
			kBasicRifle = 6,
			kAssaultRifle = 7,
			kGaussRifle = 8,
			kLaserMusket = 9,
			kLaserRifle = 10,
			kPlasmaRifle = 11,
			k1hMelee = 12,
			k2hMelee = 13,
			kH2hWeap = 14,
			kMissileLauncher = 15,
			kFatman = 16,
			kMinigun = 17,
			kGatlingLaser = 18,
			kCryolator = 19,
			kFlamer = 20,
			kFlareGun = 21,
			kGammaGun = 22,
			kJunkJet = 23,
			kRailwayRifle = 24,
			kSyringer = 25,
			kBroadsider = 26,
			kAlienBlaster = 27,
			kRipper = 28,
			kShishkebab = 29,
			kThrownWeap = 30,
			kExplosiveMine = 31,
			kBottlecapMine = 32,
			kCryoMine = 33,
			kCryoGrenade = 34,
			kPlasmaMine = 35,
			kPlasmaGrenade = 36,
			kPulseMine = 37,
			kPulseGrenade = 38,
			kMolotov = 39,
			kNukaGrenade = 40,
			kRepairKit = 41,
			kSurgeryKit = 42,
			kArmor = 43,
			kGloves = 44,
			kHelmet = 45,
			kBook = 46,
			kClothes = 47,
			kAmmo = 48,
			kAdrenaline = 49,
			kDisease = 50,
			kSleep = 51,
			kHunger = 52,
			kThirst = 53,
			kChems = 54,
			kStimpak = 55,
			kFood = 56,
			kAlcohol = 57,
			kStealthBoy = 58,
			kUnknown = 59,
			kMax = 59
		};

		enum class SORT_ON_FIELD
		{
			kAlphabetically = 0,
			kDamage = 1,
			kRof = 2,
			kRange = 3,
			kAccuracy = 4,
			kValue = 5,
			kWeight = 6
		};

		// A row of the list, and the inventory item behind it.
		struct StackEntry
		{
		public:
			// members
			PipboyObject*              linkedObject;     // 00
			InventoryInterface::Handle inventoryHandle;  // 08
		};
		static_assert(sizeof(StackEntry) == 0x10);

		struct ItemEntry
		{
		public:
			// members
			void* stackEntries;  // 00 - BSTList<StackEntry*>
		};
		static_assert(sizeof(ItemEntry) == 0x8);

		virtual ~PipboyInventoryData();  // 00

		// override (PipboyDataGroup)
		virtual void Populate(bool a_arg1) override;  // 01
		virtual void DoClearData() override;          // 02
		virtual void DoClearSink() override;          // 03

		// override (BSTEventSink), each in slot 01 of its own base
		virtual BSEventNotifyControl ProcessEvent(const BGSInventoryListEvent::Event& a_event, BSTEventSource<BGSInventoryListEvent::Event>* a_source) override;
		virtual BSEventNotifyControl ProcessEvent(const ActorEquipManagerEvent::Event& a_event, BSTEventSource<ActorEquipManagerEvent::Event>* a_source) override;
		virtual BSEventNotifyControl ProcessEvent(const ActorValueEvents::ActorValueChangedEvent& a_event, BSTEventSource<ActorValueEvents::ActorValueChangedEvent>* a_source) override;
		virtual BSEventNotifyControl ProcessEvent(const PerkValueEvents::PerkEntryUpdatedEvent& a_event, BSTEventSource<PerkValueEvents::PerkEntryUpdatedEvent>* a_source) override;
		virtual BSEventNotifyControl ProcessEvent(const PerkValueEvents::PerkValueChangedEvent& a_event, BSTEventSource<PerkValueEvents::PerkValueChangedEvent>* a_source) override;
		virtual BSEventNotifyControl ProcessEvent(const InventoryInterface::FavoriteChangedEvent& a_event, BSTEventSource<InventoryInterface::FavoriteChangedEvent>* a_source) override;
		virtual BSEventNotifyControl ProcessEvent(const HolotapeStateChanged::Event& a_event, BSTEventSource<HolotapeStateChanged::Event>* a_source) override;
		virtual BSEventNotifyControl ProcessEvent(const BGSInventoryItemEvent::Event& a_event, BSTEventSource<BGSInventoryItemEvent::Event>* a_source) override;
		virtual BSEventNotifyControl ProcessEvent(const FavoriteMgr_Events::ComponentFavoriteEvent& a_event, BSTEventSource<FavoriteMgr_Events::ComponentFavoriteEvent>* a_source) override;
		virtual BSEventNotifyControl ProcessEvent(const PlayerDifficultySettingChanged::Event& a_event, BSTEventSource<PlayerDifficultySettingChanged::Event>* a_source) override;

		// Adds an entry with its text and its value to a section of an item card, and returns it.
		PipboyObject* AddItemCardInfoEntry(const BSFixedStringCS& a_text, float a_value, PipboyArray& a_section)
		{
			using func_t = decltype(&PipboyInventoryData::AddItemCardInfoEntry);
			static REL::Relocation<func_t> func{ REL::RelocationID(1191786, 2225267) };  // VR: tested
			return func(this, a_text, a_value, a_section);
		}

		// Adds an entry with its text to a section of an item card, and returns it: the caller gives it its value.
		PipboyObject* BaseAddItemCardInfoEntry(const BSFixedStringCS& a_text, PipboyArray& a_section)
		{
			using func_t = decltype(&PipboyInventoryData::BaseAddItemCardInfoEntry);
			static REL::Relocation<func_t> func{ REL::RelocationID(1150364, 2225270) };  // VR: tested
			return func(this, a_text, a_section);
		}

		// Gives a row its item card, in place of the one it has.
		void PopulateItemCardInfo(const BGSInventoryItem* a_item, const BGSInventoryItem::Stack* a_stack, PipboyObject* a_row)
		{
			using func_t = decltype(&PipboyInventoryData::PopulateItemCardInfo);
			static REL::Relocation<func_t> func{ REL::RelocationID(54211, 2225266) };  // VR: tested
			return func(this, a_item, a_stack, a_row);
		}

		/**
		 * Fills a_row with a_stack of a_item, then its item card (PopulateItemCardInfo): the row builder's step.
		 * a_arg4 and a_arg5 are as the builder passes them, unnamed here.
		 */
		void InitializeItem(BGSInventoryItem* a_item, BGSInventoryItem::Stack* a_stack, PipboyObject* a_row, std::uint32_t& a_arg4, std::uint32_t a_arg5)
		{
			using func_t = decltype(&PipboyInventoryData::InitializeItem);
			static REL::Relocation<func_t> func{ REL::RelocationID(482276, 2225264) };  // VR: checked
			return func(this, a_item, a_stack, a_row, a_arg4, a_arg5);
		}

		// Has the item cards of a form type made again on the next update.
		void QueueItemCardRepopulate(ENUM_FORM_ID a_formType)
		{
			using func_t = decltype(&PipboyInventoryData::QueueItemCardRepopulate);
			static REL::Relocation<func_t> func{ REL::RelocationID(1034299, 2225281) };  // VR: tested
			return func(this, a_formType);
		}

		// Makes the item cards of a form type again, at once.
		void RepopulateItemCardOnSection(ENUM_FORM_ID a_formType)
		{
			using func_t = decltype(&PipboyInventoryData::RepopulateItemCardOnSection);
			static REL::Relocation<func_t> func{ REL::RelocationID(892255, 2225279) };  // VR: tested
			return func(this, a_formType);
		}

		// The row a stack would be shown in: one of the item's whose stack the list doesn't tell apart from it; null when there is none.
		[[nodiscard]] StackEntry* GetMergeableStackEntry(const BGSInventoryItem* a_item, const BGSInventoryItem::Stack* a_stack)
		{
			using func_t = decltype(&PipboyInventoryData::GetMergeableStackEntry);
			static REL::Relocation<func_t> func{ REL::RelocationID(919604, 2225277) };  // VR: tested
			return func(this, a_item, a_stack);
		}

		// Whether the list shows two stacks in one row: neither has a name or mods of its own, or both the same.
		[[nodiscard]] bool IsUIMergeableStack(const BGSInventoryItem::Stack* a_stack1, const BGSInventoryItem::Stack* a_stack2)
		{
			using func_t = decltype(&PipboyInventoryData::IsUIMergeableStack);
			static REL::Relocation<func_t> func{ REL::RelocationID(812831, 2225278) };  // VR: tested
			return func(this, a_stack1, a_stack2);
		}

		// Sorts the list, and keeps to the field for the items that come later.
		void SortItems(SORT_ON_FIELD a_field)
		{
			using func_t = decltype(&PipboyInventoryData::SortItems);
			static REL::Relocation<func_t> func{ REL::RelocationID(1292464, 2225244) };  // VR: tested
			return func(this, a_field);
		}

		/**
		 * The number of the icon the item list shows for a_form, 59 for none. a_stack may be null.
		 */
		[[nodiscard]] static std::uint32_t GetItemIconID(TESForm* a_form, BGSInventoryItem::Stack* a_stack)
		{
			using func_t = decltype(&PipboyInventoryData::GetItemIconID);
			static REL::Relocation<func_t> func{ REL::RelocationID(1423768, 2225248) };  // VR: tested
			return func(a_form, a_stack);
		}

		/**
		 * Makes an item's rows again after it changed, without the rest of the list.
		 */
		void RepopulateItem(const BGSInventoryItem* a_item)
		{
			using func_t = decltype(&PipboyInventoryData::RepopulateItem);
			static REL::Relocation<func_t> func{ REL::RelocationID(1262242, 2225280) };  // VR: tested
			return func(this, a_item);
		}

		/**
		 * Adds a stack to the list: to a row of its like, or as a row of its own.
		 */
		void AddItemToData(const BGSInventoryItem* a_item, const BGSInventoryItem::Stack* a_stack, std::uint32_t a_stackID)
		{
			using func_t = decltype(&PipboyInventoryData::AddItemToData);
			static REL::Relocation<func_t> func{ REL::RelocationID(751629, 2225260) };  // VR: tested
			return func(this, a_item, a_stack, a_stackID);
		}

		/**
		 * Takes an item's rows out of the list.
		 */
		void RemoveItem(const BGSInventoryItem* a_item)
		{
			using func_t = decltype(&PipboyInventoryData::RemoveItem);
			static REL::Relocation<func_t> func{ REL::RelocationID(992879, 2225285) };  // VR: tested
			return func(this, a_item);
		}

		/**
		 * The short name of an effect's kind of damage or resistance, for the item card.
		 */
		static void GetAbbrev(EffectItem* a_effect, BSStringT<char>& a_result)
		{
			using func_t = decltype(&PipboyInventoryData::GetAbbrev);
			static REL::Relocation<func_t> func{ REL::RelocationID(1220946, 2225249) };  // VR: checked
			return func(a_effect, a_result);
		}

		/**
		 * Fills in how each item of a section compares with the one that is worn or held.
		 */
		void PopulateComparisonInfoForSection(ENUM_FORM_ID a_type)
		{
			using func_t = decltype(&PipboyInventoryData::PopulateComparisonInfoForSection);
			static REL::Relocation<func_t> func{ REL::RelocationID(777739, 2225272) };  // VR: checked
			return func(this, a_type);
		}

		// members
		PipboyObject*                                  inventoryObject;             // 0E8
		BSTHashMap<std::uint32_t, ItemEntry*>          itemEntries;                 // 0F0 - by form ID
		BSTHashMap<const BGSComponent*, PipboyObject*> invComponents;               // 120
		BSTArray<PipboyObject*>                        sortedItems;                 // 150
		BSTSet<ENUM_FORM_ID>                           queuedRepopulateCategories;  // 168
	};
	static_assert(sizeof(PipboyInventoryData) == 0x198);

	class __declspec(novtable) PipboyQuestData :
		public PipboyDataGroup,                                 // 00
		public BSTEventSink<PlayerCharacterQuestEvent::Event>,  // 98
		public BSTEventSink<TESQuestEvent::Event>               // A0
	{
	public:
		static constexpr auto RTTI{ RTTI::PipboyQuestData };
		static constexpr auto VTABLE{ VTABLE::PipboyQuestData };

		virtual ~PipboyQuestData();  // 00

		// override (PipboyDataGroup)
		virtual void Populate(bool a_arg1) override;  // 01
		virtual void DoClearData() override;          // 02
		virtual void DoClearSink() override;          // 03

		// override (BSTEventSink), each in slot 01 of its own base
		virtual BSEventNotifyControl ProcessEvent(const PlayerCharacterQuestEvent::Event& a_event, BSTEventSource<PlayerCharacterQuestEvent::Event>* a_source) override;
		virtual BSEventNotifyControl ProcessEvent(const TESQuestEvent::Event& a_event, BSTEventSource<TESQuestEvent::Event>* a_source) override;

		/**
		 * Adds a quest with its objectives to the list, and returns the quest's object.
		 */
		[[nodiscard]] PipboyObject* GenerateStandardQuest(BGSInstancedQuestObjective* a_objective)
		{
			using func_t = decltype(&PipboyQuestData::GenerateStandardQuest);
			static REL::Relocation<func_t> func{ REL::RelocationID(753912, 2225734) };  // VR: checked
			return func(this, a_objective);
		}

		// members
		std::uint32_t sortIndex;             // A8
		PipboyArray*  questArray;            // B0
		std::uint64_t objectivesByQuest[6];  // B8 - BSTHashMap<BSTTuple<TESQuest*, std::uint64_t>, BSTArray<BGSInstancedQuestObjective>*>
	};
	static_assert(sizeof(PipboyQuestData) == 0xE8);

	class __declspec(novtable) PipboyWorkshopData :
		public PipboyDataGroup,                                         // 000
		public BSTEventSink<ActorValueEvents::ActorValueChangedEvent>,  // 098
		public BSTEventSink<Workshop::WorkshopModeEvent>                // 0A0
	{
	public:
		static constexpr auto RTTI{ RTTI::PipboyWorkshopData };
		static constexpr auto VTABLE{ VTABLE::PipboyWorkshopData };

		virtual ~PipboyWorkshopData();  // 00

		// override (PipboyDataGroup)
		virtual void Populate(bool a_arg1) override;  // 01
		virtual void DoClearData() override;          // 02
		virtual void DoClearSink() override;          // 03

		// override (BSTEventSink), each in slot 01 of its own base
		virtual BSEventNotifyControl ProcessEvent(const ActorValueEvents::ActorValueChangedEvent& a_event, BSTEventSource<ActorValueEvents::ActorValueChangedEvent>* a_source) override;
		virtual BSEventNotifyControl ProcessEvent(const Workshop::WorkshopModeEvent& a_event, BSTEventSource<Workshop::WorkshopModeEvent>* a_source) override;

		// members
		PipboyArray*                               workshopArray;          // 0A8
		BSTHashMap<std::uint32_t, PipboyObject*>   workshopMap;            // 0B0
		BSTHashMap<BSFixedStringCS, std::int32_t>  ratingUpdateFunctions;  // 0E0
		BSTHashMap<BSFixedStringCS, std::uint32_t> getValueFunctions;      // 110
	};
	static_assert(sizeof(PipboyWorkshopData) == 0x140);

	// The statistics of the Data page.
	class __declspec(novtable) PipboyLogData :
		public PipboyDataGroup,                    // 00
		public BSTEventSink<TESTrackedStatsEvent>  // 98
	{
	public:
		static constexpr auto RTTI{ RTTI::PipboyLogData };
		static constexpr auto VTABLE{ VTABLE::PipboyLogData };

		class PopulateStatsVisitor;

		virtual ~PipboyLogData();  // 00

		// override (PipboyDataGroup)
		virtual void Populate(bool a_arg1) override;  // 01
		virtual void DoClearData() override;          // 02
		virtual void DoClearSink() override;          // 03

		// override (BSTEventSink), each in slot 01 of its own base
		virtual BSEventNotifyControl ProcessEvent(const TESTrackedStatsEvent& a_event, BSTEventSource<TESTrackedStatsEvent>* a_source) override;

		// members
		PipboyArray*                             statTypeArray;  // A0
		BSTHashMap<BSFixedString, PipboyObject*> statMap;        // A8
	};
	static_assert(sizeof(PipboyLogData) == 0xD8);

	class __declspec(novtable) PipboyMapData :
		public PipboyDataGroup,                               // 000
		public BSTEventSink<TravelMarkerStateChange::Event>,  // 098
		public BSTEventSink<PlayerUpdateEvent>,               // 0A0
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
		public BSTEventSink<PausedPlayerUpdateEvent>,  // VR 0A8
#endif
		public BSTEventSink<BGSActorCellEvent>,                        // 0A8, VR 0B0
		public BSTEventSink<TESQuestEvent::Event>,                     // 0B0, VR 0B8
		public BSTEventSink<PlayerCharacterQuestEvent::Event>,         // 0B8, VR 0C0
		public BSTEventSink<CustomMarkerUpdate::Event>,                // 0C0, VR 0C8
		public BSTEventSink<LocationMarkerArrayUpdate::Event>,         // 0C8, VR 0D0
		public BSTEventSink<LocalMapCameraUpdate::Event>,              // 0D0, VR 0D8
		public BSTEventSink<TESLocationClearedEvent>,                  // 0D8, VR 0E0
		public BSTEventSink<ActorValueEvents::ActorValueChangedEvent>  // 0E0, VR 0E8
	{
	public:
		static constexpr auto RTTI{ RTTI::PipboyMapData };
		static constexpr auto VTABLE{ VTABLE::PipboyMapData };

		virtual ~PipboyMapData();  // 00

		// override (PipboyDataGroup)
		virtual void Populate(bool a_arg1) override;  // 01
		virtual void DoClearData() override;          // 02
		virtual void DoClearSink() override;          // 03

		// override (BSTEventSink), each in slot 01 of its own base
		virtual BSEventNotifyControl ProcessEvent(const TravelMarkerStateChange::Event& a_event, BSTEventSource<TravelMarkerStateChange::Event>* a_source) override;
		virtual BSEventNotifyControl ProcessEvent(const PlayerUpdateEvent& a_event, BSTEventSource<PlayerUpdateEvent>* a_source) override;
		virtual BSEventNotifyControl ProcessEvent(const BGSActorCellEvent& a_event, BSTEventSource<BGSActorCellEvent>* a_source) override;
		virtual BSEventNotifyControl ProcessEvent(const TESQuestEvent::Event& a_event, BSTEventSource<TESQuestEvent::Event>* a_source) override;
		virtual BSEventNotifyControl ProcessEvent(const PlayerCharacterQuestEvent::Event& a_event, BSTEventSource<PlayerCharacterQuestEvent::Event>* a_source) override;
		virtual BSEventNotifyControl ProcessEvent(const CustomMarkerUpdate::Event& a_event, BSTEventSource<CustomMarkerUpdate::Event>* a_source) override;
		virtual BSEventNotifyControl ProcessEvent(const LocationMarkerArrayUpdate::Event& a_event, BSTEventSource<LocationMarkerArrayUpdate::Event>* a_source) override;
		virtual BSEventNotifyControl ProcessEvent(const LocalMapCameraUpdate::Event& a_event, BSTEventSource<LocalMapCameraUpdate::Event>* a_source) override;
		virtual BSEventNotifyControl ProcessEvent(const TESLocationClearedEvent& a_event, BSTEventSource<TESLocationClearedEvent>* a_source) override;
		virtual BSEventNotifyControl ProcessEvent(const ActorValueEvents::ActorValueChangedEvent& a_event, BSTEventSource<ActorValueEvents::ActorValueChangedEvent>* a_source) override;
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
		virtual BSEventNotifyControl ProcessEvent(const PausedPlayerUpdateEvent& a_event, BSTEventSource<PausedPlayerUpdateEvent>* a_source) override;
#endif

		// The map marker behind a fast travel target, by the ID of the target's entry; an empty handle when there is none.
		[[nodiscard]] ObjectRefHandle GetTravelLocationRefr(std::uint32_t a_markerID)
		{
			using func_t = decltype(&PipboyMapData::GetTravelLocationRefr);
			static REL::Relocation<func_t> func{ REL::RelocationID(501825, 2225515) };  // VR: verified
			return func(this, a_markerID);
		}

		// Brings the quest markers of the world map or of the local map up to date with the player's quest targets.
		void UpdateQuestMarkers(PipboyArray& a_markers, BSTHashMap<ObjectRefHandle, PipboyObject*>& a_markerMap, MapMarker::MARKER_SCOPE a_scope, float a_heightReference)
		{
			using func_t = decltype(&PipboyMapData::UpdateQuestMarkers);
			static REL::Relocation<func_t> func{ REL::RelocationID(1440569, 2225549) };  // VR: tested
			return func(this, a_markers, a_markerMap, a_scope, a_heightReference);
		}

		/**
		 * What PopulateTravelLocations calls for each of the player's map markers. Its fields are not mapped.
		 */
		class AddTravelLocationFunctor
		{
		public:
			/**
			 * Adds a map marker to the list when it can be seen or travelled to. The result says whether to go on.
			 */
			std::uint32_t Add(const ObjectRefHandle& a_marker)
			{
				using func_t = decltype(&AddTravelLocationFunctor::Add);
				static REL::Relocation<func_t> func{ REL::RelocationID(759040, 2225536) };  // VR: checked
				return func(this, a_marker);
			}
		};

		/**
		 * Fills the map's list of places.
		 */
		void PopulateTravelLocations(PipboyArray& a_locations)
		{
			using func_t = decltype(&PipboyMapData::PopulateTravelLocations);
			static REL::Relocation<func_t> func{ REL::RelocationID(1457538, 2225545) };  // VR: checked
			return func(this, a_locations);
		}

		// members
		PipboyObject*                                   mapObject;                   // 0E8, VR 0F0
		BSTHashMap<const MapMarkerData*, PipboyObject*> travelLocationsMarkers;      // 0F0, VR 0F8
		BSTHashMap<std::uint32_t, ObjectRefHandle>      travelLocationRefrHandles;   // 120, VR 128
		BSTArray<PipboyObject*>                         doorMarkers;                 // 150, VR 158
		BSTArray<ObjectRefHandle>                       doorRefHandles;              // 168, VR 170
		BSTHashMap<ObjectRefHandle, PipboyObject*>      localQuestMarkers;           // 180, VR 188
		BSTHashMap<ObjectRefHandle, PipboyObject*>      worldQuestMarkers;           // 1B0, VR 1B8
		NiPoint3                                        playerLastLocationPosition;  // 1E0, VR 1E8
		NiPoint3                                        playerLastWorldPosition;     // 1EC, VR 1F4
		PipboyObject*                                   localPlayerMarker;           // 1F8, VR 200
		PipboyObject*                                   worldPlayerMarker;           // 200, VR 208
		PipboyObject*                                   localCustomMarker;           // 208, VR 210
		PipboyObject*                                   worldCustomMarker;           // 210, VR 218
		PipboyObject*                                   localPowerArmorMarker;       // 218, VR 220
		PipboyObject*                                   worldPowerArmorMarker;       // 220, VR 228
		PipboyObject*                                   worldMapExtents;             // 228, VR 230
		PipboyObject*                                   localMapExtents;             // 230, VR 238
	};
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
	static_assert(sizeof(PipboyMapData) == 0x240);
#else
	static_assert(sizeof(PipboyMapData) == 0x238);
#endif

	class __declspec(novtable) PipboyRadioData :
		public PipboyDataGroup,                                            // 00
		public BSTEventSink<RadioManager::PipboyFrequencyDetectionEvent>,  // 98
		public BSTEventSink<RadioManager::PipboyRadioTuningEvent>          // A0
	{
	public:
		static constexpr auto RTTI{ RTTI::PipboyRadioData };
		static constexpr auto VTABLE{ VTABLE::PipboyRadioData };

		virtual ~PipboyRadioData();  // 00

		// override (PipboyDataGroup)
		virtual void Populate(bool a_arg1) override;  // 01
		virtual void DoClearData() override;          // 02
		virtual void DoClearSink() override;          // 03

		// override (BSTEventSink), each in slot 01 of its own base
		virtual BSEventNotifyControl ProcessEvent(const RadioManager::PipboyFrequencyDetectionEvent& a_event, BSTEventSource<RadioManager::PipboyFrequencyDetectionEvent>* a_source) override;
		virtual BSEventNotifyControl ProcessEvent(const RadioManager::PipboyRadioTuningEvent& a_event, BSTEventSource<RadioManager::PipboyRadioTuningEvent>* a_source) override;

		// members
		PipboyArray* radioStations;  // A8
	};
	static_assert(sizeof(PipboyRadioData) == 0xB0);

	// The name, level, date and carry weight around the pages.
	class __declspec(novtable) PipboyPlayerInfoData :
		public PipboyDataGroup,                                         // 000
		public BSTEventSink<ActorValueEvents::ActorValueChangedEvent>,  // 098
		public BSTEventSink<BGSInventoryListEvent::Event>,              // 0A0
		public BSTEventSink<ActorEquipManagerEvent::Event>,             // 0A8
		public BSTEventSink<LevelIncrease::Event>,                      // 0B0
		public BSTEventSink<PerkPointIncreaseEvent>,                    // 0B8
		public BSTEventSink<PerkValueEvents::PerkEntryUpdatedEvent>,    // 0C0
		public BSTEventSink<HourPassed::Event>,                         // 0C8
		public BSTEventSink<SPECIALMenuEvent::NameChangedEvent>,        // 0D0
		public BSTEventSink<PlayerUpdateEvent>,                         // 0D8
		public BSTEventSink<BGSInventoryItemEvent::Event>,              // 0E0
		public BSTEventSink<PlayerActiveEffectChanged::Event>,          // 0E8
		public BSTEventSink<PlayerCharacterQuestEvent::Event>,          // 0F0
		public BSTEventSink<PlayerDifficultySettingChanged::Event>      // 0F8
	{
	public:
		static constexpr auto RTTI{ RTTI::PipboyPlayerInfoData };
		static constexpr auto VTABLE{ VTABLE::PipboyPlayerInfoData };

		virtual ~PipboyPlayerInfoData();  // 00

		// override (PipboyDataGroup)
		virtual void Populate(bool a_arg1) override;  // 01
		virtual void DoClearData() override;          // 02
		virtual void DoClearSink() override;          // 03

		// override (BSTEventSink), each in slot 01 of its own base
		virtual BSEventNotifyControl ProcessEvent(const ActorValueEvents::ActorValueChangedEvent& a_event, BSTEventSource<ActorValueEvents::ActorValueChangedEvent>* a_source) override;
		virtual BSEventNotifyControl ProcessEvent(const BGSInventoryListEvent::Event& a_event, BSTEventSource<BGSInventoryListEvent::Event>* a_source) override;
		virtual BSEventNotifyControl ProcessEvent(const ActorEquipManagerEvent::Event& a_event, BSTEventSource<ActorEquipManagerEvent::Event>* a_source) override;
		virtual BSEventNotifyControl ProcessEvent(const LevelIncrease::Event& a_event, BSTEventSource<LevelIncrease::Event>* a_source) override;
		virtual BSEventNotifyControl ProcessEvent(const PerkPointIncreaseEvent& a_event, BSTEventSource<PerkPointIncreaseEvent>* a_source) override;
		virtual BSEventNotifyControl ProcessEvent(const PerkValueEvents::PerkEntryUpdatedEvent& a_event, BSTEventSource<PerkValueEvents::PerkEntryUpdatedEvent>* a_source) override;
		virtual BSEventNotifyControl ProcessEvent(const HourPassed::Event& a_event, BSTEventSource<HourPassed::Event>* a_source) override;
		virtual BSEventNotifyControl ProcessEvent(const SPECIALMenuEvent::NameChangedEvent& a_event, BSTEventSource<SPECIALMenuEvent::NameChangedEvent>* a_source) override;
		virtual BSEventNotifyControl ProcessEvent(const PlayerUpdateEvent& a_event, BSTEventSource<PlayerUpdateEvent>* a_source) override;
		virtual BSEventNotifyControl ProcessEvent(const BGSInventoryItemEvent::Event& a_event, BSTEventSource<BGSInventoryItemEvent::Event>* a_source) override;
		virtual BSEventNotifyControl ProcessEvent(const PlayerActiveEffectChanged::Event& a_event, BSTEventSource<PlayerActiveEffectChanged::Event>* a_source) override;
		virtual BSEventNotifyControl ProcessEvent(const PlayerCharacterQuestEvent::Event& a_event, BSTEventSource<PlayerCharacterQuestEvent::Event>* a_source) override;
		virtual BSEventNotifyControl ProcessEvent(const PlayerDifficultySettingChanged::Event& a_event, BSTEventSource<PlayerDifficultySettingChanged::Event>* a_source) override;

		// Writes the player's carry weight and its limit to the model, as after a change of the inventory.
		void UpdateCarryWeightData()
		{
			using func_t = decltype(&PipboyPlayerInfoData::UpdateCarryWeightData);
			static REL::Relocation<func_t> func{ REL::RelocationID(338096, 2225788) };  // VR: tested
			return func(this);
		}

		// members
		PipboyObject* playerInfoObject;  // 100
	};
	static_assert(sizeof(PipboyPlayerInfoData) == 0x108);

	// What keeps the player from using the Pip-Boy now (dialogue, VATS, loading), and its colour.
	class __declspec(novtable) PipboyStatusData :
		public PipboyDataGroup,                               // 00
		public BSTEventSink<PlayerLifeStateChanged::Event>,   // 98
		public BSTEventSink<PlayerInDialogueChanged::Event>,  // A0
		public BSTEventSink<MenuOpenCloseEvent>,              // A8
		public BSTEventSink<BGSInventoryListEvent::Event>,    // B0
		public BSTEventSink<LoadingStatusChanged::Event>,     // B8
		public BSTEventSink<VATSEvents::ModeChange>,          // C0
		public BSTEventSink<UserEventEnabledEvent>            // C8
	{
	public:
		static constexpr auto RTTI{ RTTI::PipboyStatusData };
		static constexpr auto VTABLE{ VTABLE::PipboyStatusData };

		virtual ~PipboyStatusData();  // 00

		// override (PipboyDataGroup)
		virtual void Populate(bool a_arg1) override;  // 01
		virtual void DoClearData() override;          // 02
		virtual void DoClearSink() override;          // 03

		// override (BSTEventSink), each in slot 01 of its own base
		virtual BSEventNotifyControl ProcessEvent(const PlayerLifeStateChanged::Event& a_event, BSTEventSource<PlayerLifeStateChanged::Event>* a_source) override;
		virtual BSEventNotifyControl ProcessEvent(const PlayerInDialogueChanged::Event& a_event, BSTEventSource<PlayerInDialogueChanged::Event>* a_source) override;
		virtual BSEventNotifyControl ProcessEvent(const MenuOpenCloseEvent& a_event, BSTEventSource<MenuOpenCloseEvent>* a_source) override;
		virtual BSEventNotifyControl ProcessEvent(const BGSInventoryListEvent::Event& a_event, BSTEventSource<BGSInventoryListEvent::Event>* a_source) override;
		virtual BSEventNotifyControl ProcessEvent(const LoadingStatusChanged::Event& a_event, BSTEventSource<LoadingStatusChanged::Event>* a_source) override;
		virtual BSEventNotifyControl ProcessEvent(const VATSEvents::ModeChange& a_event, BSTEventSource<VATSEvents::ModeChange>* a_source) override;
		virtual BSEventNotifyControl ProcessEvent(const UserEventEnabledEvent& a_event, BSTEventSource<UserEventEnabledEvent>* a_source) override;

		// members
		PipboyObject* statusObject;            // D0
		PipboyArray*  pipboyEffectColorArray;  // D8
	};
	static_assert(sizeof(PipboyStatusData) == 0xE0);

	/**
	 * The data model behind the Pip-Boy's pages and the companion app: the menu reads its values from here. Lock a group
	 * (PipboyDataGroup::LockDataGroup) around an access from another thread than the game's.
	 */
	class PipboyDataManager :
		public BSTSingletonSDM<PipboyDataManager>  // 000
	{
	public:
		[[nodiscard]] static PipboyDataManager* GetSingleton()
		{
			static REL::Relocation<PipboyDataManager**> singleton{ REL::RelocationID(1178971, 2689086, 1178971, 4796372) };  // VR: tested
			return *singleton;
		}

		// members
		PipboyObject          rootObject;       // 008
		PipboyStatsData       statsData;        // 0A0
		PipboySpecialData     specialData;      // 1D8
		PipboyPerksData       perksData;        // 280
		PipboyInventoryData   inventoryData;    // 358
		PipboyQuestData       questData;        // 4F0
		PipboyWorkshopData    workshopData;     // 5D8
		PipboyLogData         logData;          // 718
		PipboyMapData         mapData;          // 7F0
		PipboyRadioData       radioData;        // A28, VR A30
		PipboyPlayerInfoData  playerInfoData;   // AD8, VR AE0
		PipboyStatusData      statusData;       // BE0, VR BE8
		PipboyDataGroup*      dataGroups[11];   // CC0, VR CC8
		PipboyThrottleManager throttleManager;  // D18, VR D20
	};
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
	static_assert(offsetof(PipboyDataManager, statusData) == 0xBE8);
	static_assert(sizeof(PipboyDataManager) == 0xD50);
#else
	static_assert(offsetof(PipboyDataManager, statusData) == 0xBE0);
	static_assert(sizeof(PipboyDataManager) == 0xD48);
#endif

	namespace nsPipboy_LocalMap
	{
		/**
		 * The corners of the box around the player the local map draws, turned with the worldspace's map.
		 */
		inline void GetLoadedAreaExtents(NiPoint3& a_min, NiPoint3& a_max, bool a_companionMap)
		{
			using func_t = decltype(&GetLoadedAreaExtents);
			static REL::Relocation<func_t> func{ REL::RelocationID(274773, 2224091) };  // VR: tested
			return func(a_min, a_max, a_companionMap);
		}

		/**
		 * Three corners of what the open local map's camera sees, in the world. Without a local map they stay as they are.
		 */
		inline void GetLocalMapCameraExtents(NiPoint3& a_leftTop, NiPoint3& a_rightTop, NiPoint3& a_leftBottom)
		{
			using func_t = decltype(&GetLocalMapCameraExtents);
			static REL::Relocation<func_t> func{ REL::RelocationID(1020638, 2224090) };  // VR: checked
			return func(a_leftTop, a_rightTop, a_leftBottom);
		}
	}

	namespace RadioManager
	{
		/**
		 * The Pip-Boy's radio starts or stops receiving a frequency.
		 */
		struct PipboyFrequencyDetectionEvent
		{
		public:
			// members
			float frequency;  // 0
			bool  detected;   // 4
		};
		static_assert(sizeof(PipboyFrequencyDetectionEvent) == 0x8);

		/**
		 * The Pip-Boy's radio was tuned (TunePlayerRadio) or switched on or off (EnablePlayerRadio).
		 */
		struct PipboyRadioTuningEvent
		{
		public:
			// members
			float frequency;  // 0
			bool  unk4;       // 4 - TunePlayerRadio's second argument, false from EnablePlayerRadio
		};
		static_assert(sizeof(PipboyRadioTuningEvent) == 0x8);
	}

	/**
	 * Fills the Pip-Boy's list of statistics.
	 */
	class __declspec(novtable) PipboyLogData::PopulateStatsVisitor :
		public MiscStatManager::IMiscStatVisitor  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::PipboyLogData__PopulateStatsVisitor };
		static constexpr auto VTABLE{ VTABLE::PipboyLogData__PopulateStatsVisitor };

		// override (MiscStatManager::IMiscStatVisitor)
		void Visit() override;  // 00

		// members
		PipboyLogData& data;  // 08
	};
	static_assert(sizeof(PipboyLogData::PopulateStatsVisitor) == 0x10);

	/**
	 * The Pip-Boy's local map.
	 */
	namespace nsPipboy_LocalMap
	{
		/**
		 * Makes the renderer of the local map around the player, zoomed for the Pip-Boy or for the app that shows it
		 * on another device. The caller owns it.
		 */
		[[nodiscard]] inline LocalMapRenderer* InitRenderer(bool a_companion)
		{
			using func_t = decltype(&InitRenderer);
			static REL::Relocation<func_t> func{ REL::RelocationID(433445, 2224093) };  // VR: checked
			return func(a_companion);
		}

		/**
		 * Draws the Pip-Boy's local map into its texture and gives it to the movie.
		 */
		inline void RenderLocalMap()
		{
			using func_t = decltype(&RenderLocalMap);
			static REL::Relocation<func_t> func{ REL::VariantID(1536138, 2224097, 0xB95150) };  // VR: checked
			return func();
		}
	}

	/**
	 * Draws the Pip-Boy's local map.
	 */
	class LocalMapRenderer
	{
	public:
		/**
		 * Draws the map from above with its own camera, into a texture of its own when a_saveToTexture is set.
		 */
		[[nodiscard]] NiTexture* Render(bool a_saveToTexture)
		{
			using func_t = decltype(&LocalMapRenderer::Render);
			static REL::Relocation<func_t> func{ REL::RelocationID(213532, 2194685) };  // VR: checked
			return func(this, a_saveToTexture);
		}

		// members
		BSCullingProcess               culler;           // 00
		LocalMapCamera                 camera;           // 1A0
		NiPointer<BSShaderAccumulator> accumulator;      // 208
		ImageSpaceShaderParam          imageSpaceParam;  // 210
		std::int32_t                   renderTarget;     // 2A0
		std::int32_t                   renderMode;       // 2A4
		NiPointer<NiNode>              fogOfWarOverlay;  // 2A8
	};
	static_assert(sizeof(LocalMapRenderer) == 0x2B0);
}
