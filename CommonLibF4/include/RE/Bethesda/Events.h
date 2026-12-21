#pragma once

#include "RE/Bethesda/BSFixedString.h"
#include "RE/Bethesda/BSPointerHandle.h"
#include "RE/Bethesda/BSTArray.h"
#include "RE/Bethesda/BSTEvent.h"
#include "RE/Bethesda/TESObjectREFRs.h"
#include "RE/Bethesda/UserEvents.h"
#include "RE/Havok/hkVector4.h"
#include "RE/NetImmerse/NiMatrix3.h"
#include "RE/NetImmerse/NiSmartPointer.h"
#include "RE/Scaleform/GFx/GFx_Player.h"

namespace RE
{
	enum class ACTOR_LIFE_STATE;
	enum class CrosshairMode;

	class ActiveEffect;
	class Actor;
	class AlchemyItem;
	class bhkNPCollisionObject;
	class BGSInstancedQuestObjective;
	class BGSLocation;
	class BGSMessage;
	class BGSPerk;
	class BGSPerkEntry;
	class BGSQuestObjective;
	class HUDModeType;
	class TESBoundObject;
	class TESObjectBOOK;
	class Projectile;
	class TESObjectCELL;
	class TESObjectREFR;
	class TESQuest;
	class VATSCommand;

	struct InventoryUserUIInterfaceEntry;
	struct MapMarkerData;

	enum class QuickContainerMode : std::int32_t
	{
		kLoot,
		kTeammate,
		kPowerArmor,
		kTurret,
		kWorkshop,
		kCrafting,
		kStealing,
		kStealingPowerArmor
	};

	namespace ActorEquipManagerEvent
	{
		enum class Type
		{
			Equip = 0,
			Unequip,
		};

		struct Event
		{
			// members
			REX::EnumSet<Type, std::uint16_t> changeType;     // 00
			const BGSObjectInstance*          itemAffected;   // 08
			Actor*                            actorAffected;  // 10
			std::uint32_t                     stackID;        // 18
		};
		static_assert(sizeof(Event) == 0x20);
	}

	struct BGSActorEvent
	{
	public:
		// member
		ActorHandle actor;  // 00
	};
	static_assert(sizeof(BGSActorEvent) == 0x4);

	struct BGSActorCellEvent : public BGSActorEvent
	{
	public:
		enum class CellFlag
		{
			kEnter = 0,
			kLeave = 1
		};

		// members
		std::uint32_t                         cellID;  // 04
		REX::EnumSet<CellFlag, std::uint32_t> flags;   // 08
	};
	static_assert(sizeof(BGSActorCellEvent) == 0xC);

	struct BGSActorDeathEvent : public BGSActorEvent
	{
	public:
		// members
		ActorHandle attacker;  // 04
		float       damage;    // 08
	};
	static_assert(sizeof(BGSActorDeathEvent) == 0xC);

	struct BSThreadEvent
	{
	public:
		enum class Event
		{
			kOnStartup,
			kOnShutdown
		};

		static void InitSDM()
		{
			using func_t = decltype(&BSThreadEvent::InitSDM);
			static REL::Relocation<func_t> func{ REL::RelocationID(1425097, 2268180) };
			return func();
		}
	};
	static_assert(std::is_empty_v<BSThreadEvent>);

	struct BSTransformDeltaEvent
	{
	public:
		// members
		NiMatrix3 deltaRotation;
		NiPoint4  deltaTranslation;
		NiPoint4  previousTranslation;
		NiPoint4  previousRotation;
		NiPoint4  previousScale;
		NiPoint4  currentTranslation;
		NiPoint4  currentRotation;
		NiPoint4  currentScale;
	};
	static_assert(sizeof(BSTransformDeltaEvent) == 0xA0);

	struct ApplyColorUpdateEvent
	{
	private:
		using EventSource_t = BSTGlobalEvent::EventSource<ApplyColorUpdateEvent>;

	public:
		[[nodiscard]] static EventSource_t* GetEventSource()
		{
			static REL::Relocation<EventSource_t**> singleton{ REL::RelocationID(421543, 2707340) };
			if (!*singleton) {
				*singleton = new EventSource_t(&BSTGlobalEvent::GetSingleton()->eventSourceSDMKiller);
			}
			return *singleton;
		}
	};
	static_assert(std::is_empty_v<ApplyColorUpdateEvent>);

	class CanDisplayNextHUDMessage :
		public BSTValueEvent<bool>
	{
	private:
		using EventSource_t = BSTGlobalEvent::EventSource<CanDisplayNextHUDMessage>;

	public:
		CanDisplayNextHUDMessage(bool a_value)
		{
			optionalValue = a_value;
		}

		[[nodiscard]] static EventSource_t* GetEventSource()
		{
			static REL::Relocation<EventSource_t**> singleton{ REL::RelocationID(344866, 2695041, 344866, 4802332) };
			if (!*singleton) {
				*singleton = new EventSource_t(&BSTGlobalEvent::GetSingleton()->eventSourceSDMKiller);
			}
			return *singleton;
		}
	};

	struct CellAttachDetachEvent
	{
	public:
		enum class EVENT_TYPE
		{
			kPreAttach,
			kPostAttach,
			kPreDetach,
			kPostDetach
		};

		// members
		TESObjectCELL*                         cell;  // 00
		REX::EnumSet<EVENT_TYPE, std::int32_t> type;  // 08
	};
	static_assert(sizeof(CellAttachDetachEvent) == 0x10);

	namespace CellAttachDetachEventSource
	{
		struct CellAttachDetachEventSourceSingleton :
			public BSTSingletonImplicit<CellAttachDetachEventSourceSingleton>
		{
		public:
			[[nodiscard]] static CellAttachDetachEventSourceSingleton& GetSingleton()
			{
				using func_t = decltype(&CellAttachDetachEventSourceSingleton::GetSingleton);
				static REL::Relocation<func_t> func{ REL::RelocationID(862142, 2192250) };
				return func();
			}

			// members
			BSTEventSource<CellAttachDetachEvent> source;  // 00
		};
		static_assert(sizeof(CellAttachDetachEventSourceSingleton) == 0x58);
	}

	class CurrentRadiationSourceCount :
		public BSTValueEvent<std::uint32_t>
	{
	private:
		using EventSource_t = BSTGlobalEvent::EventSource<CurrentRadiationSourceCount>;

	public:
		[[nodiscard]] static EventSource_t* GetEventSource()
		{
			static REL::Relocation<EventSource_t**> singleton{ REL::RelocationID(696410, 2696196, 696410, 4803487) };
			if (!*singleton) {
				*singleton = new EventSource_t(&BSTGlobalEvent::GetSingleton()->eventSourceSDMKiller);
			}
			return *singleton;
		}
	};
	static_assert(sizeof(CurrentRadiationSourceCount) == 0x08);

	struct ColorUpdateEvent
	{
	private:
		using EventSource_t = BSTGlobalEvent::EventSource<ColorUpdateEvent>;

	public:
		[[nodiscard]] static EventSource_t* GetEventSource()
		{
			static REL::Relocation<EventSource_t**> singleton{ REL::RelocationID(1226590, 2695540, 1226590, 4802831) };
			if (!*singleton) {
				*singleton = new EventSource_t(&BSTGlobalEvent::GetSingleton()->eventSourceSDMKiller);
			}
			return *singleton;
		}
	};
	static_assert(std::is_empty_v<ColorUpdateEvent>);

	class CurrentRadsDisplayMagnitude :
		public BSTValueEvent<float>
	{
	public:
	};
	static_assert(sizeof(CurrentRadsDisplayMagnitude) == 0x08);

	class CurrentRadsPercentOfLethal :
		public BSTValueEvent<float>
	{
	public:
	};
	static_assert(sizeof(CurrentRadsPercentOfLethal) == 0x08);

	struct DoBeforeNewOrLoadCompletedEvent
	{
	private:
		using EventSource_t = BSTGlobalEvent::EventSource<DoBeforeNewOrLoadCompletedEvent>;

	public:
		[[nodiscard]] static EventSource_t* GetEventSource()
		{
			static REL::Relocation<EventSource_t**> singleton{ REL::RelocationID(787908, 2695542, 787908, 4802833) };
			if (!*singleton) {
				*singleton = new EventSource_t(&BSTGlobalEvent::GetSingleton()->eventSourceSDMKiller);
			}
			return *singleton;
		}
	};
	static_assert(sizeof(DoBeforeNewOrLoadCompletedEvent) == 0x01);

	struct HUDModeEvent
	{
	private:
		using EventSource_t = BSTGlobalEvent::EventSource<HUDModeEvent>;

	public:
		[[nodiscard]] static EventSource_t* GetEventSource()
		{
			static REL::Relocation<EventSource_t**> singleton{ REL::RelocationID(683142, 2694697, 683142, 4801988) };
			if (!*singleton) {
				*singleton = new EventSource_t(&BSTGlobalEvent::GetSingleton()->eventSourceSDMKiller);
			}
			return *singleton;
		}

		// members
		const BSTArray<HUDModeType>* currentHUDModes;
	};
	static_assert(sizeof(HUDModeEvent) == 0x08);

	// The categories of a menu's item list, as PipboyInventoryUtils::GetFilterFlag gives them.
	enum class ITEM_CHANGE_FILTER : std::uint32_t
	{
		kNone = 0,
		kFavorites = 1 << 0,
		kWeapons = 1 << 1,
		kApparel = 1 << 2,
		kAid = 1 << 3,
		kScrolls = 1 << 4,
		kFood = 1 << 5,
		kIngredients = 1 << 6,
		kBooks = 1 << 7,
		kKeys = 1 << 8,
		kMisc = 1 << 9,
		kJunk = 1 << 10,
		kMods = 1 << 11,
		kAmmo = 1 << 12,
		kHolotapes = 1 << 13,
		kTotal = 14,  // how many there are
		kAll = (1 << 14) - 1
	};

	struct InventoryItemDisplayData
	{
	public:
		InventoryItemDisplayData(
			const ObjectRefHandle&               a_inventoryRef,
			const InventoryUserUIInterfaceEntry& a_entry)
		{
			ctor(a_inventoryRef, a_entry);
		}

		void PopulateFlashObject(Scaleform::GFx::Value& a_flashObject)
		{
			a_flashObject.SetMember("text"sv, itemName.c_str());
			a_flashObject.SetMember("count"sv, itemCount);
			a_flashObject.SetMember("equipState"sv, equipState);
			a_flashObject.SetMember("filterFlag"sv, filterFlag);
			a_flashObject.SetMember("isLegendary"sv, isLegendary);
			a_flashObject.SetMember("favorite"sv, isFavorite);
			a_flashObject.SetMember("taggedForSearch"sv, isTaggedForSearch);
			a_flashObject.SetMember("isBetterThanEquippedItem"sv, isBetterThanEquippedItem);
		}

		// members
		BSFixedStringCS itemName;                           // 00
		std::uint32_t   itemCount{ 0 };                     // 08
		std::uint32_t   equipState{ 0 };                    // 0C - EQUIP_TYPE
		std::uint32_t   filterFlag{ 0 };                    // 10 - ITEM_CHANGE_FILTER
		bool            isLegendary{ false };               // 14
		bool            isFavorite{ false };                // 15
		bool            isTaggedForSearch{ false };         // 16
		bool            isBetterThanEquippedItem{ false };  // 17

	private:
		InventoryItemDisplayData* ctor(
			const ObjectRefHandle&               a_inventoryRef,
			const InventoryUserUIInterfaceEntry& a_entry)
		{
			using func_t = decltype(&InventoryItemDisplayData::ctor);
			static REL::Relocation<func_t> func{ REL::RelocationID(679373, 2222612) };
			return func(this, a_inventoryRef, a_entry);
		}
	};
	static_assert(sizeof(InventoryItemDisplayData) == 0x18);

	class LocksPicked
	{
	public:
		struct Event
		{
		public:
		};
		static_assert(std::is_empty_v<LocksPicked::Event>);

		[[nodiscard]] static BSTEventSource<LocksPicked::Event>* GetEventSource()
		{
			using func_t = decltype(&LocksPicked::GetEventSource);
			static REL::Relocation<func_t> func{ REL::RelocationID(594991, 2249292) };
			return func();
		}
	};
	static_assert(std::is_empty_v<LocksPicked>);

	class MenuModeChangeEvent
	{
	public:
		// members
		BSFixedString menuName;          // 00
		bool          enteringMenuMode;  // 08
	};
	static_assert(sizeof(MenuModeChangeEvent) == 0x10);

	class MenuModeCounterChangedEvent
	{
	public:
		// members
		BSFixedString menuName;      // 00
		bool          incrementing;  // 08
	};
	static_assert(sizeof(MenuModeCounterChangedEvent) == 0x10);

	class MenuOpenCloseEvent
	{
	public:
		// members
		BSFixedString menuName;  // 00
		bool          opening;   // 08
	};
	static_assert(sizeof(MenuOpenCloseEvent) == 0x10);

	class PerkPointIncreaseEvent
	{
	private:
		using EventSource_t = BSTGlobalEvent::EventSource<PerkPointIncreaseEvent>;

	public:
		PerkPointIncreaseEvent(std::uint8_t a_perkCount) :
			perkCount(a_perkCount)
		{}

		[[nodiscard]] static EventSource_t* GetEventSource()
		{
			static REL::Relocation<EventSource_t**> singleton{ REL::RelocationID(685859, 2697359, 685859, 4804734) };
			if (!*singleton) {
				*singleton = new EventSource_t(&BSTGlobalEvent::GetSingleton()->eventSourceSDMKiller);
			}
			return *singleton;
		}

		// members
		std::uint8_t perkCount{ 0 };  // 00
	};
	static_assert(sizeof(PerkPointIncreaseEvent) == 0x1);

	// An actor's own events (Actor is their source). The owner's place in each is the one the Pip-Boy's handlers
	// read on VR (0xC205E0, 0xC20650).
	namespace PerkValueEvents
	{
		enum class Type : std::int32_t
		{
			kAdd,
			kRemove
		};

		// A perk added to or removed from an actor.
		struct PerkValueChangedEvent
		{
		public:
			// members
			Type         changeType;  // 00
			ActorHandle  owner;       // 04
			BGSPerk*     perk;        // 08
			std::uint8_t rank;        // 10
		};
		static_assert(sizeof(PerkValueChangedEvent) == 0x18);

		// A perk entry of an actor applied or taken away. The player's own handler reads no member of it.
		struct PerkEntryUpdatedEvent
		{
		public:
			// members
			ActorHandle   owner;      // 00
			BGSPerkEntry* perkEntry;  // 08
		};
		static_assert(sizeof(PerkEntryUpdatedEvent) == 0x10);
	}

	class PipboyLightEvent :
		public BSTValueEvent<bool>
	{
	private:
		using EventSource_t = BSTGlobalEvent::EventSource<PipboyLightEvent>;

	public:
		[[nodiscard]] static EventSource_t* GetEventSource()
		{
			static REL::Relocation<EventSource_t**> singleton{ REL::RelocationID(1140080, 2696280, 1140080, 4803571) };
			if (!*singleton) {
				*singleton = new EventSource_t(&BSTGlobalEvent::GetSingleton()->eventSourceSDMKiller);
			}
			return *singleton;
		}
	};
	static_assert(sizeof(PipboyLightEvent) == 0x02);

	struct PlayerAmmoCounts
	{
	public:
		// members
		std::uint32_t clipAmmo;     // 00
		std::uint32_t reserveAmmo;  // 04
	};
	static_assert(sizeof(PlayerAmmoCounts) == 0x08);

	class PlayerAmmoCountEvent :
		public BSTValueEvent<PlayerAmmoCounts>
	{
	public:
	};
	static_assert(sizeof(PlayerAmmoCountEvent) == 0x0C);

	class PlayerWeaponReloadEvent :
		public BSTValueEvent<bool>
	{
	public:
	};
	static_assert(sizeof(PlayerWeaponReloadEvent) == 0x02);

	struct PowerArmorLightData
	{
	private:
		using EventSource_t = BSTGlobalEvent::EventSource<PowerArmorLightData>;

	public:
		[[nodiscard]] static EventSource_t* GetEventSource()
		{
			static REL::Relocation<EventSource_t**> singleton{ REL::RelocationID(120809, 2701547) };
			if (!*singleton) {
				*singleton = new EventSource_t(&BSTGlobalEvent::GetSingleton()->eventSourceSDMKiller);
			}
			return *singleton;
		}

		// members
		bool lightOn;  // 00
	};
	static_assert(sizeof(PowerArmorLightData) == 0x01);

	struct QuickContainerStateData
	{
	public:
		// members
		BSTSmallArray<InventoryItemDisplayData, 5>     itemData;              // 00
		ObjectRefHandle                                containerRef;          // 88
		ObjectRefHandle                                inventoryRef;          // 8C
		BSFixedStringCS                                aButtonText;           // 90
		BSFixedString                                  containerName;         // 98
		BSFixedStringCS                                perkButtonText;        // A0
		std::int32_t                                   selectedClipIndex;     // A8
		REX::EnumSet<QuickContainerMode, std::int32_t> mode;                  // AC
		bool                                           perkButtonEnabled;     // B0
		bool                                           isNewContainer;        // B1
		bool                                           addedDroppedItems;     // B2
		bool                                           isLocked;              // B3
		bool                                           buttonAEnabled;        // B4
		bool                                           buttonXEnabled;        // B5
		bool                                           refreshContainerSize;  // B6
		bool                                           containerActivated;    // B7
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
		ObjectRefHandle unkB8;          // VR B8
		ObjectRefHandle unkBC;          // VR BC
		bool            primaryHand;    // VR C0 - the container the primary hand points at
		bool            secondaryHand;  // VR C1
#endif
	};
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
	static_assert(sizeof(QuickContainerStateData) == 0xC8);
#else
	static_assert(sizeof(QuickContainerStateData) == 0xB8);
#endif

	class QuickContainerStateEvent :
		public BSTValueEvent<QuickContainerStateData>  // 00
	{
	public:
	};
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
	static_assert(sizeof(QuickContainerStateEvent) == 0xD0);
#else
	static_assert(sizeof(QuickContainerStateEvent) == 0xC0);
#endif

#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
	/**
	 * VR only: the activation text of what the primary hand points at.
	 */
	struct PrimaryHUDRolloverStateData
	{
	public:
		// members
		BSFixedString unk00;  // 00
		BSFixedString unk08;  // 08
		BSFixedString unk10;  // 10
		bool          unk18;  // 18
		bool          unk19;  // 19
		bool          unk1A;  // 1A
		bool          unk1B;  // 1B
		bool          unk1C;  // 1C
		std::uint32_t unk20;  // 20
	};
	static_assert(sizeof(PrimaryHUDRolloverStateData) == 0x28);

	class PrimaryHUDRolloverStateEvent :
		public BSTValueEvent<PrimaryHUDRolloverStateData>  // 00
	{
	public:
	};
	static_assert(sizeof(PrimaryHUDRolloverStateEvent) == 0x30);
#endif

	struct HUDPerkVaultBoyData
	{
	public:
		// members
		BSFixedString                 SwfName;
		const BGSSoundDescriptorForm* soundForm;
		bool                          VATSCritAppliedAnim;
		bool                          VATSCritFillenAnim;
		bool                          dialogueSpeechChallengeAnim;
	};
	static_assert(sizeof(HUDPerkVaultBoyData) == 0x18);

	class HUDPerkVaultBoySwfDisplayEvent :
		public BSTValueEvent<HUDPerkVaultBoyData>  // 00
	{
	public:
	};
	static_assert(sizeof(HUDPerkVaultBoySwfDisplayEvent) == 0x20);

	class ShowingDialogueSpeechChallengeAnim :
		public BSTValueEvent<bool>
	{
	public:
	};
	static_assert(sizeof(ShowingDialogueSpeechChallengeAnim) == 0x2);

	namespace SPECIALMenuEvent
	{
		struct NameChangedEvent
		{
		public:
			// members
			const char* fullName;   // 00
			bool        committed;  // 08
		};
		static_assert(sizeof(NameChangedEvent) == 0x10);
	}

	class TerminalHacked
	{
	public:
		struct Event
		{
		public:
			// members
			ObjectRefHandle terminal;  // 00
		};
		static_assert(sizeof(Event) == 0x04);

		[[nodiscard]] static BSTEventSource<TerminalHacked::Event>* GetEventSource()
		{
			using func_t = decltype(&TerminalHacked::GetEventSource);
			static REL::Relocation<func_t> func{ REL::VariantID(425579, 2233751, 0xF33090) };
			return func();
		}
	};
	static_assert(std::is_empty_v<TerminalHacked>);

	struct TESActivateEvent
	{
	public:
		[[nodiscard]] static BSTEventSource<TESActivateEvent>* GetEventSource()
		{
			using func_t = decltype(&TESActivateEvent::GetEventSource);
			static REL::Relocation<func_t> func{ REL::VariantID(166230, 2201819, 0x42A390) };
			return func();
		}

		// members
		NiPointer<TESObjectREFR> objectActivated;  // 00
		NiPointer<TESObjectREFR> actionRef;        // 08
	};
	static_assert(sizeof(TESActivateEvent) == 0x10);

	struct TESContainerChangedEvent
	{
	public:
		[[nodiscard]] static BSTEventSource<TESContainerChangedEvent>* GetEventSource()
		{
			using func_t = decltype(&TESContainerChangedEvent::GetEventSource);
			static REL::Relocation<func_t> func{ REL::RelocationID(242538, 2201832) };
			return func();
		}

		// Sends the event to every sink, for a mod that moves items past the engine's own calls.
		static void Send(TESFormID a_oldContainer, TESFormID a_newContainer, TESFormID a_baseObject, std::int32_t a_count, TESFormID a_reference, std::uint16_t a_uniqueID)
		{
			using func_t = decltype(&TESContainerChangedEvent::Send);
			static REL::Relocation<func_t> func{ REL::RelocationID(1111666, 2201594) };  // VR: tested
			return func(a_oldContainer, a_newContainer, a_baseObject, a_count, a_reference, a_uniqueID);
		}

		// members
		std::uint32_t oldContainerFormID;  // 00
		std::uint32_t newContainerFormID;  // 04
		std::uint32_t baseObjectFormID;    // 08
		std::int32_t  itemCount;           // 0C
		std::uint32_t referenceFormID;     // 10
		std::uint16_t uniqueID;            // 14
	};
	static_assert(sizeof(TESContainerChangedEvent) == 0x18);

	struct TESDeathEvent
	{
	public:
		[[nodiscard]] static BSTEventSource<TESDeathEvent>* GetEventSource()
		{
			using func_t = decltype(&TESDeathEvent::GetEventSource);
			static REL::Relocation<func_t> func{ REL::RelocationID(1465690, 2201833) };
			return func();
		}

		// members
		NiPointer<TESObjectREFR> actorDying;   // 00
		NiPointer<TESObjectREFR> actorKiller;  // 08
		bool                     dead;         // 10
	};
	static_assert(sizeof(TESDeathEvent) == 0x18);

	struct TESEnterSneakingEvent
	{
		[[nodiscard]] static BSTEventSource<TESEnterSneakingEvent>* GetEventSource()
		{
			using func_t = decltype(&TESEnterSneakingEvent::GetEventSource);
			static REL::Relocation<func_t> func{ REL::RelocationID(28138, 2201837) };
			return func();
		}

		// members
		NiPointer<TESObjectREFR> actor;  // 00
	};
	static_assert(sizeof(TESEnterSneakingEvent) == 0x8);

	struct TESEquipEvent
	{
	public:
		[[nodiscard]] static BSTEventSource<TESEquipEvent>* GetEventSource()
		{
			using func_t = decltype(&TESEquipEvent::GetEventSource);
			static REL::Relocation<func_t> func{ REL::RelocationID(1251703, 2201838) };  // VR: checked
			return func();
		}

		// members
		NiPointer<TESObjectREFR> actor;         // 00
		std::uint32_t            baseObject;    // 08
		std::uint32_t            originalRefr;  // 0C
		std::uint16_t            uniqueID;      // 10
		bool                     equipped;      // 12
	};
	static_assert(sizeof(TESEquipEvent) == 0x18);

	struct TESFormDeleteEvent
	{
	public:
		[[nodiscard]] static BSTEventSource<TESFormDeleteEvent>* GetEventSource()
		{
			using func_t = decltype(&TESFormDeleteEvent::GetEventSource);
			static REL::Relocation<func_t> func{ REL::RelocationID(1396562, 2201842) };
			return func();
		}

		// members
		TESFormID formID;  // 00
	};
	static_assert(sizeof(TESFormDeleteEvent) == 0x04);

	struct TESFurnitureEvent
	{
	public:
		enum class FurnitureEventType : std::int32_t
		{
			kEnter,
			kExit
		};

		[[nodiscard]] static BSTEventSource<TESFurnitureEvent>* GetEventSource()
		{
			using func_t = decltype(&TESFurnitureEvent::GetEventSource);
			static REL::Relocation<func_t> func{ REL::VariantID(678665, 2201844, 0x42B330) };
			return func();
		}

		[[nodiscard]] constexpr bool IsEnter() const noexcept { return type == FurnitureEventType::kEnter; }
		[[nodiscard]] constexpr bool IsExit() const noexcept { return type == FurnitureEventType::kExit; }

		// members
		NiPointer<TESObjectREFR>                       actor;            // 00
		NiPointer<TESObjectREFR>                       targetFurniture;  // 08
		REX::EnumSet<FurnitureEventType, std::int32_t> type;             // 10
	};
	static_assert(sizeof(TESFurnitureEvent) == 0x18);

	struct DamageImpactData
	{
	public:
		// members
		NiPoint3A                       location;  // 00
		NiPoint3A                       normal;    // 10
		NiPoint3A                       velocity;  // 20
		NiPointer<bhkNPCollisionObject> colObj;    // 30
	};
	static_assert(sizeof(DamageImpactData) == 0x40);

	// What a trap does to an actor it hits (Actor::DoTrap).
	class TrapData
	{
	public:
		// members
		ObjectRefHandle trap;            // 00
		float           damage;          // 04
		float           leveledDamage;   // 08
		float           minVelocity;     // 0C
		float           pushBack;        // 10
		float           deathPushback;   // 14
		float           stagger;         // 18
		bool            continuous;      // 1C
		hkVector4f      pushbackVector;  // 20
		hkVector4f      hitLocation;     // 30 - in Havok units
		std::uint32_t   material;        // 40
	};
	static_assert(sizeof(TrapData) == 0x50);

	class HitData
	{
	public:
		enum class Flag
		{
			kBlocked = 1 << 0,
			kBlockWithWeapon = 1 << 1,
			kBlockCandidate = 1 << 2,
			kCritical = 1 << 3,
			kCriticalOnDeath = 1 << 4,
			kFatal = 1 << 5,
			kDismemberLimb = 1 << 6,
			kExplodeLimb = 1 << 7,
			kCrippleLimb = 1 << 8,
			kDisarm = 1 << 9,
			kDisableWeapon = 1 << 10,
			kSneakAttack = 1 << 11,
			kIgnoreCritical = 1 << 12,
			kPredictDamage = 1 << 13,
			kPredictBaseDamage = 1 << 14,
			kBash = 1 << 15,
			kTimedBash = 1 << 16,
			kPowerAttack = 1 << 17,
			kMeleeAttack = 1 << 18,
			kRicochet = 1 << 19,
			kExplosion = 1 << 20
		};

		// Adds the weapon's damage types, times a_mult, to damageTypes. The address database calls it CollectDamage.
		void ApplyDamageTypes(const BGSObjectInstanceT<TESObjectWEAP>& a_weapon, float a_mult)
		{
			using func_t = decltype(&HitData::ApplyDamageTypes);
			static REL::Relocation<func_t> func{ REL::RelocationID(15680, 2236861) };  // VR: tested
			return func(this, a_weapon, a_mult);
		}

		// Sets what a hit starts with, but for the handles, the impact and the equip index.
		void ClearData()
		{
			using func_t = decltype(&HitData::ClearData);
			static REL::Relocation<func_t> func{ REL::RelocationID(55727, 2236842) };  // VR: tested
			return func(this);
		}

		// Sets the flags of what the damage does: fatal, crippling, severing a limb.
		void DetermineOutcome()
		{
			using func_t = decltype(&HitData::DetermineOutcome);
			static REL::Relocation<func_t> func{ REL::RelocationID(684660, 2236865) };  // VR: tested
			return func(this);
		}

		// Makes it a hit with a weapon.
		void InitializeHitData(Actor* a_aggressor, Actor* a_target, const BGSObjectInstanceT<TESObjectWEAP>& a_weapon, BGSEquipIndex a_equipIndex, bool a_meleeAttack)
		{
			using func_t = void (*)(HitData*, Actor*, Actor*, const BGSObjectInstanceT<TESObjectWEAP>&, BGSEquipIndex, bool);
			static REL::Relocation<func_t> func{ REL::RelocationID(1330650, 2236845) };  // VR: tested
			return func(this, a_aggressor, a_target, a_weapon, a_equipIndex, a_meleeAttack);
		}

		// Makes it a hit by a projectile.
		void InitializeHitData(Actor* a_aggressor, Actor* a_target, Projectile* a_projectile)
		{
			using func_t = void (*)(HitData*, Actor*, Actor*, Projectile*);
			static REL::Relocation<func_t> func{ REL::RelocationID(1327603, 2236846) };  // VR: checked
			return func(this, a_aggressor, a_target, a_projectile);
		}

		// Makes it a hit of a given damage; the aggressor may be null.
		void InitializeHitData(Actor* a_aggressor, Actor* a_target, float a_damage)
		{
			using func_t = void (*)(HitData*, Actor*, Actor*, float);
			static REL::Relocation<func_t> func{ REL::RelocationID(1113731, 2236847) };  // VR: tested
			return func(this, a_aggressor, a_target, a_damage);
		}

		// Makes it a hit by a trap.
		void InitializeHitData(const TrapData& a_trap, Actor* a_target)
		{
			using func_t = void (*)(HitData*, const TrapData&, Actor*);
			static REL::Relocation<func_t> func{ REL::RelocationID(905826, 2236844) };  // VR: tested
			return func(this, a_trap, a_target);
		}

		// Takes the target's resistances off the damage.
		void ReduceDamage(bool a_ignoreBlocking)
		{
			using func_t = decltype(&HitData::ReduceDamage);
			static REL::Relocation<func_t> func{ REL::RelocationID(879813, 2236862) };  // VR: tested
			return func(this, a_ignoreBlocking);
		}

		// Finds the limb that was hit and its damage. The projectile may be null.
		void SetTargetedLimb(Projectile* a_projectile)
		{
			using func_t = decltype(&HitData::SetTargetedLimb);
			static REL::Relocation<func_t> func{ REL::RelocationID(1035766, 2236863) };  // VR: tested
			return func(this, a_projectile);
		}

		// members
		DamageImpactData                                                impactData;              // 00
		ActorHandle                                                     aggressor;               // 40
		ActorHandle                                                     target;                  // 44
		ObjectRefHandle                                                 sourceRef;               // 48
		NiPointer<BGSAttackData>                                        attackData;              // 50
		BGSObjectInstanceT<TESObjectWEAP>                               weapon;                  // 58
		SpellItem*                                                      criticalEffect;          // 68
		SpellItem*                                                      hitEffect;               // 70
		BSTSmartPointer<VATSCommand>                                    VATSCommand;             // 78
		const TESAmmo*                                                  ammo;                    // 80
		BSTArray<BSTTuple<TESForm*, BGSTypedFormValuePair::SharedVal>>* damageTypes;             // 88
		float                                                           healthDamage;            // 90
		float                                                           totalDamage;             // 94
		float                                                           physicalDamage;          // 98
		float                                                           targetedLimbDamage;      // 9C
		float                                                           percentBlocked;          // A0
		float                                                           resistedPhysicalDamage;  // A4
		float                                                           resistedTypedDamage;     // A8
		REX::EnumSet<STAGGER_MAGNITUDE, std::uint32_t>                  stagger;                 // AC
		float                                                           sneakAttackBonus;        // B0
		float                                                           bonusHealthDamageMult;   // B4
		float                                                           pushBack;                // B8
		float                                                           reflectedDamage;         // BC
		float                                                           criticalDamageMult;      // C0
		REX::EnumSet<Flag, std::uint32_t>                               flags;                   // C4
		BGSEquipIndex                                                   equipIndex;              // C8
		std::uint32_t                                                   material;                // CC
		REX::EnumSet<BGSBodyPartDefs::LIMB_ENUM, std::uint32_t>         damageLimb;              // D0
		std::uint32_t                                                   padD4;                   // D4
		void*                                                           projectileContext;       // D8
	};
	static_assert(offsetof(HitData, equipIndex) == 0xC8);
	static_assert(offsetof(HitData, material) == 0xCC);
	static_assert(offsetof(HitData, damageLimb) == 0xD0);
	static_assert(offsetof(HitData, projectileContext) == 0xD8);
	static_assert(sizeof(HitData) == 0xE0);

	// A hit of a mod's own, made and destroyed by the game's constructor and destructor: fill it with one of
	// HitData::InitializeHitData's and give it to Actor::DoHitMe.
	class ScopedHitData
	{
	public:
		ScopedHitData()
		{
			using func_t = HitData* (*)(void*);
			static REL::Relocation<func_t> func{ REL::RelocationID(335592, 2236839) };  // VR: tested
			func(buffer);
		}

		ScopedHitData(const ScopedHitData&) = delete;

		~ScopedHitData()
		{
			using func_t = void (*)(HitData*);
			static REL::Relocation<func_t> func{ REL::RelocationID(1292566, 2236841) };  // VR: tested
			func(get());
		}

		ScopedHitData& operator=(const ScopedHitData&) = delete;

		[[nodiscard]] HitData* get() noexcept { return reinterpret_cast<HitData*>(buffer); }
		[[nodiscard]] HitData& operator*() noexcept { return *get(); }
		[[nodiscard]] HitData* operator->() noexcept { return get(); }

	private:
		// members
		alignas(0x10) std::byte buffer[sizeof(HitData)];  // 00
	};
	static_assert(sizeof(ScopedHitData) == sizeof(HitData));

	class TESHitEvent
	{
	public:
		[[nodiscard]] static BSTEventSource<TESHitEvent>* GetEventSource()
		{
			using func_t = decltype(&TESHitEvent::GetEventSource);
			static REL::Relocation<func_t> func{ REL::RelocationID(1411899, 2201886) };  // VR: checked
			return func();
		}

		// members
		HitData                  hitData;           // 000
		NiPointer<TESObjectREFR> target;            // 0E0
		NiPointer<TESObjectREFR> cause;             // 0E8
		BSFixedString            material;          // 0F0
		std::uint32_t            sourceFormID;      // 0F8
		std::uint32_t            projectileFormID;  // 0FC
		bool                     usesHitData;       // 100
	};
	static_assert(sizeof(TESHitEvent) == 0x110);

	struct TESMagicEffectApplyEvent
	{
	public:
		[[nodiscard]] static BSTEventSource<TESMagicEffectApplyEvent>* GetEventSource()
		{
			using func_t = decltype(&TESMagicEffectApplyEvent::GetEventSource);
			static REL::Relocation<func_t> func{ REL::VariantID(1327824, 2201851, 0x42B790) };  // VR: checked
			return func();
		}

		// members
		NiPointer<TESObjectREFR> target;             // 00
		NiPointer<TESObjectREFR> caster;             // 08
		std::uint32_t            magicEffectFormID;  // 10
	};
	static_assert(sizeof(TESMagicEffectApplyEvent) == 0x18);

	struct TESObjectLoadedEvent
	{
	public:
		[[nodiscard]] static BSTEventSource<TESObjectLoadedEvent>* GetEventSource()
		{
			using func_t = decltype(&TESObjectLoadedEvent::GetEventSource);
			static REL::Relocation<func_t> func{ REL::VariantID(609604, 2201853, 0x42B8D0) };  // VR: checked
			return func();
		}

		// members
		TESFormID formID;  // 00
		bool      loaded;  // 04
	};
	static_assert(sizeof(TESObjectLoadedEvent) == 0x8);

	struct TESSwitchRaceCompleteEvent
	{
		[[nodiscard]] static BSTEventSource<TESSwitchRaceCompleteEvent>* GetEventSource()
		{
			using func_t = decltype(&TESSwitchRaceCompleteEvent::GetEventSource);
			static REL::Relocation<func_t> func{ REL::RelocationID(976262, 2201874) };
			return func();
		}

		// members
		NiPointer<TESObjectREFR> actor;  // 00
	};
	static_assert(sizeof(TESSwitchRaceCompleteEvent) == 0x8);

	class TutorialEvent
	{
	public:
		// members
		BSFixedString     eventName;  // 00
		const BGSMessage* assocMsg;   // 08
	};
	static_assert(sizeof(TutorialEvent) == 0x10);

	struct UIAdvanceMenusFunctionCompleteEvent
	{
	private:
		using EventSource_t = BSTGlobalEvent::EventSource<UIAdvanceMenusFunctionCompleteEvent>;

	public:
		[[nodiscard]] static EventSource_t* GetEventSource()
		{
			static REL::Relocation<EventSource_t**> singleton{ REL::RelocationID(1067039, 2694428, 1067039, 4801719) };
			if (!*singleton) {
				*singleton = new EventSource_t(&BSTGlobalEvent::GetSingleton()->eventSourceSDMKiller);
			}
			return *singleton;
		}
	};
	static_assert(std::is_empty_v<UIAdvanceMenusFunctionCompleteEvent>);

	class UserEventEnabledEvent
	{
	public:
		// members
		REX::EnumSet<UserEvents::USER_EVENT_FLAG, std::int32_t> newUserEventFlag;  // 0
		REX::EnumSet<UserEvents::USER_EVENT_FLAG, std::int32_t> oldUserEventFlag;  // 4
		REX::EnumSet<UserEvents::SENDER_ID, std::int32_t>       senderID;          // 8
	};
	static_assert(sizeof(UserEventEnabledEvent) == 0xC);

	struct PositionPlayerEvent
	{
		enum EVENT_TYPE : uint32_t
		{
			PRE_POSITION_PLAYER = 0x0,
			POSITION_PLAYER_PRE_UPDATE_PACKAGES = 0x1,
			POSITION_PLAYER_POST_UPDATE_PACKAGES = 0x2,
			POST_POSITION_PLAYER = 0x3,
			FINISH_POSITION_PLAYER = 0x4,
		};

		// members
		EVENT_TYPE type;
		bool       NoLoadScreen;
	};
	static_assert(sizeof(PositionPlayerEvent) == 0x08);

	// An item equipped. Actor::EquipObject sends it for the player only; ActorEquipManagerEvent is for every actor.
	namespace ActorItemEquipped
	{
		struct Event
		{
		public:
			// members
			const TESBoundObject* item;      // 00
			const Actor*          equipper;  // 08
		};
		static_assert(sizeof(Event) == 0x10);

		[[nodiscard]] inline BSTEventSource<Event>* GetEventSource()
		{
			using func_t = decltype(&ActorItemEquipped::GetEventSource);
			static REL::Relocation<func_t> func{ REL::RelocationID(378134, 2230879) };  // VR: checked
			return func();
		}
	}

	namespace ActorKill
	{
		struct Event
		{
		public:
			// members
			const Actor* killer;  // 00
			const Actor* victim;  // 08
		};
		static_assert(sizeof(Event) == 0x10);

		[[nodiscard]] inline BSTEventSource<Event>* GetEventSource()
		{
			using func_t = decltype(&ActorKill::GetEventSource);
			static REL::Relocation<func_t> func{ REL::RelocationID(191995, 2230880) };  // VR: checked
			return func();
		}
	}

	// An essential actor going down (Actor::SetEssentialDown).
	namespace Bleedout
	{
		struct Event
		{
		public:
			// members
			Actor* actorBleedingOut;  // 00
		};
		static_assert(sizeof(Event) == 0x8);

		[[nodiscard]] inline BSTEventSource<Event>* GetEventSource()
		{
			using func_t = decltype(&Bleedout::GetEventSource);
			static REL::Relocation<func_t> func{ REL::RelocationID(1052896, 2231216) };  // VR: checked
			return func();
		}
	}

	namespace BobbleheadCollected
	{
		struct Event
		{};
		static_assert(std::is_empty_v<Event>);

		[[nodiscard]] inline BSTEventSource<Event>* GetEventSource()
		{
			using func_t = decltype(&BobbleheadCollected::GetEventSource);
			static REL::Relocation<func_t> func{ REL::VariantID(486756, 2233716, 0xF31D30) };  // VR: checked
			return func();
		}
	}

	namespace BooksRead
	{
		struct Event
		{
		public:
			// members
			const TESObjectBOOK* book;                // 00
			bool                 advancedActorValue;  // 08
			bool                 addedPerk;           // 09
		};
		static_assert(sizeof(Event) == 0x10);

		[[nodiscard]] inline BSTEventSource<Event>* GetEventSource()
		{
			using func_t = decltype(&BooksRead::GetEventSource);
			static REL::Relocation<func_t> func{ REL::RelocationID(642340, 2198633) };  // VR: checked
			return func();
		}
	}

	// The player's own map marker, or the power armor's, set or removed.
	namespace CustomMarkerUpdate
	{
		struct Event
		{};
		static_assert(std::is_empty_v<Event>);

		[[nodiscard]] inline BSTEventSource<Event>* GetEventSource()
		{
			using func_t = decltype(&CustomMarkerUpdate::GetEventSource);
			static REL::Relocation<func_t> func{ REL::RelocationID(632277, 2233721) };  // VR: checked
			return func();
		}
	}

	namespace FatmanDeaths
	{
		struct Event
		{
		public:
			// members
			Actor* victim;  // 00
		};
		static_assert(sizeof(Event) == 0x8);

		[[nodiscard]] inline BSTEventSource<Event>* GetEventSource()
		{
			using func_t = decltype(&FatmanDeaths::GetEventSource);
			static REL::Relocation<func_t> func{ REL::VariantID(1496150, 2233723, 0xF320F0) };  // VR: checked
			return func();
		}
	}

	// The player's holotape played, paused or stopped.
	namespace HolotapeStateChanged
	{
		struct Event
		{};
		static_assert(std::is_empty_v<Event>);

		[[nodiscard]] inline BSTEventSource<Event>* GetEventSource()
		{
			using func_t = decltype(&HolotapeStateChanged::GetEventSource);
			static REL::Relocation<func_t> func{ REL::RelocationID(58711, 2233728) };  // VR: checked
			return func();
		}
	}

	// Not once an hour: Calendar::Update sends it each time it moves the clock.
	namespace HourPassed
	{
		struct Event
		{};
		static_assert(std::is_empty_v<Event>);

		[[nodiscard]] inline BSTEventSource<Event>* GetEventSource()
		{
			using func_t = decltype(&HourPassed::GetEventSource);
			static REL::Relocation<func_t> func{ REL::RelocationID(1151601, 2228591) };  // VR: checked
			return func();
		}
	}

	namespace LevelIncrease
	{
		struct Event
		{
		public:
			// members
			std::uint32_t newLevel;  // 00
		};
		static_assert(sizeof(Event) == 0x4);

		[[nodiscard]] inline BSTEventSource<Event>* GetEventSource()
		{
			using func_t = decltype(&LevelIncrease::GetEventSource);
			static REL::Relocation<func_t> func{ REL::RelocationID(349120, 2233736) };  // VR: tested
			return func();
		}
	}

	// The loading menu shown (TES::ShowLoadingMenu) or hidden (TES::HideLoadingMenu).
	namespace LoadingStatusChanged
	{
		struct Event
		{
		public:
			// members
			bool isLoading;  // 00
		};
		static_assert(sizeof(Event) == 0x1);

		[[nodiscard]] inline BSTEventSource<Event>* GetEventSource()
		{
			using func_t = decltype(&LoadingStatusChanged::GetEventSource);
			static REL::Relocation<func_t> func{ REL::RelocationID(199922, 2192179) };  // VR: checked
			return func();
		}
	}

	namespace LocalMapCameraUpdate
	{
		struct Event
		{};
		static_assert(std::is_empty_v<Event>);

		[[nodiscard]] inline BSTEventSource<Event>* GetEventSource()
		{
			using func_t = decltype(&LocalMapCameraUpdate::GetEventSource);
			static REL::Relocation<func_t> func{ REL::RelocationID(516248, 2224130) };  // VR: checked
			return func();
		}
	}

	namespace LocationMarkerArrayUpdate
	{
		struct Event
		{
		public:
			// members
			bool shouldClearMapMarkers;  // 00
		};
		static_assert(sizeof(Event) == 0x1);

		[[nodiscard]] inline BSTEventSource<Event>* GetEventSource()
		{
			using func_t = decltype(&LocationMarkerArrayUpdate::GetEventSource);
			static REL::Relocation<func_t> func{ REL::RelocationID(1572555, 2233737) };  // VR: checked
			return func();
		}
	}

	namespace PerkAdded
	{
		struct Event
		{
		public:
			// members
			const Actor*   adder;  // 00 - the actor who has the perk now
			const BGSPerk* perk;   // 08
			std::uint8_t   rank;   // 10
		};
		static_assert(sizeof(Event) == 0x18);

		[[nodiscard]] inline BSTEventSource<Event>* GetEventSource()
		{
			using func_t = decltype(&PerkAdded::GetEventSource);
			static REL::Relocation<func_t> func{ REL::RelocationID(870532, 2206609) };  // VR: checked
			return func();
		}
	}

	namespace PlayerActiveEffectChanged
	{
		enum Status : std::int32_t
		{
			kAdded = 0,
			kRemoved = 1,
			kStatusChanged = 2
		};

		struct Event
		{
		public:
			// members
			BSTSmartPointer<ActiveEffect> effect;  // 00
			Status                        status;  // 08
		};
		static_assert(sizeof(Event) == 0x10);

		[[nodiscard]] inline BSTEventSource<Event>* GetEventSource()
		{
			using func_t = decltype(&PlayerActiveEffectChanged::GetEventSource);
			static REL::Relocation<func_t> func{ REL::RelocationID(304936, 2233740) };  // VR: checked
			return func();
		}
	}

	namespace PlayerAddicted
	{
		struct Event
		{
		public:
			// members
			const AlchemyItem* chem;  // 00
		};
		static_assert(sizeof(Event) == 0x8);

		[[nodiscard]] inline BSTEventSource<Event>* GetEventSource()
		{
			using func_t = decltype(&PlayerAddicted::GetEventSource);
			static REL::Relocation<func_t> func{ REL::VariantID(494381, 2233741, 0xF32AF0) };  // VR: checked
			return func();
		}
	}

	namespace PlayerCharacterQuestEvent
	{
		enum Type : std::int32_t
		{
			kAddObjective = 0,
			kUpdateObjective = 1,
			kRemoveQuest = 2,
			kRemoveQuestTarget = 3,
			kUpdateQuestTarget = 4
		};

		struct Event
		{
		public:
			// members
			Type                        changeType;      // 00
			BGSInstancedQuestObjective* questObjective;  // 08
		};
		static_assert(sizeof(Event) == 0x10);

		[[nodiscard]] inline BSTEventSource<Event>* GetEventSource()
		{
			using func_t = decltype(&PlayerCharacterQuestEvent::GetEventSource);
			static REL::Relocation<func_t> func{ REL::RelocationID(755328, 2233742) };  // VR: checked
			return func();
		}
	}

	namespace PlayerDifficultySettingChanged
	{
		struct Event
		{
		public:
			// members
			std::uint32_t oldDifficulty;  // 00 - DIFFICULTY_LEVEL
			std::uint32_t newDifficulty;  // 04
		};
		static_assert(sizeof(Event) == 0x8);

		[[nodiscard]] inline BSTEventSource<Event>* GetEventSource()
		{
			using func_t = decltype(&PlayerDifficultySettingChanged::GetEventSource);
			static REL::Relocation<func_t> func{ REL::RelocationID(135270, 2233743) };  // VR: checked
			return func();
		}
	}

	namespace PlayerInDialogueChanged
	{
		struct Event
		{
		public:
			// members
			bool isPlayerInDialogue;  // 00
		};
		static_assert(sizeof(Event) == 0x1);

		[[nodiscard]] inline BSTEventSource<Event>* GetEventSource()
		{
			using func_t = decltype(&PlayerInDialogueChanged::GetEventSource);
			static REL::Relocation<func_t> func{ REL::VariantID(1358031, 2233744, 0xF32C30) };  // VR: checked
			return func();
		}
	}

	namespace PlayerLifeStateChanged
	{
		struct Event
		{
		public:
			// members
			ACTOR_LIFE_STATE lifeState;  // 00
		};
		static_assert(sizeof(Event) == 0x4);

		[[nodiscard]] inline BSTEventSource<Event>* GetEventSource()
		{
			using func_t = decltype(&PlayerLifeStateChanged::GetEventSource);
			static REL::Relocation<func_t> func{ REL::RelocationID(998799, 2233745) };  // VR: checked
			return func();
		}
	}

	namespace TESHarvestEvent
	{
		struct ItemHarvested
		{
		public:
			[[nodiscard]] static BSTEventSource<ItemHarvested>* GetEventSource()
			{
				using func_t = decltype(&ItemHarvested::GetEventSource);
				static REL::Relocation<func_t> func{ REL::RelocationID(693088, 2193351) };  // VR: tested
				return func();
			}

			// members
			const TESBoundObject* itemHarvested;       // 00
			TESObjectREFR*        referenceHarvested;  // 08
			const Actor*          harvestedBy;         // 10 - null from TESProduceForm::SetHarvested
		};
		static_assert(sizeof(ItemHarvested) == 0x18);
	}

	namespace TESQuestEvent
	{
		enum Type : std::int32_t
		{
			kUpdateQuestActiveStatus = 0,
			kUpdateQuestEnableStatus = 1,
			kUpdateQuestStageChange = 2,
			kUpdateMiscQuestVisibility = 3
		};

		struct Event
		{
		public:
			// members
			Type      changeType;  // 00
			TESQuest* quest;       // 08
		};
		static_assert(sizeof(Event) == 0x10);

		[[nodiscard]] inline BSTEventSource<Event>* GetEventSource()
		{
			using func_t = decltype(&TESQuestEvent::GetEventSource);
			static REL::Relocation<func_t> func{ REL::RelocationID(476335, 2208010) };  // VR: checked
			return func();
		}
	}

	struct TESCellFullyLoadedEvent
	{
	public:
		[[nodiscard]] static BSTEventSource<TESCellFullyLoadedEvent>* GetEventSource()
		{
			using func_t = decltype(&TESCellFullyLoadedEvent::GetEventSource);
			static REL::Relocation<func_t> func{ REL::VariantID(1534478, 2201824, 0x42A6B0) };  // VR: tested
			return func();
		}

		// members
		TESObjectCELL* cell;  // 00
	};
	static_assert(sizeof(TESCellFullyLoadedEvent) == 0x8);

	// A save loaded (BGSSaveLoadManager::EndLoadGame).
	struct TESLoadGameEvent
	{
	public:
		[[nodiscard]] static BSTEventSource<TESLoadGameEvent>* GetEventSource()
		{
			using func_t = decltype(&TESLoadGameEvent::GetEventSource);
			static REL::Relocation<func_t> func{ REL::VariantID(823570, 2201848, 0x42B5B0) };  // VR: tested
			return func();
		}
	};
	static_assert(sizeof(TESLoadGameEvent) == 0x1);

	struct TESLocationClearedEvent
	{
	public:
		[[nodiscard]] static BSTEventSource<TESLocationClearedEvent>* GetEventSource()
		{
			using func_t = decltype(&TESLocationClearedEvent::GetEventSource);
			static REL::Relocation<func_t> func{ REL::RelocationID(463910, 2201849) };  // VR: tested
			return func();
		}

		// members
		const BGSLocation* location;  // 00
	};
	static_assert(sizeof(TESLocationClearedEvent) == 0x8);

	// A stat of the Pip-Boy's log with its new value.
	struct TESTrackedStatsEvent
	{
	public:
		[[nodiscard]] static BSTEventSource<TESTrackedStatsEvent>* GetEventSource()
		{
			using func_t = decltype(&TESTrackedStatsEvent::GetEventSource);
			static REL::Relocation<func_t> func{ REL::RelocationID(257918, 2201876) };  // VR: checked
			return func();
		}

		// members
		BSFixedString stat;   // 00
		std::int32_t  value;  // 08
	};
	static_assert(sizeof(TESTrackedStatsEvent) == 0x10);

	// Sent when an item's unique ID changes because it moved: TESObjectREFR::AddInventoryItem gives it the new owner's next ID.
	struct TESUniqueIDChangeEvent
	{
	public:
		[[nodiscard]] static BSTEventSource<TESUniqueIDChangeEvent>* GetEventSource()
		{
			using func_t = decltype(&TESUniqueIDChangeEvent::GetEventSource);
			static REL::Relocation<func_t> func{ REL::RelocationID(43761, 2201881) };  // VR: tested
			return func();
		}

		// Sends the event to every sink (TESObjectREFR_Events::SendUniqueIDChange). The argument order is the engine's.
		static void Send(std::uint16_t a_oldUniqueID, TESFormID a_oldOwnerID, std::uint16_t a_newUniqueID, TESFormID a_newOwnerID, TESFormID a_baseObjectID)
		{
			using func_t = decltype(&TESUniqueIDChangeEvent::Send);
			static REL::Relocation<func_t> func{ REL::RelocationID(948211, 2201743) };  // VR: tested
			return func(a_oldUniqueID, a_oldOwnerID, a_newUniqueID, a_newOwnerID, a_baseObjectID);
		}

		// members
		TESFormID     oldOwnerID;    // 00
		TESFormID     newOwnerID;    // 04
		TESFormID     baseObjectID;  // 08
		std::uint16_t oldUniqueID;   // 0C
		std::uint16_t newUniqueID;   // 0E
	};
	static_assert(sizeof(TESUniqueIDChangeEvent) == 0x10);

	class PlayerCrosshairModeEvent :
		public BSTValueEvent<CrosshairMode>  // 00
	{
	private:
		using EventSource_t = BSTGlobalEvent::EventSource<PlayerCrosshairModeEvent>;

	public:
		[[nodiscard]] static EventSource_t* GetEventSource()
		{
			static REL::Relocation<EventSource_t**> singleton{ REL::RelocationID(1231665, 2694517, 1231665, 4801808) };  // VR: tested
			if (!*singleton) {
				*singleton = new EventSource_t(&BSTGlobalEvent::GetSingleton()->eventSourceSDMKiller);
			}
			return *singleton;
		}
	};
	static_assert(sizeof(PlayerCrosshairModeEvent) == 0x08);

	// Sent once for every update of the player.
	struct PlayerUpdateEvent
	{
	private:
		using EventSource_t = BSTGlobalEvent::EventSource<PlayerUpdateEvent>;

	public:
		[[nodiscard]] static EventSource_t* GetEventSource()
		{
			static REL::Relocation<EventSource_t**> singleton{ REL::RelocationID(587138, 2697300, 587138, 4804675) };  // VR: checked
			if (!*singleton) {
				*singleton = new EventSource_t(&BSTGlobalEvent::GetSingleton()->eventSourceSDMKiller);
			}
			return *singleton;
		}
	};
	static_assert(std::is_empty_v<PlayerUpdateEvent>);

	struct HUDSubtitleDisplayData
	{
	public:
		[[nodiscard]] bool operator==(const HUDSubtitleDisplayData& a_rhs) const { return speakerName == a_rhs.speakerName && subtitleText == a_rhs.subtitleText; }

		// members
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
		std::uint32_t unk00;  // VR 00
#endif
		BSFixedStringCS speakerName;   // 00, VR 08
		BSFixedStringCS subtitleText;  // 08, VR 10
	};
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
	static_assert(sizeof(HUDSubtitleDisplayData) == 0x18);
#else
	static_assert(sizeof(HUDSubtitleDisplayData) == 0x10);
#endif

	// The subtitle on the screen; no value when it goes away.
	class HUDSubtitleDisplayEvent :
		public BSTValueEvent<HUDSubtitleDisplayData>  // 00
	{
	private:
		using EventSource_t = BSTGlobalEvent::EventSource<HUDSubtitleDisplayEvent>;

	public:
		[[nodiscard]] static EventSource_t* GetEventSource()
		{
			static REL::Relocation<EventSource_t**> singleton{ REL::VariantID(53894, 2696413, 0x5AC89F8, 4803704) };  // VR: checked
			if (!*singleton) {
				*singleton = new EventSource_t(&BSTGlobalEvent::GetSingleton()->eventSourceSDMKiller);
			}
			return *singleton;
		}
	};
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
	static_assert(sizeof(HUDSubtitleDisplayEvent) == 0x20);
#else
	static_assert(sizeof(HUDSubtitleDisplayEvent) == 0x18);
#endif

	struct XPChangeData
	{
	public:
		// members
		std::uint32_t playerLevel;              // 00
		float         initialExperiencePoints;  // 04
		float         experiencePointsAdded;    // 08
		bool          syncedXP;                 // 0C
	};
	static_assert(sizeof(XPChangeData) == 0x10);

	// A quest or objective message of the HUD, as SendHUDMessage's functions send it.
	struct HUDNotificationEvent
	{
	private:
		using EventSource_t = BSTGlobalEvent::EventSource<HUDNotificationEvent>;

	public:
		[[nodiscard]] static EventSource_t* GetEventSource()
		{
			static REL::Relocation<EventSource_t**> singleton{ REL::RelocationID(457958, 2695746, 457958, 4803037) };  // VR: checked
			if (!*singleton) {
				*singleton = new EventSource_t(&BSTGlobalEvent::GetSingleton()->eventSourceSDMKiller);
			}
			return *singleton;
		}

		// members
		BSFixedString             messageType;           // 00
		BSFixedStringCS           messageTitle;          // 08
		TESQuest*                 quest;                 // 10
		BGSQuestObjective*        objective;             // 18
		const MapMarkerData*      markerData;            // 20
		BSTOptional<XPChangeData> xpChange;              // 28
		bool                      suppressNotification;  // 3C
	};
	static_assert(sizeof(HUDNotificationEvent) == 0x40);

	class TESInitScriptEvent
	{
	public:
		[[nodiscard]] static BSTEventSource<TESInitScriptEvent>* GetEventSource()
		{
			using func_t = decltype(&TESInitScriptEvent::GetEventSource);
			static REL::Relocation<func_t> func{ REL::RelocationID(1542080, 2201846) };  // VR: tested
			return func();
		}

		// Members
		TESObjectREFR* hObjectInitialized;  // 00
	};
	static_assert(sizeof(TESInitScriptEvent) == 0x08);

	class TESInitScriptEventSource : public BSTEventSource<TESInitScriptEvent>
	{
	public:
		[[nodiscard]] static TESInitScriptEventSource* GetSingleton()
		{
			static REL::Relocation<TESInitScriptEventSource*> singleton{ REL::VariantID(444105, 2691330, 0x5A398F0, 4798623) };  // VR: checked
			return singleton.get();
		}
	};
}
