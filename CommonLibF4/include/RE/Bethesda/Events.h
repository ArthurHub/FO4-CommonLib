#pragma once

#include "RE/Bethesda/BSFixedString.h"
#include "RE/Bethesda/BSPointerHandle.h"
#include "RE/Bethesda/BSTArray.h"
#include "RE/Bethesda/BSTEvent.h"
#include "RE/Bethesda/BSTSmartPointer.h"
#include "RE/Bethesda/TESObjectREFRs.h"
#include "RE/Bethesda/UserEvents.h"
#include "RE/Havok/hkVector4.h"
#include "RE/NetImmerse/NiColor.h"
#include "RE/NetImmerse/NiMatrix3.h"
#include "RE/NetImmerse/NiPoint.h"
#include "RE/NetImmerse/NiSmartPointer.h"
#include "RE/Scaleform/GFx/GFx_Player.h"

namespace RE
{
	class BGSExplosion;
	class TESObjectWEAP;

	enum class ACTOR_COMBAT_STATE : std::int32_t;
	enum class ACTOR_LIFE_STATE;
	enum class CrosshairMode;

	class ActiveEffect;
	class Actor;
	class ActorValueInfo;
	class AlchemyItem;
	class bhkNPCollisionObject;
	class BGSInstancedQuestObjective;
	class BGSKeyword;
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

	namespace BGSMod::Attachment
	{
		class Mod;
	}

	namespace BSCoreMessage
	{
		struct Event;
	}

	namespace REFREventCallbacks
	{
		class IEventCallback;
	}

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
		struct ThreadEvent;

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

		/**
		 * Adds a listener to the start and the end of the engine's threads. It is called on that thread. The first
		 * registration makes the source.
		 */
		static void RegisterSink(BSTEventSink<ThreadEvent>* a_sink)
		{
			using func_t = decltype(&BSThreadEvent::RegisterSink);
			static REL::Relocation<func_t> func{ REL::RelocationID(1159379, 2268181) };  // VR: checked
			return func(a_sink);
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
	private:
		using EventSource_t = BSTGlobalEvent::EventSource<CurrentRadsDisplayMagnitude>;

	public:
		[[nodiscard]] static EventSource_t* GetEventSource()
		{
			static REL::Relocation<EventSource_t**> singleton{ REL::RelocationID(271155, 2696174, 271155, 4803465) };  // VR: tested
			if (!*singleton) {
				*singleton = new EventSource_t(&BSTGlobalEvent::GetSingleton()->eventSourceSDMKiller);
			}
			return *singleton;
		}
	};
	static_assert(sizeof(CurrentRadsDisplayMagnitude) == 0x08);

	class CurrentRadsPercentOfLethal :
		public BSTValueEvent<float>
	{
	private:
		using EventSource_t = BSTGlobalEvent::EventSource<CurrentRadsPercentOfLethal>;

	public:
		[[nodiscard]] static EventSource_t* GetEventSource()
		{
			static REL::Relocation<EventSource_t**> singleton{ REL::RelocationID(554041, 2695971, 554041, 4803262) };  // VR: tested
			if (!*singleton) {
				*singleton = new EventSource_t(&BSTGlobalEvent::GetSingleton()->eventSourceSDMKiller);
			}
			return *singleton;
		}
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

	/**
	 * What the activation prompt shows: the name of what the player looks at and the labels of its two buttons.
	 * VR's PrimaryHUDRolloverStateData is this.
	 */
	struct ShowRolloverParameters
	{
	public:
		// members
		BSFixedString rolloverName;           // 00 - RolloverName_tf's text; empty hides it
		BSFixedString activateButtonText;     // 08 - ActivateButton's label; empty hides the button
		BSFixedString secondButtonText;       // 10 - PlayHolotapeButton's label (Transfer, Play...); empty hides it
		bool          activateButtonEnabled;  // 18
		bool          secondButtonEnabled;    // 19
		bool          holotape;               // 1A - with no secondButtonText: shows the second button with the game's own label
		bool          showLegendaryIcon;      // 1B - LegendaryIcon_mc
		bool          showTaggedIcon;         // 1C - TaggedForSearchIcon_mc
		std::int32_t  inputContextOverride;   // 20
	};
	static_assert(sizeof(ShowRolloverParameters) == 0x28);

#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
	// VR only: the activation text of what the primary hand points at. RENAMED: its members were unk00..unk20.
	using PrimaryHUDRolloverStateData = ShowRolloverParameters;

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

		/**
		 * Sends TerminalHacked::Event for a_terminal through GetEventSource().
		 */
		static void NotifyOfTerminalHacked(const ObjectRefHandle& a_terminal)
		{
			using func_t = decltype(&TerminalHacked::NotifyOfTerminalHacked);
			static REL::Relocation<func_t> func{ REL::RelocationID(1449174, 2232866) };  // VR: tested
			return func(a_terminal);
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
			static REL::Relocation<func_t> func{ REL::RelocationID(1251703, 2201838) };  // VR: tested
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
			static REL::Relocation<func_t> func{ REL::RelocationID(1327603, 2236846) };  // VR: tested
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

		/**
		 * The damage one attack of a_weapon with a_ammo by a_aggressor on a_target would do: the healthDamage of a HitData
		 * set up with kPredictBaseDamage, scaled for a kChargingReload weapon, plus the damage of the explosion its
		 * projectile carries. Nothing is applied.
		 */
		[[nodiscard]] static float PredictBaseDamage(Actor* a_aggressor, Actor* a_target, const BGSObjectInstanceT<TESObjectWEAP>& a_weapon, TESAmmo* a_ammo)
		{
			using func_t = decltype(&HitData::PredictBaseDamage);
			static REL::Relocation<func_t> func{ REL::RelocationID(233343, 2236853) };  // VR: tested
			return func(a_aggressor, a_target, a_weapon, a_ammo);
		}

		/**
		* Rolls the critical hit and adds its damage; the hit's callers read healthDamage right after.
		*/
		[[nodiscard]] float DetermineCriticalDamage()
		{
			using func_t = decltype(&HitData::DetermineCriticalDamage);
			static REL::Relocation<func_t> func{ REL::RelocationID(470088, 2236866) };  // VR: tested
			return func(this);
		}

		/**
		* The stagger the hit causes.
		*/
		[[nodiscard]] STAGGER_MAGNITUDE CalculateStagger(Actor* a_aggressor, Actor* a_target)
		{
			using func_t = decltype(&HitData::CalculateStagger);
			static REL::Relocation<func_t> func{ REL::RelocationID(271587, 2236854) };  // VR: tested
			return func(this, a_aggressor, a_target);
		}

		/**
		* Copies a_other into this hit.
		*/
		void Copy(const HitData& a_other)
		{
			using func_t = decltype(&HitData::Copy);
			static REL::Relocation<func_t> func{ REL::RelocationID(123210, 2236860) };  // VR: tested
			return func(this, a_other);
		}

		/**
		 * Puts the attacker's perks, sneak attack and critical into the damage of a hit whose weapon and actors are set; part of how
		 * the game fills a hit, so a second call multiplies again.
		 */
		void AdjustAttackDamage()
		{
			using func_t = decltype(&HitData::AdjustAttackDamage);
			static REL::Relocation<func_t> func{ REL::RelocationID(1364261, 2236864) };  // VR: checked
			return func(this);
		}

		/**
		 * Fills the hit of an explosion on a_target: a_damage times a_mult, then what criticals, resistances and difficulty make of
		 * it. a_attacker may be null.
		 */
		void InitializeExplosionData(Actor* a_attacker, Actor* a_target, const BGSObjectInstanceT<TESObjectWEAP>& a_weapon, BGSExplosion& a_explosion, float a_damage, float a_mult)
		{
			using func_t = decltype(&HitData::InitializeExplosionData);
			static REL::Relocation<func_t> func{ REL::RelocationID(568163, 2236849) };  // VR: tested
			return func(this, a_attacker, a_target, a_weapon, a_explosion, a_damage, a_mult);
		}

		/**
		 * Multiplies the damage by the hit body part's own, as a headshot's. Nothing without a damaged limb.
		 */
		void MultLimbDamage()
		{
			using func_t = decltype(&HitData::MultLimbDamage);
			static REL::Relocation<func_t> func{ REL::RelocationID(1300407, 2236872) };  // VR: tested
			return func(this);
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
			static REL::Relocation<func_t> func{ REL::RelocationID(1292566, 2236841) };  // VR: checked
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
			static REL::Relocation<func_t> func{ REL::RelocationID(1411899, 2201886) };  // VR: tested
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
			static REL::Relocation<func_t> func{ REL::VariantID(1327824, 2201851, 0x42B790) };  // VR: tested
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
			static REL::Relocation<func_t> func{ REL::VariantID(609604, 2201853, 0x42B8D0) };  // VR: tested
			return func();
		}

		/**
		 * Sends the event for a reference to every sink (TESObjectREFR_Events::SendObjectLoaded). The game sends one
		 * itself only for a reference that tracks load events (form flag 0x400000, or in a quest alias).
		 */
		static void Send(TESFormID a_formID, bool a_loaded)
		{
			using func_t = decltype(&TESObjectLoadedEvent::Send);
			static REL::Relocation<func_t> func{ REL::RelocationID(1022934, 2201668) };  // VR: tested
			return func(a_formID, a_loaded);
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
			static REL::Relocation<func_t> func{ REL::RelocationID(378134, 2230879) };  // VR: tested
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
			static REL::Relocation<func_t> func{ REL::RelocationID(191995, 2230880) };  // VR: verified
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
			static REL::Relocation<func_t> func{ REL::RelocationID(1052896, 2231216) };  // VR: tested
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
			static REL::Relocation<func_t> func{ REL::VariantID(486756, 2233716, 0xF31D30) };  // VR: verified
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
			static REL::Relocation<func_t> func{ REL::RelocationID(642340, 2198633) };  // VR: tested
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
			static REL::Relocation<func_t> func{ REL::RelocationID(632277, 2233721) };  // VR: verified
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
			static REL::Relocation<func_t> func{ REL::VariantID(1496150, 2233723, 0xF320F0) };  // VR: tested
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
			static REL::Relocation<func_t> func{ REL::RelocationID(58711, 2233728) };  // VR: tested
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
			static REL::Relocation<func_t> func{ REL::RelocationID(1151601, 2228591) };  // VR: tested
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
			static REL::Relocation<func_t> func{ REL::RelocationID(349120, 2233736) };  // VR: verified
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
			static REL::Relocation<func_t> func{ REL::RelocationID(199922, 2192179) };  // VR: tested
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
			static REL::Relocation<func_t> func{ REL::RelocationID(516248, 2224130) };  // VR: tested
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
			static REL::Relocation<func_t> func{ REL::RelocationID(1572555, 2233737) };  // VR: tested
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
			static REL::Relocation<func_t> func{ REL::RelocationID(870532, 2206609) };  // VR: tested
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
			static REL::Relocation<func_t> func{ REL::RelocationID(304936, 2233740) };  // VR: tested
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
			static REL::Relocation<func_t> func{ REL::VariantID(494381, 2233741, 0xF32AF0) };  // VR: tested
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
			static REL::Relocation<func_t> func{ REL::RelocationID(755328, 2233742) };  // VR: tested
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
			static REL::Relocation<func_t> func{ REL::RelocationID(135270, 2233743) };  // VR: tested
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
			static REL::Relocation<func_t> func{ REL::VariantID(1358031, 2233744, 0xF32C30) };  // VR: tested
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
			static REL::Relocation<func_t> func{ REL::RelocationID(998799, 2233745) };  // VR: tested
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
			static REL::Relocation<func_t> func{ REL::RelocationID(476335, 2208010) };  // VR: tested
			return func();
		}
	}

	struct TESCellFullyLoadedEvent
	{
	public:
		[[nodiscard]] static BSTEventSource<TESCellFullyLoadedEvent>* GetEventSource()
		{
			using func_t = decltype(&TESCellFullyLoadedEvent::GetEventSource);
			static REL::Relocation<func_t> func{ REL::VariantID(1534478, 2201824, 0x42A6B0) };  // VR: verified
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
			static REL::Relocation<func_t> func{ REL::RelocationID(463910, 2201849) };  // VR: verified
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
			static REL::Relocation<func_t> func{ REL::RelocationID(257918, 2201876) };  // VR: tested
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
			static REL::Relocation<func_t> func{ REL::RelocationID(43761, 2201881) };  // VR: checked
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
			static REL::Relocation<EventSource_t**> singleton{ REL::RelocationID(587138, 2697300, 587138, 4804675) };  // VR: tested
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
			static REL::Relocation<EventSource_t**> singleton{ REL::VariantID(53894, 2696413, 0x5AC89F8, 4803704) };  // VR: tested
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
			static REL::Relocation<EventSource_t**> singleton{ REL::RelocationID(457958, 2695746, 457958, 4803037) };  // VR: tested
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
			static REL::Relocation<TESInitScriptEventSource*> singleton{ REL::VariantID(444105, 2691330, 0x5A398F0, 4798623) };  // VR: tested
			return singleton.get();
		}
	};

	// The game paused or resumed by MenuControls::ForcePauseGame / ForceResumeGame.
	struct BGSAppPausedEvent
	{
	private:
		using EventSource_t = BSTGlobalEvent::EventSource<BGSAppPausedEvent>;

	public:
		[[nodiscard]] static EventSource_t* GetEventSource()
		{
			static REL::Relocation<EventSource_t**> singleton{ REL::RelocationID(304210, 2701675, 304210, 2701675) };  // VR: tested
			if (!*singleton) {
				*singleton = new EventSource_t(&BSTGlobalEvent::GetSingleton()->eventSourceSDMKiller);
			}
			return *singleton;
		}

		// members
		bool paused;  // 00
	};
	static_assert(sizeof(BGSAppPausedEvent) == 0x1);

	struct BGSOnPlayerCompanionDismiss
	{
	public:
		[[nodiscard]] static BSTEventSource<BGSOnPlayerCompanionDismiss>* GetEventSource()
		{
			using func_t = decltype(&BGSOnPlayerCompanionDismiss::GetEventSource);
			static REL::Relocation<func_t> func{ REL::VariantID(448593, 2201805, 0x429A30) };  // VR: tested
			return func();
		}

		// members
		NiPointer<TESObjectREFR> ref;  // 00
	};
	static_assert(sizeof(BGSOnPlayerCompanionDismiss) == 0x8);

	struct BGSOnPlayerCreateRobotEvent
	{
	public:
		[[nodiscard]] static BSTEventSource<BGSOnPlayerCreateRobotEvent>* GetEventSource()
		{
			using func_t = decltype(&BGSOnPlayerCreateRobotEvent::GetEventSource);
			static REL::Relocation<func_t> func{ REL::VariantID(89625, 2201806, 0x429AD0) };  // VR: tested
			return func();
		}

		// members
		NiPointer<TESObjectREFR> ref;  // 00
	};
	static_assert(sizeof(BGSOnPlayerCreateRobotEvent) == 0x8);

	struct BGSOnPlayerEnterVertibirdEvent
	{
	public:
		[[nodiscard]] static BSTEventSource<BGSOnPlayerEnterVertibirdEvent>* GetEventSource()
		{
			using func_t = decltype(&BGSOnPlayerEnterVertibirdEvent::GetEventSource);
			static REL::Relocation<func_t> func{ REL::VariantID(1312499, 2201807, 0x429B70) };  // VR: tested
			return func();
		}

		// members
		NiPointer<TESObjectREFR> ref;  // 00
	};
	static_assert(sizeof(BGSOnPlayerEnterVertibirdEvent) == 0x8);

	struct BGSOnPlayerFallLongDistances
	{
	public:
		[[nodiscard]] static BSTEventSource<BGSOnPlayerFallLongDistances>* GetEventSource()
		{
			using func_t = decltype(&BGSOnPlayerFallLongDistances::GetEventSource);
			static REL::Relocation<func_t> func{ REL::RelocationID(953392, 2201808) };  // VR: tested
			return func();
		}

		// members
		float damage;  // 00 - of the fall, before the actor takes it
	};
	static_assert(sizeof(BGSOnPlayerFallLongDistances) == 0x4);

	struct BGSOnPlayerFireWeaponEvent
	{
	public:
		[[nodiscard]] static BSTEventSource<BGSOnPlayerFireWeaponEvent>* GetEventSource()
		{
			using func_t = decltype(&BGSOnPlayerFireWeaponEvent::GetEventSource);
			static REL::Relocation<func_t> func{ REL::VariantID(594318, 2201809, 0x429CB0) };  // VR: tested
			return func();
		}

		// members
		TESBoundObject* object;  // 00
	};
	static_assert(sizeof(BGSOnPlayerFireWeaponEvent) == 0x8);

	struct BGSOnPlayerHealTeammateEvent
	{
	public:
		[[nodiscard]] static BSTEventSource<BGSOnPlayerHealTeammateEvent>* GetEventSource()
		{
			using func_t = decltype(&BGSOnPlayerHealTeammateEvent::GetEventSource);
			static REL::Relocation<func_t> func{ REL::VariantID(234967, 2201810, 0x429D50) };  // VR: tested
			return func();
		}

		// members
		NiPointer<TESObjectREFR> ref;  // 00
	};
	static_assert(sizeof(BGSOnPlayerHealTeammateEvent) == 0x8);

	struct BGSOnPlayerModArmorWeaponEvent
	{
	public:
		[[nodiscard]] static BSTEventSource<BGSOnPlayerModArmorWeaponEvent>* GetEventSource()
		{
			using func_t = decltype(&BGSOnPlayerModArmorWeaponEvent::GetEventSource);
			static REL::Relocation<func_t> func{ REL::VariantID(1457918, 2201811, 0x429E90) };  // VR: tested
			return func();
		}

		// members
		TESBoundObject*          object;  // 00
		BGSMod::Attachment::Mod* mod;     // 08
	};
	static_assert(sizeof(BGSOnPlayerModArmorWeaponEvent) == 0x10);

	struct BGSOnPlayerModRobotEvent
	{
	public:
		[[nodiscard]] static BSTEventSource<BGSOnPlayerModRobotEvent>* GetEventSource()
		{
			using func_t = decltype(&BGSOnPlayerModRobotEvent::GetEventSource);
			static REL::Relocation<func_t> func{ REL::RelocationID(1098671, 2201812) };  // VR: tested
			return func();
		}

		// members
		NiPointer<TESObjectREFR> ref;  // 00
		BGSMod::Attachment::Mod* mod;  // 08
	};
	static_assert(sizeof(BGSOnPlayerModRobotEvent) == 0x10);

	struct BGSOnPlayerSwimmingEvent
	{
	public:
		[[nodiscard]] static BSTEventSource<BGSOnPlayerSwimmingEvent>* GetEventSource()
		{
			using func_t = decltype(&BGSOnPlayerSwimmingEvent::GetEventSource);
			static REL::Relocation<func_t> func{ REL::VariantID(739665, 2201813, 0x429FD0) };  // VR: tested
			return func();
		}
	};
	static_assert(std::is_empty_v<BGSOnPlayerSwimmingEvent>);

	struct BGSOnPlayerUseWorkBenchEvent
	{
	public:
		[[nodiscard]] static BSTEventSource<BGSOnPlayerUseWorkBenchEvent>* GetEventSource()
		{
			using func_t = decltype(&BGSOnPlayerUseWorkBenchEvent::GetEventSource);
			static REL::Relocation<func_t> func{ REL::VariantID(379998, 2201814, 0x42A070) };  // VR: tested
			return func();
		}

		// members
		NiPointer<TESObjectREFR> ref;  // 00
	};
	static_assert(sizeof(BGSOnPlayerUseWorkBenchEvent) == 0x8);

	struct BGSOnSpeechChallengeAvailable
	{
	public:
		[[nodiscard]] static BSTEventSource<BGSOnSpeechChallengeAvailable>* GetEventSource()
		{
			using func_t = decltype(&BGSOnSpeechChallengeAvailable::GetEventSource);
			static REL::Relocation<func_t> func{ REL::VariantID(20387, 2201815, 0x42A110) };  // VR: tested
			return func();
		}

		// members
		NiPointer<TESObjectREFR> ref;  // 00
	};
	static_assert(sizeof(BGSOnSpeechChallengeAvailable) == 0x8);

	struct BGSRadiationDamageEvent
	{
	public:
		[[nodiscard]] static BSTEventSource<BGSRadiationDamageEvent>* GetEventSource()
		{
			using func_t = decltype(&BGSRadiationDamageEvent::GetEventSource);
			static REL::Relocation<func_t> func{ REL::RelocationID(1244003, 2201816) };  // VR: tested
			return func();
		}

		// members
		NiPointer<TESObjectREFR> ref;       // 00
		bool                     ingested;  // 08 - the effect's resistance is the one to ingested radiation
	};
	static_assert(sizeof(BGSRadiationDamageEvent) == 0x10);

	struct HolotapePlayEvent
	{
	public:
		[[nodiscard]] static BSTEventSource<HolotapePlayEvent>* GetEventSource()
		{
			using func_t = decltype(&HolotapePlayEvent::GetEventSource);
			static REL::Relocation<func_t> func{ REL::RelocationID(525346, 2201818) };  // VR: tested
			return func();
		}

		// members
		NiPointer<TESObjectREFR> holotapeRef;       // 00
		NiPointer<TESObjectREFR> terminalRef;       // 08 - what plays it
		std::uint32_t            holotapeFormID;    // 10
		std::uint16_t            holotapeUniqueID;  // 14
	};
	static_assert(sizeof(HolotapePlayEvent) == 0x18);

	struct TESActiveEffectApplyRemoveEvent
	{
	public:
		[[nodiscard]] static BSTEventSource<TESActiveEffectApplyRemoveEvent>* GetEventSource()
		{
			using func_t = decltype(&TESActiveEffectApplyRemoveEvent::GetEventSource);
			static REL::Relocation<func_t> func{ REL::RelocationID(1388854, 2201820) };  // VR: tested
			return func();
		}

		// members
		NiPointer<TESObjectREFR> casterRef;             // 00
		NiPointer<TESObjectREFR> targetRef;             // 08
		std::uint16_t            activeEffectUniqueID;  // 10
		bool                     applied;               // 12 - else removed
	};
	static_assert(sizeof(TESActiveEffectApplyRemoveEvent) == 0x18);

	struct TESActorLocationChangeEvent
	{
	public:
		[[nodiscard]] static BSTEventSource<TESActorLocationChangeEvent>* GetEventSource()
		{
			using func_t = decltype(&TESActorLocationChangeEvent::GetEventSource);
			static REL::Relocation<func_t> func{ REL::VariantID(1029687, 2201821, 0x42A4D0) };  // VR: tested
			return func();
		}

		// members
		NiPointer<TESObjectREFR> ref;     // 00
		BGSLocation*             oldLoc;  // 08 - the location the actor left (null for none)
		BGSLocation*             newLoc;  // 10 - the location it is in now (null for none)
	};
	static_assert(sizeof(TESActorLocationChangeEvent) == 0x18);

	struct TESBookReadEvent
	{
	public:
		[[nodiscard]] static BSTEventSource<TESBookReadEvent>* GetEventSource()
		{
			using func_t = decltype(&TESBookReadEvent::GetEventSource);
			static REL::Relocation<func_t> func{ REL::RelocationID(670837, 2201822) };  // VR: tested
			return func();
		}

		// members
		NiPointer<TESObjectREFR> ref;       // 00
		std::uint32_t            ownerID;   // 08 - a book read from an inventory: its unique ID's owner (ExtraDataList::GetUniqueID), else 0
		std::uint16_t            uniqueID;  // 0C - and its unique ID, else 0
	};
	static_assert(sizeof(TESBookReadEvent) == 0x10);

	struct TESCellReadyToApplyDecalsEvent
	{
	public:
		[[nodiscard]] static BSTEventSource<TESCellReadyToApplyDecalsEvent>* GetEventSource()
		{
			using func_t = decltype(&TESCellReadyToApplyDecalsEvent::GetEventSource);
			static REL::Relocation<func_t> func{ REL::VariantID(1175067, 2201825, 0x42A750) };  // VR: tested
			return func();
		}

		// members
		TESObjectCELL* cell;  // 00
	};
	static_assert(sizeof(TESCellReadyToApplyDecalsEvent) == 0x8);

	struct TESCombatEvent
	{
	public:
		[[nodiscard]] static BSTEventSource<TESCombatEvent>* GetEventSource()
		{
			using func_t = decltype(&TESCombatEvent::GetEventSource);
			static REL::Relocation<func_t> func{ REL::VariantID(815924, 2201826, 0x42A7F0) };  // VR: tested
			return func();
		}

		// members
		NiPointer<TESObjectREFR>                       actor;        // 00 - the actor whose combat state changed
		NiPointer<TESObjectREFR>                       target;       // 08 - its combat target
		REX::EnumSet<ACTOR_COMBAT_STATE, std::int32_t> combatState;  // 10
	};
	static_assert(sizeof(TESCombatEvent) == 0x18);

	struct TESCommandModeCompleteCommandEvent
	{
	public:
		[[nodiscard]] static BSTEventSource<TESCommandModeCompleteCommandEvent>* GetEventSource()
		{
			using func_t = decltype(&TESCommandModeCompleteCommandEvent::GetEventSource);
			static REL::Relocation<func_t> func{ REL::VariantID(456275, 2201827, 0x42A890) };  // VR: tested
			return func();
		}

		// members
		NiPointer<TESObjectREFR> sourceRef;    // 00
		NiPointer<TESObjectREFR> targetRef;    // 08
		std::int32_t             commandType;  // 10
	};
	static_assert(sizeof(TESCommandModeCompleteCommandEvent) == 0x18);

	struct TESCommandModeEnterEvent
	{
	public:
		[[nodiscard]] static BSTEventSource<TESCommandModeEnterEvent>* GetEventSource()
		{
			using func_t = decltype(&TESCommandModeEnterEvent::GetEventSource);
			static REL::Relocation<func_t> func{ REL::VariantID(97273, 2201828, 0x42A930) };  // VR: tested
			return func();
		}

		// members
		NiPointer<TESObjectREFR> ref;  // 00
	};
	static_assert(sizeof(TESCommandModeEnterEvent) == 0x8);

	struct TESCommandModeExitEvent
	{
	public:
		[[nodiscard]] static BSTEventSource<TESCommandModeExitEvent>* GetEventSource()
		{
			using func_t = decltype(&TESCommandModeExitEvent::GetEventSource);
			static REL::Relocation<func_t> func{ REL::VariantID(1320161, 2201829, 0x42A9D0) };  // VR: tested
			return func();
		}

		// members
		NiPointer<TESObjectREFR> ref;  // 00
	};
	static_assert(sizeof(TESCommandModeExitEvent) == 0x8);

	struct TESCommandModeGiveCommandEvent
	{
	public:
		[[nodiscard]] static BSTEventSource<TESCommandModeGiveCommandEvent>* GetEventSource()
		{
			using func_t = decltype(&TESCommandModeGiveCommandEvent::GetEventSource);
			static REL::Relocation<func_t> func{ REL::VariantID(960995, 2201830, 0x42AA70) };  // VR: tested
			return func();
		}

		// members
		NiPointer<TESObjectREFR> sourceRef;    // 00
		NiPointer<TESObjectREFR> targetRef;    // 08
		std::int32_t             commandType;  // 10
	};
	static_assert(sizeof(TESCommandModeGiveCommandEvent) == 0x18);

	struct TESConsciousnessEvent
	{
	public:
		[[nodiscard]] static BSTEventSource<TESConsciousnessEvent>* GetEventSource()
		{
			using func_t = decltype(&TESConsciousnessEvent::GetEventSource);
			static REL::Relocation<func_t> func{ REL::RelocationID(601920, 2201831) };  // VR: tested
			return func();
		}

		// members
		NiPointer<TESObjectREFR> ref;          // 00
		bool                     unconscious;  // 08 - true when knocked out, false when it wakes
	};
	static_assert(sizeof(TESConsciousnessEvent) == 0x10);

	struct TESDeferredKillEvent
	{
	public:
		[[nodiscard]] static BSTEventSource<TESDeferredKillEvent>* GetEventSource()
		{
			using func_t = decltype(&TESDeferredKillEvent::GetEventSource);
			static REL::Relocation<func_t> func{ REL::VariantID(1106254, 2201834, 0x42ACF0) };  // VR: tested
			return func();
		}

		// members
		NiPointer<TESObjectREFR> dyingActorRef;   // 00
		NiPointer<TESObjectREFR> killerActorRef;  // 08
	};
	static_assert(sizeof(TESDeferredKillEvent) == 0x10);

	struct TESDestructionStageChangedEvent
	{
	public:
		[[nodiscard]] static BSTEventSource<TESDestructionStageChangedEvent>* GetEventSource()
		{
			using func_t = decltype(&TESDestructionStageChangedEvent::GetEventSource);
			static REL::Relocation<func_t> func{ REL::VariantID(747291, 2201835, 0x42AD90) };  // VR: tested
			return func();
		}

		// members
		NiPointer<TESObjectREFR> ref;       // 00
		std::uint32_t            oldStage;  // 08
		std::uint32_t            newStage;  // 0C
	};
	static_assert(sizeof(TESDestructionStageChangedEvent) == 0x10);

	struct TESEnterBleedoutEvent
	{
	public:
		[[nodiscard]] static BSTEventSource<TESEnterBleedoutEvent>* GetEventSource()
		{
			using func_t = decltype(&TESEnterBleedoutEvent::GetEventSource);
			static REL::Relocation<func_t> func{ REL::VariantID(387731, 2201836, 0x42AE30) };  // VR: tested
			return func();
		}

		// members
		NiPointer<TESObjectREFR> ref;  // 00
	};
	static_assert(sizeof(TESEnterBleedoutEvent) == 0x8);

	struct TESEscortWaitStartEvent
	{
	public:
		[[nodiscard]] static BSTEventSource<TESEscortWaitStartEvent>* GetEventSource()
		{
			using func_t = decltype(&TESEscortWaitStartEvent::GetEventSource);
			static REL::Relocation<func_t> func{ REL::VariantID(892350, 2201839, 0x42B010) };  // VR: tested
			return func();
		}

		// members
		NiPointer<TESObjectREFR> ref;  // 00
	};
	static_assert(sizeof(TESEscortWaitStartEvent) == 0x8);

	struct TESEscortWaitStopEvent
	{
	public:
		[[nodiscard]] static BSTEventSource<TESEscortWaitStopEvent>* GetEventSource()
		{
			using func_t = decltype(&TESEscortWaitStopEvent::GetEventSource);
			static REL::Relocation<func_t> func{ REL::VariantID(533153, 2201840, 0x42B0B0) };  // VR: tested
			return func();
		}

		// members
		NiPointer<TESObjectREFR> ref;  // 00
	};
	static_assert(sizeof(TESEscortWaitStopEvent) == 0x8);

	struct TESExitFurnitureEvent
	{
	public:
		[[nodiscard]] static BSTEventSource<TESExitFurnitureEvent>* GetEventSource()
		{
			using func_t = decltype(&TESExitFurnitureEvent::GetEventSource);
			static REL::Relocation<func_t> func{ REL::VariantID(174010, 2201841, 0x42B150) };  // VR: tested
			return func();
		}

		// members
		NiPointer<TESObjectREFR> furnitureRef;  // 00
		NiPointer<TESObjectREFR> actionRef;     // 08
	};
	static_assert(sizeof(TESExitFurnitureEvent) == 0x10);

	struct TESFormIDRemapEvent
	{
	public:
		[[nodiscard]] static BSTEventSource<TESFormIDRemapEvent>* GetEventSource()
		{
			using func_t = decltype(&TESFormIDRemapEvent::GetEventSource);
			static REL::Relocation<func_t> func{ REL::VariantID(1037385, 2201843, 0x42B290) };  // VR: tested
			return func();
		}

		// members
		std::uint32_t oldFormID;  // 00
		std::uint32_t newFormID;  // 04
	};
	static_assert(sizeof(TESFormIDRemapEvent) == 0x8);

	struct TESGrabReleaseEvent
	{
	public:
		[[nodiscard]] static BSTEventSource<TESGrabReleaseEvent>* GetEventSource()
		{
			using func_t = decltype(&TESGrabReleaseEvent::GetEventSource);
			static REL::Relocation<func_t> func{ REL::VariantID(319018, 2201845, 0x42B3D0) };  // VR: tested
			return func();
		}

		// members
		NiPointer<TESObjectREFR> ref;      // 00
		bool                     grabbed;  // 08 - else it was let go
	};
	static_assert(sizeof(TESGrabReleaseEvent) == 0x10);

	struct TESLimbCrippleEvent
	{
	public:
		[[nodiscard]] static BSTEventSource<TESLimbCrippleEvent>* GetEventSource()
		{
			using func_t = decltype(&TESLimbCrippleEvent::GetEventSource);
			static REL::Relocation<func_t> func{ REL::RelocationID(1182805, 2201847) };  // VR: tested
			return func();
		}

		// members
		NiPointer<TESObjectREFR> ref;         // 00
		ActorValueInfo*          actorValue;  // 08
		bool                     crippled;    // 10
		bool                     partial;     // 11 - Papyrus gets OnPartialCripple, not OnCripple
	};
	static_assert(sizeof(TESLimbCrippleEvent) == 0x18);

	struct TESLockChangedEvent
	{
	public:
		[[nodiscard]] static BSTEventSource<TESLockChangedEvent>* GetEventSource()
		{
			using func_t = decltype(&TESLockChangedEvent::GetEventSource);
			static REL::Relocation<func_t> func{ REL::VariantID(105061, 2201850, 0x42B6F0) };  // VR: tested
			return func();
		}

		// members
		NiPointer<TESObjectREFR> ref;  // 00
	};
	static_assert(sizeof(TESLockChangedEvent) == 0x8);

	// unk08 is a REFR_TRANSLATION_EVENT_TYPE.
	struct TESObjectREFRTranslationEvent
	{
	public:
		[[nodiscard]] static BSTEventSource<TESObjectREFRTranslationEvent>* GetEventSource()
		{
			using func_t = decltype(&TESObjectREFRTranslationEvent::GetEventSource);
			static REL::Relocation<func_t> func{ REL::VariantID(250283, 2201854, 0x42B970) };  // VR: tested
			return func();
		}

		// members
		NiPointer<TESObjectREFR> ref;        // 00
		std::uint32_t            eventType;  // 08
	};
	static_assert(sizeof(TESObjectREFRTranslationEvent) == 0x10);

	struct TESOnPCDialogueTargetEvent
	{
	public:
		[[nodiscard]] static BSTEventSource<TESOnPCDialogueTargetEvent>* GetEventSource()
		{
			using func_t = decltype(&TESOnPCDialogueTargetEvent::GetEventSource);
			static REL::Relocation<func_t> func{ REL::VariantID(1473468, 2201855, 0x42BA10) };  // VR: tested
			return func();
		}

		// members
		NiPointer<TESObjectREFR> ref;  // 00
	};
	static_assert(sizeof(TESOnPCDialogueTargetEvent) == 0x8);

	struct TESOpenCloseEvent
	{
	public:
		[[nodiscard]] static BSTEventSource<TESOpenCloseEvent>* GetEventSource()
		{
			using func_t = decltype(&TESOpenCloseEvent::GetEventSource);
			static REL::Relocation<func_t> func{ REL::RelocationID(1113930, 2201856) };  // VR: tested
			return func();
		}

		// members
		NiPointer<TESObjectREFR> ref;        // 00 - what opened or closed
		NiPointer<TESObjectREFR> activeRef;  // 08 - who opened or closed it
		bool                     opened;     // 10 - else it closed
	};
	static_assert(sizeof(TESOpenCloseEvent) == 0x18);

	enum class PackageEventType : std::uint32_t
	{
		kStart = 0,
		kDone = 1,
		kChange = 2
	};

	struct TESPackageEvent
	{
	public:
		[[nodiscard]] static BSTEventSource<TESPackageEvent>* GetEventSource()
		{
			using func_t = decltype(&TESPackageEvent::GetEventSource);
			static REL::Relocation<func_t> func{ REL::VariantID(755003, 2201857, 0x42BB50) };  // VR: tested
			return func();
		}

		// members
		NiPointer<TESObjectREFR>                      ref;        // 00
		std::uint32_t                                 packageID;  // 08 - the form ID of the package
		REX::EnumSet<PackageEventType, std::uint32_t> type;       // 0C
	};
	static_assert(sizeof(TESPackageEvent) == 0x10);

	struct TESPerkEntryRunEvent
	{
	public:
		[[nodiscard]] static BSTEventSource<TESPerkEntryRunEvent>* GetEventSource()
		{
			using func_t = decltype(&TESPerkEntryRunEvent::GetEventSource);
			static REL::Relocation<func_t> func{ REL::RelocationID(395379, 2201858) };  // VR: tested
			return func();
		}

		// members
		NiPointer<TESObjectREFR> target;   // 00
		NiPointer<TESObjectREFR> owner;    // 08 - who has the perk
		std::uint32_t            perkID;   // 10 - the perk's form ID
		std::uint16_t            entryID;  // 14
	};
	static_assert(sizeof(TESPerkEntryRunEvent) == 0x18);

	struct TESPickNewIdleEvent
	{
	public:
		[[nodiscard]] static BSTEventSource<TESPickNewIdleEvent>* GetEventSource()
		{
			using func_t = decltype(&TESPickNewIdleEvent::GetEventSource);
			static REL::Relocation<func_t> func{ REL::VariantID(35951, 2201859, 0x42BC90) };  // VR: tested
			return func();
		}

		// members
		NiPointer<TESObjectREFR> ref;  // 00
	};
	static_assert(sizeof(TESPickNewIdleEvent) == 0x8);

	struct TESPickpocketFailedEvent
	{
	public:
		[[nodiscard]] static BSTEventSource<TESPickpocketFailedEvent>* GetEventSource()
		{
			using func_t = decltype(&TESPickpocketFailedEvent::GetEventSource);
			static REL::Relocation<func_t> func{ REL::VariantID(1259305, 2201860, 0x42BD30) };  // VR: tested
			return func();
		}

		// members
		NiPointer<TESObjectREFR> ref;  // 00
	};
	static_assert(sizeof(TESPickpocketFailedEvent) == 0x8);

	struct TESQuestInitEvent
	{
	public:
		[[nodiscard]] static BSTEventSource<TESQuestInitEvent>* GetEventSource()
		{
			using func_t = decltype(&TESQuestInitEvent::GetEventSource);
			static REL::Relocation<func_t> func{ REL::VariantID(899964, 2201861, 0x42BDD0) };  // VR: tested
			return func();
		}

		// members
		std::uint32_t formID;  // 00 - the quest's form ID
	};
	static_assert(sizeof(TESQuestInitEvent) == 0x4);

	struct TESQuestStageEvent
	{
	public:
		[[nodiscard]] static BSTEventSource<TESQuestStageEvent>* GetEventSource()
		{
			using func_t = decltype(&TESQuestStageEvent::GetEventSource);
			static REL::Relocation<func_t> func{ REL::RelocationID(540905, 2201862) };  // VR: tested
			return func();
		}

		// members
		BSTSmartPointer<REFREventCallbacks::IEventCallback> callback;  // 00
		std::uint32_t                                       formID;    // 08 - the quest's form ID
		std::uint16_t                                       stage;     // 0C - the stage set
		std::uint8_t                                        item;      // 0E - the index of the stage's item
	};
	static_assert(sizeof(TESQuestStageEvent) == 0x10);

	struct TESQuestStageItemDoneEvent
	{
	public:
		[[nodiscard]] static BSTEventSource<TESQuestStageItemDoneEvent>* GetEventSource()
		{
			using func_t = decltype(&TESQuestStageItemDoneEvent::GetEventSource);
			static REL::Relocation<func_t> func{ REL::RelocationID(181651, 2201863) };  // VR: tested
			return func();
		}

		// members
		std::uint32_t formID;  // 00 - the quest's form ID
		std::uint16_t stage;   // 04 - the stage whose item is done
		std::uint8_t  item;    // 06 - the index of the stage's item
	};
	static_assert(sizeof(TESQuestStageItemDoneEvent) == 0x8);

	struct TESQuestStartStopEvent
	{
	public:
		[[nodiscard]] static BSTEventSource<TESQuestStartStopEvent>* GetEventSource()
		{
			using func_t = decltype(&TESQuestStartStopEvent::GetEventSource);
			static REL::Relocation<func_t> func{ REL::RelocationID(1404315, 2201864) };  // VR: tested
			return func();
		}

		// members
		std::uint32_t formID;   // 00 - the quest's form ID
		bool          started;  // 04 - true when it started, false when it stopped
		bool          failed;   // 05
	};
	static_assert(sizeof(TESQuestStartStopEvent) == 0x8);

	struct TESResetEvent
	{
	public:
		[[nodiscard]] static BSTEventSource<TESResetEvent>* GetEventSource()
		{
			using func_t = decltype(&TESResetEvent::GetEventSource);
			static REL::Relocation<func_t> func{ REL::VariantID(1045137, 2201865, 0x42C050) };  // VR: tested
			return func();
		}

		// members
		NiPointer<TESObjectREFR> ref;  // 00
	};
	static_assert(sizeof(TESResetEvent) == 0x8);

	struct TESResolveNPCTemplatesEvent
	{
	public:
		[[nodiscard]] static BSTEventSource<TESResolveNPCTemplatesEvent>* GetEventSource()
		{
			using func_t = decltype(&TESResolveNPCTemplatesEvent::GetEventSource);
			static REL::Relocation<func_t> func{ REL::VariantID(686294, 2201866, 0x42C0F0) };  // VR: tested
			return func();
		}

		// members
		std::uint32_t npcFormID;  // 00
	};
	static_assert(sizeof(TESResolveNPCTemplatesEvent) == 0x4);

	struct TESSceneActionEvent
	{
	public:
		[[nodiscard]] static BSTEventSource<TESSceneActionEvent>* GetEventSource()
		{
			using func_t = decltype(&TESSceneActionEvent::GetEventSource);
			static REL::Relocation<func_t> func{ REL::RelocationID(326650, 2201867) };  // VR: tested
			return func();
		}

		// members
		std::uint32_t                                       sceneID;       // 00 - the scene's form ID
		std::uint32_t                                       actionID;      // 04
		std::uint32_t                                       questID;       // 08 - the form ID of the scene's quest
		std::uint32_t                                       aliasID;       // 0C - the actor's alias
		std::uint16_t                                       questStageID;  // 10
		BSTSmartPointer<REFREventCallbacks::IEventCallback> callback;      // 18
	};
	static_assert(sizeof(TESSceneActionEvent) == 0x20);

	enum class SceneEventType : std::uint32_t
	{
		kBegin = 0,
		kEnd = 1
	};

	struct TESSceneEvent
	{
	public:
		[[nodiscard]] static BSTEventSource<TESSceneEvent>* GetEventSource()
		{
			using func_t = decltype(&TESSceneEvent::GetEventSource);
			static REL::Relocation<func_t> func{ REL::RelocationID(1549776, 2201868) };  // VR: tested
			return func();
		}

		// members
		std::uint32_t                                       sceneID;       // 00 - the scene's form ID
		REX::EnumSet<SceneEventType, std::uint32_t>         type;          // 04
		std::uint16_t                                       questStageID;  // 08
		BSTSmartPointer<REFREventCallbacks::IEventCallback> callback;      // 10
	};
	static_assert(sizeof(TESSceneEvent) == 0x18);

	enum class ScenePhaseEventType : std::uint32_t
	{
		kBegin = 0,
		kEnd = 1
	};

	struct TESScenePhaseEvent
	{
	public:
		[[nodiscard]] static BSTEventSource<TESScenePhaseEvent>* GetEventSource()
		{
			using func_t = decltype(&TESScenePhaseEvent::GetEventSource);
			static REL::Relocation<func_t> func{ REL::RelocationID(1190467, 2201869) };  // VR: tested
			return func();
		}

		// members
		std::uint32_t                                       sceneID;       // 00 - the scene's form ID
		std::uint32_t                                       phase;         // 04 - the phase's index
		REX::EnumSet<ScenePhaseEventType, std::uint32_t>    type;          // 08
		std::uint16_t                                       questStageID;  // 0C
		BSTSmartPointer<REFREventCallbacks::IEventCallback> callback;      // 10
	};
	static_assert(sizeof(TESScenePhaseEvent) == 0x18);

	struct TESSellEvent
	{
	public:
		[[nodiscard]] static BSTEventSource<TESSellEvent>* GetEventSource()
		{
			using func_t = decltype(&TESSellEvent::GetEventSource);
			static REL::Relocation<func_t> func{ REL::RelocationID(831202, 2201870) };  // VR: tested
			return func();
		}

		// members
		NiPointer<TESObjectREFR> ref;           // 00
		std::uint32_t            itemFormID;    // 08 - the sold item's
		std::uint16_t            itemUniqueID;  // 0C
	};
	static_assert(sizeof(TESSellEvent) == 0x10);

	struct TESSleepStartEvent
	{
	public:
		[[nodiscard]] static BSTEventSource<TESSleepStartEvent>* GetEventSource()
		{
			using func_t = decltype(&TESSleepStartEvent::GetEventSource);
			static REL::Relocation<func_t> func{ REL::RelocationID(471701, 2201871) };  // VR: tested
			return func();
		}

		// members
		float                    startTime;       // 00 - in game days, as Calendar counts them
		float                    desiredEndTime;  // 04 - in game days
		NiPointer<TESObjectREFR> ref;             // 08
	};
	static_assert(sizeof(TESSleepStartEvent) == 0x10);

	struct TESSleepStopEvent
	{
	public:
		[[nodiscard]] static BSTEventSource<TESSleepStopEvent>* GetEventSource()
		{
			using func_t = decltype(&TESSleepStopEvent::GetEventSource);
			static REL::Relocation<func_t> func{ REL::RelocationID(112659, 2201872) };  // VR: tested
			return func();
		}

		// members
		bool                     interrupted;  // 00
		NiPointer<TESObjectREFR> ref;          // 08
	};
	static_assert(sizeof(TESSleepStopEvent) == 0x10);

	struct TESSpellCastEvent
	{
	public:
		[[nodiscard]] static BSTEventSource<TESSpellCastEvent>* GetEventSource()
		{
			using func_t = decltype(&TESSpellCastEvent::GetEventSource);
			static REL::Relocation<func_t> func{ REL::VariantID(1335446, 2201873, 0x42C550) };  // VR: tested
			return func();
		}

		// members
		NiPointer<TESObjectREFR> ref;          // 00
		std::uint32_t            spellFormID;  // 08
	};
	static_assert(sizeof(TESSpellCastEvent) == 0x10);

	enum class TopicInfoEventType : std::uint32_t
	{
		kBegin = 0,
		kEnd = 1
	};

	struct TESTopicInfoEvent
	{
	public:
		[[nodiscard]] static BSTEventSource<TESTopicInfoEvent>* GetEventSource()
		{
			using func_t = decltype(&TESTopicInfoEvent::GetEventSource);
			static REL::Relocation<func_t> func{ REL::RelocationID(617263, 2201875) };  // VR: tested
			return func();
		}

		// members
		NiPointer<TESObjectREFR>                            ref;           // 00
		BSTSmartPointer<REFREventCallbacks::IEventCallback> callback;      // 08
		std::uint32_t                                       topicInfoID;   // 10 - the topic info's form ID
		REX::EnumSet<TopicInfoEventType, std::uint32_t>     type;          // 14
		std::uint16_t                                       questStageID;  // 18
	};
	static_assert(sizeof(TESTopicInfoEvent) == 0x20);

	/**
	 * Sent for a reference that is in a trigger volume, between the trigger's enter and leave events.
	 */
	struct TESTriggerEvent
	{
	public:
		[[nodiscard]] static BSTEventSource<TESTriggerEvent>* GetEventSource()
		{
			using func_t = decltype(&TESTriggerEvent::GetEventSource);
			static REL::Relocation<func_t> func{ REL::VariantID(762621, 2201879, 0x42C910) };  // VR: checked
			return func();
		}

		// members
		NiPointer<TESObjectREFR> triggerRef;  // 00
		NiPointer<TESObjectREFR> actionRef;   // 08
	};
	static_assert(sizeof(TESTriggerEvent) == 0x10);

	struct TESTriggerEnterEvent
	{
	public:
		[[nodiscard]] static BSTEventSource<TESTriggerEnterEvent>* GetEventSource()
		{
			using func_t = decltype(&TESTriggerEnterEvent::GetEventSource);
			static REL::Relocation<func_t> func{ REL::VariantID(1121550, 2201878, 0x42C870) };  // VR: tested
			return func();
		}

		// members
		NiPointer<TESObjectREFR> triggerRef;  // 00
		NiPointer<TESObjectREFR> actionRef;   // 08
	};
	static_assert(sizeof(TESTriggerEnterEvent) == 0x10);

	struct TESTriggerLeaveEvent
	{
	public:
		[[nodiscard]] static BSTEventSource<TESTriggerLeaveEvent>* GetEventSource()
		{
			using func_t = decltype(&TESTriggerLeaveEvent::GetEventSource);
			static REL::Relocation<func_t> func{ REL::VariantID(403011, 2201880, 0x42C9B0) };  // VR: tested
			return func();
		}

		// members
		NiPointer<TESObjectREFR> triggerRef;  // 00
		NiPointer<TESObjectREFR> actionRef;   // 08
	};
	static_assert(sizeof(TESTriggerLeaveEvent) == 0x10);

	struct TESWaitStartEvent
	{
	public:
		[[nodiscard]] static BSTEventSource<TESWaitStartEvent>* GetEventSource()
		{
			using func_t = decltype(&TESWaitStartEvent::GetEventSource);
			static REL::Relocation<func_t> func{ REL::RelocationID(1266964, 2201882) };  // VR: tested
			return func();
		}

		// members
		float startTime;       // 00 - in game days, as Calendar counts them
		float desiredEndTime;  // 04 - in game days
	};
	static_assert(sizeof(TESWaitStartEvent) == 0x8);

	struct TESWaitStopEvent
	{
	public:
		[[nodiscard]] static BSTEventSource<TESWaitStopEvent>* GetEventSource()
		{
			using func_t = decltype(&TESWaitStopEvent::GetEventSource);
			static REL::Relocation<func_t> func{ REL::VariantID(907679, 2201883, 0x42CB90) };  // VR: tested
			return func();
		}

		// members
		bool interrupted;  // 00
	};
	static_assert(sizeof(TESWaitStopEvent) == 0x1);

	struct TerminalMenuItemRunEvent
	{
	public:
		[[nodiscard]] static BSTEventSource<TerminalMenuItemRunEvent>* GetEventSource()
		{
			using func_t = decltype(&TerminalMenuItemRunEvent::GetEventSource);
			static REL::Relocation<func_t> func{ REL::RelocationID(548625, 2201884) };  // VR: tested
			return func();
		}

		// members
		BSTSmartPointer<REFREventCallbacks::IEventCallback> callback;    // 00
		TESObjectREFR*                                      ref;         // 08
		std::uint32_t                                       terminalID;  // 10 - the terminal's form ID
		std::uint16_t                                       menuItemID;  // 14
	};
	static_assert(sizeof(TerminalMenuItemRunEvent) == 0x18);

	struct WorkshopNPCTransferEvent
	{
	public:
		[[nodiscard]] static BSTEventSource<WorkshopNPCTransferEvent>* GetEventSource()
		{
			using func_t = decltype(&WorkshopNPCTransferEvent::GetEventSource);
			static REL::Relocation<func_t> func{ REL::VariantID(189426, 2201885, 0x42CCD0) };  // VR: tested
			return func();
		}

		// members
		NiPointer<TESObjectREFR> ref;       // 00
		BGSLocation*             location;  // 08
		BGSKeyword*              keyword;   // 10
	};
	static_assert(sizeof(WorkshopNPCTransferEvent) == 0x18);

#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
	// VR only.
	struct BGSOnPlayerInWaterShoulderDepthEvent
	{
	public:
		[[nodiscard]] static BSTEventSource<BGSOnPlayerInWaterShoulderDepthEvent>* GetEventSource()
		{
			using func_t = decltype(&BGSOnPlayerInWaterShoulderDepthEvent::GetEventSource);
			static REL::Relocation<func_t> func{ REL::VariantID(0, 0, 0x429DF0) };  // VR: tested
			return func();
		}
	};
	static_assert(std::is_empty_v<BGSOnPlayerInWaterShoulderDepthEvent>);
#endif

	class BlockPipboyOpeningEvent :
		public BSTValueEvent<bool>  // 00
	{
	private:
		using EventSource_t = BSTGlobalEvent::EventSource<BlockPipboyOpeningEvent>;

	public:
		[[nodiscard]] static EventSource_t* GetEventSource()
		{
			static REL::Relocation<EventSource_t**> singleton{ REL::RelocationID(358750, 2696084, 358750, 4803375) };  // VR: tested
			if (!*singleton) {
				*singleton = new EventSource_t(&BSTGlobalEvent::GetSingleton()->eventSourceSDMKiller);
			}
			return *singleton;
		}
	};
	static_assert(sizeof(BlockPipboyOpeningEvent) == 0x02);

	class CanDisplayNextHUDObjective :
		public BSTValueEvent<bool>  // 00
	{
	private:
		using EventSource_t = BSTGlobalEvent::EventSource<CanDisplayNextHUDObjective>;

	public:
		[[nodiscard]] static EventSource_t* GetEventSource()
		{
			static REL::Relocation<EventSource_t**> singleton{ REL::RelocationID(1555312, 2695745, 1555312, 4803036) };  // VR: tested
			if (!*singleton) {
				*singleton = new EventSource_t(&BSTGlobalEvent::GetSingleton()->eventSourceSDMKiller);
			}
			return *singleton;
		}
	};
	static_assert(sizeof(CanDisplayNextHUDObjective) == 0x02);

	class CompanionMenuEnabled :
		public BSTValueEvent<bool>  // 00
	{
	private:
		using EventSource_t = BSTGlobalEvent::EventSource<CompanionMenuEnabled>;

	public:
		[[nodiscard]] static EventSource_t* GetEventSource()
		{
			static REL::Relocation<EventSource_t**> singleton{ REL::VariantID(502270, 2694415, 0x5AC0E30, 4801706) };  // VR: tested
			if (!*singleton) {
				*singleton = new EventSource_t(&BSTGlobalEvent::GetSingleton()->eventSourceSDMKiller);
			}
			return *singleton;
		}
	};
	static_assert(sizeof(CompanionMenuEnabled) == 0x02);

	class ControlsRemappedEvent :
		public BSTValueEvent<bool>  // 00
	{
	private:
		using EventSource_t = BSTGlobalEvent::EventSource<ControlsRemappedEvent>;

	public:
		[[nodiscard]] static EventSource_t* GetEventSource()
		{
			static REL::Relocation<EventSource_t**> singleton{ REL::RelocationID(1184475, 2696025, 1184475, 4803316) };  // VR: tested
			if (!*singleton) {
				*singleton = new EventSource_t(&BSTGlobalEvent::GetSingleton()->eventSourceSDMKiller);
			}
			return *singleton;
		}
	};
	static_assert(sizeof(ControlsRemappedEvent) == 0x02);

	class DisplayFatigueWarningEvent :
		public BSTValueEvent<bool>  // 00
	{
	private:
		using EventSource_t = BSTGlobalEvent::EventSource<DisplayFatigueWarningEvent>;

	public:
		[[nodiscard]] static EventSource_t* GetEventSource()
		{
			static REL::Relocation<EventSource_t**> singleton{ REL::RelocationID(800656, 2694800, 800656, 4802091) };  // VR: tested
			if (!*singleton) {
				*singleton = new EventSource_t(&BSTGlobalEvent::GetSingleton()->eventSourceSDMKiller);
			}
			return *singleton;
		}
	};
	static_assert(sizeof(DisplayFatigueWarningEvent) == 0x02);

	struct HUDCommmandModeEvent :
		public BSTValueEvent<bool>  // 00
	{
	private:
		using EventSource_t = BSTGlobalEvent::EventSource<HUDCommmandModeEvent>;

	public:
		[[nodiscard]] static EventSource_t* GetEventSource()
		{
			static REL::Relocation<EventSource_t**> singleton{ REL::VariantID(608229, 2696268, 0x5AC7FC8, 4803559) };  // VR: tested
			if (!*singleton) {
				*singleton = new EventSource_t(&BSTGlobalEvent::GetSingleton()->eventSourceSDMKiller);
			}
			return *singleton;
		}
	};
	static_assert(sizeof(HUDCommmandModeEvent) == 0x02);

	class HUDExperienceUpdateEvent :
		public BSTValueEvent<XPChangeData>  // 00
	{
	private:
		using EventSource_t = BSTGlobalEvent::EventSource<HUDExperienceUpdateEvent>;

	public:
		[[nodiscard]] static EventSource_t* GetEventSource()
		{
			static REL::Relocation<EventSource_t**> singleton{ REL::RelocationID(238887, 2695747, 238887, 4803038) };  // VR: tested
			if (!*singleton) {
				*singleton = new EventSource_t(&BSTGlobalEvent::GetSingleton()->eventSourceSDMKiller);
			}
			return *singleton;
		}
	};
	static_assert(sizeof(HUDExperienceUpdateEvent) == 0x14);

	class HUDQuestVaultBoySwfName :
		public BSTValueEvent<BSFixedString>  // 00
	{
	private:
		using EventSource_t = BSTGlobalEvent::EventSource<HUDQuestVaultBoySwfName>;

	public:
		[[nodiscard]] static EventSource_t* GetEventSource()
		{
			static REL::Relocation<EventSource_t**> singleton{ REL::RelocationID(611091, 2695036, 611091, 4802327) };  // VR: tested
			if (!*singleton) {
				*singleton = new EventSource_t(&BSTGlobalEvent::GetSingleton()->eventSourceSDMKiller);
			}
			return *singleton;
		}
	};
	static_assert(sizeof(HUDQuestVaultBoySwfName) == 0x10);

	struct HUDReinitializedEvent :
		public BSTValueEvent<bool>  // 00
	{
	private:
		using EventSource_t = BSTGlobalEvent::EventSource<HUDReinitializedEvent>;

	public:
		[[nodiscard]] static EventSource_t* GetEventSource()
		{
			static REL::Relocation<EventSource_t**> singleton{ REL::VariantID(216148, 2696271, 0x5AC7F50, 4803562) };  // VR: tested
			if (!*singleton) {
				*singleton = new EventSource_t(&BSTGlobalEvent::GetSingleton()->eventSourceSDMKiller);
			}
			return *singleton;
		}
	};
	static_assert(sizeof(HUDReinitializedEvent) == 0x02);

	struct HUDRolloverIsCrime :
		public BSTValueEvent<bool>  // 00
	{
	private:
		using EventSource_t = BSTGlobalEvent::EventSource<HUDRolloverIsCrime>;

	public:
		[[nodiscard]] static EventSource_t* GetEventSource()
		{
			static REL::Relocation<EventSource_t**> singleton{ REL::RelocationID(257775, 2694673, 257775, 4801964) };  // VR: tested
			if (!*singleton) {
				*singleton = new EventSource_t(&BSTGlobalEvent::GetSingleton()->eventSourceSDMKiller);
			}
			return *singleton;
		}
	};
	static_assert(sizeof(HUDRolloverIsCrime) == 0x02);

	class HUDTutorialTextEvent :
		public BSTValueEvent<BSFixedString>  // 00
	{
	private:
		using EventSource_t = BSTGlobalEvent::EventSource<HUDTutorialTextEvent>;

	public:
		[[nodiscard]] static EventSource_t* GetEventSource()
		{
			static REL::Relocation<EventSource_t**> singleton{ REL::RelocationID(411445, 2695739, 411445, 4803030) };  // VR: tested
			if (!*singleton) {
				*singleton = new EventSource_t(&BSTGlobalEvent::GetSingleton()->eventSourceSDMKiller);
			}
			return *singleton;
		}
	};
	static_assert(sizeof(HUDTutorialTextEvent) == 0x10);

	class HasHUDMessagesEvent :
		public BSTValueEvent<bool>  // 00
	{
	private:
		using EventSource_t = BSTGlobalEvent::EventSource<HasHUDMessagesEvent>;

	public:
		[[nodiscard]] static EventSource_t* GetEventSource()
		{
			static REL::Relocation<EventSource_t**> singleton{ REL::RelocationID(564480, 2695042, 564480, 4802333) };  // VR: tested
			if (!*singleton) {
				*singleton = new EventSource_t(&BSTGlobalEvent::GetSingleton()->eventSourceSDMKiller);
			}
			return *singleton;
		}
	};
	static_assert(sizeof(HasHUDMessagesEvent) == 0x02);

	class InventoryUpdateEvent :
		public BSTValueEvent<ObjectRefHandle>  // 00
	{
	private:
		using EventSource_t = BSTGlobalEvent::EventSource<InventoryUpdateEvent>;

	public:
		[[nodiscard]] static EventSource_t* GetEventSource()
		{
			static REL::Relocation<EventSource_t**> singleton{ REL::RelocationID(1312790, 2696277, 1312790, 4803568) };  // VR: tested
			if (!*singleton) {
				*singleton = new EventSource_t(&BSTGlobalEvent::GetSingleton()->eventSourceSDMKiller);
			}
			return *singleton;
		}
	};
	static_assert(sizeof(InventoryUpdateEvent) == 0x08);

	class ObjectivesInWayOfXP :
		public BSTValueEvent<bool>  // 00
	{
	private:
		using EventSource_t = BSTGlobalEvent::EventSource<ObjectivesInWayOfXP>;

	public:
		[[nodiscard]] static EventSource_t* GetEventSource()
		{
			static REL::Relocation<EventSource_t**> singleton{ REL::VariantID(806268, 2695993, 0x5AC6E98, 4803284) };  // VR: tested
			if (!*singleton) {
				*singleton = new EventSource_t(&BSTGlobalEvent::GetSingleton()->eventSourceSDMKiller);
			}
			return *singleton;
		}
	};
	static_assert(sizeof(ObjectivesInWayOfXP) == 0x02);

	struct PickRefStateChangedEvent :
		public BSTValueEvent<bool>  // 00
	{
	private:
		using EventSource_t = BSTGlobalEvent::EventSource<PickRefStateChangedEvent>;

	public:
		[[nodiscard]] static EventSource_t* GetEventSource()
		{
			static REL::Relocation<EventSource_t**> singleton{ REL::RelocationID(584707, 2689210, 584707, 4796497) };  // VR: tested
			if (!*singleton) {
				*singleton = new EventSource_t(&BSTGlobalEvent::GetSingleton()->eventSourceSDMKiller);
			}
			return *singleton;
		}
	};
	static_assert(sizeof(PickRefStateChangedEvent) == 0x02);

	class QuickContainerStateRequiresUpdate :
		public BSTValueEvent<bool>  // 00
	{
	private:
		using EventSource_t = BSTGlobalEvent::EventSource<QuickContainerStateRequiresUpdate>;

	public:
		[[nodiscard]] static EventSource_t* GetEventSource()
		{
			static REL::Relocation<EventSource_t**> singleton{ REL::RelocationID(625093, 2696090, 625093, 4803381) };  // VR: tested
			if (!*singleton) {
				*singleton = new EventSource_t(&BSTGlobalEvent::GetSingleton()->eventSourceSDMKiller);
			}
			return *singleton;
		}
	};
	static_assert(sizeof(QuickContainerStateRequiresUpdate) == 0x02);

	class RolloverSuppressedEvent :
		public BSTValueEvent<bool>  // 00
	{
	private:
		using EventSource_t = BSTGlobalEvent::EventSource<RolloverSuppressedEvent>;

	public:
		[[nodiscard]] static EventSource_t* GetEventSource()
		{
			static REL::Relocation<EventSource_t**> singleton{ REL::VariantID(139487, 2696085, 0x5AC7318, 4803376) };  // VR: tested
			if (!*singleton) {
				*singleton = new EventSource_t(&BSTGlobalEvent::GetSingleton()->eventSourceSDMKiller);
			}
			return *singleton;
		}
	};
	static_assert(sizeof(RolloverSuppressedEvent) == 0x02);

	struct SaveLoadMessageTypeEvent :
		public BSTValueEvent<std::uint32_t>  // 00
	{
	private:
		using EventSource_t = BSTGlobalEvent::EventSource<SaveLoadMessageTypeEvent>;

	public:
		[[nodiscard]] static EventSource_t* GetEventSource()
		{
			static REL::Relocation<EventSource_t**> singleton{ REL::RelocationID(568440, 2695543, 568440, 4802834) };  // VR: tested
			if (!*singleton) {
				*singleton = new EventSource_t(&BSTGlobalEvent::GetSingleton()->eventSourceSDMKiller);
			}
			return *singleton;
		}
	};
	static_assert(sizeof(SaveLoadMessageTypeEvent) == 0x08);

	class ShowingExperienceEvent :
		public BSTValueEvent<bool>  // 00
	{
	private:
		using EventSource_t = BSTGlobalEvent::EventSource<ShowingExperienceEvent>;

	public:
		[[nodiscard]] static EventSource_t* GetEventSource()
		{
			static REL::Relocation<EventSource_t**> singleton{ REL::RelocationID(1069663, 2695736, 1069663, 4803027) };  // VR: tested
			if (!*singleton) {
				*singleton = new EventSource_t(&BSTGlobalEvent::GetSingleton()->eventSourceSDMKiller);
			}
			return *singleton;
		}
	};
	static_assert(sizeof(ShowingExperienceEvent) == 0x02);

	class ShowingFeaturedItemVaultBoyEvent :
		public BSTValueEvent<bool>  // 00
	{
	private:
		using EventSource_t = BSTGlobalEvent::EventSource<ShowingFeaturedItemVaultBoyEvent>;

	public:
		[[nodiscard]] static EventSource_t* GetEventSource()
		{
			static REL::Relocation<EventSource_t**> singleton{ REL::RelocationID(1488741, 2695039, 1488741, 4802330) };  // VR: tested
			if (!*singleton) {
				*singleton = new EventSource_t(&BSTGlobalEvent::GetSingleton()->eventSourceSDMKiller);
			}
			return *singleton;
		}
	};
	static_assert(sizeof(ShowingFeaturedItemVaultBoyEvent) == 0x02);

	class ShowingLongSubtitleEvent :
		public BSTValueEvent<bool>  // 00
	{
	private:
		using EventSource_t = BSTGlobalEvent::EventSource<ShowingLongSubtitleEvent>;

	public:
		[[nodiscard]] static EventSource_t* GetEventSource()
		{
			static REL::Relocation<EventSource_t**> singleton{ REL::VariantID(1129769, 2694615, 0x5AC1858, 4801906) };  // VR: tested
			if (!*singleton) {
				*singleton = new EventSource_t(&BSTGlobalEvent::GetSingleton()->eventSourceSDMKiller);
			}
			return *singleton;
		}
	};
	static_assert(sizeof(ShowingLongSubtitleEvent) == 0x02);

	class ShowingPerkVaultBoyState :
		public BSTValueEvent<bool>  // 00
	{
	private:
		using EventSource_t = BSTGlobalEvent::EventSource<ShowingPerkVaultBoyState>;

	public:
		[[nodiscard]] static EventSource_t* GetEventSource()
		{
			static REL::Relocation<EventSource_t**> singleton{ REL::RelocationID(1047609, 2695869, 1047609, 4803160) };  // VR: tested
			if (!*singleton) {
				*singleton = new EventSource_t(&BSTGlobalEvent::GetSingleton()->eventSourceSDMKiller);
			}
			return *singleton;
		}
	};
	static_assert(sizeof(ShowingPerkVaultBoyState) == 0x02);

	class ShowingVATSCritAnim :
		public BSTValueEvent<bool>  // 00
	{
	private:
		using EventSource_t = BSTGlobalEvent::EventSource<ShowingVATSCritAnim>;

	public:
		[[nodiscard]] static EventSource_t* GetEventSource()
		{
			static REL::Relocation<EventSource_t**> singleton{ REL::RelocationID(1113306, 2695915, 1113306, 4803206) };  // VR: tested
			if (!*singleton) {
				*singleton = new EventSource_t(&BSTGlobalEvent::GetSingleton()->eventSourceSDMKiller);
			}
			return *singleton;
		}
	};
	static_assert(sizeof(ShowingVATSCritAnim) == 0x02);

	class ShowingWideSubtitleEvent :
		public BSTValueEvent<bool>  // 00
	{
	private:
		using EventSource_t = BSTGlobalEvent::EventSource<ShowingWideSubtitleEvent>;

	public:
		[[nodiscard]] static EventSource_t* GetEventSource()
		{
			static REL::Relocation<EventSource_t**> singleton{ REL::RelocationID(222710, 2694443, 222710, 4801734) };  // VR: tested
			if (!*singleton) {
				*singleton = new EventSource_t(&BSTGlobalEvent::GetSingleton()->eventSourceSDMKiller);
			}
			return *singleton;
		}
	};
	static_assert(sizeof(ShowingWideSubtitleEvent) == 0x02);

#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
	struct PrimaryHUDRolloverIsCrime :
		public BSTValueEvent<bool>  // 00
	{
	private:
		using EventSource_t = BSTGlobalEvent::EventSource<PrimaryHUDRolloverIsCrime>;

	public:
		[[nodiscard]] static EventSource_t* GetEventSource()
		{
			static REL::Relocation<EventSource_t**> singleton{ REL::VariantOffset(0, 0, 0x5AC7A00) };  // VR: tested
			if (!*singleton) {
				*singleton = new EventSource_t(&BSTGlobalEvent::GetSingleton()->eventSourceSDMKiller);
			}
			return *singleton;
		}
	};
	static_assert(sizeof(PrimaryHUDRolloverIsCrime) == 0x02);

	struct SecondaryHUDRolloverIsCrime :
		public BSTValueEvent<bool>  // 00
	{
	private:
		using EventSource_t = BSTGlobalEvent::EventSource<SecondaryHUDRolloverIsCrime>;

	public:
		[[nodiscard]] static EventSource_t* GetEventSource()
		{
			static REL::Relocation<EventSource_t**> singleton{ REL::VariantOffset(0, 0, 0x5AC7A20) };  // VR: tested
			if (!*singleton) {
				*singleton = new EventSource_t(&BSTGlobalEvent::GetSingleton()->eventSourceSDMKiller);
			}
			return *singleton;
		}
	};
	static_assert(sizeof(SecondaryHUDRolloverIsCrime) == 0x02);

	class VATSAllowCriticalEvent :
		public BSTValueEvent<bool>  // 00
	{
	private:
		using EventSource_t = BSTGlobalEvent::EventSource<VATSAllowCriticalEvent>;

	public:
		[[nodiscard]] static EventSource_t* GetEventSource()
		{
			static REL::Relocation<EventSource_t**> singleton{ REL::VariantOffset(0, 0, 0x5AC1AC0) };  // VR: tested
			if (!*singleton) {
				*singleton = new EventSource_t(&BSTGlobalEvent::GetSingleton()->eventSourceSDMKiller);
			}
			return *singleton;
		}
	};
	static_assert(sizeof(VATSAllowCriticalEvent) == 0x02);
#endif

	/**
	* Sent when the animation data is cleaned up; the animation singletons' sinks drop their tables.
	* Carries nothing: no sink reads the event.
	*/
	struct AnimationDataCleanupEvent
	{
	private:
		using EventSource_t = BSTGlobalEvent::EventSource<AnimationDataCleanupEvent>;

	public:
		[[nodiscard]] static EventSource_t* GetEventSource()
		{
			static REL::Relocation<EventSource_t**> singleton{ REL::RelocationID(1111589, 2688822, 1111589, 4796086) };  // VR: tested
			if (!*singleton) {
				*singleton = new EventSource_t(&BSTGlobalEvent::GetSingleton()->eventSourceSDMKiller);
			}
			return *singleton;
		}
	};
	static_assert(std::is_empty_v<AnimationDataCleanupEvent>);

	/**
	* Sent when the animation data is set up; the animation singletons' sinks rebuild their tables.
	* Carries nothing: no sink reads the event.
	*/
	struct AnimationDataSetupEvent
	{
	private:
		using EventSource_t = BSTGlobalEvent::EventSource<AnimationDataSetupEvent>;

	public:
		[[nodiscard]] static EventSource_t* GetEventSource()
		{
			static REL::Relocation<EventSource_t**> singleton{ REL::RelocationID(892296, 2688823, 892296, 4796087) };  // VR: tested
			if (!*singleton) {
				*singleton = new EventSource_t(&BSTGlobalEvent::GetSingleton()->eventSourceSDMKiller);
			}
			return *singleton;
		}
	};
	static_assert(std::is_empty_v<AnimationDataSetupEvent>);

	/**
	* Sent when a Bink movie stops playing.
	* Carries nothing: no sink reads the event.
	*/
	struct BinkMovieStoppedPlayingEvent
	{
	private:
		using EventSource_t = BSTGlobalEvent::EventSource<BinkMovieStoppedPlayingEvent>;

	public:
		[[nodiscard]] static EventSource_t* GetEventSource()
		{
			static REL::Relocation<EventSource_t**> singleton{ REL::RelocationID(447478, 2697007, 447478, 4804379) };  // VR: tested
			if (!*singleton) {
				*singleton = new EventSource_t(&BSTGlobalEvent::GetSingleton()->eventSourceSDMKiller);
			}
			return *singleton;
		}
	};
	static_assert(std::is_empty_v<BinkMovieStoppedPlayingEvent>);

	/**
	* Clears the HUD's messages: HUDMessages and HUDMessagesModel sink it.
	* Carries nothing: no sink reads the event.
	*/
	struct ClearHUDMessagesEvent
	{
	private:
		using EventSource_t = BSTGlobalEvent::EventSource<ClearHUDMessagesEvent>;

	public:
		[[nodiscard]] static EventSource_t* GetEventSource()
		{
			static REL::Relocation<EventSource_t**> singleton{ REL::RelocationID(1535238, 2695043, 1535238, 4802334) };  // VR: tested
			if (!*singleton) {
				*singleton = new EventSource_t(&BSTGlobalEvent::GetSingleton()->eventSourceSDMKiller);
			}
			return *singleton;
		}
	};
	static_assert(std::is_empty_v<ClearHUDMessagesEvent>);

	/**
	* Clears the quick container (HUDQuickContainer's sink).
	* Carries nothing: no sink reads the event.
	*/
	struct ClearQuickContainerEvent
	{
	private:
		using EventSource_t = BSTGlobalEvent::EventSource<ClearQuickContainerEvent>;

	public:
		[[nodiscard]] static EventSource_t* GetEventSource()
		{
			static REL::Relocation<EventSource_t**> singleton{ REL::RelocationID(1227570, 2690623, 1227570, 4797912) };  // VR: tested
			if (!*singleton) {
				*singleton = new EventSource_t(&BSTGlobalEvent::GetSingleton()->eventSourceSDMKiller);
			}
			return *singleton;
		}
	};
	static_assert(std::is_empty_v<ClearQuickContainerEvent>);

	/**
	* Sent when a game finishes loading; the HUD's active-effect and radiation models refill on it.
	* Carries nothing: no sink reads the event.
	*/
	struct EndLoadGameEvent
	{
	private:
		using EventSource_t = BSTGlobalEvent::EventSource<EndLoadGameEvent>;

	public:
		[[nodiscard]] static EventSource_t* GetEventSource()
		{
			static REL::Relocation<EventSource_t**> singleton{ REL::RelocationID(979159, 2694499, 979159, 4801790) };  // VR: tested
			if (!*singleton) {
				*singleton = new EventSource_t(&BSTGlobalEvent::GetSingleton()->eventSourceSDMKiller);
			}
			return *singleton;
		}
	};
	static_assert(std::is_empty_v<EndLoadGameEvent>);

	/**
	* Sent when the player releases a melee attack.
	* Carries nothing: no sink reads the event.
	*/
	struct MeleeAttackJustReleasedEvent
	{
	private:
		using EventSource_t = BSTGlobalEvent::EventSource<MeleeAttackJustReleasedEvent>;

	public:
		[[nodiscard]] static EventSource_t* GetEventSource()
		{
			static REL::Relocation<EventSource_t**> singleton{ REL::RelocationID(2545, 2694444, 2545, 4801735) };  // VR: tested
			if (!*singleton) {
				*singleton = new EventSource_t(&BSTGlobalEvent::GetSingleton()->eventSourceSDMKiller);
			}
			return *singleton;
		}
	};
	static_assert(std::is_empty_v<MeleeAttackJustReleasedEvent>);

	/**
	* Queues the survival bump-down message.
	* Carries nothing: no sink reads the event.
	*/
	struct QueueSurvivalBumpDownMessage
	{
	private:
		using EventSource_t = BSTGlobalEvent::EventSource<QueueSurvivalBumpDownMessage>;

	public:
		[[nodiscard]] static EventSource_t* GetEventSource()
		{
			static REL::Relocation<EventSource_t**> singleton{ REL::RelocationID(1445773, 2695539, 1445773, 4802830) };  // VR: tested
			if (!*singleton) {
				*singleton = new EventSource_t(&BSTGlobalEvent::GetSingleton()->eventSourceSDMKiller);
			}
			return *singleton;
		}
	};
	static_assert(std::is_empty_v<QueueSurvivalBumpDownMessage>);

	/**
	* Sent when the player character is reverted.
	* Carries nothing: no sink reads the event.
	*/
	struct RevertPlayerCharacterEvent
	{
	private:
		using EventSource_t = BSTGlobalEvent::EventSource<RevertPlayerCharacterEvent>;

	public:
		[[nodiscard]] static EventSource_t* GetEventSource()
		{
			static REL::Relocation<EventSource_t**> singleton{ REL::RelocationID(1006899, 2695541, 1006899, 4802832) };  // VR: tested
			if (!*singleton) {
				*singleton = new EventSource_t(&BSTGlobalEvent::GetSingleton()->eventSourceSDMKiller);
			}
			return *singleton;
		}
	};
	static_assert(std::is_empty_v<RevertPlayerCharacterEvent>);

#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
	/**
	* VR only: sent while the game is paused, for the player's update. Null off VR.
	* Carries nothing: no sink reads the event.
	*/
	struct PausedPlayerUpdateEvent
	{
	private:
		using EventSource_t = BSTGlobalEvent::EventSource<PausedPlayerUpdateEvent>;

	public:
		[[nodiscard]] static EventSource_t* GetEventSource()
		{
			static REL::Relocation<EventSource_t**> singleton{ REL::VariantOffset(0, 0, 0x5ACA030) };  // VR: tested
			if (!singleton.address()) {
				return nullptr;
			}
			if (!*singleton) {
				*singleton = new EventSource_t(&BSTGlobalEvent::GetSingleton()->eventSourceSDMKiller);
			}
			return *singleton;
		}
	};
	static_assert(std::is_empty_v<PausedPlayerUpdateEvent>);

	/**
	* VR only: the HUD's opacity changed; each Interface3D renderer's sink rereads it. Null off VR.
	* Carries nothing: no sink reads the event.
	*/
	struct UIHUDOpacityUpdateEvent
	{
	private:
		using EventSource_t = BSTGlobalEvent::EventSource<UIHUDOpacityUpdateEvent>;

	public:
		[[nodiscard]] static EventSource_t* GetEventSource()
		{
			static REL::Relocation<EventSource_t**> singleton{ REL::VariantOffset(0, 0, 0x5ACC3C0) };  // VR: tested
			if (!singleton.address()) {
				return nullptr;
			}
			if (!*singleton) {
				*singleton = new EventSource_t(&BSTGlobalEvent::GetSingleton()->eventSourceSDMKiller);
			}
			return *singleton;
		}
	};
	static_assert(std::is_empty_v<UIHUDOpacityUpdateEvent>);

#endif

	/**
	* What the enemy health meter shows. The name is ours; the members' meanings are unread (unkNN).
	*/
	struct HUDEnemyHealthDisplayData
	{
	public:
		// members
		BSFixedString name;               // 00
		float         healthPercent;      // 08
		float         backgroundPercent;  // 0C - the damage just done, the lighter part of the bar
		bool          showWarningColor;   // 10 - an enemy
		bool          legendary;          // 11 - shows LegendaryIcon_mc
		bool          showSkull;          // 12 - shows SkullIcon_mc: far above the player's level
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
		std::uint64_t unk18;  // VR 18
#endif
	};
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
	static_assert(sizeof(HUDEnemyHealthDisplayData) == 0x20);
#else
	static_assert(sizeof(HUDEnemyHealthDisplayData) == 0x18);
#endif

	class HUDEnemyHealthDisplayEvent :
		public BSTValueEvent<HUDEnemyHealthDisplayData>  // 00
	{
	private:
		using EventSource_t = BSTGlobalEvent::EventSource<HUDEnemyHealthDisplayEvent>;

	public:
		[[nodiscard]] static EventSource_t* GetEventSource()
		{
			static REL::Relocation<EventSource_t**> singleton{ REL::RelocationID(1280504, 2694730, 1280504, 4802021) };  // VR: tested
			if (!*singleton) {
				*singleton = new EventSource_t(&BSTGlobalEvent::GetSingleton()->eventSourceSDMKiller);
			}
			return *singleton;
		}

		/**
		 * Sends the event, and makes its source when there is none. The name is ours. 1.10.163 has it inlined.
		 */
		static void Send(const HUDEnemyHealthDisplayEvent& a_event)
		{
			using func_t = decltype(&HUDEnemyHealthDisplayEvent::Send);
			static REL::Relocation<func_t> func{ REL::VariantID(0, 2220923, 0) };  // VR: broken (VR has none)
			return func(a_event);
		}

		/**
		 * Sends the enemy's health that a part of the HUD keeps, under that part's lock. The name is ours.
		 */
		static void SendKeptValue(void* a_part)
		{
			using func_t = decltype(&HUDEnemyHealthDisplayEvent::SendKeptValue);
			static REL::Relocation<func_t> func{ REL::VariantID(80907, 2221048, 0xA5FCF0) };  // VR: checked
			return func(a_part);
		}
	};
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
	static_assert(sizeof(HUDEnemyHealthDisplayEvent) == 0x28);
#else
	static_assert(sizeof(HUDEnemyHealthDisplayEvent) == 0x20);
#endif

	/**
	* What the quest objective widget shows. The name is ours; the members' meanings are unread (unkNN).
	*/
	struct HUDObjectiveDisplayData
	{
	public:
		// members
		BSFixedStringCS objectiveName;   // 00
		bool            completed;       // 08
		bool            orWithPrevious;  // 09 - shown as another way to do the one before
	};
	static_assert(sizeof(HUDObjectiveDisplayData) == 0x10);

	class HUDObjectiveDisplayEvent :
		public BSTValueEvent<HUDObjectiveDisplayData>  // 00
	{
	private:
		using EventSource_t = BSTGlobalEvent::EventSource<HUDObjectiveDisplayEvent>;

	public:
		[[nodiscard]] static EventSource_t* GetEventSource()
		{
			static REL::Relocation<EventSource_t**> singleton{ REL::RelocationID(631241, 2695738, 631241, 4803029) };  // VR: tested
			if (!*singleton) {
				*singleton = new EventSource_t(&BSTGlobalEvent::GetSingleton()->eventSourceSDMKiller);
			}
			return *singleton;
		}
	};
	static_assert(sizeof(HUDObjectiveDisplayEvent) == 0x18);

	struct HUDNotificationDisplayData
	{
	public:
		// members
		BSFixedStringCS title;        // 00
		BSFixedStringCS description;  // 08
	};
	static_assert(sizeof(HUDNotificationDisplayData) == 0x10);

	class HUDNotificationDisplayEvent :
		public BSTValueEvent<HUDNotificationDisplayData>  // 00
	{
	private:
		using EventSource_t = BSTGlobalEvent::EventSource<HUDNotificationDisplayEvent>;

	public:
		[[nodiscard]] static EventSource_t* GetEventSource()
		{
			static REL::Relocation<EventSource_t**> singleton{ REL::RelocationID(850337, 2695737, 850337, 4803028) };  // VR: tested
			if (!*singleton) {
				*singleton = new EventSource_t(&BSTGlobalEvent::GetSingleton()->eventSourceSDMKiller);
			}
			return *singleton;
		}
	};
	static_assert(sizeof(HUDNotificationDisplayEvent) == 0x18);

	struct SaveLoadMessageStringData
	{
	public:
		// members
		BSFixedStringCS message;  // 00
		BSFixedString   sound;    // 08 - played with it, empty for none
	};
	static_assert(sizeof(SaveLoadMessageStringData) == 0x10);

	class SaveLoadMessageStringEvent :
		public BSTValueEvent<SaveLoadMessageStringData>  // 00
	{
	private:
		using EventSource_t = BSTGlobalEvent::EventSource<SaveLoadMessageStringEvent>;

	public:
		[[nodiscard]] static EventSource_t* GetEventSource()
		{
			static REL::Relocation<EventSource_t**> singleton{ REL::RelocationID(1352312, 2695538, 1352312, 4802829) };  // VR: tested
			if (!*singleton) {
				*singleton = new EventSource_t(&BSTGlobalEvent::GetSingleton()->eventSourceSDMKiller);
			}
			return *singleton;
		}
	};
	static_assert(sizeof(SaveLoadMessageStringEvent) == 0x18);

	/**
	* A HUD message to show, as SendHUDMessage::ShowHUDMessage builds it. HUDMessagesModel copies it into its message
	* arena; HUDMessageDisplayDataEvent carries one as its value.
	*/
	struct ShowHUDMessageEvent
	{
	private:
		using EventSource_t = BSTGlobalEvent::EventSource<ShowHUDMessageEvent>;

	public:
		[[nodiscard]] static EventSource_t* GetEventSource()
		{
			static REL::Relocation<EventSource_t**> singleton{ REL::RelocationID(150161, 2695155, 150161, 4802446) };  // VR: tested
			if (!*singleton) {
				*singleton = new EventSource_t(&BSTGlobalEvent::GetSingleton()->eventSourceSDMKiller);
			}
			return *singleton;
		}

		// members
		BSFixedString message;         // 00
		BSFixedString sound;           // 08
		bool          throttle;        // 10
		bool          warning;         // 11
		bool          isRadioMessage;  // 12 - SendHUDMessage::ShowHUDMessage sends false, ShowRadioMessage true
	};
	static_assert(sizeof(ShowHUDMessageEvent) == 0x18);

	class HUDMessageDisplayDataEvent :
		public BSTValueEvent<ShowHUDMessageEvent>  // 00
	{
	private:
		using EventSource_t = BSTGlobalEvent::EventSource<HUDMessageDisplayDataEvent>;

	public:
		[[nodiscard]] static EventSource_t* GetEventSource()
		{
			static REL::Relocation<EventSource_t**> singleton{ REL::RelocationID(1049682, 2695037, 1049682, 4802328) };  // VR: tested
			if (!*singleton) {
				*singleton = new EventSource_t(&BSTGlobalEvent::GetSingleton()->eventSourceSDMKiller);
			}
			return *singleton;
		}
	};
	static_assert(sizeof(HUDMessageDisplayDataEvent) == 0x20);

	/**
	* What the experience meter shows. The name is ours; the members' meanings are unread (unkNN).
	*/
	struct ExperienceMeterDisplayData
	{
	public:
		// members
		std::uint32_t xpAmount;         // 00
		float         progressPercent;  // 04 - 0 to 1, of the way to the next level
		bool          showLevelUp;      // 08
		bool          syncedXP;         // 09
	};
	static_assert(sizeof(ExperienceMeterDisplayData) == 0x0C);

	class ExperienceMeterDisplayEvent :
		public BSTValueEvent<ExperienceMeterDisplayData>  // 00
	{
	private:
		using EventSource_t = BSTGlobalEvent::EventSource<ExperienceMeterDisplayEvent>;

	public:
		[[nodiscard]] static EventSource_t* GetEventSource()
		{
			static REL::Relocation<EventSource_t**> singleton{ REL::RelocationID(123261, 2694754, 123261, 4802045) };  // VR: tested
			if (!*singleton) {
				*singleton = new EventSource_t(&BSTGlobalEvent::GetSingleton()->eventSourceSDMKiller);
			}
			return *singleton;
		}
	};
	static_assert(sizeof(ExperienceMeterDisplayEvent) == 0x10);

	/**
	* The fader menu's colour.
	*/
	class FaderMenuDisplayState :
		public BSTValueEvent<NiColorA>  // 00
	{
	private:
		using EventSource_t = BSTGlobalEvent::EventSource<FaderMenuDisplayState>;

	public:
		[[nodiscard]] static EventSource_t* GetEventSource()
		{
			static REL::Relocation<EventSource_t**> singleton{ REL::RelocationID(694784, 2695535, 694784, 4802826) };  // VR: tested
			if (!*singleton) {
				*singleton = new EventSource_t(&BSTGlobalEvent::GetSingleton()->eventSourceSDMKiller);
			}
			return *singleton;
		}
	};
	static_assert(sizeof(FaderMenuDisplayState) == 0x14);

	/**
	* The auto-load door's rollover text. The name is ours; the members' meanings are unread (unkNN).
	*/
	struct AutoLoadDoorRolloverData
	{
	public:
		// members
		std::uint32_t   unk00;  // 00
		BSFixedStringCS unk08;  // 08
	};
	static_assert(sizeof(AutoLoadDoorRolloverData) == 0x10);

	struct AutoLoadDoorRolloverEvent :
		public BSTValueEvent<AutoLoadDoorRolloverData>  // 00
	{
	private:
		using EventSource_t = BSTGlobalEvent::EventSource<AutoLoadDoorRolloverEvent>;

	public:
		[[nodiscard]] static EventSource_t* GetEventSource()
		{
			static REL::Relocation<EventSource_t**> singleton{ REL::RelocationID(1446795, 2690622, 1446795, 4797911) };  // VR: tested
			if (!*singleton) {
				*singleton = new EventSource_t(&BSTGlobalEvent::GetSingleton()->eventSourceSDMKiller);
			}
			return *singleton;
		}
	};
	static_assert(sizeof(AutoLoadDoorRolloverEvent) == 0x18);

	/**
	* What the Pip-Boy's condition boy shows (PipboyStatsData reads both). The name is ours; the meanings are unread.
	*/
	struct ConditionBoyData
	{
	public:
		// members
		std::uint32_t unk00;  // 00
		std::uint32_t unk04;  // 04
	};
	static_assert(sizeof(ConditionBoyData) == 0x08);

	class ConditionBoyEvent :
		public BSTValueEvent<ConditionBoyData>  // 00
	{
	private:
		using EventSource_t = BSTGlobalEvent::EventSource<ConditionBoyEvent>;

	public:
		[[nodiscard]] static EventSource_t* GetEventSource()
		{
			static REL::Relocation<EventSource_t**> singleton{ REL::RelocationID(1133084, 2695537, 1133084, 4802828) };  // VR: tested
			if (!*singleton) {
				*singleton = new EventSource_t(&BSTGlobalEvent::GetSingleton()->eventSourceSDMKiller);
			}
			return *singleton;
		}
	};
	static_assert(sizeof(ConditionBoyEvent) == 0x0C);

	struct HUDDirectionalHitIndicatorData
	{
	public:
		// members
		std::uint64_t hitTime;   // 00
		float         angle;     // 08 - to the player
		std::uint32_t pad0C;     // 0C - not copied by the array's CopyTo
		ActorHandle   attacker;  // 10
		bool          newHit;    // 14 - the indicator flashes
	};
	static_assert(sizeof(HUDDirectionalHitIndicatorData) == 0x18);

	class DirectionalHitIndicatorResultEvent :
		public BSTValueEvent<BSTArray<HUDDirectionalHitIndicatorData>>  // 00
	{
	private:
		using EventSource_t = BSTGlobalEvent::EventSource<DirectionalHitIndicatorResultEvent>;

	public:
		[[nodiscard]] static EventSource_t* GetEventSource()
		{
			static REL::Relocation<EventSource_t**> singleton{ REL::VariantID(1121379, 2694695, 0x5AC1E80, 4801986) };  // VR: tested
			if (!*singleton) {
				*singleton = new EventSource_t(&BSTGlobalEvent::GetSingleton()->eventSourceSDMKiller);
			}
			return *singleton;
		}
	};
	static_assert(sizeof(DirectionalHitIndicatorResultEvent) == 0x20);

	struct HUDExplosiveIndicatorData
	{
	public:
		// members
		std::uint32_t indicatorType;  // 00 - a grenade, a mine or a car
		float         distance;       // 04 - what the indicators are sorted by, the nearest first
		float         angle;          // 08 - to the player
	};
	static_assert(sizeof(HUDExplosiveIndicatorData) == 0x0C);

	class ExplosiveIndicatorResultEvent :
		public BSTValueEvent<BSTArray<HUDExplosiveIndicatorData>>  // 00
	{
	private:
		using EventSource_t = BSTGlobalEvent::EventSource<ExplosiveIndicatorResultEvent>;

	public:
		[[nodiscard]] static EventSource_t* GetEventSource()
		{
			static REL::Relocation<EventSource_t**> singleton{ REL::VariantID(767797, 2694776, 0x5AC2248, 4802067) };  // VR: tested
			if (!*singleton) {
				*singleton = new EventSource_t(&BSTGlobalEvent::GetSingleton()->eventSourceSDMKiller);
			}
			return *singleton;
		}
	};
	static_assert(sizeof(ExplosiveIndicatorResultEvent) == 0x20);

	/**
	* The player's active-effect icons: 0x20 bytes the engine copies with memcpy_s, contents unread. 8-aligned: the
	* sink's optional ends at 0x28.
	*/
	struct PlayerActiveEffectIcons
	{
	public:
		// members
		std::uint64_t unk00[4];  // 00
	};
	static_assert(sizeof(PlayerActiveEffectIcons) == 0x20);

	struct PlayerActiveEffectIconsEvent :
		public BSTValueEvent<PlayerActiveEffectIcons>  // 00
	{
	private:
		using EventSource_t = BSTGlobalEvent::EventSource<PlayerActiveEffectIconsEvent>;

	public:
		[[nodiscard]] static EventSource_t* GetEventSource()
		{
			static REL::Relocation<EventSource_t**> singleton{ REL::RelocationID(773933, 2694477, 773933, 4801768) };  // VR: tested
			if (!*singleton) {
				*singleton = new EventSource_t(&BSTGlobalEvent::GetSingleton()->eventSourceSDMKiller);
			}
			return *singleton;
		}
	};
	static_assert(sizeof(PlayerActiveEffectIconsEvent) == 0x28);

	/**
	* The target of the V.A.T.S. command being run (VATSCommand::target); no value while there is none.
	*/
	class VATSCommandTargetEvent :
		public BSTValueEvent<ObjectRefHandle>  // 00
	{
	private:
		using EventSource_t = BSTGlobalEvent::EventSource<VATSCommandTargetEvent>;

	public:
		[[nodiscard]] static EventSource_t* GetEventSource()
		{
			static REL::Relocation<EventSource_t**> singleton{ REL::RelocationID(302163, 2695526, 302163, 4802817) };  // VR: tested
			if (!*singleton) {
				*singleton = new EventSource_t(&BSTGlobalEvent::GetSingleton()->eventSourceSDMKiller);
			}
			return *singleton;
		}
	};
	static_assert(sizeof(VATSCommandTargetEvent) == 0x08);

	/**
	* The health percentage V.A.T.S. forces the enemy meter to show (a fraction scaled by a constant); no value
	* while none is forced.
	*/
	class VATSForcedEnemyHealthPercentEvent :
		public BSTValueEvent<float>  // 00
	{
	private:
		using EventSource_t = BSTGlobalEvent::EventSource<VATSForcedEnemyHealthPercentEvent>;

	public:
		[[nodiscard]] static EventSource_t* GetEventSource()
		{
			static REL::Relocation<EventSource_t**> singleton{ REL::RelocationID(1398922, 2695531, 1398922, 4802822) };  // VR: tested
			if (!*singleton) {
				*singleton = new EventSource_t(&BSTGlobalEvent::GetSingleton()->eventSourceSDMKiller);
			}
			return *singleton;
		}
	};
	static_assert(sizeof(VATSForcedEnemyHealthPercentEvent) == 0x08);

	// The events of references, sent as the game sends them: every sink hears them, Papyrus too.
	namespace TESObjectREFR_Events
	{
		/**
		 * Sends a TESActivateEvent, as the game does for an activation.
		 */
		inline void SendActivate(const NiPointer<TESObjectREFR>& a_activated, const NiPointer<TESObjectREFR>& a_actionRef)
		{
			using func_t = decltype(&SendActivate);
			static REL::Relocation<func_t> func{ REL::RelocationID(199175, 2201555) };  // VR: tested
			return func(a_activated, a_actionRef);
		}

		/**
		 * Sends a TESBookReadEvent. The IDs are ExtraDataList::GetUniqueID's, 0 for a book in the world.
		 */
		inline void SendBookRead(const NiPointer<TESObjectREFR>& a_ref, std::uint16_t a_uniqueID, std::uint32_t a_ownerID)
		{
			using func_t = decltype(&SendBookRead);
			static REL::Relocation<func_t> func{ REL::VariantID(503178, 2201567, 0x41D180) };  // VR: checked
			return func(a_ref, a_uniqueID, a_ownerID);
		}

		/**
		 * Sends a TESHitEvent of a_hit: what the game does for a hit with a weapon. Hook it to see every one.
		 */
		inline void SendHit(const HitData& a_hit)
		{
			using func_t = void (*)(const HitData&);
			static REL::Relocation<func_t> func{ REL::VariantID(1133049, 2201638, 0x41E5E0) };  // VR: checked
			return func(a_hit);
		}

		/**
		 * Sends a TESHitEvent without hit data (usesHitData false), as for a hit on an object. a_source and a_projectile are form IDs.
		 */
		inline void SendHit(const NiPointer<TESObjectREFR>& a_target, const NiPointer<TESObjectREFR>& a_cause, std::uint32_t a_source, std::uint32_t a_projectile, const BSFixedString& a_material)
		{
			using func_t = void (*)(const NiPointer<TESObjectREFR>&, const NiPointer<TESObjectREFR>&, std::uint32_t, std::uint32_t, const BSFixedString&);
			static REL::Relocation<func_t> func{ REL::RelocationID(708603, 2201637) };  // VR: checked
			return func(a_target, a_cause, a_source, a_projectile, a_material);
		}

		/**
		 * Sends a TESOpenCloseEvent.
		 */
		inline void SendOpenCloseEvent(const NiPointer<TESObjectREFR>& a_ref, const NiPointer<TESObjectREFR>& a_activeRef, bool a_opened)
		{
			using func_t = decltype(&SendOpenCloseEvent);
			static REL::Relocation<func_t> func{ REL::RelocationID(225224, 2201671) };  // VR: verified
			return func(a_ref, a_activeRef, a_opened);
		}

		/**
		 * Adds a sink for the event of a loaded save.
		 */
		inline void RegisterForLoadGame(BSTEventSink<TESLoadGameEvent>* a_sink)
		{
			using func_t = decltype(&RegisterForLoadGame);
			static REL::Relocation<func_t> func{ REL::RelocationID(532497, 2201657) };  // VR: checked
			return func(a_sink);
		}

		/**
		 * Adds a sink for the events of the AI packages.
		 */
		inline void RegisterForPackage(BSTEventSink<TESPackageEvent>* a_sink)
		{
			using func_t = decltype(&RegisterForPackage);
			static REL::Relocation<func_t> func{ REL::RelocationID(1448133, 2201672) };  // VR: checked
			return func(a_sink);
		}

		/**
		 * Sends the event of a command the player gives a companion.
		 */
		inline void SendCommandModeGiveCommand(NiPointer<TESObjectREFR>& a_commanded, NiPointer<TESObjectREFR>& a_target, std::int32_t a_command)
		{
			using func_t = decltype(&SendCommandModeGiveCommand);
			static REL::Relocation<func_t> func{ REL::RelocationID(420514, 2201591) };  // VR: checked
			return func(a_commanded, a_target, a_command);
		}

		/**
		 * Sends the event of a line that begins or ends. The callback runs when the scripts have handled it.
		 */
		inline void SendTopicInfo(std::uint32_t a_topicInfoID, NiPointer<TESObjectREFR>& a_speaker, TopicInfoEventType a_type, std::uint16_t a_unk4, BSTSmartPointer<REFREventCallbacks::IEventCallback>& a_callback)
		{
			using func_t = decltype(&SendTopicInfo);
			static REL::Relocation<func_t> func{ REL::RelocationID(1469712, 2201722) };  // VR: checked
			return func(a_topicInfoID, a_speaker, a_type, a_unk4, a_callback);
		}

		/**
		 * Sends the event of a settler who moves to another settlement.
		 */
		inline void SendWNPCTransferEvent(ObjectRefHandle& a_npc, BGSLocation* a_location, BGSKeyword* a_keyword)
		{
			using func_t = decltype(&SendWNPCTransferEvent);
			static REL::Relocation<func_t> func{ REL::RelocationID(387081, 2201647) };  // VR: checked
			return func(a_npc, a_location, a_keyword);
		}

		/**
		 * Removes a sink for the events of the AI packages.
		 */
		inline void UnregisterForPackage(BSTEventSink<TESPackageEvent>* a_sink)
		{
			using func_t = decltype(&UnregisterForPackage);
			static REL::Relocation<func_t> func{ REL::RelocationID(1182113, 2201673) };  // VR: checked
			return func(a_sink);
		}
	}

	/**
	 * The story manager handled an event that waited in its queue; eventID is what BGSStoryEventManager::AddEvent returned.
	 */
	struct BGSEventProcessedEvent
	{
	public:
		[[nodiscard]] static BSTEventSource<BGSEventProcessedEvent>* GetEventSource()
		{
			using func_t = decltype(&BGSEventProcessedEvent::GetEventSource);
			static REL::Relocation<func_t> func{ REL::VariantID(1167364, 2201803, 0x4298F0) };  // VR: tested
			return func();
		}

		// members
		std::uint32_t eventID;       // 00
		bool          startedQuest;  // 04
	};
	static_assert(sizeof(BGSEventProcessedEvent) == 0x08);

	/**
	 * A location loaded: the player came into it and its references are there.
	 */
	struct BGSLocationLoadedEvent
	{
	public:
		[[nodiscard]] static BSTEventSource<BGSLocationLoadedEvent>* GetEventSource()
		{
			using func_t = decltype(&BGSLocationLoadedEvent::GetEventSource);
			static REL::Relocation<func_t> func{ REL::VariantID(808292, 2201804, 0x429990) };  // VR: checked
			return func();
		}

		// members
		const BGSLocation* location;  // 00
	};
	static_assert(sizeof(BGSLocationLoadedEvent) == 0x08);

	/**
	 * A holotape's program sent a message to its script (Papyrus OnHolotapeChatter): a text and a number.
	 */
	struct HolotapeChatterEvent
	{
	public:
		[[nodiscard]] static BSTEventSource<HolotapeChatterEvent>* GetEventSource()
		{
			using func_t = decltype(&HolotapeChatterEvent::GetEventSource);
			static REL::Relocation<func_t> func{ REL::RelocationID(884534, 2201817) };  // VR: checked
			return func();
		}

		// members
		NiPointer<TESObjectREFR> terminalRef;       // 00 - what plays the holotape
		BSFixedString            message;           // 08
		float                    numericData;       // 10
		NiPointer<TESObjectREFR> holotapeRef;       // 18 - null when the holotape is an inventory item
		TESFormID                holotapeFormID;    // 20
		std::uint16_t            holotapeUniqueID;  // 24
	};
	static_assert(sizeof(HolotapeChatterEvent) == 0x28);

	/**
	 * A trap began or stopped to hit something (Papyrus OnTrapHitStart and OnTrapHitStop); the velocity and the place come
	 * with the start.
	 */
	struct TESTrapHitEvent
	{
	public:
		enum class EventType : std::uint32_t
		{
			kStart = 0,
			kStop = 1
		};

		[[nodiscard]] static BSTEventSource<TESTrapHitEvent>* GetEventSource()
		{
			using func_t = decltype(&TESTrapHitEvent::GetEventSource);
			static REL::Relocation<func_t> func{ REL::RelocationID(1481256, 2201877) };  // VR: checked
			return func();
		}

		// members
		NiPointer<TESObjectREFR>               target;        // 00
		NiPointer<TESObjectREFR>               trap;          // 08
		REX::EnumSet<EventType, std::uint32_t> type;          // 10
		hkVector4f                             velocity;      // 20
		hkVector4f                             position;      // 30
		std::uint32_t                          materialID;    // 40
		std::uint32_t                          motionType;    // 44
		bool                                   isInitialHit;  // 48
	};
	static_assert(sizeof(TESTrapHitEvent) == 0x50);

	/**
	 * The HUD's line about an item that went into or out of the player's inventory.
	 */
	struct HUDInventoryChangeMessageEvent
	{
	private:
		using EventSource_t = BSTGlobalEvent::EventSource<HUDInventoryChangeMessageEvent>;

	public:
		[[nodiscard]] static EventSource_t* GetEventSource()
		{
			static REL::Relocation<EventSource_t**> singleton{ REL::RelocationID(1513216, 2695156, 1513216, 4802447) };  // VR: checked
			if (!*singleton) {
				*singleton = new EventSource_t(&BSTGlobalEvent::GetSingleton()->eventSourceSDMKiller);
			}
			return *singleton;
		}

		// members
		TESBoundObject* object;       // 00
		BSFixedStringCS displayName;  // 08
		std::uint32_t   count;        // 10
		std::uint32_t   changeType;   // 14 - 0: added
	};
	static_assert(sizeof(HUDInventoryChangeMessageEvent) == 0x18);

	// A location was cleared: its last boss died. TESLocationClearedEvent names the location; this one has no data.
	namespace LocationCleared
	{
		struct Event
		{};
		static_assert(std::is_empty_v<Event>);

		[[nodiscard]] inline BSTEventSource<Event>* GetEventSource()
		{
			using func_t = decltype(&LocationCleared::GetEventSource);
			static REL::Relocation<func_t> func{ REL::RelocationID(1481292, 2199749) };  // VR: checked
			return func();
		}
	}

	// Two locations were linked by a keyword, or their link was removed: a supply line between settlements, for one.
	namespace LocationLinked
	{
		struct Event
		{
		public:
			// members
			BGSLocation* location;    // 00
			BGSLocation* linkedWith;  // 08
			BGSKeyword*  keyword;     // 10
			bool         isLinked;    // 18 - false when the link was removed
		};
		static_assert(sizeof(Event) == 0x20);

		[[nodiscard]] inline BSTEventSource<Event>* GetEventSource()
		{
			using func_t = decltype(&LocationLinked::GetEventSource);
			static REL::Relocation<func_t> func{ REL::RelocationID(855681, 2199750) };  // VR: checked
			return func();
		}
	}

	/**
	 * What the player points at changed, or came into reach. PlayerCharacter::GetPickRefEventSource sends it.
	 */
	struct PickRefUpdateEvent
	{
	public:
		// members
		ObjectRefHandle ref;                      // 0 - empty for nothing
		bool            hasChanged;               // 4 - ref is another one than before
		bool            activateDistanceChanged;  // 5 - it came into or out of reach
		bool            connectionTypeChanged;    // 6 - the player's source leaves it false
	};
	static_assert(sizeof(PickRefUpdateEvent) == 0x8);

	/**
	 * PickRefUpdateEvent for what the primary wand points at. FO4VR only.
	 */
	struct PrimaryPickRefUpdateEvent :
		public PickRefUpdateEvent
	{};
	static_assert(sizeof(PrimaryPickRefUpdateEvent) == 0x8);

	/**
	 * PickRefUpdateEvent for what the secondary wand points at. FO4VR only.
	 */
	struct SecondaryPickRefUpdateEvent :
		public PickRefUpdateEvent
	{};
	static_assert(sizeof(SecondaryPickRefUpdateEvent) == 0x8);

	class BeamProjectile;
	class NiAVObject;
	class TESDataHandler;

	/**
	 * An actor cast a permanent spell on itself (Actor::CastPermanentMagic). The actor's own source sends it.
	 */
	struct ActorCPMEvent
	{
	public:
		// members
		ActorHandle actor;  // 0
	};
	static_assert(sizeof(ActorCPMEvent) == 0x4);

	/**
	 * A beam hit something. The beam's own source sends it.
	 */
	struct BeamProjectileImpactEvent
	{
	public:
		// members
		BeamProjectile* projectile;  // 00
		NiPoint3        position;    // 08 - where, in the world
	};
	static_assert(sizeof(BeamProjectileImpactEvent) == 0x18);

	/**
	 * An actor's foot came down. BGSImpactManager's source sends it.
	 */
	struct BGSFootstepEvent
	{
	public:
		// members
		ActorHandle   actor;  // 00
		BSFixedString tag;    // 08 - the animation event's tag: which foot
	};
	static_assert(sizeof(BGSFootstepEvent) == 0x10);

	/**
	 * A plugin was loaded while the game runs (TESDataHandler::HotLoadPlugin). It has no fields.
	 */
	struct BGSHotloadCompletedEvent
	{
	};
	static_assert(std::is_empty_v<BGSHotloadCompletedEvent>);

	/**
	 * A character controller finished its step. The controller's own source sends it.
	 */
	class bhkCharacterMoveFinishEvent
	{
	public:
		// members
		NiPoint3 position;  // 0 - GetPositionImpl's, in the game's units
	};
	static_assert(sizeof(bhkCharacterMoveFinishEvent) == 0xC);

	/**
	 * Asks an animation graph that isn't running to take over. It has no fields.
	 */
	struct BSActiveGraphIfInactiveEvent
	{
	};
	static_assert(std::is_empty_v<BSActiveGraphIfInactiveEvent>);

	/**
	 * An animation graph's movement data changed. It has no fields.
	 */
	struct BSMovementDataChangedEvent
	{
	};
	static_assert(std::is_empty_v<BSMovementDataChangedEvent>);

	/**
	 * A path's event. BSPathEventManager sends one for each of the event's listeners.
	 */
	struct BSPathEvent
	{
	public:
		// members
		std::uint32_t unk0;  // 0 - the listener's number
		bool          unk4;  // 4
	};
	static_assert(sizeof(BSPathEvent) == 0x8);

	/**
	 * A procedural geometry (the lightning of a beam) was made or is about to go.
	 */
	class BSProceduralGeomEvent
	{
	public:
		// members
		NiAVObject* object;  // 0
	};
	static_assert(sizeof(BSProceduralGeomEvent) == 0x8);

	/**
	 * A streamed sound's packet changed its state.
	 */
	struct BSXAudio2StreamEvent
	{
	public:
		// members
		void*         packet;  // 00
		std::uint32_t type;    // 08 - 1 it is ready to play, 2 it was played
	};
	static_assert(sizeof(BSXAudio2StreamEvent) == 0x10);

	/**
	 * What the button bar at the foot of a menu shows (nsButtonBarMenu).
	 */
	class ButtonBarMenuUpdateEvent
	{
	public:
		// members
		const void*   data;  // 00 - what SetButtonHintData or HideButtons was given
		std::uint32_t type;  // 08 - 0 SetButtonHintData, 1 HideButtons
	};
	static_assert(sizeof(ButtonBarMenuUpdateEvent) == 0x10);

	/**
	 * The explosives counter of the HUD. HUDAmmoCountModel::UpdateAmmoCount sends it when one of the two changed.
	 */
	struct HUDExplosiveAmmoCounterData
	{
	public:
		// members
		std::uint32_t unk0;  // 0 - 1 before anything is counted
		std::uint32_t unk4;  // 4 - 0 before anything is counted
	};
	static_assert(sizeof(HUDExplosiveAmmoCounterData) == 0x8);

	/**
	 * An entry of the inventory's interface changed or went.
	 */
	struct InvInterfaceStateChangeEvent
	{
	public:
		// members
		std::uint32_t type;    // 0 - 0 it is still there, 1 its object is gone
		std::uint32_t handle;  // 4 - InventoryInterface::Handle's ID
	};
	static_assert(sizeof(InvInterfaceStateChangeEvent) == 0x8);

	/**
	 * A container is about to be opened (ContainerMenu::OpenContainerMenu sends it before the menu shows).
	 */
	struct OpenContainerMenuEventData
	{
	public:
		// members
		ObjectRefHandle container;  // 0
		std::uint32_t   mode;       // 4 - 1 where taking from it is stealing
		bool            unk8;       // 8
	};
	static_assert(sizeof(OpenContainerMenuEventData) == 0xC);

	/**
	 * A value of the Pip-Boy's data changed: the value's own source sends it, so the sender is the value. It has no fields.
	 */
	struct PipboyValueChangedEvent
	{
	};
	static_assert(std::is_empty_v<PipboyValueChangedEvent>);

	/**
	 * The list of plugins is built and none is loaded yet (TESDataHandler::BuildFileList).
	 */
	struct TESDataHandlerPostBuildFileListEvent
	{
	public:
		// members
		TESDataHandler* dataHandler;  // 0
	};
	static_assert(sizeof(TESDataHandlerPostBuildFileListEvent) == 0x8);

	/**
	 * A thread of the engine's starts or ends.
	 */
	struct BSThreadEvent::ThreadEvent
	{
	public:
		// members
		void*         thread;  // 00 - its BSThread, null for the main thread
		std::uint32_t type;    // 08 - 0 it starts (BSThread::CallThreadProc)
	};
	static_assert(sizeof(BSThreadEvent::ThreadEvent) == 0x10);

	/**
	 * A magic ward was hit. Nothing in this game has a ward, so nothing sends it.
	 */
	struct TESMagicWardHitEvent
	{
	public:
		/**
		 * The source, made at its first use.
		 */
		[[nodiscard]] static BSTEventSource<TESMagicWardHitEvent>* GetEventSource()
		{
			using func_t = decltype(&TESMagicWardHitEvent::GetEventSource);
			static REL::Relocation<func_t> func{ REL::RelocationID(968652, 2201852) };  // VR: checked
			return func();
		}

		// members
		NiPointer<TESObjectREFR> target;  // 00
		NiPointer<TESObjectREFR> cause;   // 08
		std::uint32_t            spell;   // 10 - a form ID
		std::uint32_t            status;  // 14
	};

	class HitData;
	class IMenu;

	/**
	 * An actor put an item on or took it off (AIProcess::NotifyItemEquipped). The process's own source sends it.
	 */
	struct ActorInventoryEvent
	{
	public:
		// members
		std::uint32_t type;        // 0
		BGSEquipIndex equipIndex;  // 4
	};
	static_assert(sizeof(ActorInventoryEvent) == 0x8);

	namespace DeferredDeleter
	{
		/**
		 * How the queue of references to be deleted stands.
		 */
		struct QueueStatusEvent
		{
		public:
			// members
			BSFixedString name;   // 00
			std::uint32_t unk08;  // 08
			std::uint32_t unk0C;  // 0C
		};
		static_assert(sizeof(QueueStatusEvent) == 0x10);
	}

	/**
	 * A hit is about to show its impact.
	 */
	struct BGSCombatImpactEvent
	{
	public:
		// members
		const HitData* hitData;  // 0
	};
	static_assert(sizeof(BGSCombatImpactEvent) == 0x8);

	/**
	 * A part of an animation graph was switched on or off.
	 */
	struct BSSubGraphActivationUpdate
	{
	public:
		// members
		SubgraphIdentifier identifier;  // 00
		bool               activated;   // 08
	};
	static_assert(sizeof(BSSubGraphActivationUpdate) == 0x10);

#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
	/**
	 * The HUD asks a menu for the HUD modes it wants.
	 */
	struct RequestHUDModesEvent
	{
	public:
		// members
		IMenu* menu;   // 00
		void*  unk08;  // 08 - a second one that is asked for its HUD modes
	};
	static_assert(sizeof(RequestHUDModesEvent) == 0x10);
#else
	/**
	 * The HUD asks a menu for the HUD modes it wants.
	 */
	struct RequestHUDModesEvent
	{
	public:
		// members
		IMenu* menu;  // 0
	};
	static_assert(sizeof(RequestHUDModesEvent) == 0x8);
#endif

	/**
	 * A thread of the task manager went through its tasks once. The spelling is the engine's.
	 */
	struct BSTaskManagerTaskCycleComleteEvent
	{
	public:
		// members
		std::uint32_t thread;  // 0
	};
	static_assert(sizeof(BSTaskManagerTaskCycleComleteEvent) == 0x4);

	/**
	 * The game's window became the active one, or another did. Only 1.11.240 has it.
	 */
	struct GameActiveChangeEvent
	{
	public:
		// members
		bool active;  // 0
	};
	static_assert(sizeof(GameActiveChangeEvent) == 0x1);

	/**
	 * Which entry of the rollover's list of actions is the chosen one.
	 */
	class MultiActivateUseRolloverEvent :
		public BSTValueEvent<std::uint32_t>  // 0
	{
	private:
		using EventSource_t = BSTGlobalEvent::EventSource<MultiActivateUseRolloverEvent>;

	public:
		[[nodiscard]] static EventSource_t* GetEventSource()
		{
			static REL::Relocation<EventSource_t**> singleton{ REL::VariantID(1167655, 2696222, 0x5AC7FB8, 4803513) };  // VR: checked
			if (!*singleton) {
				*singleton = new EventSource_t(&BSTGlobalEvent::GetSingleton()->eventSourceSDMKiller);
			}
			return *singleton;
		}
	};
	static_assert(sizeof(MultiActivateUseRolloverEvent) == 0x8);

#ifdef ENABLE_FALLOUT_VR
	/**
	 * MultiActivateUseRolloverEvent for the primary wand's rollover.
	 */
	class PrimaryMultiActivateUseRolloverEvent :
		public BSTValueEvent<std::uint32_t>  // 0
	{
	private:
		using EventSource_t = BSTGlobalEvent::EventSource<PrimaryMultiActivateUseRolloverEvent>;

	public:
		[[nodiscard]] static EventSource_t* GetEventSource()
		{
			static REL::Relocation<EventSource_t**> singleton{ REL::VariantID(0, 0, 0x5AC7F90) };  // VR: checked
			if (!*singleton) {
				*singleton = new EventSource_t(&BSTGlobalEvent::GetSingleton()->eventSourceSDMKiller);
			}
			return *singleton;
		}
	};
	static_assert(sizeof(PrimaryMultiActivateUseRolloverEvent) == 0x8);

	/**
	 * MultiActivateUseRolloverEvent for the other wand's rollover.
	 */
	class SecondaryMultiActivateUseRolloverEvent :
		public BSTValueEvent<std::uint32_t>  // 0
	{
	private:
		using EventSource_t = BSTGlobalEvent::EventSource<SecondaryMultiActivateUseRolloverEvent>;

	public:
		[[nodiscard]] static EventSource_t* GetEventSource()
		{
			static REL::Relocation<EventSource_t**> singleton{ REL::VariantID(0, 0, 0x5AC7FA8) };  // VR: checked
			if (!*singleton) {
				*singleton = new EventSource_t(&BSTGlobalEvent::GetSingleton()->eventSourceSDMKiller);
			}
			return *singleton;
		}
	};
	static_assert(sizeof(SecondaryMultiActivateUseRolloverEvent) == 0x8);
#endif
}
