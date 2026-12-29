#pragma once

#include "RE/Bethesda/AITimeStamp.h"
#include "RE/Bethesda/BSFixedString.h"
#include "RE/Bethesda/BSLock.h"
#include "RE/Bethesda/BSModelDB.h"
#include "RE/Bethesda/BSPointerHandle.h"
#include "RE/Bethesda/BSSoundHandle.h"
#include "RE/Bethesda/BSStringT.h"
#include "RE/Bethesda/BSTArray.h"
#include "RE/Bethesda/BSTEvent.h"
#include "RE/Bethesda/BSTHashMap.h"
#include "RE/Bethesda/BSTList.h"
#include "RE/Bethesda/BSTSmartPointer.h"
#include "RE/Bethesda/BSTTuple.h"
#include "RE/Bethesda/FormComponents.h"
#include "RE/Bethesda/MemoryManager.h"
#include "RE/NetImmerse/NiPoint.h"
#include "RE/NetImmerse/NiSmartPointer.h"
#include "RE/NetImmerse/NiTransform.h"

namespace RE
{
	class ActorCause;
	class ActorPackageData;
	class AddCellGrassTask;
	class BGSAnimationSequencer;
	class CollisionData;
	class BGSSoundCategory;
	class BGSSoundKeywordMapping;
	class BSInstanceTriShape;
	class CellHfCollision;
	class BGSDialogueBranch;
	class DialogueItem;
	class InitActionI;
	class NiAVObject;
	class NiControllerSequence;
	class PatrolRefData;
	class QueuedFile;
	class SeenData;
	class TESTopic;
	class TESCombatStyle;
	class BGSVoiceType;
	class bhkWorld;

	class TESTopicInfo;

	class RefrInteraction;

	struct TESRegionList;
	class BGSMusicType;
	class BGSGodRays;
	class BGSAcousticSpace;
	class TESModel;
	class TESRace;

	class AlchemyItem;
	class BGSObjectInstanceExtra;
	class BGSSoundOutput;
	class BGSPrimitive;
	class BSExtraData;
	class ExtraAliasInstanceArray;
	class ExtraCellWaterType;
	class ExtraInstanceData;
	class ExtraLightData;
	class BSLight;
	class NiLight;
	class ExtraLight;
	class ExtraLocation;
	class ExtraMaterialSwap;
	class ExtraPowerLinks;
	class ExtraReferenceHandles;
	class ExtraTextDisplayData;
	class ExtraUniqueID;
	class TrespassPackage;
	class BGSLightingTemplate;
	class BGSScene;
	class BSInputEnableLayer;
	class BSMultiBound;
	class BSMultiBoundRoom;
	class MultiBoundMarkerData;
	class TESWaterForm;

	class OcclusionPlaneLinkedRefData;
	class BGSLoadFormBuffer;
	class BGSSaveFormBuffer;
	class BGSSaveGameBuffer;
	class ExtraMissingRefIDs;
	class NiNode;
	class TESFile;
	class TESObjectLAND;

	namespace TESObjectREFRDef
	{
		class IAliasFunctor;
		class ILinkedReferenceFunctor;
	}

	enum EXTRA_DATA_TYPE : std::uint32_t
	{
		kNone,  // BSExtraData
		kHavok,
		kCell3D,
		kWaterType,  // ExtraCellWaterType
		kRegionList,
		kSeenData,
		kEditorID,
		kCellMusicType,
		kSkyRegion,
		kCellMidLowProcess,
		kCellDetachTime,
		kPersistentCell,
		kKeywords,
		kAction,
		kStartingPosition,
		kAnim,
		kHavokAnim,
		kBiped,
		kUsedMarkers,
		kDistantData,
		kRagdollData,
		kCellPrevisRefs,
		kInitActions,
		kEssentialProtected,
		kPackagesStartLoc,
		kPackage,
		kTrespassPackage,
		kRunOncePackages,
		kReferenceHandle,  // ExtraReferenceHandles
		kFollower,
		kLevCreaMod,
		kGhost,
		kOriginalReference,
		kOwnership,
		kGlobal,
		kRank,
		kCount,
		kHealth,  // ExtraHealth
		kRangeDistOverride,
		kTimeLeft,
		kCharge,
		kLight,     // ExtraLight
		kLock,      // ExtraLock
		kTeleport,  // ExtraTeleport
		kMapMarker,
		kLeveledCreature,  // ExtraLeveledCreature
		kLevelItem,
		kScale,
		kSeed,
		kMagicCaster,
		kMagicTarget,
		kMasterFileCell,
		kPlayerCrimeList,
		kObjectInstance,  // BGSObjectInstanceExtra
		kEnableStateParent,
		kEnableStateChildren,
		kItemDropper,
		kDroppedItemList,
		kTeleportMarker,
		kInactivePowerArmor,
		kSavedHavokData,
		kCannotWear,
		kPoison,
		kMagicLight,
		kLastFinishedSequence,
		kSavedAnimation,
		kNorthRotation,
		kSpawnCount,
		kFriendHits,
		kHeadTrackTarget,
		kBoundArmor,
		kRefractionProperty,
		kStartingWorldOrCell,  // ExtraStartingWorldOrCell
		kFavorite,             // ExtraFavorite
		kEditorRef3DData,
		kEditorRefMoveData,
		kInfoGeneralTopic,
		kNoRumors,
		kSound,
		kTerminalState,
		kLinkedRef,
		kLinkedRefChildren,
		kActivateRef,
		kActivateRefChildren,
		kTalkToPlayer,
		kObjectHealth,
		kImageSpace,
		kNavmeshPortal,
		kModelSwap,
		kRadius,
		kRadiation,
		kFactionChanges,
		kDismemberedLimbs,
		kActorCause,
		kMultibound,
		kMultiboundData,
		kMultiboundRef,
		kReflectedRefs,
		kReflectorRefs,
		kEmittanceSource,
		kRadioData,
		kCombatStyle,
		kLinkColorPair,
		kPrimitive,
		kOpenCloseActivateRef,
		kAnimNoteReceiver,
		kAmmo,
		kPatrolRefData,
		kPackageData,
		kOcclusionShape,
		kCollisionData,
		kSayOnceADayTopicInfo,
		kEncounterZone,
		kSayToTopicInfo,
		kOcclusionPlaneRefData,
		kPortalRefData,
		kPortal,
		kRoom,
		kGodRays,
		kRoomRefData,
		kGuardedRefData,
		kCreatureAwakeSound,
		kWaterZoneMap,
		kHorse,
		kIgnoredBySandbox,
		kCellAcousticSpace,
		kReservedMarkers,
		kCellTransCount,
		kWaterLightRefs,
		kLitWaterRefs,
		kRadioRepeater,
		kActivateLoopSound,
		kPatrolRefInUseData,
		kAshpileRef,
		kCreatureMovementSound,
		kFollowerSwimBreadcrumbs,
		kAliasInstanceArray,  // ExtraAliasInstanceArray
		kLocation,            // ExtraLocation
		kMasterLocation,
		kLocationRefType,
		kPromotedRef,
		kAnimSequencer,
		kOutfitItem,
		kEditorLocation,
		kLeveledItemBase,
		kLightData,  // ExtraLightData
		kScene,
		kBadPosition,
		kHeadTrackingWeight,
		kFromAlias,
		kShouldWear,
		kFavorCost,
		kAttachArrows3D,
		kTextDisplayData,  // ExtraTextDisplayData
		kAlphaCutoff,
		kEnchantment,
		kSoul,
		kForcedTarget,
		kSoundOutput,
		kUniqueID,  // ExtraUniqueID
		kFlags,
		kRefrPath,
		kDecalGroup,
		kLockList,
		kForcedLandingMarker,
		kLargeRefOwnerCells,
		kCellWaterEnvMap,
		kCellGrassData,
		kTeleportName,
		kActorInteraction,
		kWaterData,
		kWaterCurrentZoneData,
		kAttachRef,
		kAttachRefChildren,
		kGroupConstraint,
		kScriptedAnimDependence,
		kCachedScale,
		kRaceData,
		kGIDBuffer,
		kMissingRefIDs,
		kBendableSplineParams,
		kReferenceGroup,
		kLayer,
		kMovementController,
		kReferenceCharacterController,
		kMaterialSwap,  // ExtraMaterialSwap
		kInstanceData,  // ExtraInstanceData
		kPowerArmor,
		kAcousticParent,
		kInputEnableLayer,
		kProjectedDecalRef,
		kWorkshop,  // Workshop::ExtraData
		kRadioReceiver,
		kCulledBone,
		kActorValueStorage,
		kDirectAtTarget,
		kActivateText,
		kCellCombinedRefs,
		kObjectBreakable,
		kSavedDynamicIdles,
		kIgnoredAttractKeywords,
		kModRank,
		kInteriorLODWorldspace,
		kActorBoneScaleMap,
		kActorFXPickNodes,
		kPowerArmorPreload,
		kAnimGraphPreload,
		kAnimSounds,
		kPowerLinks,  // ExtraPowerLinks
		kSavedUnrecoverableSubgraphs,
		kRefWeaponSounds,
		kRefInvestedGold,
		kRefFurnitureEntryData,
		kVoiceType,

		kTotal
	};

	class Actor;
	class BGSAttachParentArray;
	class BGSAwakeSoundData;
	class BGSDecalGroup;
	class BGSEncounterZone;
	class BGSLocation;
	class BGSLocationRefType;
	class Crime;
	class TESObjectREFR;
	class BGSMaterialSwap;
	class BGSMessage;
	class BGSRefAlias;
	class TBO_InstanceData;
	class TESActorBase;
	class EnchantmentItem;
	class TESBoundObject;
	class TESForm;
	class TESObjectCELL;
	class TESPackage;
	class TESQuest;
	class TESWaterForm;

	class BGSOutfit;
	class BipedAnim;
	class BSAnimationGraphManager;
	class BSOcclusionShape;
	class BSPortal;
	class ExtraDismemberedLimbs;
	class TESGlobal;
	class TESImageSpace;
	class TESLevItem;
	class TESNPC;

	struct INSTANCE_FILTER;
	struct REFR_LOCK;

	namespace BGSMod
	{
		struct ObjectIndexData;

		namespace Attachment
		{
			class Mod;
		}

		namespace Template
		{
			class Item;
		}

		/**
		* For each attach point of the part and all that is under it, detaches the first node of that name under a_root: at once on the
		* main thread, else through the task queue.
		*/
		inline void DetachParentsAddedByNode(NiPointer<NiAVObject>& a_part, NiNode& a_root)
		{
			using func_t = decltype(&DetachParentsAddedByNode);
			static REL::Relocation<func_t> func{ REL::RelocationID(1548116, 2197536) };  // VR: checked
			return func(a_part, a_root);
		}
	}

	class __declspec(novtable) BSExtraData
	{
	public:
		static constexpr auto RTTI{ RTTI::BSExtraData };
		static constexpr auto VTABLE{ VTABLE::BSExtraData };
		static constexpr auto TYPE{ EXTRA_DATA_TYPE::kNone };

		BSExtraData() :
			BSExtraData(EXTRA_DATA_TYPE::kNone)
		{}

		BSExtraData(EXTRA_DATA_TYPE a_type) :
			type(a_type)
		{
			stl::emplace_vtable(this);
		}

		virtual ~BSExtraData() = default;  // 00

		// add
		virtual bool CompareImpl([[maybe_unused]] const BSExtraData& a_compare) const { return false; }  // 01
		virtual bool CompareForUI(const BSExtraData* a_compare) const                                    // 02
		{
			if (a_compare && type == a_compare->type) {
				return CompareImpl(*a_compare);
			} else {
				return true;
			}
		}

		F4_HEAP_REDEFINE_NEW(BSExtraData);

		[[nodiscard]] EXTRA_DATA_TYPE GetExtraType() const noexcept { return *type; }

		// members
		BSExtraData*                                next{ nullptr };                 // 08
		std::uint16_t                               flags{ 0 };                      // 10
		REX::EnumSet<EXTRA_DATA_TYPE, std::uint8_t> type{ EXTRA_DATA_TYPE::kNone };  // 12
	};
	static_assert(sizeof(BSExtraData) == 0x18);

	class __declspec(novtable) ExtraCellWaterType :
		public BSExtraData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ExtraCellWaterType };
		static constexpr auto VTABLE{ VTABLE::ExtraCellWaterType };
		static constexpr auto TYPE{ EXTRA_DATA_TYPE::kWaterType };

		// members
		TESWaterForm* water;  // 18
	};
	static_assert(sizeof(ExtraCellWaterType) == 0x20);

	class __declspec(novtable) ExtraReferenceHandles :
		public BSExtraData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ExtraReferenceHandles };
		static constexpr auto VTABLE{ VTABLE::ExtraReferenceHandles };
		static constexpr auto TYPE{ EXTRA_DATA_TYPE::kReferenceHandle };

		// members
		ObjectRefHandle originalRef;   // 18
		ObjectRefHandle containerRef;  // 1C
	};
	static_assert(sizeof(ExtraReferenceHandles) == 0x20);

	// The region whose weather an interior cell's sky shows
	class __declspec(novtable) ExtraCellSkyRegion :
		public BSExtraData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ExtraCellSkyRegion };
		static constexpr auto VTABLE{ VTABLE::ExtraCellSkyRegion };
		static constexpr auto TYPE{ EXTRA_DATA_TYPE::kSkyRegion };

		// members
		TESRegion* skyRegion;  // 18
	};
	static_assert(sizeof(ExtraCellSkyRegion) == 0x20);

	class __declspec(novtable) ExtraRadius :
		public BSExtraData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ExtraRadius };
		static constexpr auto VTABLE{ VTABLE::ExtraRadius };
		static constexpr auto TYPE{ EXTRA_DATA_TYPE::kRadius };

		// members
		float radius;  // 18
	};
	static_assert(sizeof(ExtraRadius) == 0x20);

	// The references this one links to, by keyword. TESObjectREFR::GetLinkedRef looks one up.
	class __declspec(novtable) ExtraLinkedRef :
		public BSExtraData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ExtraLinkedRef };
		static constexpr auto VTABLE{ VTABLE::ExtraLinkedRef };
		static constexpr auto TYPE{ EXTRA_DATA_TYPE::kLinkedRef };

		/**
		 * Writes the links into a save: their count, then each link's keyword and target (its form ID when the link keeps
		 * one, as LinkedRef says), each as a save form ID.
		 */
		void SaveGame(BGSSaveFormBuffer* a_buffer)
		{
			using func_t = decltype(&ExtraLinkedRef::SaveGame);
			static REL::Relocation<func_t> func{ REL::RelocationID(1126706, 2191124) };  // VR: verified
			return func(this, a_buffer);
		}

		/**
		 * One link. The engine keeps the target's form ID in refID (the upper 4 bytes zero) while the extra's transientRefs
		 * is set or the keyword is the WorkshopStackedItemParentObject or WorkshopAcousticSpaceKeyword_DO default object's,
		 * and the TESObjectREFR* in ref otherwise. GetLinkedRef resolves either.
		 */
		struct LinkedRef
		{
		public:
			// members
			BGSKeyword* keyword;  // 00 - null for a link without one
			// CHANGED: ref shares its place with refID; it holds a form ID for a link kept by ID.
			union
			{
				TESObjectREFR* ref;    // 08 - a link kept by pointer
				std::uint32_t  refID;  // 08 - a link kept by form ID
			};
		};
		static_assert(sizeof(LinkedRef) == 0x10);

		/**
		 * Sets a_keyword's link (null: the link without a keyword) to a_ref, adding an entry when there is none; a null a_ref
		 * leaves the entry linking nothing. The entry keeps a_ref's form ID or the pointer as LinkedRef says; a_asPointer
		 * keeps the pointer whatever it says. ExtraDataList::SetLinkedRefData adds the extra and calls this.
		 */
		void SetLinkedRef(BGSKeyword* a_keyword, TESObjectREFR* a_ref, bool a_asPointer)
		{
			using func_t = decltype(&ExtraLinkedRef::SetLinkedRef);
			static REL::Relocation<func_t> func{ REL::RelocationID(529173, 2191122) };  // VR: tested
			return func(this, a_keyword, a_ref, a_asPointer);
		}

		// members
		BSTSmallArray<LinkedRef, 1> linkedRefs;     // 18
		bool                        transientRefs;  // 38
	};
	static_assert(sizeof(ExtraLinkedRef) == 0x40);

	// The references linked to this one (each one's ExtraLinkedRef names it), by their keyword, as the engine's
	// ExtraDataList::ForEachLinkedRefChild walks them: a small array of 16-byte entries, its one element in place while
	// the capacity's high bit is set, else on the heap (VR 0x140236000 reads it so).
	class __declspec(novtable) ExtraLinkedRefChildren :
		public BSExtraData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ExtraLinkedRefChildren };
		static constexpr auto VTABLE{ VTABLE::ExtraLinkedRefChildren };
		static constexpr auto TYPE{ EXTRA_DATA_TYPE::kLinkedRefChildren };

		struct LinkedChild
		{
		public:
			// members
			BGSKeyword*     keyword;  // 00
			ObjectRefHandle child;    // 08
		};
		static_assert(sizeof(LinkedChild) == 0x10);

		// The children, in place or on the heap.
		[[nodiscard]] std::span<const LinkedChild> Children() const noexcept
		{
			const auto* data = (capacity & IN_PLACE) != 0 ? reinterpret_cast<const LinkedChild*>(storage) : *reinterpret_cast<const LinkedChild* const*>(storage);
			return { data, size };
		}

		// members
		std::uint32_t capacity;     // 18
		std::uint32_t pad1C;        // 1C
		std::byte     storage[16];  // 20 the one child in place, or the pointer to the children on the heap
		std::uint32_t size;         // 30

	private:
		static constexpr std::uint32_t IN_PLACE = 0x80000000;
	};
	static_assert(sizeof(ExtraLinkedRefChildren) == 0x38);
	static_assert(offsetof(ExtraLinkedRefChildren, storage) == 0x20);
	static_assert(offsetof(ExtraLinkedRefChildren, size) == 0x30);

	class __declspec(novtable) ExtraHealth :
		public BSExtraData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ExtraHealth };
		static constexpr auto VTABLE{ VTABLE::ExtraHealth };
		static constexpr auto TYPE{ EXTRA_DATA_TYPE::kHealth };

		ExtraHealth(float a_health) :
			BSExtraData(TYPE),
			health(a_health)
		{
			stl::emplace_vtable(this);
		}

		// members
		float health;  // 18
	};
	static_assert(sizeof(ExtraHealth) == 0x20);

	class __declspec(novtable) ExtraCharge :
		public BSExtraData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ExtraCharge };
		static constexpr auto VTABLE{ VTABLE::ExtraCharge };
		static constexpr auto TYPE{ EXTRA_DATA_TYPE::kCharge };

		// members
		float charge;  // 18
	};
	static_assert(sizeof(ExtraCharge) == 0x20);

	// The icon of a map marker, MapMarkerData::type. A record has one below kCountEditor; the rest are the map's own.
	enum class MARKER_TYPE : std::uint32_t
	{
		kCave = 0,
		kCity = 1,
		kDiamondCity = 2,
		kEncampment = 3,
		kIndustrial = 4,
		kGovtBuilding = 5,
		kMetro = 6,
		kMilitaryBase = 7,
		kLandmark = 8,
		kOffice = 9,
		kRuinsTown = 10,
		kRuinsUrban = 11,
		kSanctuary = 12,
		kSettlement = 13,
		kSewer = 14,
		kVault = 15,
		kAirfield = 16,
		kBunkerHill = 17,
		kCamper = 18,
		kCar = 19,
		kChurch = 20,
		kCountryClub = 21,
		kCustomHouse = 22,
		kDriveIn = 23,
		kElevatedHighway = 24,
		kFaneuilHall = 25,
		kFarm = 26,
		kFillingStation = 27,
		kForest = 28,
		kGoodNeighbor = 29,
		kGraveyard = 30,
		kHospital = 31,
		kIndustrialDome = 32,
		kIndustrialStacks = 33,
		kInstitute = 34,
		kIrishPride = 35,
		kJunkyard = 36,
		kObservatory = 37,
		kPier = 38,
		kPondOrLake = 39,
		kQuarry = 40,
		kRadioactiveArea = 41,
		kRadioTower = 42,
		kSalem = 43,
		kSchool = 44,
		kShipwreck = 45,
		kSubmarine = 46,
		kSwanPond = 47,
		kSynthHead = 48,
		kTown = 49,
		kBOS = 50,
		kBrownstone = 51,
		kBunker = 52,
		kCastle = 53,
		kSkyscraper = 54,
		kLibertalia = 55,
		kLowrise = 56,
		kMinutemen = 57,
		kPoliceStation = 58,
		kPrydwen = 59,
		kRailroadFaction = 60,
		kRailroad = 61,
		kSatellite = 62,
		kSentinel = 63,
		kUSSConstitution = 64,
		kMechanist = 65,
		kRaiderSettlement = 66,
		kVassalSettlement = 67,
		kPotentialVassalSettlement = 68,
		kBottlingPlant = 69,
		kGalactic = 70,
		kHub = 71,
		kKiddieKingdom = 72,
		kMonorail = 73,
		kRides = 74,
		kSafari = 75,
		kWildWest = 76,
		kPOI = 77,
		kDisciples = 78,
		kOperators = 79,
		kPack = 80,
		kDoor = 81,
		kCountEditor = 82,
		kQuest = 83,
		kQuestDoor = 84,
		kQuestMultiple = 85,
		kPlayerSet = 86,
		kPlayerLocation = 87,
		kPowerArmorLocation = 88,
		kDogmeat = 89,
		kTeammate = 90,
		kCountTotal = 91
	};

	struct __declspec(novtable) MapMarkerData :
		public TESFullName  // 00
	{
		// the bits of flags, as MapMarkerData's accessors read them (GetVisible, GetTravelLoc, GetHidden);
		// VR: tested, each read in game and the first two set
		enum class Flag : std::uint8_t
		{
			kVisible = 1u << 0,      // shown on the map
			kCanTravelTo = 1u << 1,  // a fast travel target
			kHidden = 1u << 2,       // never shown on the map
		};

		[[nodiscard]] const char* GetLocationName()
		{
			using func_t = decltype(&MapMarkerData::GetLocationName);
			static REL::Relocation<func_t> func{ REL::RelocationID(50980, 2191791) };  // VR: tested
			return func(this);
		}

		/**
		 * Sets the name the map shows.
		 */
		void SetLocationName(const char* a_name)
		{
			using func_t = decltype(&MapMarkerData::SetLocationName);
			static REL::Relocation<func_t> func{ REL::RelocationID(489722, 2191792) };  // VR: tested
			return func(this, a_name);
		}

		// members
		REX::EnumSet<Flag, std::uint8_t> flags;          // 10 - as the game has them now
		REX::EnumSet<Flag, std::uint8_t> originalFlags;  // 11 - as the plugin has them (VR: read in game)
		std::uint16_t                    type;           // 12 - the marker's icon (VR: read in game)
		std::uint32_t                    pad14;          // 14
	};
	static_assert(sizeof(MapMarkerData) == 0x18);

	class __declspec(novtable) ExtraMapMarker :
		public BSExtraData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ExtraMapMarker };
		static constexpr auto VTABLE{ VTABLE::ExtraMapMarker };
		static constexpr auto TYPE{ EXTRA_DATA_TYPE::kMapMarker };

		// members
		MapMarkerData* mapMarkerData;  // 18
	};
	static_assert(sizeof(ExtraMapMarker) == 0x20);

	struct TravelMarkerStateChange
	{
	public:
		// A map marker whose flags changed. NotifyOfChange sends it.
		struct Event
		{
		public:
			// members
			ObjectRefHandle markerRef;            // 00
			MapMarkerData*  data;                 // 08
			std::uint32_t   selectedMarkerIndex;  // 10
			bool            discovered;           // 14
		};
		static_assert(sizeof(Event) == 0x18);

		[[nodiscard]] static BSTEventSource<Event>* GetEventSource()
		{
			using func_t = decltype(&TravelMarkerStateChange::GetEventSource);
			static REL::Relocation<func_t> func{ REL::RelocationID(1289495, 2233752) };  // VR: tested
			return func();
		}

		// Tells the map that a marker's flags changed, as the console's tmm and AddToMap do after they set them;
		// a_shown is whether the marker is now shown on the map.
		static void NotifyOfChange(ObjectRefHandle& a_marker, MapMarkerData* a_data, std::uint32_t a_unknown, bool a_shown)
		{
			using func_t = decltype(&TravelMarkerStateChange::NotifyOfChange);
			static REL::Relocation<func_t> func{ REL::RelocationID(1435139, 2232872) };  // VR: tested
			return func(a_marker, a_data, a_unknown, a_shown);
		}
	};

	class __declspec(novtable) ExtraLock :
		public BSExtraData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ExtraLock };
		static constexpr auto VTABLE{ VTABLE::ExtraLock };
		static constexpr auto TYPE{ EXTRA_DATA_TYPE::kLock };

		// members
		REFR_LOCK* lock;  // 18
	};
	static_assert(sizeof(ExtraLock) == 0x20);

	class DoorTeleportData
	{
	public:
		// The bits of flags. kInstant shows no loading screen; kRelative keeps the player's place in front of the door.
		enum class TELEPORT_DATA_FLAGS
		{
			kNoAlarm = 1 << 0,
			kInstant = 1 << 1,
			kRelative = 1 << 2
		};

		// members
		TESObjectCELL*  transitionCell;  // 00
		ObjectRefHandle linkedDoor;      // 08
		NiPoint3        position;        // 0C
		NiPoint3        rotation;        // 18
		std::uint8_t    flags;           // 24
	};
	static_assert(sizeof(DoorTeleportData) == 0x28);

	class __declspec(novtable) ExtraTeleport :
		public BSExtraData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ExtraTeleport };
		static constexpr auto VTABLE{ VTABLE::ExtraTeleport };
		static constexpr auto TYPE{ EXTRA_DATA_TYPE::kTeleport };

		// members
		DoorTeleportData* teleportData;  // 18
	};
	static_assert(sizeof(ExtraTeleport) == 0x20);

	class __declspec(novtable) ExtraLeveledCreature :
		public BSExtraData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ExtraLeveledCreature };
		static constexpr auto VTABLE{ VTABLE::ExtraLeveledCreature };
		static constexpr auto TYPE{ EXTRA_DATA_TYPE::kLeveledCreature };

		// members
		TESActorBase* originalBase;   // 18
		TESActorBase* templates[13];  // 20
	};
	static_assert(sizeof(ExtraLeveledCreature) == 0x88);

	class __declspec(novtable) ExtraInstanceData :
		public BSExtraData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ExtraInstanceData };
		static constexpr auto VTABLE{ VTABLE::ExtraInstanceData };
		static constexpr auto TYPE{ EXTRA_DATA_TYPE::kInstanceData };

		ExtraInstanceData();
		ExtraInstanceData(const TESBoundObject* a_base, BSTSmartPointer<TBO_InstanceData> a_data);

		// members
		const TESBoundObject*             base{ nullptr };  // 18
		BSTSmartPointer<TBO_InstanceData> data;             // 20
	};
	static_assert(sizeof(ExtraInstanceData) == 0x28);

	class __declspec(novtable) BGSObjectInstanceExtra :
		public BSExtraData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSObjectInstanceExtra };
		static constexpr auto VTABLE{ VTABLE::BGSObjectInstanceExtra };
		static constexpr auto TYPE{ EXTRA_DATA_TYPE::kObjectInstance };

		BGSObjectInstanceExtra() :
			BSExtraData(TYPE)
		{
			stl::emplace_vtable(this);
		}

		BGSObjectInstanceExtra(const BGSMod::Template::Item* a_item, TESForm* a_parentForm, const INSTANCE_FILTER* a_filter)
		{
			ctor(a_item, a_parentForm, a_filter);
		}

		static bool AttachModToReference(TESObjectREFR& a_ref, BGSMod::Attachment::Mod& a_mod, std::uint8_t a_attachIndex, std::uint8_t a_rank)
		{
			using func_t = decltype(&BGSObjectInstanceExtra::AttachModToReference);
			static REL::Relocation<func_t> func{ REL::RelocationID(3303, 2189033) };
			return func(a_ref, a_mod, a_attachIndex, a_rank);
		}

		bool HasMod(const BGSMod::Attachment::Mod& a_mod)
		{
			using func_t = decltype(&BGSObjectInstanceExtra::HasMod);
			static REL::Relocation<func_t> func{ REL::RelocationID(963890, 2189026) };
			return func(this, a_mod);
		}

		void AddMod(const BGSMod::Attachment::Mod& a_newMod, std::uint8_t a_attachIndex, std::uint8_t a_rank, bool a_removeInvalidMods)
		{
			using func_t = decltype(&BGSObjectInstanceExtra::AddMod);
			static REL::Relocation<func_t> func{ REL::RelocationID(1191757, 2189025) };
			return func(this, a_newMod, a_attachIndex, a_rank, a_removeInvalidMods);
		}

		void CreateBaseInstanceData(const TESBoundObject& a_object, BSTSmartPointer<TBO_InstanceData>& a_instanceData) const;

		// The object mod of a form ID, as ObjectIndexData::objectID holds it; null for any other form.
		[[nodiscard]] static BGSMod::Attachment::Mod* GetModFromID(std::uint32_t a_formID)
		{
			using func_t = decltype(&BGSObjectInstanceExtra::GetModFromID);
			static REL::Relocation<func_t> func{ REL::RelocationID(270045, 2189032) };  // VR: tested
			return func(a_formID);
		}

		// The mods attached, disabled ones too. With a_ignoreCollections, those flagged as a mod collection don't count.
		[[nodiscard]] std::uint32_t GetNumMods(bool a_ignoreCollections) const
		{
			using func_t = decltype(&BGSObjectInstanceExtra::GetNumMods);
			static REL::Relocation<func_t> func{ REL::RelocationID(1526690, 2189019) };  // VR: tested
			return func(this, a_ignoreCollections);
		}

		[[nodiscard]] std::span<BGSMod::ObjectIndexData> GetIndexData() const noexcept;

		std::uint32_t RemoveInvalidMods(const BGSAttachParentArray* a_baseObjectParents)
		{
			using func_t = decltype(&BGSObjectInstanceExtra::RemoveInvalidMods);
			static REL::Relocation<func_t> func{ REL::RelocationID(1548060, 2189028) };
			return func(this, a_baseObjectParents);
		}

		std::uint32_t RemoveMod(const BGSMod::Attachment::Mod* a_mod, std::uint8_t a_attachIndex)
		{
			using func_t = decltype(&BGSObjectInstanceExtra::RemoveMod);
			static REL::Relocation<func_t> func{ REL::RelocationID(1136607, 2189027) };
			return func(this, a_mod, a_attachIndex);
		}

		/**
		 * What a queued load of the mods' 3D hands to Attach3D. The first members are known.
		 */
		struct QueueData
		{
		public:
			// members
			TESObjectREFR*        ref;   // 00
			TESBoundObject*       item;  // 08
			NiPointer<NiAVObject> root;  // 10
		};

		/**
		 * Attaches the loaded 3D of an item's object mods to a reference, and returns how many. The mods' queued load
		 * calls it.
		 */
		[[nodiscard]] std::uint32_t Attach3D(QueueData& a_data)
		{
			using func_t = decltype(&BGSObjectInstanceExtra::Attach3D);
			static REL::Relocation<func_t> func{ REL::RelocationID(808188, 0) };  // VR: checked
			return func(this, a_data);
		}

		/**
		 * Loads the models of an item's object mods and attaches them to its 3D, and returns how many. FO4VR's is
		 * LoadAndAttach3DVR.
		 */
		[[nodiscard]] std::uint32_t LoadAndAttach3D(NiNode* a_parent, const BSModelDB::DBTraits::ArgsType& a_args, TESObjectREFR* a_owner, BSModelDB::HandleListHead* a_handles, bool a_firstPerson, TBO_InstanceData* a_instanceData, bool a_forceHighLOD) const
		{
			using func_t = decltype(&BGSObjectInstanceExtra::LoadAndAttach3D);
			static REL::Relocation<func_t> func{ REL::VariantID(1578610, 2189024, 0) };  // VR: broken (other arguments there)
			return func(this, a_parent, a_args, a_owner, a_handles, a_firstPerson, a_instanceData, a_forceHighLOD);
		}

		/**
		 * FO4VR's LoadAndAttach3D. a_scale is the scale of the attached models; -1 takes the owner's, or 1 without an owner.
		 */
		[[nodiscard]] std::uint32_t LoadAndAttach3DVR(NiNode* a_parent, const BSModelDB::DBTraits::ArgsType& a_args, TESObjectREFR* a_owner, BSModelDB::HandleListHead* a_handles, bool a_firstPerson, float a_scale, TBO_InstanceData* a_instanceData, bool a_forceHighLOD) const
		{
			using func_t = decltype(&BGSObjectInstanceExtra::LoadAndAttach3DVR);
			static REL::Relocation<func_t> func{ REL::VariantID(0, 0, 0x3C8B0) };  // VR: checked
			return func(this, a_parent, a_args, a_owner, a_handles, a_firstPerson, a_scale, a_instanceData, a_forceHighLOD);
		}

		// members
		const BSTDataBuffer<1>* values{ nullptr };  // 18
		std::uint16_t           itemIndex{ 0 };     // 20

	private:
		BGSObjectInstanceExtra* ctor(const BGSMod::Template::Item* a_item, TESForm* a_parentForm, const INSTANCE_FILTER* a_filter)
		{
			using func_t = decltype(&BGSObjectInstanceExtra::ctor);
			static REL::Relocation<func_t> func{ REL::RelocationID(1222521, 2189015) };
			return func(this, a_item, a_parentForm, a_filter);
		}
	};
	static_assert(sizeof(BGSObjectInstanceExtra) == 0x28);

	class __declspec(novtable) ExtraStartingWorldOrCell :
		public BSExtraData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ExtraStartingWorldOrCell };
		static constexpr auto VTABLE{ VTABLE::ExtraStartingWorldOrCell };
		static constexpr auto TYPE{ EXTRA_DATA_TYPE::kStartingWorldOrCell };

		ExtraStartingWorldOrCell() :
			ExtraStartingWorldOrCell(nullptr)
		{}

		ExtraStartingWorldOrCell(TESForm* a_form) :
			BSExtraData(TYPE),
			startingWorldOrCell(a_form)
		{
			stl::emplace_vtable(this);
		}

		// members
		TESForm* startingWorldOrCell;  // 18
	};
	static_assert(sizeof(ExtraStartingWorldOrCell) == 0x20);

	// The rounds loaded in a stack's weapon.
	class __declspec(novtable) ExtraAmmo :
		public BSExtraData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ExtraAmmo };
		static constexpr auto VTABLE{ VTABLE::ExtraAmmo };
		static constexpr auto TYPE{ EXTRA_DATA_TYPE::kAmmo };

		// members
		std::uint32_t count;  // 18
	};
	static_assert(sizeof(ExtraAmmo) == 0x20);

	class __declspec(novtable) ExtraFavorite :
		public BSExtraData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ExtraFavorite };
		static constexpr auto VTABLE{ VTABLE::ExtraFavorite };
		static constexpr auto TYPE{ EXTRA_DATA_TYPE::kFavorite };

		// members
		std::int8_t quickkeyIndex;  //18
	};
	static_assert(sizeof(ExtraFavorite) == 0x20);

	// An item a leveled list gave.
	class __declspec(novtable) ExtraLeveledItem :
		public BSExtraData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ExtraLeveledItem };
		static constexpr auto VTABLE{ VTABLE::ExtraLeveledItem };
		static constexpr auto TYPE{ EXTRA_DATA_TYPE::kLevelItem };

		explicit ExtraLeveledItem(TESFormID a_levItem) :
			BSExtraData(TYPE),
			levItem(a_levItem)
		{
			stl::emplace_vtable(this);
		}

		// members
		TESFormID levItem;  // 18 - the leveled list's
	};
	static_assert(sizeof(ExtraLeveledItem) == 0x20);

	// An item an actor has for its outfit.
	class __declspec(novtable) ExtraOutfitItem :
		public BSExtraData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ExtraOutfitItem };
		static constexpr auto VTABLE{ VTABLE::ExtraOutfitItem };
		static constexpr auto TYPE{ EXTRA_DATA_TYPE::kOutfitItem };

		explicit ExtraOutfitItem(TESFormID a_outfit) :
			BSExtraData(TYPE),
			outfit(a_outfit)
		{
			stl::emplace_vtable(this);
		}

		// members
		TESFormID outfit;  // 18 - the outfit's
	};
	static_assert(sizeof(ExtraOutfitItem) == 0x20);

	class __declspec(novtable) ExtraPoison :
		public BSExtraData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ExtraPoison };
		static constexpr auto VTABLE{ VTABLE::ExtraPoison };
		static constexpr auto TYPE{ EXTRA_DATA_TYPE::kPoison };

		// members
		std::uint32_t count;   // 18 - the doses left
		AlchemyItem*  poison;  // 20

		/**
		 * Sets the poison. A created poison (one the player made) is counted in BGSCreatedObjectManager: the old one
		 * is released and the new one held.
		 */
		void SetPoison(AlchemyItem* a_poison)
		{
			using func_t = decltype(&ExtraPoison::SetPoison);
			static REL::Relocation<func_t> func{ REL::RelocationID(527763, 2191175) };  // VR: tested
			return func(this, a_poison);
		}
	};
	static_assert(sizeof(ExtraPoison) == 0x28);

	struct BGSRefAliasInstanceData
	{
	public:
		/**
		 * Reads an entry of ExtraAliasInstanceArray from a save: its quest, alias and packages (the extra's LoadGame calls it
		 * for each entry).
		 */
		void LoadGame(BGSLoadFormBuffer* a_buffer)
		{
			using func_t = decltype(&BGSRefAliasInstanceData::LoadGame);
			static REL::Relocation<func_t> func{ REL::RelocationID(1414277, 2191283) };  // VR: tested
			return func(this, a_buffer);
		}

		// members
		TESQuest*              quest;              // 00
		BGSRefAlias*           alias;              // 08
		BSTArray<TESPackage*>* instancedPackages;  // 10
	};
	static_assert(sizeof(BGSRefAliasInstanceData) == 0x18);

	class __declspec(novtable) ExtraAliasInstanceArray :
		public BSExtraData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ExtraAliasInstanceArray };
		static constexpr auto VTABLE{ VTABLE::ExtraAliasInstanceArray };
		static constexpr auto TYPE{ EXTRA_DATA_TYPE::kAliasInstanceArray };

		/**
		 * Writes the alias entries into a save (ExtraDataList::SaveGame calls it, after the extra's type byte).
		 */
		void SaveGame(BGSSaveFormBuffer* a_buffer)
		{
			using func_t = decltype(&ExtraAliasInstanceArray::SaveGame);
			static REL::Relocation<func_t> func{ REL::RelocationID(1301296, 2191298) };  // VR: tested
			return func(this, a_buffer);
		}

		/**
		 * Calls a_functor for each entry's alias, under aliasArray's lock, while it returns 1.
		 */
		void ForEachAlias(TESObjectREFRDef::IAliasFunctor& a_functor)
		{
			using func_t = decltype(&ExtraAliasInstanceArray::ForEachAlias);
			static REL::Relocation<func_t> func{ REL::RelocationID(1186769, 2191289) };  // VR: tested
			return func(this, a_functor);
		}

		// members
		BSTArray<BGSRefAliasInstanceData> aliasArray;      // 18
		BSReadWriteLock                   aliasArrayLock;  // 30
	};
	static_assert(sizeof(ExtraAliasInstanceArray) == 0x38);

	class __declspec(novtable) ExtraKeywords :
		public BSExtraData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ExtraKeywords };
		static constexpr auto VTABLE{ VTABLE::ExtraKeywords };
		static constexpr auto TYPE{ EXTRA_DATA_TYPE::kKeywords };

		/**
		 * Writes the keyword overrides into a save (ExtraDataList::SaveGame calls it, after the extra's type byte).
		 */
		void SaveGame(BGSSaveGameBuffer* a_buffer)
		{
			using func_t = decltype(&ExtraKeywords::SaveGame);
			static REL::Relocation<func_t> func{ REL::RelocationID(1265117, 2191404) };  // VR: tested
			return func(this, a_buffer);
		}

		// A keyword the reference has or lacks whatever its base says. ExtraDataList::AddKeywordOverride adds one.
		struct KeywordOverride
		{
		public:
			// members
			BGSKeyword* keyword;  // 00
			bool        removed;  // 08 - true when the reference lacks it
		};
		static_assert(sizeof(KeywordOverride) == 0x10);

		/**
		 * Whether the extra overrides a_keyword, under its lock; when it does, a_has says whether the reference has it.
		 */
		[[nodiscard]] bool GetOverride(BGSKeyword& a_keyword, bool& a_has)
		{
			using func_t = decltype(&ExtraKeywords::GetOverride);
			static REL::Relocation<func_t> func{ REL::RelocationID(1254363, 2191399) };  // VR: tested
			return func(this, a_keyword, a_has);
		}

		// members
		// RENAMED, RETYPED: was BSTArray<BGSKeyword*> keywordArray_maybe; the engine keeps pairs, sorted by the keyword's form ID.
		BSTArray<KeywordOverride> keywordOverrides;  // 18
		BSReadWriteLock           extraRWLock;       // 30
	};
	static_assert(sizeof(ExtraKeywords) == 0x38);

	// TODO: finish RE'ing
	struct ExtraLightDataStruct
	{
		ExtraLightDataStruct();
		~ExtraLightDataStruct() = default;

		float fov;                  // 00
		float fade;                 // 04
		float endDistanceCap;       // 08
		float shadowDepthBias;      // 0C
		float spotNear;             // 10
		float volumetricIntensity;  // 14
	};
	static_assert(sizeof(ExtraLightDataStruct) == 0x18);

	class __declspec(novtable) ExtraLightData :
		public BSExtraData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ExtraLightData };
		static constexpr auto VTABLE{ VTABLE::ExtraLightData };
		static constexpr auto TYPE{ EXTRA_DATA_TYPE::kLightData };

		ExtraLightDataStruct data;  // 18
	};
	static_assert(sizeof(ExtraLightData) == 0x30);

	struct REFR_LIGHT
	{
		NiPointer<NiLight> light;       // 00
		NiPointer<BSLight> bsLight;     // 08
		float              wantDimmer;  // 10
		std::uint32_t      pad14;       // 14
	};
	static_assert(sizeof(REFR_LIGHT) == 0x18);

	class __declspec(novtable) ExtraLight :
		public BSExtraData  // 00
	{
	public:
		inline static constexpr auto RTTI{ RTTI::ExtraLight };
		static constexpr auto        VTABLE{ VTABLE::ExtraLight };
		inline static constexpr auto TYPE{ EXTRA_DATA_TYPE::kLight };

		// members
		REFR_LIGHT lightData;  // 18
	};
	static_assert(sizeof(ExtraLight) == 0x30);

	// An actor's own changes to its base's factions, and the faction its crimes count for.
	class __declspec(novtable) ExtraFactionChanges :
		public BSExtraData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ExtraFactionChanges };
		static constexpr auto VTABLE{ VTABLE::ExtraFactionChanges };
		static constexpr auto TYPE{ EXTRA_DATA_TYPE::kFactionChanges };

		// members
		bool                   removeCrimeFaction;  // 18
		BSTArray<FACTION_RANK> factionChanges;      // 20
		TESFaction*            crimeFaction;        // 38
	};
	static_assert(sizeof(ExtraFactionChanges) == 0x40);

	struct RagDollBone
	{
	public:
		// members
		std::uint8_t boneID;   // 00
		NiPoint3     bonePos;  // 04
		NiPoint3     boneRot;  // 10
	};
	static_assert(sizeof(RagDollBone) == 0x1C);

	struct RagDollData
	{
	public:
		/**
		 * Whether a_other DIFFERS from this pose: boneCount, bip01Rot or the bones' bytes; true for a null a_other, false
		 * only when the two are equal.
		 */
		[[nodiscard]] bool Compare(RagDollData* a_other)
		{
			using func_t = decltype(&RagDollData::Compare);
			static REL::Relocation<func_t> func{ REL::RelocationID(491783, 2194769) };  // VR: tested
			return func(this, a_other);
		}

		/**
		 * Makes this pose a copy of a_other: frees boneArray (the game's heap), copies boneCount and bip01Rot, and copies
		 * the bones into a new array of the game's heap. A null a_other does nothing.
		 */
		void Copy(RagDollData* a_other)
		{
			using func_t = decltype(&RagDollData::Copy);
			static REL::Relocation<func_t> func{ REL::VariantID(678862, 2194768, 0x1F0D60) };  // VR: tested
			return func(this, a_other);
		}

		/**
		 * Rebuilds the pose for a_ref's 3D: frees boneArray, counts the ragdoll bones, makes a new array of the game's heap
		 * for them and records them (UpdateRagDollDataFromNode with a_assignIDs); boneCount 0 without 3D.
		 */
		void CreateRagDollBoneArray(TESObjectREFR* a_ref)
		{
			using func_t = decltype(&RagDollData::CreateRagDollBoneArray);
			static REL::Relocation<func_t> func{ REL::RelocationID(1379903, 2194773) };  // VR: tested
			return func(this, a_ref);
		}

		/**
		 * Fills the pose from a_ref's 3D: an actor's bip01Rot, then the bones (CreateRagDollBoneArray first when there
		 * are none, again when they don't match); false without 3D. ExtraDataList::SetRagDollData calls it.
		 */
		bool UpdateDataFromReference(TESObjectREFR* a_ref)
		{
			using func_t = decltype(&RagDollData::UpdateDataFromReference);
			static REL::Relocation<func_t> func{ REL::VariantID(398572, 2194770, 0x1F0EB0) };  // VR: tested
			return func(this, a_ref);
		}

		/**
		 * Walks a_node's tree and records each node with a collision object as bone a_index (which moves on): its local
		 * translate and rotation (Euler angles), and with a_assignIDs its bone ID; without it a bone whose recorded ID
		 * differs gives false. Stops at boneCount.
		 */
		bool UpdateRagDollDataFromNode(NiNode* a_node, std::uint32_t& a_index, bool a_assignIDs)
		{
			using func_t = decltype(&RagDollData::UpdateRagDollDataFromNode);
			static REL::Relocation<func_t> func{ REL::RelocationID(50018, 2194774) };  // VR: tested
			return func(this, a_node, a_index, a_assignIDs);
		}

		// members
		std::uint8_t boneCount;  // 00
		RagDollBone* boneArray;  // 08
		NiPoint3     bip01Rot;   // 10
	};
	static_assert(sizeof(RagDollData) == 0x20);

	// The pose a placed body has in its cell.
	class __declspec(novtable) ExtraRagDollData :
		public BSExtraData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ExtraRagDollData };
		static constexpr auto VTABLE{ VTABLE::ExtraRagDollData };
		static constexpr auto TYPE{ EXTRA_DATA_TYPE::kRagdollData };

		// members
		RagDollData* ragDollData;  // 18
	};
	static_assert(sizeof(ExtraRagDollData) == 0x20);

	class __declspec(novtable) ExtraLocation :
		public BSExtraData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ExtraLocation };
		static constexpr auto VTABLE{ VTABLE::ExtraLocation };
		static constexpr auto TYPE{ EXTRA_DATA_TYPE::kLocation };

		// members
		BGSLocation* location;  // 18
	};
	static_assert(sizeof(ExtraLocation) == 0x20);

	class __declspec(novtable) ExtraMaterialSwap :
		public BSExtraData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ExtraMaterialSwap };
		static constexpr auto VTABLE{ VTABLE::ExtraMaterialSwap };
		static constexpr auto TYPE{ EXTRA_DATA_TYPE::kMaterialSwap };

		ExtraMaterialSwap() :
			BSExtraData(TYPE)
		{
			stl::emplace_vtable(this);
		}

		// members
		BGSMaterialSwap* swap{ nullptr };  // 18
	};
	static_assert(sizeof(ExtraMaterialSwap) == 0x20);

	class __declspec(novtable) ExtraTextDisplayData :
		public BSExtraData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ExtraTextDisplayData };
		static constexpr auto VTABLE{ VTABLE::ExtraTextDisplayData };
		static constexpr auto TYPE{ EXTRA_DATA_TYPE::kTextDisplayData };

		/**
		 * Writes the display name's data into a save (ExtraDataList::SaveGame calls it, after the extra's type byte).
		 */
		void SaveGame(BGSSaveFormBuffer* a_buffer)
		{
			using func_t = decltype(&ExtraTextDisplayData::SaveGame);
			static REL::Relocation<func_t> func{ REL::RelocationID(1520345, 2191326) };  // VR: tested
			return func(this, a_buffer);
		}

		enum class DisplayDataType
		{
			kUninitialized = -1,
			kCustomName = -2
		};

		[[nodiscard]] const BSFixedStringCS& GetDisplayName(TESBoundObject* a_baseObject)
		{
			using func_t = decltype(&ExtraTextDisplayData::GetDisplayName);
			static REL::Relocation<func_t> func{ REL::RelocationID(1523343, 2191318) };
			return func(this, a_baseObject);
		}

		/**
		 * Replaces the text's tags (<Alias=...>, <Global=...>) by the values this extra data keeps.
		 */
		void ReplaceTagsInString(BSStringT<char>& a_text)
		{
			using func_t = decltype(&ExtraTextDisplayData::ReplaceTagsInString);
			static REL::Relocation<func_t> func{ REL::RelocationID(1229720, 2191322) };  // VR: tested
			return func(this, a_text);
		}

		// members
		BSFixedStringCS                              displayName;       // 18
		BGSMessage*                                  displayNameText;   // 20
		TESQuest*                                    ownerQuest;        // 28
		REX::EnumSet<DisplayDataType, std::int32_t>  ownerInstance;     // 30
		BSTArray<BSTTuple<BSFixedString, TESForm*>>* textPairs;         // 38
		std::uint16_t                                customNameLength;  // 40
	};
	static_assert(sizeof(ExtraTextDisplayData) == 0x48);

	class __declspec(novtable) ExtraUniqueID :
		public BSExtraData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ExtraUniqueID };
		static constexpr auto VTABLE{ VTABLE::ExtraUniqueID };
		static constexpr auto TYPE{ EXTRA_DATA_TYPE::kUniqueID };

		// members
		std::uint16_t uniqueID;  // 18
		std::uint32_t baseID;    // 1C
	};
	static_assert(sizeof(ExtraUniqueID) == 0x20);

	// On an actor in power armor (PowerArmor::ActorInPowerArmor looks for it). The layout is the constructor's, the
	// same on VR (0xC68C0), 1.10.163 (0xC5CD0), 1.10.984 and 1.11.240.
	class __declspec(novtable) ExtraPowerArmor :
		public BSExtraData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ExtraPowerArmor };
		static constexpr auto VTABLE{ VTABLE::ExtraPowerArmor };
		static constexpr auto TYPE{ EXTRA_DATA_TYPE::kPowerArmor };

		/**
		 * Writes frame's reference (a save form ID, null for an empty handle) and state's byte into a save.
		 */
		void SaveGame(BGSSaveFormBuffer* a_buffer)
		{
			using func_t = decltype(&ExtraPowerArmor::SaveGame);
			static REL::Relocation<func_t> func{ REL::RelocationID(771456, 2191411) };  // VR: tested
			return func(this, a_buffer);
		}

		// members
		ObjectRefHandle frame;  // 18 - the power armor frame the actor wears, its reference disabled meanwhile
		std::int32_t    unk1C;  // 1C - -1 as constructed
		void*           unk20;  // 20
		// RENAMED, RETYPED: was bool unk28; ExtraDataList::GetPowerArmorState and SetPowerArmorState read and write it.
		std::int8_t state;  // 28
		bool        unk29;  // 29 - true as constructed
	};
	static_assert(sizeof(ExtraPowerArmor) == 0x30);

	class __declspec(novtable) ExtraPowerLinks :
		public BSExtraData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ExtraPowerLinks };
		static constexpr auto VTABLE{ VTABLE::ExtraPowerLinks };
		static constexpr auto TYPE{ EXTRA_DATA_TYPE::kPowerLinks };

		/**
		 * Writes powerLinks into a save: the count (a variable-size value), then each element's form ID (a save form ID)
		 * and its 4-byte linkType.
		 */
		void SaveGame(BGSSaveFormBuffer* a_buffer)
		{
			using func_t = decltype(&ExtraPowerLinks::SaveGame);
			static REL::Relocation<func_t> func{ REL::RelocationID(366971, 2191132) };  // VR: tested
			return func(this, a_buffer);
		}

		struct Element
		{
		public:
			// members
			TESFormID     formID;    // 0
			std::uint32_t linkType;  // 4
		};
		static_assert(sizeof(Element) == 0x8);

		// members
		BSTArray<Element> powerLinks;  // 18
	};
	static_assert(sizeof(ExtraPowerLinks) == 0x30);

	class __declspec(novtable) ExtraBendableSplineParams :
		public BSExtraData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ExtraBendableSplineParams };
		static constexpr auto VTABLE{ VTABLE::ExtraBendableSplineParams };
		static constexpr auto TYPE{ EXTRA_DATA_TYPE::kBendableSplineParams };

		/**
		 * Writes params into a save as they are in memory: 0x18 bytes (BGSSaveGameBuffer::SaveDataEndian).
		 */
		void SaveGame(BGSSaveFormBuffer* a_buffer)
		{
			using func_t = decltype(&ExtraBendableSplineParams::SaveGame);
			static REL::Relocation<func_t> func{ REL::RelocationID(1388613, 2191395) };  // VR: tested
			return func(this, a_buffer);
		}

		struct ParamData_Untilv13
		{
			// members
			float    slack;        // 00
			float    thickness;    // 04
			NiPoint3 halfExtents;  // 08
		};
		static_assert(sizeof(ParamData_Untilv13) == 0x14);

		struct ParamData : public ParamData_Untilv13
		{
			// members
			bool endDetached;  // 14
		};
		static_assert(sizeof(ParamData) == 0x18);

		// members
		ParamData data;  // 18
	};
	static_assert(sizeof(ExtraBendableSplineParams) == 0x30);

	class __declspec(novtable) ExtraEditorID :
		public BSExtraData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ExtraEditorID };
		static constexpr auto VTABLE{ VTABLE::ExtraEditorID };
		static constexpr auto TYPE{ EXTRA_DATA_TYPE::kEditorID };

		// members
		BSFixedString editorID;  // 18
	};
	static_assert(sizeof(ExtraEditorID) == 0x20);

	class __declspec(novtable) ExtraTresPassPackage :
		public BSExtraData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ExtraTresPassPackage };
		static constexpr auto VTABLE{ VTABLE::ExtraTresPassPackage };
		static constexpr auto TYPE{ EXTRA_DATA_TYPE::kTrespassPackage };

		// members
		TrespassPackage* pack;  // 18 - owned: the destructor deletes it
	};
	static_assert(sizeof(ExtraTresPassPackage) == 0x20);

	// A radio transmitter's station.
	struct RADIO_DATA
	{
	public:
		// members
		float radioStation;         // 00 - the frequency
		float minWeakSignalRange;   // 04
		float maxWeakSignalRange;   // 08
		bool  ignoreDistanceCheck;  // 0C
	};
	static_assert(sizeof(RADIO_DATA) == 0x10);

	class __declspec(novtable) ExtraRadioData :
		public BSExtraData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ExtraRadioData };
		static constexpr auto VTABLE{ VTABLE::ExtraRadioData };
		static constexpr auto TYPE{ EXTRA_DATA_TYPE::kRadioData };

		// members
		RADIO_DATA data;  // 18
	};
	static_assert(sizeof(ExtraRadioData) == 0x28);

	namespace TESObjectACTIDefs
	{
		// A radio receiver: what it plays through, and the RADR record's frequency, volume and flags.
		struct RadioReceiverData
		{
		public:
			// members
			BGSSoundOutput* outputOverride;  // 00
			float           frequency;       // 08
			float           volume;          // 0C
			bool            active;          // 10
			bool            noStatic;        // 11
		};
		static_assert(sizeof(RadioReceiverData) == 0x18);
	}

	class __declspec(novtable) ExtraRadioReceiver :
		public BSExtraData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ExtraRadioReceiver };
		static constexpr auto VTABLE{ VTABLE::ExtraRadioReceiver };
		static constexpr auto TYPE{ EXTRA_DATA_TYPE::kRadioReceiver };

		/**
		 * Writes the receiver's data into a save: the two floats at +0x20 and +0x24, the byte at +0x28, then the form ID of
		 * the form at +0x18 (0 without one) as a save form ID.
		 */
		void SaveGame(BGSSaveFormBuffer* a_buffer)
		{
			using func_t = decltype(&ExtraRadioReceiver::SaveGame);
			static REL::Relocation<func_t> func{ REL::RelocationID(449959, 2191426) };  // VR: tested
			return func(this, a_buffer);
		}

		// members
		TESObjectACTIDefs::RadioReceiverData data;  // 18
	};
	static_assert(sizeof(ExtraRadioReceiver) == 0x30);

	class __declspec(novtable) ExtraRadioRepeater :
		public BSExtraData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ExtraRadioRepeater };
		static constexpr auto VTABLE{ VTABLE::ExtraRadioRepeater };
		static constexpr auto TYPE{ EXTRA_DATA_TYPE::kRadioRepeater };

		/**
		 * Writes transmitterToRepeat's reference (a save form ID), innerRadius, outerRadius and unlimitedRange into a save.
		 */
		void SaveGame(BGSSaveFormBuffer* a_buffer)
		{
			using func_t = decltype(&ExtraRadioRepeater::SaveGame);
			static REL::Relocation<func_t> func{ REL::RelocationID(515965, 2191429) };  // VR: tested
			return func(this, a_buffer);
		}

		// members
		ObjectRefHandle transmitterToRepeat;  // 18
		float           innerRadius;          // 1C
		float           outerRadius;          // 20
		bool            unlimitedRange;       // 24
	};
	static_assert(sizeof(ExtraRadioRepeater) == 0x28);

	// The constructor's type byte, the allocation's size and the fields below were read on all four runtimes (the constructors,
	// ExtraDataList's setters that allocate each one, and the getters that read them): VR and 1.10.163 alike, 1.10.984 and
	// 1.11.x alike. A field without a getter that proves its meaning is unkNN.

	class __declspec(novtable) ExtraAction :
		public BSExtraData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ExtraAction };
		static constexpr auto VTABLE{ VTABLE::ExtraAction };
		static constexpr auto TYPE{ EXTRA_DATA_TYPE::kAction };

		// members
		std::uint8_t   actionFlags;  // 18 - what ExtraDataList::GetAction tests; 1 as constructed without an argument
		TESObjectREFR* actionRef;    // 20 - what SetActionRef gives; not counted
	};
	static_assert(sizeof(ExtraAction) == 0x28);

	// The ash pile a disintegrated actor left.
	class __declspec(novtable) ExtraAshPileRef :
		public BSExtraData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ExtraAshPileRef };
		static constexpr auto VTABLE{ VTABLE::ExtraAshPileRef };
		static constexpr auto TYPE{ EXTRA_DATA_TYPE::kAshpileRef };

		// members
		ObjectRefHandle ashPileRef;  // 18
	};
	static_assert(sizeof(ExtraAshPileRef) == 0x20);

	// The reference this one is attached to.
	class __declspec(novtable) ExtraAttachRef :
		public BSExtraData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ExtraAttachRef };
		static constexpr auto VTABLE{ VTABLE::ExtraAttachRef };
		static constexpr auto TYPE{ EXTRA_DATA_TYPE::kAttachRef };

		// members
		ObjectRefHandle attachRef;  // 18
	};
	static_assert(sizeof(ExtraAttachRef) == 0x20);

	// The references attached to this one, and the transform of the node they attach to.
	class __declspec(novtable) ExtraAttachRefChildren :
		public BSExtraData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ExtraAttachRefChildren };
		static constexpr auto VTABLE{ VTABLE::ExtraAttachRefChildren };
		static constexpr auto TYPE{ EXTRA_DATA_TYPE::kAttachRefChildren };

		// members
		std::uint64_t                 unk18;             // 18
		NiTransform                   initialTransform;  // 20 - its scale is -1 as constructed, until SetAttachNodeInitialTransform
		BSSimpleList<ObjectRefHandle> children;          // 60 - newest first; what ExtraDataList::GetAttachRefChildren returns the address of
	};
	static_assert(offsetof(ExtraAttachRefChildren, initialTransform) == 0x20);
	static_assert(offsetof(ExtraAttachRefChildren, children) == 0x60);
	static_assert(sizeof(ExtraAttachRefChildren) == 0x70);

	// A mark the engine puts on a reference it found in a bad place; no data.
	class __declspec(novtable) ExtraBadPosition :
		public BSExtraData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ExtraBadPosition };
		static constexpr auto VTABLE{ VTABLE::ExtraBadPosition };
		static constexpr auto TYPE{ EXTRA_DATA_TYPE::kBadPosition };
	};
	static_assert(sizeof(ExtraBadPosition) == 0x18);

	// The count of a stack in an inventory or of a dropped reference. ExtraDataList::SetCount sets it, and removes it for 1.
	class __declspec(novtable) ExtraCount :
		public BSExtraData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ExtraCount };
		static constexpr auto VTABLE{ VTABLE::ExtraCount };
		static constexpr auto TYPE{ EXTRA_DATA_TYPE::kCount };

		// members
		std::int16_t count;  // 18
	};
	static_assert(sizeof(ExtraCount) == 0x20);

	// The sound a creature makes while it is awake: BGSAwakeSoundData's fields, which ExtraDataList::GetCreatureAwakeSound
	// copies out.
	class __declspec(novtable) ExtraCreatureAwakeSound :
		public BSExtraData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ExtraCreatureAwakeSound };
		static constexpr auto VTABLE{ VTABLE::ExtraCreatureAwakeSound };
		static constexpr auto TYPE{ EXTRA_DATA_TYPE::kCreatureAwakeSound };

		// members
		BSSoundHandle sound;        // 18
		std::uint32_t soundFormID;  // 20
		float         volume;       // 24
		std::uint32_t state;        // 28 - BGSAwakeSoundData::State
	};
	static_assert(sizeof(ExtraCreatureAwakeSound) == 0x30);

	// The decal group of a reference. The extra owns it: setting another frees this one.
	class __declspec(novtable) ExtraDecalGroup :
		public BSExtraData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ExtraDecalGroup };
		static constexpr auto VTABLE{ VTABLE::ExtraDecalGroup };
		static constexpr auto TYPE{ EXTRA_DATA_TYPE::kDecalGroup };

		// members
		BGSDecalGroup* decalGroup;  // 18
	};
	static_assert(sizeof(ExtraDecalGroup) == 0x20);

	class __declspec(novtable) ExtraDetachTime :
		public BSExtraData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ExtraDetachTime };
		static constexpr auto VTABLE{ VTABLE::ExtraDetachTime };
		static constexpr auto TYPE{ EXTRA_DATA_TYPE::kCellDetachTime };

		// members
		std::int32_t detachTime;  // 18
	};
	static_assert(sizeof(ExtraDetachTime) == 0x20);

	// The references an actor dropped.
	class __declspec(novtable) ExtraDroppedItemList :
		public BSExtraData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ExtraDroppedItemList };
		static constexpr auto VTABLE{ VTABLE::ExtraDroppedItemList };
		static constexpr auto TYPE{ EXTRA_DATA_TYPE::kDroppedItemList };

		// members
		BSSimpleList<ObjectRefHandle> droppedItems;  // 18
	};
	static_assert(sizeof(ExtraDroppedItemList) == 0x28);

	class __declspec(novtable) ExtraEncounterZone :
		public BSExtraData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ExtraEncounterZone };
		static constexpr auto VTABLE{ VTABLE::ExtraEncounterZone };
		static constexpr auto TYPE{ EXTRA_DATA_TYPE::kEncounterZone };

		// members
		BGSEncounterZone* encounterZone;  // 18
	};
	static_assert(sizeof(ExtraEncounterZone) == 0x20);

	// The actors following this one, by handle.
	class __declspec(novtable) ExtraFollower :
		public BSExtraData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ExtraFollower };
		static constexpr auto VTABLE{ VTABLE::ExtraFollower };
		static constexpr auto TYPE{ EXTRA_DATA_TYPE::kFollower };

		struct FollowerData
		{
		public:
			// members
			ActorHandle actor;  // 0
			float       unk4;   // 4 - ExtraDataList::AddFollower's float
		};
		static_assert(sizeof(FollowerData) == 0x8);

		// members
		BSTArray<FollowerData> followers;  // 18
	};
	static_assert(sizeof(ExtraFollower) == 0x30);

	// The head-tracking target of an actor.
	class __declspec(novtable) ExtraHeadingTarget :
		public BSExtraData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ExtraHeadingTarget };
		static constexpr auto VTABLE{ VTABLE::ExtraHeadingTarget };
		static constexpr auto TYPE{ EXTRA_DATA_TYPE::kHeadTrackTarget };

		// members
		ObjectRefHandle target;  // 18
	};
	static_assert(sizeof(ExtraHeadingTarget) == 0x20);

	// The actor that dropped this reference.
	class __declspec(novtable) ExtraItemDropper :
		public BSExtraData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ExtraItemDropper };
		static constexpr auto VTABLE{ VTABLE::ExtraItemDropper };
		static constexpr auto TYPE{ EXTRA_DATA_TYPE::kItemDropper };

		// members
		ObjectRefHandle dropper;  // 18
	};
	static_assert(sizeof(ExtraItemDropper) == 0x20);

	class __declspec(novtable) ExtraLevCreaModifier :
		public BSExtraData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ExtraLevCreaModifier };
		static constexpr auto VTABLE{ VTABLE::ExtraLevCreaModifier };
		static constexpr auto TYPE{ EXTRA_DATA_TYPE::kLevCreaMod };

		/**
		 * The leveled actor multiplier of a_modifier: the setting fLeveledActorMult Easy, Medium, Hard or VeryHard for 0
		 * to 3, 1 for any other.
		 */
		[[nodiscard]] static float GetMultiplier(std::int32_t a_modifier)
		{
			using func_t = float (*)(std::int32_t);
			static REL::Relocation<func_t> func{ REL::RelocationID(541637, 2191169) };  // VR: tested
			return func(a_modifier);
		}

		/**
		 * GetMultiplier(modifier): this extra's own multiplier.
		 */
		[[nodiscard]] float GetMultiplier() const
		{
			using func_t = float (*)(const ExtraLevCreaModifier*);
			static REL::Relocation<func_t> func{ REL::RelocationID(275430, 2191170) };  // VR: tested
			return func(this);
		}

		/**
		 * The engine's mapping of modifier for its "all below" leveled lists: 1 for 0, 2 for 3, 0 for 4, -1 for any other.
		 */
		[[nodiscard]] std::int32_t GetAllBelowForce() const
		{
			using func_t = decltype(&ExtraLevCreaModifier::GetAllBelowForce);
			static REL::Relocation<func_t> func{ REL::RelocationID(8888, 2191171) };  // VR: tested
			return func(this);
		}

		// members
		std::int32_t modifier;  // 18
	};
	static_assert(sizeof(ExtraLevCreaModifier) == 0x20);

	class __declspec(novtable) ExtraModRank :
		public BSExtraData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ExtraModRank };
		static constexpr auto VTABLE{ VTABLE::ExtraModRank };
		static constexpr auto TYPE{ EXTRA_DATA_TYPE::kModRank };

		// members
		std::int32_t rank;  // 18
	};
	static_assert(sizeof(ExtraModRank) == 0x20);

	class __declspec(novtable) ExtraMultiBoundRef :
		public BSExtraData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ExtraMultiBoundRef };
		static constexpr auto VTABLE{ VTABLE::ExtraMultiBoundRef };
		static constexpr auto TYPE{ EXTRA_DATA_TYPE::kMultiboundRef };

		// members
		TESObjectREFR* multiBoundRef;  // 18
	};
	static_assert(sizeof(ExtraMultiBoundRef) == 0x20);

	class __declspec(novtable) ExtraObjectHealth :
		public BSExtraData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ExtraObjectHealth };
		static constexpr auto VTABLE{ VTABLE::ExtraObjectHealth };
		static constexpr auto TYPE{ EXTRA_DATA_TYPE::kObjectHealth };

		// members
		float health;  // 18
	};
	static_assert(sizeof(ExtraObjectHealth) == 0x20);

	// Who owns a reference or an item: a form (an NPC or a faction), or an actor reference by form ID.
	class __declspec(novtable) ExtraOwnership :
		public BSExtraData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ExtraOwnership };
		static constexpr auto VTABLE{ VTABLE::ExtraOwnership };
		static constexpr auto TYPE{ EXTRA_DATA_TYPE::kOwnership };

		// members
		TESForm*  owner;       // 18 - ExtraDataList::GetOwner's answer when ownerRefID names no actor
		TESFormID ownerRefID;  // 20 - an actor reference's form ID, 0 for none
		bool      noCrime;     // 24 - taking it is no crime (ExtraDataList::GetOwnedNoCrime)
	};
	static_assert(sizeof(ExtraOwnership) == 0x28);

	// The package an actor runs, kept on its reference.
	class __declspec(novtable) ExtraPackage :
		public BSExtraData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ExtraPackage };
		static constexpr auto VTABLE{ VTABLE::ExtraPackage };
		static constexpr auto TYPE{ EXTRA_DATA_TYPE::kPackage };

		// members
		TESPackage*     package;         // 18
		std::int32_t    index;           // 20 - -1 as constructed
		ObjectRefHandle target;          // 24
		bool            actionComplete;  // 28
		bool            activated;       // 29
		bool            doneOnce;        // 2A
	};
	static_assert(sizeof(ExtraPackage) == 0x30);

	class __declspec(novtable) ExtraPersistentCell :
		public BSExtraData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ExtraPersistentCell };
		static constexpr auto VTABLE{ VTABLE::ExtraPersistentCell };
		static constexpr auto TYPE{ EXTRA_DATA_TYPE::kPersistentCell };

		// members
		TESObjectCELL* persistentCell;  // 18
	};
	static_assert(sizeof(ExtraPersistentCell) == 0x20);

	// The player's crimes against a reference: a list the extra allocates with one empty node.
	class __declspec(novtable) ExtraPlayerCrimeList :
		public BSExtraData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ExtraPlayerCrimeList };
		static constexpr auto VTABLE{ VTABLE::ExtraPlayerCrimeList };
		static constexpr auto TYPE{ EXTRA_DATA_TYPE::kPlayerCrimeList };

		// members
		BSSimpleList<Crime*>* crimes;  // 18
	};
	static_assert(sizeof(ExtraPlayerCrimeList) == 0x20);

	// The sound a reference plays (a radio, a loop).
	class __declspec(novtable) ExtraSound :
		public BSExtraData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ExtraSound };
		static constexpr auto VTABLE{ VTABLE::ExtraSound };
		static constexpr auto TYPE{ EXTRA_DATA_TYPE::kSound };

		// members
		BSSoundHandle sound;  // 18
	};
	static_assert(sizeof(ExtraSound) == 0x20);

	// Where a reference started: its constructor copies the reference's position, angle and location.
	class __declspec(novtable) ExtraStartingPosition :
		public BSExtraData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ExtraStartingPosition };
		static constexpr auto VTABLE{ VTABLE::ExtraStartingPosition };
		static constexpr auto TYPE{ EXTRA_DATA_TYPE::kStartingPosition };

		// members
		NiPoint3     position;  // 18 - the reference's data.location
		NiPoint3     angle;     // 24 - its data.angle
		BGSLocation* location;  // 30 - its GetCurrentLocation()
	};
	static_assert(sizeof(ExtraStartingPosition) == 0x38);

	class __declspec(novtable) ExtraTimeLeft :
		public BSExtraData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ExtraTimeLeft };
		static constexpr auto VTABLE{ VTABLE::ExtraTimeLeft };
		static constexpr auto TYPE{ EXTRA_DATA_TYPE::kTimeLeft };

		// members
		float timeLeft;  // 18
	};
	static_assert(sizeof(ExtraTimeLeft) == 0x20);

	// A reference that activates this one when it is activated (ExtraActivateRef's list).
	struct REF_ACTIVATE_DATA
	{
	public:
		// members
		ObjectRefHandle parent;         // 0
		float           activateDelay;  // 04 - in seconds
	};
	static_assert(sizeof(REF_ACTIVATE_DATA) == 0x8);

	class BaseExtraList
	{
	public:
		void AddExtra(BSExtraData* a_extra)
		{
			assert(a_extra != nullptr);
			assert(a_extra->next == nullptr);

			const auto type = a_extra->GetExtraType();
			assert(!HasType(type));

			if (!_head || !IsHighUseExtra(type)) {
				assert(_tail != nullptr);
				*_tail = a_extra;
				_tail = std::addressof(a_extra->next);
			} else {
				a_extra->next = _head;
				_head = a_extra;
			}

			MarkType(type, true);
		}

		[[nodiscard]] BSExtraData* GetByType(EXTRA_DATA_TYPE a_type) const noexcept
		{
			if (HasType(a_type)) {
				for (auto iter = _head; iter; iter = iter->next) {
					if (iter->GetExtraType() == a_type) {
						return iter;
					}
				}
			}

			return nullptr;
		}

		[[nodiscard]] bool HasType(EXTRA_DATA_TYPE a_type) const noexcept
		{
			assert(a_type < EXTRA_DATA_TYPE::kTotal);
			const auto idx = std::to_underlying(a_type) / 8;
			const auto flags = GetFlags();
			if (!flags.empty() && idx < flags.size()) {
				const auto pos = static_cast<std::uint8_t>(1u << (std::to_underlying(a_type) % 8));
				return (flags[idx] & pos) != 0;
			} else {
				return false;
			}
		}

		std::unique_ptr<BSExtraData> RemoveExtra(EXTRA_DATA_TYPE a_type)
		{
			if (HasType(a_type)) {
				BSExtraData* prev = nullptr;
				for (auto iter = _head; iter; prev = iter, iter = iter->next) {
					if (iter->GetExtraType() == a_type) {
						if (prev) {
							prev->next = iter->next;
						} else {
							_head = iter->next;
						}

						// the last one: the tail goes back to the link before it, as the engine's unlink does
						if (!_tail || _tail == std::addressof(iter->next)) {
							_tail = std::addressof(prev ? prev->next : _head);
						}
						iter->next = nullptr;

						MarkType(a_type, false);
						return std::unique_ptr<BSExtraData>{ iter };
					}
				}
			}

			return nullptr;
		}

		/**
		 * Unlinks every extra data, deleting each one when a_delete is set, and frees the type flags. Takes no lock: on
		 * an ExtraDataList's extraData, hold its write lock.
		 */
		void RemoveAllDefault(bool a_delete)
		{
			using func_t = decltype(&BaseExtraList::RemoveAllDefault);
			static REL::Relocation<func_t> func{ REL::RelocationID(787543, 2190078) };  // VR: tested
			return func(this, a_delete);
		}

	private:
		static constexpr std::size_t N = (std::to_underlying(EXTRA_DATA_TYPE::kTotal) / 8) + 1;

		[[nodiscard]] static bool IsHighUseExtra(EXTRA_DATA_TYPE a_type) noexcept
		{
			return !((std::to_underlying(a_type) - 11) & ~0x22u) && a_type != EXTRA_DATA_TYPE::kLeveledCreature;
		}

		void CreateFlags() { _flags = calloc<std::uint8_t>(N); }

		[[nodiscard]] std::span<std::uint8_t> GetFlags() const noexcept
		{
			if (_flags) {
				return { _flags, N };
			} else {
				return {};
			}
		}

		[[nodiscard]] std::span<std::uint8_t, N> GetOrCreateFlags()
		{
			if (!_flags) {
				CreateFlags();
			}

			return std::span{ reinterpret_cast<std::uint8_t(&)[N]>(*_flags) };
		}

		void MarkType(EXTRA_DATA_TYPE a_type, bool a_set)
		{
			assert(a_type < EXTRA_DATA_TYPE::kTotal);
			const auto idx = std::to_underlying(a_type) / 8;
			const auto pos = static_cast<std::uint8_t>(1u << (std::to_underlying(a_type) % 8));
			const auto flags = GetOrCreateFlags();
			if (a_set) {
				flags[idx] |= pos;
			} else {
				flags[idx] &= ~pos;
			}
		}

		/**
		 * Takes every extra data off the list and deletes it. 1.10.163 and FO4VR only forget them when a_delete is
		 * false; 1.10.984 and later don't read it.
		 */
		void RemoveAll(bool a_delete)
		{
			using func_t = decltype(&BaseExtraList::RemoveAll);
			static REL::Relocation<func_t> func{ REL::RelocationID(787543, 2190077) };  // VR: tested
			return func(this, a_delete);
		}

		// members
		BSExtraData*  _head{ nullptr };                // 00
		BSExtraData** _tail{ std::addressof(_head) };  // 08
		std::uint8_t* _flags{ nullptr };               // 10
	};
	static_assert(sizeof(BaseExtraList) == 0x18);

	namespace detail
	{
		/**
		 * An extra the typed ExtraDataList calls (GetByType<T>, HasType<T>, RemoveExtra<T>) can take. T must declare its
		 * own TYPE: one inherited from BSExtraData is kNone, so the call would ask the list for no extra at all and act on
		 * the wrong one or none. A class without its TYPE is a compile error here instead.
		 */
		template <class T>
		concept ExtraDataListConstraint =
			std::derived_from<T, BSExtraData> &&
			!std::is_pointer_v<T> &&
			!std::is_reference_v<T> &&
			(T::TYPE != EXTRA_DATA_TYPE::kNone);
	}

	class ExtraDataList :
		public BSIntrusiveRefCounted  // 00
	{
	public:
		F4_HEAP_REDEFINE_NEW(ExtraDataList);

		// Which extra data CompareList is to compare; ComparisonQualifiers has the engine's.
		using ComparisonQualifier = bool (*)(const BSExtraData*);

		// What a list is kept for, for the engine's removal of the extra data that has no place there.
		enum class CLEAR_FOR
		{
			kContainer = 0,
			kReference = 1
		};

		ExtraDataList() { ctor(); }

		void AddExtra(BSExtraData* a_extra)
		{
			const BSAutoWriteLock l{ extraRWLock };
			extraData.AddExtra(a_extra);
		}

		// True when the lists DIFFER in extra data the qualifier takes, false when they are equal. With the engine's own UI
		// qualifier it compares as the menus stack items.
		[[nodiscard]] bool CompareList(const ExtraDataList& a_other, ComparisonQualifier a_qualifier)
		{
			using func_t = decltype(&ExtraDataList::CompareList);
			static REL::Relocation<func_t> func{ REL::RelocationID(585876, 2190098) };  // VR: tested
			return func(this, a_other, a_qualifier);
		}

		// Drops what can be copied of this list's extra data, then copies a_other's.
		void CopyList(const ExtraDataList* a_other)
		{
			using func_t = decltype(&ExtraDataList::CopyList);
			static REL::Relocation<func_t> func{ REL::RelocationID(561304, 2190094) };  // VR: tested
			return func(this, a_other);
		}

		stl::observer<TBO_InstanceData*> CreateInstanceData(TESBoundObject* a_object, bool a_generateName)
		{
			using func_t = decltype(&ExtraDataList::CreateInstanceData);
			static REL::Relocation<func_t> func{ REL::RelocationID(1280130, 2190185) };
			return func(this, a_object, a_generateName);
		}

		// ExtraAmmo's count, 0 without one.
		[[nodiscard]] std::uint32_t GetAmmoCount()
		{
			using func_t = decltype(&ExtraDataList::GetAmmoCount);
			static REL::Relocation<func_t> func{ REL::RelocationID(556390, 2190537) };  // VR: tested
			return func(this);
		}

		[[nodiscard]] BSExtraData* GetByType(EXTRA_DATA_TYPE a_type) const noexcept
		{
			const BSAutoReadLock l{ extraRWLock };
			return extraData.GetByType(a_type);
		}

		template <detail::ExtraDataListConstraint T>
		[[nodiscard]] T* GetByType() const noexcept
		{
			return static_cast<T*>(GetByType(T::TYPE));
		}

		// ExtraInstanceData's data, null without one.
		[[nodiscard]] TBO_InstanceData* GetInstanceData()
		{
			using func_t = decltype(&ExtraDataList::GetInstanceData);
			static REL::Relocation<func_t> func{ REL::RelocationID(1345655, 2190186) };  // VR: tested
			return func(this);
		}

		[[nodiscard]] BGSMod::Attachment::Mod* GetLegendaryMod()
		{
			using func_t = decltype(&ExtraDataList::GetLegendaryMod);
			static REL::Relocation<func_t> func{ REL::RelocationID(178075, 2190180) };
			return func(this);
		}

		// Gives ExtraPowerArmor's frame; false, with an empty handle, without one.
		bool GetPowerArmorHandle(ObjectRefHandle& a_frame)
		{
			using func_t = decltype(&ExtraDataList::GetPowerArmorHandle);
			static REL::Relocation<func_t> func{ REL::RelocationID(606934, 2190600) };  // VR: tested
			return func(this, a_frame);
		}

		// The shape of a trigger or marker reference, null without one.
		[[nodiscard]] BGSPrimitive* GetPrimitive()
		{
			using func_t = decltype(&ExtraDataList::GetPrimitive);
			static REL::Relocation<func_t> func{ REL::RelocationID(1271508, 2190427) };  // VR: verified
			return func(this);
		}

		// Gives ExtraUniqueID's two IDs, 0 and 0 without one.
		void GetUniqueID(std::uint16_t& a_uniqueID, std::uint32_t& a_baseID)
		{
			using func_t = decltype(&ExtraDataList::GetUniqueID);
			static REL::Relocation<func_t> func{ REL::RelocationID(1430471, 2190548) };  // VR: tested
			return func(this, a_uniqueID, a_baseID);
		}

		[[nodiscard]] bool HasType(EXTRA_DATA_TYPE a_type) const noexcept
		{
			const BSAutoReadLock l{ extraRWLock };
			return extraData.HasType(a_type);
		}

		template <detail::ExtraDataListConstraint T>
		[[nodiscard]] bool HasType() const noexcept
		{
			return HasType(T::TYPE);
		}

		// Whether its health is below full; false without any.
		[[nodiscard]] bool IsDamaged()
		{
			using func_t = decltype(&ExtraDataList::IsDamaged);
			static REL::Relocation<func_t> func{ REL::RelocationID(116730, 2190224) };  // VR: tested
			return func(this);
		}

		// Whether its health is 0 or less; false without any.
		[[nodiscard]] bool IsItemBroken()
		{
			using func_t = decltype(&ExtraDataList::IsItemBroken);
			static REL::Relocation<func_t> func{ REL::RelocationID(382709, 2190223) };  // VR: tested
			return func(this);
		}

		std::unique_ptr<BSExtraData> RemoveExtra(EXTRA_DATA_TYPE a_type)
		{
			const BSAutoWriteLock l{ extraRWLock };
			return extraData.RemoveExtra(a_type);
		}

		template <detail::ExtraDataListConstraint T>
		std::unique_ptr<T> RemoveExtra()
		{
			return std::unique_ptr<T>{ static_cast<T*>(RemoveExtra(T::TYPE).release()) };
		}

		void SetBendableSplineInfo(float* a_thickness, float* a_slack, NiPoint3* a_halfExtents = nullptr, bool* a_detachedEnd = nullptr)
		{
			using func_t = decltype(&ExtraDataList::SetBendableSplineInfo);
			static REL::Relocation<func_t> func{ REL::RelocationID(894306, 2190623) };
			return func(this, a_thickness, a_slack, a_halfExtents, a_detachedEnd);
		}

		void SetDisplayNameFromInstanceData(BGSObjectInstanceExtra* a_instExtra, TESBoundObject* a_object, const BSTSmartPointer<TBO_InstanceData>& a_data)
		{
			using func_t = decltype(&ExtraDataList::SetDisplayNameFromInstanceData);
			static REL::Relocation<func_t> func{ REL::RelocationID(457340, 2190179) };
			return func(this, a_instExtra, a_object, a_data);
		}

		void SetOverrideName(const char* a_name)
		{
			using func_t = decltype(&ExtraDataList::SetOverrideName);
			static REL::Relocation<func_t> func{ REL::RelocationID(222303, 2190167) };
			return func(this, a_name);
		}

		void SetStartingWorldOrCell(TESForm* a_form)
		{
			using func_t = decltype(&ExtraDataList::SetStartingWorldOrCell);
			static REL::Relocation<func_t> func{ REL::RelocationID(603621, 2190506) };
			return func(this, a_form);
		}

		float GetHealthPercent()
		{
			using func_t = decltype(&ExtraDataList::GetHealthPercent);
			static REL::Relocation<func_t> func{ REL::RelocationID(196530, 2190226) };
			return func(this);
		}

		/**
		 * a_object's full health scaled by the list's ExtraHealth (its kHealth extra) when it has one. -1 for an object
		 * without health.
		 */
		float GetHealth(TESBoundObject* a_object)
		{
			using func_t = decltype(&ExtraDataList::GetHealth);
			static REL::Relocation<func_t> func{ REL::RelocationID(289351, 2190225) };  // VR: verified
			return func(this, a_object);
		}

		/**
		 * The enchantment of the list's ExtraEnchantment (the pointer at its 0x20), null without one.
		 */
		[[nodiscard]] EnchantmentItem* GetEnchantment()
		{
			using func_t = decltype(&ExtraDataList::GetEnchantment);
			static REL::Relocation<func_t> func{ REL::RelocationID(398744, 2190580) };  // VR: tested
			return func(this);
		}

		void SetAmmoCount(std::uint32_t a_count)
		{
			using func_t = decltype(&ExtraDataList::SetAmmoCount);
			static REL::Relocation<func_t> func{ REL::RelocationID(290026, 2190538) };  // VR: checked
			return func(this, a_count);
		}

		void SetCount(std::int16_t a_count)
		{
			using func_t = decltype(&ExtraDataList::SetCount);
			static REL::Relocation<func_t> func{ REL::RelocationID(1460465, 2190125) };  // VR: tested
			return func(this, a_count);
		}

		void SetHealthPercent(float a_healthPerc)
		{
			using func_t = decltype(&ExtraDataList::SetHealthPercent);
			static REL::Relocation<func_t> func{ REL::RelocationID(1208294, 2190124) };
			return func(this, a_healthPerc);
		}

		void SetMultiBoundRef(TESObjectREFR* a_ref)
		{
			using func_t = decltype(&ExtraDataList::SetMultiBoundRef);
			static REL::Relocation<func_t> func{ REL::RelocationID(840201, 2190365) };  // VR: tested
			return func(this, a_ref);
		}

		void SetPersistentCell(TESObjectCELL* a_cell)
		{
			using func_t = decltype(&ExtraDataList::SetPersistentCell);
			static REL::Relocation<func_t> func{ REL::RelocationID(335243, 2190147) };  // VR: checked
			return func(this, a_cell);
		}

		// Makes the item a favorite: a_quickKeyIndex is its slot in the favorites menu, -1 for none. -2 takes the mark off.
		void SetFavorite(std::int8_t a_quickKeyIndex)
		{
			using func_t = decltype(&ExtraDataList::SetFavorite);
			static REL::Relocation<func_t> func{ REL::RelocationID(534268, 2190188) };  // VR: verified
			return func(this, a_quickKeyIndex);
		}

		// Sets ExtraUniqueID, or removes it for 0 and 0. TESObjectREFR::GetNextUniqueID gives a free one.
		void SetUniqueID(std::uint16_t a_uniqueID, std::uint32_t a_baseID)
		{
			using func_t = decltype(&ExtraDataList::SetUniqueID);
			static REL::Relocation<func_t> func{ REL::RelocationID(459599, 2190549) };  // VR: tested
			return func(this, a_uniqueID, a_baseID);
		}

		/**
		 * Removes ExtraFavorite: true when the list had one. It takes no argument on any runtime (it passes the type to the
		 * list's remove by type in dl itself).
		 */
		bool ClearFavorite()
		{
			using func_t = decltype(&ExtraDataList::ClearFavorite);
			static REL::Relocation<func_t> func{ REL::VariantID(254434, 2190191, 0x8B340) };  // VR: checked
			return func(this);
		}

		bool IsFavorite()
		{
			using func_t = decltype(&ExtraDataList::IsFavorite);
			static REL::Relocation<func_t> func{ REL::RelocationID(786568, 2190189) };
			return func(this);
		}

		float GetScale()
		{
			using func_t = decltype(&ExtraDataList::GetScale);
			static REL::Relocation<func_t> func{ REL::VariantID(1499172, 2190233, 0x8C080) };  // VR: checked
			return func(this);
		}

		float GetCurrentCharge()
		{
			using func_t = decltype(&ExtraDataList::GetCurrentCharge);
			static REL::Relocation<func_t> func{ REL::RelocationID(980329, 2190229) };  // VR: checked
			return func(this);
		}

		void SetCurrentCharge(float a_charge)
		{
			using func_t = decltype(&ExtraDataList::SetCurrentCharge);
			static REL::Relocation<func_t> func{ REL::RelocationID(648722, 2190127) };  // VR: checked
			return func(this, a_charge);
		}

		// The engine's ExtraDataList functions below find their extra through GetByType, which holds the read lock only for
		// the lookup, and read or write it after; adding or removing one takes the write lock. Those that say so hold the
		// write lock for the whole call.

		// Adds ExtraBadPosition, a mark without data, if it isn't there.
		void AddBadPositionExtra()
		{
			using func_t = decltype(&ExtraDataList::AddBadPositionExtra);
			static REL::Relocation<func_t> func{ REL::RelocationID(539201, 2190344) };  // VR: tested
			return func(this);
		}

		// Adds an actor to ExtraFollower's list with the float, adding the extra; the player's handle does nothing. Holds the write
		// lock.
		void AddFollower(const ActorHandle& a_follower, float a_followDistance)
		{
			using func_t = decltype(&ExtraDataList::AddFollower);
			static REL::Relocation<func_t> func{ REL::RelocationID(384117, 2190158) };  // VR: tested
			return func(this, a_follower, a_followDistance);
		}

		// Makes the reference have (a_has) or lack the keyword, whatever its base says, in ExtraKeywords. Holds the write lock.
		void AddKeywordOverride(BGSKeyword& a_keyword, bool a_has)
		{
			using func_t = decltype(&ExtraDataList::AddKeywordOverride);
			static REL::Relocation<func_t> func{ REL::RelocationID(153571, 2190174) };  // VR: tested
			return func(this, a_keyword, a_has);
		}

		// Adds a location ref type to ExtraLocationRefType, adding the extra; null does nothing.
		void AddLocationRefType(BGSLocationRefType* a_type)
		{
			using func_t = decltype(&ExtraDataList::AddLocationRefType);
			static REL::Relocation<func_t> func{ REL::RelocationID(1351900, 2190294) };  // VR: tested
			return func(this, a_type);
		}

		// Appends a link to a_ref (by form ID) to ExtraPowerLinks, adding the extra.
		void AddPowerLink(TESObjectREFR& a_ref, std::uint32_t a_linkType)
		{
			using func_t = decltype(&ExtraDataList::AddPowerLink);
			static REL::Relocation<func_t> func{ REL::RelocationID(1345883, 2190312) };  // VR: tested
			return func(this, a_ref, a_linkType);
		}

		// Adds a crime to ExtraPlayerCrimeList, adding the extra; a crime already listed is not added again. The float is not read. Only the pointer is kept: nothing here or in the extra's destructor reads the crime.
		void AddToPlayerCrimeList(Crime* a_crime, float a_unused)
		{
			using func_t = decltype(&ExtraDataList::AddToPlayerCrimeList);
			static REL::Relocation<func_t> func{ REL::RelocationID(801672, 2190145) };  // VR: tested
			return func(this, a_crime, a_unused);
		}

		// Whether ExtraAction's flags have any of a_actionFlags; without one the flags are 1.
		[[nodiscard]] bool GetAction(std::uint32_t a_actionFlags)
		{
			using func_t = decltype(&ExtraDataList::GetAction);
			static REL::Relocation<func_t> func{ REL::RelocationID(935256, 2190510) };  // VR: tested
			return func(this, a_actionFlags);
		}

		// The ash pile a disintegrated actor left (ExtraAshPileRef), an empty handle without one.
		[[nodiscard]] ObjectRefHandle GetAshPileRef()
		{
			using func_t = decltype(&ExtraDataList::GetAshPileRef);
			static REL::Relocation<func_t> func{ REL::RelocationID(1376367, 2190301) };  // VR: tested
			return func(this);
		}

		// The reference this one is attached to (ExtraAttachRef); null without one.
		void GetAttachRef(NiPointer<TESObjectREFR>& a_ref)
		{
			using func_t = decltype(&ExtraDataList::GetAttachRef);
			static REL::Relocation<func_t> func{ REL::RelocationID(335466, 2190273) };  // VR: tested
			return func(this, a_ref);
		}

		// Reads ExtraBendableSplineParams into the non-null pointers, defaults without one; true when there is one.
		[[nodiscard]] bool GetBendableSplineInfo(float* a_thickness, float* a_slack, NiPoint3* a_halfExtents = nullptr, bool* a_detachedEnd = nullptr)
		{
			using func_t = decltype(&ExtraDataList::GetBendableSplineInfo);
			static REL::Relocation<func_t> func{ REL::RelocationID(376013, 2190622) };  // VR: tested
			return func(this, a_thickness, a_slack, a_halfExtents, a_detachedEnd);
		}

		// The container this item reference came from (ExtraReferenceHandles), an empty handle without one.
		[[nodiscard]] ObjectRefHandle GetContainerReferenceHandle()
		{
			using func_t = decltype(&ExtraDataList::GetContainerReferenceHandle);
			static REL::Relocation<func_t> func{ REL::RelocationID(859728, 2190241) };  // VR: tested
			return func(this);
		}

		// Copies ExtraCreatureAwakeSound's data; false, a_data untouched, without one.
		[[nodiscard]] bool GetCreatureAwakeSound(BGSAwakeSoundData& a_data)
		{
			using func_t = decltype(&ExtraDataList::GetCreatureAwakeSound);
			static REL::Relocation<func_t> func{ REL::RelocationID(262009, 2190235) };  // VR: tested
			return func(this, a_data);
		}

		// ExtraDetachTime's time, 0 without one.
		[[nodiscard]] std::int32_t GetDetachTime()
		{
			using func_t = decltype(&ExtraDataList::GetDetachTime);
			static REL::Relocation<func_t> func{ REL::RelocationID(1005064, 2190340) };  // VR: tested
			return func(this);
		}

		// The references an actor dropped (ExtraDroppedItemList), null without one.
		[[nodiscard]] BSSimpleList<ObjectRefHandle>* GetDroppedItemList()
		{
			using func_t = decltype(&ExtraDataList::GetDroppedItemList);
			static REL::Relocation<func_t> func{ REL::RelocationID(943902, 2190282) };  // VR: tested
			return func(this);
		}

		// The actor that dropped this reference (ExtraItemDropper), an empty handle without one. The game records none when
		// the player drops it (TESObjectREFR::SetDroppedItemData skips the player).
		[[nodiscard]] ObjectRefHandle GetItemDropper()
		{
			using func_t = decltype(&ExtraDataList::GetItemDropper);
			static REL::Relocation<func_t> func{ REL::RelocationID(785167, 2190280) };  // VR: tested
			return func(this);
		}

		// Copies ExtraLight's light; false, a_light untouched, without one.
		[[nodiscard]] bool GetLight(REFR_LIGHT& a_light)
		{
			using func_t = decltype(&ExtraDataList::GetLight);
			static REL::Relocation<func_t> func{ REL::RelocationID(783539, 2190206) };  // VR: tested
			return func(this, a_light);
		}

		// ExtraModRank's rank, -1 without one.
		[[nodiscard]] std::int32_t GetModRank()
		{
			using func_t = decltype(&ExtraDataList::GetModRank);
			static REL::Relocation<func_t> func{ REL::RelocationID(1431179, 2190169) };  // VR: tested
			return func(this);
		}

		// ExtraMultiBoundRef's reference, null without one.
		[[nodiscard]] TESObjectREFR* GetMultiBoundRef()
		{
			using func_t = decltype(&ExtraDataList::GetMultiBoundRef);
			static REL::Relocation<func_t> func{ REL::RelocationID(1106154, 2190364) };  // VR: tested
			return func(this);
		}

		// ExtraObjectHealth's health, -1 without one.
		[[nodiscard]] float GetObjectHealth()
		{
			using func_t = decltype(&ExtraDataList::GetObjectHealth);
			static REL::Relocation<func_t> func{ REL::RelocationID(1025343, 2190518) };  // VR: tested
			return func(this);
		}

		// The reference this one was made from (ExtraReferenceHandles), an empty handle without one.
		[[nodiscard]] ObjectRefHandle GetOriginalReferenceHandle()
		{
			using func_t = decltype(&ExtraDataList::GetOriginalReferenceHandle);
			static REL::Relocation<func_t> func{ REL::RelocationID(687344, 2190240) };  // VR: tested
			return func(this);
		}

		// Whether ExtraOwnership marks taking it as no crime; false without one.
		[[nodiscard]] bool GetOwnedNoCrime()
		{
			using func_t = decltype(&ExtraDataList::GetOwnedNoCrime);
			static REL::Relocation<func_t> func{ REL::RelocationID(1101391, 2190217) };  // VR: tested
			return func(this);
		}

		// The owner: an owning actor reference's owner, else ExtraOwnership's form; null without one.
		[[nodiscard]] TESForm* GetOwner()
		{
			using func_t = decltype(&ExtraDataList::GetOwner);
			static REL::Relocation<func_t> func{ REL::RelocationID(942243, 2190213) };  // VR: tested
			return func(this);
		}

		// The actor reference that owns it (ExtraOwnership's ownerRefID), null when the owner is a form or none.
		[[nodiscard]] Actor* GetOwnerAsRef()
		{
			using func_t = decltype(&ExtraDataList::GetOwnerAsRef);
			static REL::Relocation<func_t> func{ REL::RelocationID(1194634, 2190215) };  // VR: tested
			return func(this);
		}

		// ExtraPackage's package, null without one.
		[[nodiscard]] TESPackage* GetPackageExtra()
		{
			using func_t = decltype(&ExtraDataList::GetPackageExtra);
			static REL::Relocation<func_t> func{ REL::RelocationID(1032396, 2190242) };  // VR: tested
			return func(this);
		}

		// ExtraPackage's target, an empty handle without one.
		[[nodiscard]] ObjectRefHandle GetPackageExtraTarget()
		{
			using func_t = decltype(&ExtraDataList::GetPackageExtraTarget);
			static REL::Relocation<func_t> func{ REL::RelocationID(1284782, 2190247) };  // VR: tested
			return func(this);
		}

		// ExtraPersistentCell's cell, null without one.
		[[nodiscard]] TESObjectCELL* GetPersistentCell()
		{
			using func_t = decltype(&ExtraDataList::GetPersistentCell);
			static REL::Relocation<func_t> func{ REL::RelocationID(925437, 2190250) };  // VR: tested
			return func(this);
		}

		// The player's crimes against this reference (ExtraPlayerCrimeList), null without one.
		[[nodiscard]] BSSimpleList<Crime*>* GetPlayerCrimeList()
		{
			using func_t = decltype(&ExtraDataList::GetPlayerCrimeList);
			static REL::Relocation<func_t> func{ REL::RelocationID(1457598, 2190248) };  // VR: tested
			return func(this);
		}

		// ExtraPowerArmor's state byte at +28, 7 without one.
		[[nodiscard]] std::int8_t GetPowerArmorState()
		{
			using func_t = decltype(&ExtraDataList::GetPowerArmorState);
			static REL::Relocation<func_t> func{ REL::RelocationID(1297723, 2190605) };  // VR: tested
			return func(this);
		}

		// ExtraFavorite's slot in the favorites menu: -1 for none, -2 when the item isn't a favorite.
		[[nodiscard]] std::int8_t GetQuickkeyIndex()
		{
			using func_t = decltype(&ExtraDataList::GetQuickkeyIndex);
			static REL::Relocation<func_t> func{ REL::RelocationID(520381, 2190190) };  // VR: tested
			return func(this);
		}

		// Gives ExtraSound's handle; false and an invalid handle without one.
		[[nodiscard]] bool GetSound(BSSoundHandle& a_sound)
		{
			using func_t = decltype(&ExtraDataList::GetSound);
			static REL::Relocation<func_t> func{ REL::RelocationID(1232892, 2190234) };  // VR: tested
			return func(this, a_sound);
		}

		// ExtraTeleport's data, null without one.
		[[nodiscard]] DoorTeleportData* GetTeleport()
		{
			using func_t = decltype(&ExtraDataList::GetTeleport);
			static REL::Relocation<func_t> func{ REL::RelocationID(423918, 2190209) };  // VR: tested
			return func(this);
		}

		// ExtraTresPassPackage's package, null without one.
		[[nodiscard]] TrespassPackage* GetTrespassPackage()
		{
			using func_t = decltype(&ExtraDataList::GetTrespassPackage);
			static REL::Relocation<func_t> func{ REL::RelocationID(234662, 2190245) };  // VR: tested
			return func(this);
		}

		// Whether ExtraOwnership names an owner reference (ownerRefID not 0).
		[[nodiscard]] bool HasOwnerRef()
		{
			using func_t = decltype(&ExtraDataList::HasOwnerRef);
			static REL::Relocation<func_t> func{ REL::RelocationID(1367010, 2190216) };  // VR: tested
			return func(this);
		}

		// Whether a quest alias holds the item: through the original reference's aliases first, then its own.
		[[nodiscard]] bool HasQuestObjectAlias()
		{
			using func_t = decltype(&ExtraDataList::HasQuestObjectAlias);
			static REL::Relocation<func_t> func{ REL::RelocationID(1265713, 2190568) };  // VR: tested
			return func(this);
		}

		// Takes an actor off ExtraFollower's list; the extra stays. Holds the write lock.
		void RemoveFollower(const ActorHandle& a_follower)
		{
			using func_t = decltype(&ExtraDataList::RemoveFollower);
			static REL::Relocation<func_t> func{ REL::RelocationID(515654, 2190163) };  // VR: tested
			return func(this, a_follower);
		}

		// Drops the keyword's override from ExtraKeywords, and the extra when it is left empty. Holds the write lock.
		void RemoveKeywordOverride(BGSKeyword& a_keyword)
		{
			using func_t = decltype(&ExtraDataList::RemoveKeywordOverride);
			static REL::Relocation<func_t> func{ REL::RelocationID(139574, 2190175) };  // VR: tested
			return func(this, a_keyword);
		}

		// Sets ExtraAttachRefChildren's initial transform, adding the extra.
		void SetAttachNodeInitialTransform(const NiTransform& a_transform)
		{
			using func_t = decltype(&ExtraDataList::SetAttachNodeInitialTransform);
			static REL::Relocation<func_t> func{ REL::RelocationID(1531135, 2190277) };  // VR: tested
			return func(this, a_transform);
		}

		// Copies a_data into ExtraCreatureAwakeSound, adding it; null, or data with no sound, the default volume and state 0, removes it.
		void SetCreatureAwakeSound(const BGSAwakeSoundData* a_data)
		{
			using func_t = decltype(&ExtraDataList::SetCreatureAwakeSound);
			static REL::Relocation<func_t> func{ REL::RelocationID(1032172, 2190132) };  // VR: tested
			return func(this, a_data);
		}

		// Sets ExtraDecalGroup, adding it; null removes it. The extra owns the group: it frees the one it replaces, so give it one from the game's heap.
		void SetDecalGroup(BGSDecalGroup* a_group)
		{
			using func_t = decltype(&ExtraDataList::SetDecalGroup);
			static REL::Relocation<func_t> func{ REL::RelocationID(1020290, 2190292) };  // VR: tested
			return func(this, a_group);
		}

		/**
		 * Makes a_owner (a TESNPC, a TESFaction or an Actor) the owner, null for none, a_noCrime when taking it is no
		 * crime (ExtraOwnership). A form made in the game is refused, but for a reference.
		 */
		void SetOwnership(TESForm* a_owner, bool a_noCrime)
		{
			using func_t = decltype(&ExtraDataList::SetOwnership);
			static REL::Relocation<func_t> func{ REL::RelocationID(772604, 2190115) };  // VR: verified
			return func(this, a_owner, a_noCrime);
		}

		// Sets ExtraEncounterZone, adding it; null removes it. Holds the write lock.
		void SetEncounterZone(BGSEncounterZone* a_zone)
		{
			using func_t = decltype(&ExtraDataList::SetEncounterZone);
			static REL::Relocation<func_t> func{ REL::RelocationID(1254509, 2190357) };  // VR: tested
			return func(this, a_zone);
		}

		// Sets ExtraHeadingTarget to a_target, adding it; a handle that names no reference removes it.
		void SetHeadTrackTargetExtra(const ObjectRefHandle& a_target)
		{
			using func_t = decltype(&ExtraDataList::SetHeadTrackTargetExtra);
			static REL::Relocation<func_t> func{ REL::RelocationID(1370082, 2190197) };  // VR: tested
			return func(this, a_target);
		}

		// Sets ExtraLevCreaModifier, adding it; 4 removes it.
		void SetLevCreaModifier(std::int32_t a_modifier)
		{
			using func_t = decltype(&ExtraDataList::SetLevCreaModifier);
			static REL::Relocation<func_t> func{ REL::RelocationID(780729, 2190333) };  // VR: tested
			return func(this, a_modifier);
		}

		// Sets ExtraLocation's location, adding the extra; null removes it.
		void SetLocation(BGSLocation* a_location)
		{
			using func_t = decltype(&ExtraDataList::SetLocation);
			static REL::Relocation<func_t> func{ REL::RelocationID(3318, 2190359) };  // VR: tested
			return func(this, a_location);
		}

		// Sets ExtraModRank, adding it; -1 removes it.
		void SetModRank(std::int32_t a_rank)
		{
			using func_t = decltype(&ExtraDataList::SetModRank);
			static REL::Relocation<func_t> func{ REL::RelocationID(1165459, 2190170) };  // VR: tested
			return func(this, a_rank);
		}

		// Sets ExtraPowerArmor's state byte at +28; does nothing without one.
		void SetPowerArmorState(std::int8_t a_state)
		{
			using func_t = decltype(&ExtraDataList::SetPowerArmorState);
			static REL::Relocation<func_t> func{ REL::RelocationID(1031639, 2190606) };  // VR: tested
			return func(this, a_state);
		}

		// Fills ExtraRagDollData from a_ref's ragdoll, adding the extra; null removes it.
		void SetRagDollData(TESObjectREFR* a_ref)
		{
			using func_t = decltype(&ExtraDataList::SetRagDollData);
			static REL::Relocation<func_t> func{ REL::RelocationID(121210, 2190149) };  // VR: tested
			return func(this, a_ref);
		}

		// Sets ExtraSound's handle, adding the extra; a handle with soundID -1 removes it. It neither plays nor stops the sound.
		void SetSound(const BSSoundHandle& a_sound)
		{
			using func_t = decltype(&ExtraDataList::SetSound);
			static REL::Relocation<func_t> func{ REL::RelocationID(1219092, 2190131) };  // VR: tested
			return func(this, a_sound);
		}

		// Adds ExtraStartingPosition from a_ref's position, angle and location if there is none; returns the extra. Holds the write lock.
		ExtraStartingPosition* SetStartingPositionPtr(TESObjectREFR* a_ref)
		{
			using func_t = decltype(&ExtraDataList::SetStartingPositionPtr);
			static REL::Relocation<func_t> func{ REL::RelocationID(1507957, 2190105) };  // VR: tested
			return func(this, a_ref);
		}

		// Sets ExtraTimeLeft, adding it.
		void SetTimeLeft(float a_time)
		{
			using func_t = decltype(&ExtraDataList::SetTimeLeft);
			static REL::Relocation<func_t> func{ REL::RelocationID(1273893, 2190126) };  // VR: tested
			return func(this, a_time);
		}

		// Adds a_child to ExtraAttachRefChildren's list if it isn't there, adding the extra; an empty handle does nothing.
		void AddAttachRefChild(const ObjectRefHandle& a_child)
		{
			using func_t = decltype(&ExtraDataList::AddAttachRefChild);
			static REL::Relocation<func_t> func{ REL::RelocationID(546704, 2190278) };  // VR: tested
			return func(this, a_child);
		}

		/**
		 * a_parent's entry in ExtraActivateRef, null without one. When there is none but ExtraMissingRefIDs keeps
		 * a_parent's form ID, the entry is made from it (and the extra with it).
		 */
		REF_ACTIVATE_DATA* GetActivateData(TESObjectREFR* a_parent)
		{
			using func_t = decltype(&ExtraDataList::GetActivateData);
			static REL::Relocation<func_t> func{ REL::RelocationID(427143, 2190316) };  // VR: tested
			return func(this, a_parent);
		}

		// The references that activate this one (ExtraActivateRef's list), null without one.
		[[nodiscard]] BSSimpleList<REF_ACTIVATE_DATA*>* GetActivateParentList()
		{
			using func_t = decltype(&ExtraDataList::GetActivateParentList);
			static REL::Relocation<func_t> func{ REL::RelocationID(693672, 2190315) };  // VR: tested
			return func(this);
		}

		// Copies ExtraAttachRefChildren's initial transform; false, a_transform untouched, without one or before it is set.
		[[nodiscard]] bool GetAttachNodeInitialTransform(NiTransform& a_transform)
		{
			using func_t = decltype(&ExtraDataList::GetAttachNodeInitialTransform);
			static REL::Relocation<func_t> func{ REL::RelocationID(574099, 2190276) };  // VR: tested
			return func(this, a_transform);
		}

		/**
		 * The references attached to this one (ExtraAttachRefChildren's list), newest first; null without the extra.
		 */
		[[nodiscard]] BSSimpleList<ObjectRefHandle>* GetAttachRefChildren()
		{
			using func_t = decltype(&ExtraDataList::GetAttachRefChildren);
			static REL::Relocation<func_t> func{ REL::RelocationID(839976, 2190275) };  // VR: verified
			return func(this);
		}

		/**
		 * The first playable weapon an actor dropped (ExtraDroppedItemList), other than a staff, and of a_object when
		 * given; null without one. Entries whose reference is gone are taken off the list on the way.
		 */
		void GetDroppedWeapon(NiPointer<TESObjectREFR>& a_weapon, TESBoundObject* a_object)
		{
			using func_t = decltype(&ExtraDataList::GetDroppedWeapon);
			static REL::Relocation<func_t> func{ REL::RelocationID(557351, 2190286) };  // VR: tested
			return func(this, a_weapon, a_object);
		}

		/**
		 * ExtraEnableStateParent's parent, an empty handle without one. A parent that has no handle yet is looked up by
		 * the form ID ExtraMissingRefIDs keeps, and its handle kept in the extra.
		 */
		[[nodiscard]] ObjectRefHandle GetEnableStateParent()
		{
			using func_t = decltype(&ExtraDataList::GetEnableStateParent);
			static REL::Relocation<func_t> func{ REL::RelocationID(843058, 2190261) };  // VR: tested
			return func(this);
		}

		// Gives ExtraInputEnableLayer's layer, an empty pointer without one.
		void GetInputEnableLayer(BSTSmartPointer<BSInputEnableLayer>& a_layer)
		{
			using func_t = decltype(&ExtraDataList::GetInputEnableLayer);
			static REL::Relocation<func_t> func{ REL::RelocationID(134448, 2190628) };  // VR: tested
			return func(this, a_layer);
		}

		/**
		 * Whether ExtraKeywords overrides a_keyword; a_has then says whether the override gives it (true) or takes it
		 * away. Holds the read lock.
		 */
		[[nodiscard]] bool GetKeywordOverride(BGSKeyword& a_keyword, bool& a_has)
		{
			using func_t = decltype(&ExtraDataList::GetKeywordOverride);
			static REL::Relocation<func_t> func{ REL::RelocationID(658181, 2190176) };  // VR: tested
			return func(this, a_keyword, a_has);
		}

		// ExtraLastFinishedSequence's sequence name, null without one.
		[[nodiscard]] const char* GetLastFinishedSequence()
		{
			using func_t = decltype(&ExtraDataList::GetLastFinishedSequence);
			static REL::Relocation<func_t> func{ REL::RelocationID(393386, 2190252) };  // VR: tested
			return func(this);
		}

		// The master room of a room reference, followed through the rooms ExtraRoomRefData links; an empty handle without one.
		[[nodiscard]] ObjectRefHandle GetMasterRoom()
		{
			using func_t = decltype(&ExtraDataList::GetMasterRoom);
			static REL::Relocation<func_t> func{ REL::RelocationID(1577275, 2190391) };  // VR: tested
			return func(this);
		}

		// ExtraPackage's index (at +20), 0 without one.
		[[nodiscard]] std::int32_t GetPackageExtraIndex()
		{
			using func_t = decltype(&ExtraDataList::GetPackageExtraIndex);
			static REL::Relocation<func_t> func{ REL::RelocationID(1550893, 2190246) };  // VR: tested
			return func(this);
		}

		// ExtraRagDollData's data, null without one.
		[[nodiscard]] RagDollData* GetRagDollData()
		{
			using func_t = decltype(&ExtraDataList::GetRagDollData);
			static REL::Relocation<func_t> func{ REL::RelocationID(659793, 2190251) };  // VR: tested
			return func(this);
		}

		// The lighting template of the room data ExtraRoomRefData points to, null without one.
		[[nodiscard]] BGSLightingTemplate* GetRoomLightingTemplate()
		{
			using func_t = decltype(&ExtraDataList::GetRoomLightingTemplate);
			static REL::Relocation<func_t> func{ REL::RelocationID(74405, 2190392) };  // VR: tested
			return func(this);
		}

		// Copies the light of a spell effect (ExtraMagicLight); false, a_light untouched, without one.
		[[nodiscard]] bool GetSpellEffectLight(REFR_LIGHT& a_light)
		{
			using func_t = decltype(&ExtraDataList::GetSpellEffectLight);
			static REL::Relocation<func_t> func{ REL::RelocationID(1388758, 2190350) };  // VR: tested
			return func(this, a_light);
		}

		// The name (at +28) of the form ExtraTeleportName holds; an empty string without one.
		[[nodiscard]] const BSFixedString& GetTeleportName()
		{
			using func_t = decltype(&ExtraDataList::GetTeleportName);
			static REL::Relocation<func_t> func{ REL::RelocationID(127509, 2190253) };  // VR: tested
			return func(this);
		}

		/**
		 * Whether a quest alias holding the item has a_keyword: the aliases on the original reference's list
		 * (ExtraReferenceHandles) when that reference has form flag 0x20, else on its own.
		 */
		[[nodiscard]] bool HasKeyWordOnAlias(BGSKeyword* a_keyword)
		{
			using func_t = decltype(&ExtraDataList::HasKeyWordOnAlias);
			static REL::Relocation<func_t> func{ REL::RelocationID(1452227, 2190567) };  // VR: tested
			return func(this, a_keyword);
		}

		// Whether a copy of a list carries a_extra, by its type (a table of the engine's); true for null.
		[[nodiscard]] static bool IsCopyableExtra(const BSExtraData* a_extra)
		{
			using func_t = decltype(&ExtraDataList::IsCopyableExtra);
			static REL::Relocation<func_t> func{ REL::RelocationID(798256, 2190090) };  // VR: tested
			return func(a_extra);
		}

		// Takes a_parent's entry out of ExtraActivateRef, and the extra when its list is left empty.
		void RemoveActivateParent(TESObjectREFR* a_parent)
		{
			using func_t = decltype(&ExtraDataList::RemoveActivateParent);
			static REL::Relocation<func_t> func{ REL::RelocationID(904315, 2190318) };  // VR: tested
			return func(this, a_parent);
		}

		/**
		 * Takes a_item off ExtraDroppedItemList, and the extra when its list is left empty (under the write lock). Does
		 * nothing when the handle names no reference.
		 */
		void RemoveDroppedItem(const ObjectRefHandle& a_item)
		{
			using func_t = decltype(&ExtraDataList::RemoveDroppedItem);
			static REL::Relocation<func_t> func{ REL::RelocationID(132132, 2190285) };  // VR: tested
			return func(this, a_item);
		}

		// Sets ExtraAcousticParent's parent, adding it; an empty handle removes it.
		void SetAcousticParent(const ObjectRefHandle& a_parent)
		{
			using func_t = decltype(&ExtraDataList::SetAcousticParent);
			static REL::Relocation<func_t> func{ REL::RelocationID(1268274, 2190355) };  // VR: tested
			return func(this, a_parent);
		}

		// Sets ExtraAttachRef's reference, adding it; an empty handle removes it.
		void SetAttachRef(const ObjectRefHandle& a_ref)
		{
			using func_t = decltype(&ExtraDataList::SetAttachRef);
			static REL::Relocation<func_t> func{ REL::RelocationID(149016, 2190274) };  // VR: tested
			return func(this, a_ref);
		}

		// Sets ExtraEnableStateParent's parent, adding it; an empty handle removes it.
		void SetEnableStateParent(const ObjectRefHandle& a_parent)
		{
			using func_t = decltype(&ExtraDataList::SetEnableStateParent);
			static REL::Relocation<func_t> func{ REL::RelocationID(483705, 2190262) };  // VR: tested
			return func(this, a_parent);
		}

		// Sets ExtraLastFinishedSequence's name, adding it; null removes it.
		void SetLastFinishedSequence(const char* a_sequence)
		{
			using func_t = decltype(&ExtraDataList::SetLastFinishedSequence);
			static REL::Relocation<func_t> func{ REL::RelocationID(1196039, 2190156) };  // VR: tested
			return func(this, a_sequence);
		}

		// Sets ExtraLeveledItem's leveled list, adding it.
		void SetLevelItemExtra(TESFormID a_levItem)
		{
			using func_t = decltype(&ExtraDataList::SetLevelItemExtra);
			static REL::Relocation<func_t> func{ REL::RelocationID(960483, 2190146) };  // VR: tested
			return func(this, a_levItem);
		}

		/**
		 * Links a_ref under a_keyword in ExtraLinkedRef, adding the extra; a null a_ref unlinks the keyword's reference.
		 * ExtraLinkedRef::SetLinkedRef takes the rest: a_asPointer keeps a_ref as a pointer even where the link is kept by ID.
		 */
		void SetLinkedRefData(TESObjectREFR* a_ref, BGSKeyword* a_keyword, bool a_asPointer)
		{
			using func_t = decltype(&ExtraDataList::SetLinkedRefData);
			static REL::Relocation<func_t> func{ REL::RelocationID(1307757, 2190307) };  // VR: tested
			return func(this, a_ref, a_keyword, a_asPointer);
		}

		// Sets ExtraLockList's form, adding it; null removes it.
		void SetLockList(TESForm* a_list)
		{
			using func_t = decltype(&ExtraDataList::SetLockList);
			static REL::Relocation<func_t> func{ REL::RelocationID(1466736, 2190184) };  // VR: tested
			return func(this, a_list);
		}

		// Sets ExtraMultiBound's multibound, which it holds a reference to, adding it; null removes it.
		void SetMultiBound(BSMultiBound* a_multiBound)
		{
			using func_t = decltype(&ExtraDataList::SetMultiBound);
			static REL::Relocation<func_t> func{ REL::RelocationID(1158198, 2190369) };  // VR: tested
			return func(this, a_multiBound);
		}

		// Sets ExtraMultiBoundData's data, adding it; null removes it. The extra owns the data: it deletes the one it replaces.
		void SetMultiBoundData(MultiBoundMarkerData* a_data)
		{
			using func_t = decltype(&ExtraDataList::SetMultiBoundData);
			static REL::Relocation<func_t> func{ REL::RelocationID(387629, 2190367) };  // VR: tested
			return func(this, a_data);
		}

		// Sets ExtraPoison's poison and doses (0 counts as 1), adding it.
		void SetPoison(AlchemyItem* a_poison, std::uint32_t a_count)
		{
			using func_t = decltype(&ExtraDataList::SetPoison);
			static REL::Relocation<func_t> func{ REL::RelocationID(525246, 2190348) };  // VR: tested
			return func(this, a_poison, a_count);
		}

		// Sets ExtraRandomTeleportMarker's reference, adding it; null removes it.
		void SetRandomTeleportMarker(TESObjectREFR* a_marker)
		{
			using func_t = decltype(&ExtraDataList::SetRandomTeleportMarker);
			static REL::Relocation<func_t> func{ REL::RelocationID(1324420, 2190297) };  // VR: tested
			return func(this, a_marker);
		}

		// Sets ExtraRoom's room, which it holds a reference to, adding it; null removes it.
		void SetRoom(BSMultiBoundRoom* a_room)
		{
			using func_t = decltype(&ExtraDataList::SetRoom);
			static REL::Relocation<func_t> func{ REL::RelocationID(477817, 2190375) };  // VR: tested
			return func(this, a_room);
		}

		// Sets ExtraSceneData's scene, adding it; null removes it.
		void SetSceneExtra(BGSScene* a_scene)
		{
			using func_t = decltype(&ExtraDataList::SetSceneExtra);
			static REL::Relocation<func_t> func{ REL::RelocationID(552957, 2190342) };  // VR: tested
			return func(this, a_scene);
		}

		// Sets ExtraCellWaterType's water, adding it; null removes it.
		void SetWaterType(TESWaterForm* a_water)
		{
			using func_t = decltype(&ExtraDataList::SetWaterType);
			static REL::Relocation<func_t> func{ REL::RelocationID(1473148, 2190290) };  // VR: tested
			return func(this, a_water);
		}

		/**
		 * Adds a_parent to ExtraActivateRef's activate parents, adding the extra; nothing for null or one it has.
		 */
		void AddActivateParent(TESObjectREFR* a_parent)
		{
			using func_t = decltype(&ExtraDataList::AddActivateParent);
			static REL::Relocation<func_t> func{ REL::RelocationID(666034, 2190317) };  // VR: verified
			return func(this, a_parent);
		}

		/**
		 * Adds a_quest's a_alias, with its packages, to ExtraAliasInstanceArray, adding the extra.
		 */
		void AddAliasToExtraInstanceArray(TESQuest* a_quest, BGSRefAlias* a_alias, BSTArray<TESPackage*>* a_packages)
		{
			using func_t = decltype(&ExtraDataList::AddAliasToExtraInstanceArray);
			static REL::Relocation<func_t> func{ REL::RelocationID(1399976, 2190563) };  // VR: tested
			return func(this, a_quest, a_alias, a_packages);
		}

		/**
		 * ExtraDismemberedLimbs, added first when the list has none.
		 */
		ExtraDismemberedLimbs* AddDismembermentExtra()
		{
			using func_t = decltype(&ExtraDataList::AddDismembermentExtra);
			static REL::Relocation<func_t> func{ REL::RelocationID(863330, 2190530) };  // VR: verified
			return func(this);
		}

		/**
		 * Adds a_item to ExtraDroppedItemList, adding the extra; nothing for null.
		 */
		void AddDroppedItem(TESObjectREFR* a_item)
		{
			using func_t = decltype(&ExtraDataList::AddDroppedItem);
			static REL::Relocation<func_t> func{ REL::RelocationID(1116615, 2190284) };  // VR: tested
			return func(this, a_item);
		}

		/**
		 * Adds a_child to ExtraEnableStateChildren, adding the extra; nothing for an empty handle.
		 */
		void AddEnableStateChild(const ObjectRefHandle& a_child)
		{
			using func_t = decltype(&ExtraDataList::AddEnableStateChild);
			static REL::Relocation<func_t> func{ REL::RelocationID(1506805, 2190271) };  // VR: tested
			return func(this, a_child);
		}

		/**
		 * Adds the followers of a_followers to this list's ExtraFollower, adding the extra; no check for ones it lists already.
		 */
		void AddFollowersUnchecked(ExtraFollower* a_followers)
		{
			using func_t = decltype(&ExtraDataList::AddFollowersUnchecked);
			static REL::Relocation<func_t> func{ REL::RelocationID(1154655, 2190159) };  // VR: tested
			return func(this, a_followers);
		}

		/**
		 * Counts a hit from a friend in ExtraFriendHits, adding the extra. Returns how many hits it now holds.
		 */
		std::int32_t AddFriendHit()
		{
			using func_t = decltype(&ExtraDataList::AddFriendHit);
			static REL::Relocation<func_t> func{ REL::RelocationID(240588, 2190194) };  // VR: tested
			return func(this);
		}

		/**
		 * Adds a_portal to the portals ExtraRoomRefData links this room marker to.
		 */
		void AddRoomLinkedPortalRef(const ObjectRefHandle& a_portal)
		{
			using func_t = decltype(&ExtraDataList::AddRoomLinkedPortalRef);
			static REL::Relocation<func_t> func{ REL::RelocationID(1352130, 2190385) };  // VR: tested
			return func(this, a_portal);
		}

		/**
		 * Adds a_room to the rooms ExtraRoomRefData links this room marker to.
		 */
		void AddRoomLinkedRoomRef(const ObjectRefHandle& a_room)
		{
			using func_t = decltype(&ExtraDataList::AddRoomLinkedRoomRef);
			static REL::Relocation<func_t> func{ REL::RelocationID(1193445, 2190383) };  // VR: tested
			return func(this, a_room);
		}

		/**
		 * Whether the reference has a_keyword once ExtraKeywords' override for it is applied to a_has, its base's answer.
		 */
		[[nodiscard]] bool ApplyKeywordOverrides(BGSKeyword& a_keyword, bool a_has)
		{
			using func_t = bool (ExtraDataList::*)(BGSKeyword&, bool);
			static REL::Relocation<func_t> func{ REL::RelocationID(737695, 2190177) };  // VR: tested
			return func(this, a_keyword, a_has);
		}

		/**
		 * Applies ExtraKeywords' overrides to a_keywords, the base's keywords: adds and removes as they say.
		 */
		void ApplyKeywordOverrides(BSScrapArray<BGSKeyword*>& a_keywords)
		{
			using func_t = void (ExtraDataList::*)(BSScrapArray<BGSKeyword*>&);
			static REL::Relocation<func_t> func{ REL::RelocationID(1255690, 2190178) };  // VR: tested
			return func(this, a_keywords);
		}

		/**
		 * Runs ExtraRunOncePacks' day check for a_day, which takes packages off the list.
		 */
		void CheckRemoveRunOnceDayPackage(std::int8_t a_day)
		{
			using func_t = decltype(&ExtraDataList::CheckRemoveRunOnceDayPackage);
			static REL::Relocation<func_t> func{ REL::VariantID(86279, 2190258, 0x8C830) };  // VR: tested
			return func(this, a_day);
		}

		/**
		 * Clears ExtraTextDisplayData when its message and owner quest are a_message and a_quest; a_object is the item it names.
		 */
		void ClearMatchingTextData(BGSMessage* a_message, TESQuest* a_quest, TESBoundObject* a_object)
		{
			using func_t = decltype(&ExtraDataList::ClearMatchingTextData);
			static REL::Relocation<func_t> func{ REL::RelocationID(301522, 2190168) };  // VR: tested
			return func(this, a_message, a_quest, a_object);
		}

		/**
		 * ExtraAcousticParent's reference; an empty handle without the extra.
		 */
		[[nodiscard]] ObjectRefHandle GetAcousticParent()
		{
			using func_t = decltype(&ExtraDataList::GetAcousticParent);
			static REL::Relocation<func_t> func{ REL::VariantID(656982, 2190354, 0x90C90) };  // VR: tested
			return func(this);
		}

		/**
		 * The delay of the activate parent a_parent in ExtraActivateRef, 0 when it isn't one.
		 */
		[[nodiscard]] float GetActivateDelay(TESObjectREFR* a_parent)
		{
			using func_t = decltype(&ExtraDataList::GetActivateDelay);
			static REL::Relocation<func_t> func{ REL::RelocationID(718193, 2190319) };  // VR: tested
			return func(this, a_parent);
		}

		/**
		 * ExtraActivateLoopSound's sound handle into a_sound; an empty handle without the extra.
		 */
		void GetActivateLoopSound(BSSoundHandle& a_sound)
		{
			using func_t = decltype(&ExtraDataList::GetActivateLoopSound);
			static REL::Relocation<func_t> func{ REL::VariantID(1046280, 2190237, 0x8C190) };  // VR: tested
			return func(this, a_sound);
		}

		/**
		 * ExtraHavokAnim's animation graph manager into a_manager; whether a_manager holds one after.
		 */
		[[nodiscard]] bool GetAnimationGraphManager(BSTSmartPointer<BSAnimationGraphManager>& a_manager)
		{
			using func_t = decltype(&ExtraDataList::GetAnimationGraphManager);
			static REL::Relocation<func_t> func{ REL::VariantID(1502204, 2190203, 0x8B910) };  // VR: tested
			return func(this, a_manager);
		}

		/**
		 * ExtraBiped's biped, or an empty pointer without the extra.
		 */
		[[nodiscard]] const BSTSmartPointer<BipedAnim>& GetBiped()
		{
			using func_t = decltype(&ExtraDataList::GetBiped);
			static REL::Relocation<func_t> func{ REL::VariantID(1315203, 2190205, 0x8B9F0) };  // VR: tested
			return func(this);
		}

		/**
		 * ExtraCachedScale's 3D scale, 1 without the extra.
		 */
		[[nodiscard]] float GetCached3DScale()
		{
			using func_t = decltype(&ExtraDataList::GetCached3DScale);
			static REL::Relocation<func_t> func{ REL::VariantID(448287, 2190231, 0x8C020) };  // VR: tested
			return func(this);
		}

		/**
		 * ExtraCachedScale's reference scale, 1 without the extra.
		 */
		[[nodiscard]] float GetCachedRefScale()
		{
			using func_t = decltype(&ExtraDataList::GetCachedRefScale);
			static REL::Relocation<func_t> func{ REL::VariantID(182724, 2190232, 0x8C050) };  // VR: tested
			return func(this);
		}

		/**
		 * ExtraCount's count: how many items the stack holds; 1 without the extra.
		 */
		[[nodiscard]] std::int16_t GetCount()
		{
			using func_t = decltype(&ExtraDataList::GetCount);
			static REL::Relocation<func_t> func{ REL::RelocationID(1512810, 2190227) };  // VR: tested
			return func(this);
		}

		/**
		 * ExtraDecalGroup's decal group, null without the extra (og's GetDecalGroup is this; VR inlines it).
		 */
		[[nodiscard]] BGSDecalGroup* GetDecalGroup() const
		{
			const auto extra = GetByType<ExtraDecalGroup>();
			return extra ? extra->decalGroup : nullptr;
		}

		/**
		 * The first shield, torch or staff on ExtraDroppedItemList, into a_item; entries whose reference is gone are taken off.
		 */
		void GetDroppedShieldTorchStaff(NiPointer<TESObjectREFR>& a_item)
		{
			using func_t = decltype(&ExtraDataList::GetDroppedShieldTorchStaff);
			static REL::Relocation<func_t> func{ REL::RelocationID(968325, 2190288) };  // VR: tested
			return func(this, a_item);
		}

		/**
		 * ExtraStartingPosition's location, null without the extra.
		 */
		[[nodiscard]] BGSLocation* GetEditorLocation()
		{
			using func_t = decltype(&ExtraDataList::GetEditorLocation);
			static REL::Relocation<func_t> func{ REL::RelocationID(1399509, 2190360) };  // VR: tested
			return func(this);
		}

		/**
		 * ExtraEmittanceSource's light or region, null without the extra.
		 */
		[[nodiscard]] TESForm* GetEmittanceSource()
		{
			using func_t = decltype(&ExtraDataList::GetEmittanceSource);
			static REL::Relocation<func_t> func{ REL::RelocationID(1558875, 2190362) };  // VR: tested
			return func(this);
		}

		/**
		 * The references whose enable state follows this one (ExtraEnableStateChildren's list); null without the extra.
		 */
		[[nodiscard]] BSSimpleList<ObjectRefHandle>* GetEnableStateChildren()
		{
			using func_t = decltype(&ExtraDataList::GetEnableStateChildren);
			static REL::Relocation<func_t> func{ REL::RelocationID(190522, 2190270) };  // VR: tested
			return func(this);
		}

		/**
		 * ExtraEncounterZone's zone, null without the extra (the reference's own, not its cell's).
		 */
		[[nodiscard]] BGSEncounterZone* GetEncounterZone()
		{
			using func_t = decltype(&ExtraDataList::GetEncounterZone);
			static REL::Relocation<func_t> func{ REL::RelocationID(1520699, 2190356) };  // VR: tested
			return func(this);
		}

		/**
		 * Overrides the essential flag of an actor's record (ExtraEssentialProtected), as a script's SetEssential. The actor
		 * follows it from Actor::CalculateEssentialProtected on.
		 */
		void SetEssentialOverridden(bool a_essential)
		{
			using func_t = decltype(&ExtraDataList::SetEssentialOverridden);
			static REL::Relocation<func_t> func{ REL::VariantID(328650, 2190653, 0x9C590) };  // VR: verified
			return func(this, a_essential);
		}

		/**
		 * Whether ExtraEssentialProtected overrides the essential flag; its value into a_essential when it does.
		 */
		[[nodiscard]] bool GetEssentialOverridden(bool& a_essential)
		{
			using func_t = decltype(&ExtraDataList::GetEssentialOverridden);
			static REL::Relocation<func_t> func{ REL::RelocationID(1565696, 2190651) };  // VR: tested
			return func(this, a_essential);
		}

		/**
		 * ExtraRefInvestedGold's gold, 0 without the extra.
		 */
		[[nodiscard]] std::uint32_t GetExtraInvestedGold()
		{
			using func_t = decltype(&ExtraDataList::GetExtraInvestedGold);
			static REL::Relocation<func_t> func{ REL::RelocationID(487554, 2190655) };  // VR: tested
			return func(this);
		}

		/**
		 * The day ExtraRunOncePacks recorded for a_package; -1 when it has none.
		 */
		[[nodiscard]] std::int8_t GetExtraRunOnceDay(TESPackage* a_package)
		{
			using func_t = decltype(&ExtraDataList::GetExtraRunOnceDay);
			static REL::Relocation<func_t> func{ REL::VariantID(286379, 2190256, 0x8C630) };  // VR: tested
			return func(this, a_package);
		}

		/**
		 * How many hits from friends ExtraFriendHits counts (it updates its list first); 0 without the extra.
		 */
		[[nodiscard]] std::uint32_t GetFriendHitCount()
		{
			using func_t = decltype(&ExtraDataList::GetFriendHitCount);
			static REL::Relocation<func_t> func{ REL::RelocationID(1197762, 2190195) };  // VR: tested
			return func(this);
		}

		/**
		 * ExtraGlobal's global (the owner's rank or a quest global), null without the extra.
		 */
		[[nodiscard]] TESGlobal* GetGlobal()
		{
			using func_t = decltype(&ExtraDataList::GetGlobal);
			static REL::Relocation<func_t> func{ REL::RelocationID(569442, 2190219) };  // VR: tested
			return func(this);
		}

		/**
		 * ExtraHeadTrackTarget's target; an empty handle without the extra.
		 */
		[[nodiscard]] ObjectRefHandle GetHeadTrackTargetExtra()
		{
			using func_t = decltype(&ExtraDataList::GetHeadTrackTargetExtra);
			static REL::Relocation<func_t> func{ REL::RelocationID(213209, 2190198) };  // VR: tested
			return func(this);
		}

		/**
		 * Whether a_ref is a playable weapon: its base is a weapon whose type isn't 8, and its instance data (or the base's
		 * data) lacks the non-playable flag.
		 */
		[[nodiscard]] static bool GetIsPlayableDroppedWeapon(TESObjectREFR& a_ref)
		{
			using func_t = decltype(&ExtraDataList::GetIsPlayableDroppedWeapon);
			static REL::Relocation<func_t> func{ REL::RelocationID(1500857, 2190287) };  // VR: tested
			return func(a_ref);
		}

		/**
		 * ExtraLeveledItemBase's leveled list, null without the extra.
		 */
		[[nodiscard]] TESLevItem* GetLeveledItemBase()
		{
			using func_t = decltype(&ExtraDataList::GetLeveledItemBase);
			static REL::Relocation<func_t> func{ REL::RelocationID(1138077, 2190298) };  // VR: tested
			return func(this);
		}

		/**
		 * ExtraLightData's end distance cap, 0 without the extra.
		 */
		[[nodiscard]] float GetLightEndDistanceCap()
		{
			using func_t = decltype(&ExtraDataList::GetLightEndDistanceCap);
			static REL::Relocation<func_t> func{ REL::RelocationID(254865, 2190409) };  // VR: tested
			return func(this);
		}

		/**
		 * The occlusion plane linked on side a_index of ExtraOcclusionPlaneRefData; an empty handle without one.
		 */
		[[nodiscard]] ObjectRefHandle GetLinkedPlaneRef(std::int32_t a_index)
		{
			using func_t = decltype(&ExtraDataList::GetLinkedPlaneRef);
			static REL::Relocation<func_t> func{ REL::VariantID(1341439, 2190376, 0x91C70) };  // VR: tested
			return func(this, a_index);
		}

		/**
		 * ExtraOcclusionPlaneRefData's data (GetLinkedPlaneRef reads it), null without the extra.
		 */
		[[nodiscard]] OcclusionPlaneLinkedRefData* GetOcclusionPlaneLinkedRefData()
		{
			using func_t = decltype(&ExtraDataList::GetOcclusionPlaneLinkedRefData);
			static REL::Relocation<func_t> func{ REL::RelocationID(1234764, 2190378) };  // VR: tested
			return func(this);
		}

		/**
		 * Gives ExtraOcclusionPlaneRefData a_data, adding the extra when there is none; the extra owns it and frees the
		 * data it held with the game's heap (MemoryManager), so a_data must come from there. Null removes the extra.
		 */
		void SetOcclusionPlaneLinkedRefData(OcclusionPlaneLinkedRefData* a_data)
		{
			using func_t = decltype(&ExtraDataList::SetOcclusionPlaneLinkedRefData);
			static REL::Relocation<func_t> func{ REL::RelocationID(968566, 2190379) };  // VR: tested
			return func(this, a_data);
		}

		/**
		 * Calls a_functor for each reference ExtraLinkedRefChildren lists (the references linked to this one), with the
		 * link's keyword. Every child is visited, whatever Visit returns.
		 */
		void ForEachLinkedRefChild(TESObjectREFRDef::ILinkedReferenceFunctor& a_functor)
		{
			using func_t = decltype(&ExtraDataList::ForEachLinkedRefChild);
			static REL::Relocation<func_t> func{ REL::RelocationID(123095, 2190310) };  // VR: tested
			return func(this, a_functor);
		}

		/**
		 * ExtraAliasInstanceArray::ForEachAlias on this list, or on the list of the reference ExtraReferenceHandles names
		 * when that reference's form flag 0x20 is set.
		 */
		void ForEachAliasInExtraInstanceArray(TESObjectREFRDef::IAliasFunctor& a_functor)
		{
			using func_t = decltype(&ExtraDataList::ForEachAliasInExtraInstanceArray);
			static REL::Relocation<func_t> func{ REL::RelocationID(494990, 2190566) };  // VR: tested
			return func(this, a_functor);
		}

		/**
		 * The reference linked by a_keyword (null: the link without a keyword): a quest alias's linked-reference override
		 * (ExtraAliasInstanceArray) first, else ExtraLinkedRef's link. No build reads a_unused.
		 */
		[[nodiscard]] TESObjectREFR* GetLinkedRef(BGSKeyword* a_keyword, bool a_unused = false)
		{
			using func_t = decltype(&ExtraDataList::GetLinkedRef);
			static REL::Relocation<func_t> func{ REL::RelocationID(1096928, 2190303) };  // VR: tested
			return func(this, a_keyword, a_unused);
		}

		/**
		 * ExtraLocation's location, null without the extra.
		 */
		[[nodiscard]] BGSLocation* GetLocation()
		{
			using func_t = decltype(&ExtraDataList::GetLocation);
			static REL::Relocation<func_t> func{ REL::RelocationID(270059, 2190358) };  // VR: tested
			return func(this);
		}

		/**
		 * ExtraLock's lock, null without the extra.
		 */
		[[nodiscard]] REFR_LOCK* GetLock()
		{
			using func_t = decltype(&ExtraDataList::GetLock);
			static REL::Relocation<func_t> func{ REL::RelocationID(956108, 2190207) };  // VR: tested
			return func(this);
		}

		/**
		 * ExtraLockList's form list, null without the extra.
		 */
		[[nodiscard]] TESForm* GetLockList()
		{
			using func_t = decltype(&ExtraDataList::GetLockList);
			static REL::Relocation<func_t> func{ REL::RelocationID(835330, 2190218) };  // VR: tested
			return func(this);
		}

		/**
		 * ExtraMapMarker's data, null without the extra.
		 */
		[[nodiscard]] MapMarkerData* GetMapMarkerData()
		{
			using func_t = decltype(&ExtraDataList::GetMapMarkerData);
			static REL::Relocation<func_t> func{ REL::RelocationID(158211, 2190210) };  // VR: tested
			return func(this);
		}

		/**
		 * ExtraMultiBound's multibound, null without the extra.
		 */
		[[nodiscard]] BSMultiBound* GetMultiBound()
		{
			using func_t = decltype(&ExtraDataList::GetMultiBound);
			static REL::Relocation<func_t> func{ REL::RelocationID(1078632, 2190368) };  // VR: tested
			return func(this);
		}

		/**
		 * ExtraMultiBoundData's data, null without the extra.
		 */
		[[nodiscard]] MultiBoundMarkerData* GetMultiBoundData()
		{
			using func_t = decltype(&ExtraDataList::GetMultiBoundData);
			static REL::Relocation<func_t> func{ REL::RelocationID(653989, 2190366) };  // VR: tested
			return func(this);
		}

		/**
		 * The owner as an NPC: the owning actor reference's base (ExtraOwnership's reference), else its owner form when that
		 * is an NPC; null otherwise.
		 */
		[[nodiscard]] TESNPC* GetOwnerAsNPC()
		{
			using func_t = decltype(&ExtraDataList::GetOwnerAsNPC);
			static REL::Relocation<func_t> func{ REL::RelocationID(849018, 2190214) };  // VR: tested
			return func(this);
		}

		/**
		* ExtraOwnership's owner form when it is an NPC (TESNPC), null otherwise; an owning actor reference is not
		* looked at (GetOwnerAsNPC follows it).
		*/
		[[nodiscard]] TESNPC* GetOwnerNPC()
		{
			using func_t = decltype(&ExtraDataList::GetOwnerNPC);
			static REL::Relocation<func_t> func{ REL::VariantID(1474610, 2190211, 0x8BB50) };  // VR: tested
			return func(this);
		}

		/**
		* Adds a_child, linked with a_keyword, to ExtraLinkedRefChildren (the references linked to this one), adding
		* the extra; ExtraLinkedRef's side is the caller's.
		*/
		void AddLinkedRefChild(const ObjectRefHandle& a_child, BGSKeyword* a_keyword)
		{
			using func_t = decltype(&ExtraDataList::AddLinkedRefChild);
			static REL::Relocation<func_t> func{ REL::RelocationID(1083073, 2190305) };  // VR: tested
			return func(this, a_child, a_keyword);
		}

		/**
		* Takes a_child, linked with a_keyword, off ExtraLinkedRefChildren.
		*/
		void RemoveLinkedRefChild(const ObjectRefHandle& a_child, BGSKeyword* a_keyword)
		{
			using func_t = decltype(&ExtraDataList::RemoveLinkedRefChild);
			static REL::Relocation<func_t> func{ REL::RelocationID(271484, 2190306) };  // VR: tested
			return func(this, a_child, a_keyword);
		}

		/**
		* Unlinks the reference a_ref owns this list of from what ExtraLinkedRef links it to and from its
		* ExtraLinkedRefChildren; with a_removeFromChildren it is taken out of its links' ExtraLinkedRefChildren too.
		*/
		void CleanUpLinkedRefs(TESObjectREFR* a_ref, bool a_removeFromChildren)
		{
			using func_t = decltype(&ExtraDataList::CleanUpLinkedRefs);
			static REL::Relocation<func_t> func{ REL::RelocationID(669053, 2190309) };  // VR: tested
			return func(this, a_ref, a_removeFromChildren);
		}

		/**
		* Whether ExtraLinkedRef links this reference to a_ref; the keyword of that link goes to a_keyword when it is
		* not null. False without the extra.
		*/
		[[nodiscard]] bool GetIsLinkedTo(TESObjectREFR* a_ref, BGSKeyword** a_keyword)
		{
			using func_t = decltype(&ExtraDataList::GetIsLinkedTo);
			static REL::Relocation<func_t> func{ REL::VariantID(737928, 2190304, 0x8E930) };  // VR: tested
			return func(this, a_ref, a_keyword);
		}

		/**
		* The first reference ExtraLinkedRefChildren links with a_keyword; with a_after, the first one after a_after
		* (the engine's SearchLinkedRefChildrenFunctor). Null when there is none.
		*/
		[[nodiscard]] TESObjectREFR* GetLinkedRefChild(BGSKeyword* a_keyword, TESObjectREFR* a_after = nullptr)
		{
			using func_t = decltype(&ExtraDataList::GetLinkedRefChild);
			static REL::Relocation<func_t> func{ REL::RelocationID(295632, 2190311) };  // VR: tested
			return func(this, a_keyword, a_after);
		}

		/**
		* Takes a_child off ExtraAttachRefChildren (the references attached to this one).
		*/
		void RemoveAttachRefChild(const ObjectRefHandle& a_child)
		{
			using func_t = decltype(&ExtraDataList::RemoveAttachRefChild);
			static REL::Relocation<func_t> func{ REL::VariantID(439213, 2190279, 0x8D670) };  // VR: tested
			return func(this, a_child);
		}

		/**
		* The form ID ExtraLevelItem keeps (the leveled list the reference came from); 0 without the extra.
		*/
		[[nodiscard]] TESFormID GetExtraLevelItemFormID()
		{
			using func_t = decltype(&ExtraDataList::GetExtraLevelItemFormID);
			static REL::Relocation<func_t> func{ REL::RelocationID(1191562, 2190249) };  // VR: tested
			return func(this);
		}

		/**
		* ExtraOriginalReference's handle, an empty handle without one.
		*/
		[[nodiscard]] ObjectRefHandle GetOriginalReference()
		{
			using func_t = decltype(&ExtraDataList::GetOriginalReference);
			static REL::Relocation<func_t> func{ REL::RelocationID(1328876, 2190202) };  // VR: tested
			return func(this);
		}

		/**
		* ExtraSoul's soul level (a signed byte, widened), 0 without the extra.
		*/
		[[nodiscard]] std::int32_t GetSoul()
		{
			using func_t = decltype(&ExtraDataList::GetSoul);
			static REL::Relocation<func_t> func{ REL::VariantID(714983, 2190230, 0x8BFF0) };  // VR: tested
			return func(this);
		}

		/**
		* ExtraSeed's byte, 0xFF without the extra.
		*/
		[[nodiscard]] std::uint8_t GetSeedIndex()
		{
			using func_t = decltype(&ExtraDataList::GetSeedIndex);
			static REL::Relocation<func_t> func{ REL::VariantID(1219313, 2190238, 0x8C1D0) };  // VR: tested
			return func(this);
		}

		/**
		* The message ExtraTeleportName holds (GetTeleportName gives its name), null without the extra.
		*/
		[[nodiscard]] BGSMessage* GetTeleportNameMessage()
		{
			using func_t = decltype(&ExtraDataList::GetTeleportNameMessage);
			static REL::Relocation<func_t> func{ REL::VariantID(33963, 2190254, 0x8C540) };  // VR: tested
			return func(this);
		}

		/**
		* Copies ExtraCreatureMovementSound's sound handle to a_sound; without the extra a_sound becomes an empty handle
		* (ID -1).
		*/
		void GetCreatureMovementSound(BSSoundHandle& a_sound)
		{
			using func_t = decltype(&ExtraDataList::GetCreatureMovementSound);
			static REL::Relocation<func_t> func{ REL::VariantID(873431, 2190236, 0x8C150) };  // VR: tested
			return func(this, a_sound);
		}

		/**
		* Sets or clears bit 0 of ExtraEnableStateParent's flags (IsEnableStateInverse); nothing without the extra.
		*/
		void SetEnableStateInverse(bool a_inverse)
		{
			using func_t = decltype(&ExtraDataList::SetEnableStateInverse);
			static REL::Relocation<func_t> func{ REL::VariantID(469728, 2190264, 0x8CCC0, 4476331) };  // VR: tested
			return func(this, a_inverse);
		}

		/**
		* Sets or clears bit 1 of ExtraEnableStateParent's flags (ShouldPopInWhenEnabledByParent); nothing without the
		* extra.
		*/
		void SetPopInWhenEnabledByParent(bool a_popIn)
		{
			using func_t = decltype(&ExtraDataList::SetPopInWhenEnabledByParent);
			static REL::Relocation<func_t> func{ REL::VariantID(376725, 2190266, 0x8CD30) };  // VR: tested
			return func(this, a_popIn);
		}

		/**
		* Sets or clears bit 2 of ExtraEnableStateParent's flags (ShouldPopOutWhenDisabledByParent); nothing without
		* the extra.
		*/
		void SetPopOutWhenDisabledByParent(bool a_popOut)
		{
			using func_t = decltype(&ExtraDataList::SetPopOutWhenDisabledByParent);
			static REL::Relocation<func_t> func{ REL::VariantID(283436, 2190268, 0x8CDA0) };  // VR: tested
			return func(this, a_popOut);
		}

		/**
		* Writes ExtraEnableStateParent's whole flags byte (bit 0 inverse, 1 pop in, 2 pop out); nothing without the
		* extra.
		*/
		void SetEnableStateParentFlags(std::uint8_t a_flags)
		{
			using func_t = decltype(&ExtraDataList::SetEnableStateParentFlags);
			static REL::Relocation<func_t> func{ REL::VariantID(455964, 2190269, 0x8CDE0) };  // VR: tested
			return func(this, a_flags);
		}

		/**
		* The rooms the room marker's room data (ExtraRoomRefData) links it to: the list at the data's +0x10, null
		* without the extra or the data.
		*/
		[[nodiscard]] BSSimpleList<ObjectRefHandle>* GetRoomLinkedRoomRefList()
		{
			using func_t = decltype(&ExtraDataList::GetRoomLinkedRoomRefList);
			static REL::Relocation<func_t> func{ REL::VariantID(1459461, 2190382, 0x92130) };  // VR: tested
			return func(this);
		}

		/**
		* The portals the room marker's room data (ExtraRoomRefData) links it to: the list at the data's start, null
		* without the extra.
		*/
		[[nodiscard]] BSSimpleList<ObjectRefHandle>* GetRoomLinkedPortalRefList()
		{
			using func_t = decltype(&ExtraDataList::GetRoomLinkedPortalRefList);
			static REL::Relocation<func_t> func{ REL::VariantID(35850, 2190384, 0x92290) };  // VR: tested
			return func(this);
		}

		/**
		* Sets whether the room marker's room data (ExtraRoomRefData, byte +0x20) makes it a master room; nothing
		* without the extra.
		*/
		void SetRoomIsMaster(bool a_master)
		{
			using func_t = decltype(&ExtraDataList::SetRoomIsMaster);
			static REL::Relocation<func_t> func{ REL::VariantID(260812, 2190390, 0x925C0) };  // VR: tested
			return func(this, a_master);
		}

		/**
		* Takes a_portal off the portals the room marker's room data links it to.
		*/
		void RemoveRoomLinkedPortalRef(const ObjectRefHandle& a_portal)
		{
			using func_t = decltype(&ExtraDataList::RemoveRoomLinkedPortalRef);
			static REL::Relocation<func_t> func{ REL::VariantID(899887, 2190386, 0x923D0) };  // VR: verified
			return func(this, a_portal);
		}

		/**
		* Puts a_room at a_index of the portal's linked rooms (ExtraPortalRefData), adding the extra.
		*/
		void SetPortalLinkedRoomRef(std::int32_t a_index, const ObjectRefHandle& a_room)
		{
			using func_t = decltype(&ExtraDataList::SetPortalLinkedRoomRef);
			static REL::Relocation<func_t> func{ REL::RelocationID(1127479, 2190381) };  // VR: tested
			return func(this, a_index, a_room);
		}

		/**
		* ExtraOcclusionShape's shape, null without the extra; the extra keeps its reference.
		*/
		[[nodiscard]] BSOcclusionShape* GetOcclusionShape()
		{
			using func_t = decltype(&ExtraDataList::GetOcclusionShape);
			static REL::Relocation<func_t> func{ REL::RelocationID(439430, 2190370) };  // VR: tested
			return func(this);
		}

		/**
		* ExtraPortal's portal, null without the extra; the extra keeps its reference (the engine's temporary
		* NiPointer is released before the return).
		*/
		[[nodiscard]] BSPortal* GetPortal()
		{
			using func_t = decltype(&ExtraDataList::GetPortal);
			static REL::Relocation<func_t> func{ REL::RelocationID(1037284, 2190372) };  // VR: tested
			return func(this);
		}

		/**
		* ExtraRoom's room, null without the extra; the extra keeps its reference.
		*/
		[[nodiscard]] BSMultiBoundRoom* GetRoom()
		{
			using func_t = decltype(&ExtraDataList::GetRoom);
			static REL::Relocation<func_t> func{ REL::RelocationID(398288, 2190374) };  // VR: tested
			return func(this);
		}

		/**
		 * ExtraPackage's byte 0x29 (an activate flag of the package's action); false without the extra.
		 */
		[[nodiscard]] bool GetPackageExtraActivate()
		{
			using func_t = decltype(&ExtraDataList::GetPackageExtraActivate);
			static REL::Relocation<func_t> func{ REL::RelocationID(500444, 2190244) };  // VR: tested
			return func(this);
		}

		/**
		 * Whether ExtraPackage's package action is complete (its byte 0x28); false without the extra.
		 */
		[[nodiscard]] bool GetPackageExtraComplete()
		{
			using func_t = decltype(&ExtraDataList::GetPackageExtraComplete);
			static REL::Relocation<func_t> func{ REL::RelocationID(766740, 2190243) };  // VR: tested
			return func(this);
		}

		/**
		 * ExtraPackage's byte 0x2A (set once the package has run); false without the extra.
		 */
		[[nodiscard]] bool GetPackageExtraDoneOnce()
		{
			using func_t = decltype(&ExtraDataList::GetPackageExtraDoneOnce);
			static REL::Relocation<func_t> func{ REL::RelocationID(80027, 2190152) };  // VR: tested
			return func(this);
		}

		/**
		 * ExtraPoison's poison, null without the extra.
		 */
		[[nodiscard]] AlchemyItem* GetPoison()
		{
			using func_t = decltype(&ExtraDataList::GetPoison);
			static REL::Relocation<func_t> func{ REL::RelocationID(791442, 2190347) };  // VR: tested
			return func(this);
		}

		/**
		 * ExtraPoison's doses left, 0 without the extra (og and VR inline it).
		 */
		[[nodiscard]] std::uint32_t GetPoisonDoses() const
		{
			const auto extra = GetByType<ExtraPoison>();
			return extra ? extra->count : 0;
		}

		/**
		 * The room on side a_index (0 or 1) of a portal marker (ExtraPortalRefData); an empty handle without the extra.
		 */
		[[nodiscard]] ObjectRefHandle GetPortalLinkedRoomRef(std::int32_t a_index)
		{
			using func_t = decltype(&ExtraDataList::GetPortalLinkedRoomRef);
			static REL::Relocation<func_t> func{ REL::RelocationID(516101, 2190380) };  // VR: tested
			return func(this, a_index);
		}

		/**
		 * Overrides the protected flag of an actor's record (ExtraEssentialProtected), as a script's SetProtected. The actor
		 * follows it from Actor::CalculateEssentialProtected on.
		 */
		void SetProtectedOverridden(bool a_protected)
		{
			using func_t = decltype(&ExtraDataList::SetProtectedOverridden);
			static REL::Relocation<func_t> func{ REL::VariantID(408037, 2190654, 0x9C640) };  // VR: tested
			return func(this, a_protected);
		}

		/**
		 * Whether ExtraEssentialProtected overrides the protected flag; its value into a_protected when it does.
		 */
		[[nodiscard]] bool GetProtectedOverridden(bool& a_protected)
		{
			using func_t = decltype(&ExtraDataList::GetProtectedOverridden);
			static REL::Relocation<func_t> func{ REL::RelocationID(156065, 2190652) };  // VR: tested
			return func(this, a_protected);
		}

		/**
		 * ExtraRadius's radius, 0 without the extra.
		 */
		[[nodiscard]] float GetRadius()
		{
			using func_t = decltype(&ExtraDataList::GetRadius);
			static REL::Relocation<func_t> func{ REL::RelocationID(510073, 2190403) };  // VR: tested
			return func(this);
		}

		/**
		 * ExtraTeleportMarker's random teleport marker, null without the extra.
		 */
		[[nodiscard]] TESObjectREFR* GetRandomTeleportMarker()
		{
			using func_t = decltype(&ExtraDataList::GetRandomTeleportMarker);
			static REL::Relocation<func_t> func{ REL::VariantID(7842, 2190296, 0x8E420) };  // VR: tested
			return func(this);
		}

		/**
		 * The image space of the room marker's room data (ExtraRoomRefData); null without it.
		 */
		[[nodiscard]] TESImageSpace* GetRoomImageSpace()
		{
			using func_t = decltype(&ExtraDataList::GetRoomImageSpace);
			static REL::Relocation<func_t> func{ REL::VariantID(1390369, 2190393, 0x926D0) };  // VR: tested
			return func(this);
		}

		/**
		 * Whether ExtraRoomRefData links this room marker to a_room.
		 */
		[[nodiscard]] bool GetRoomIsLinked(const ObjectRefHandle& a_room)
		{
			using func_t = decltype(&ExtraDataList::GetRoomIsLinked);
			static REL::Relocation<func_t> func{ REL::VariantID(1058739, 2190388, 0x92530) };  // VR: tested
			return func(this, a_room);
		}

		/**
		 * Whether the room marker's room data (ExtraRoomRefData) makes it a master room; true too without the extra, and for
		 * a room linked to no other.
		 */
		[[nodiscard]] bool GetRoomIsMaster()
		{
			using func_t = decltype(&ExtraDataList::GetRoomIsMaster);
			static REL::Relocation<func_t> func{ REL::RelocationID(88156, 2190389) };  // VR: tested
			return func(this);
		}

		/**
		 * ExtraScene's scene, null without the extra.
		 */
		[[nodiscard]] BGSScene* GetSceneExtra()
		{
			using func_t = decltype(&ExtraDataList::GetSceneExtra);
			static REL::Relocation<func_t> func{ REL::RelocationID(805203, 2190343) };  // VR: tested
			return func(this);
		}

		/**
		 * ExtraTimeLeft's time, -1 without the extra.
		 */
		[[nodiscard]] float GetTimeLeft()
		{
			using func_t = decltype(&ExtraDataList::GetTimeLeft);
			static REL::Relocation<func_t> func{ REL::RelocationID(1246721, 2190228) };  // VR: tested
			return func(this);
		}

		/**
		 * ExtraCellWaterType's water, null without the extra.
		 */
		[[nodiscard]] TESWaterForm* GetWaterType()
		{
			using func_t = decltype(&ExtraDataList::GetWaterType);
			static REL::Relocation<func_t> func{ REL::RelocationID(156803, 2190289) };  // VR: tested
			return func(this);
		}

		/**
		 * Whether ExtraFollower lists a_follower, under the read lock.
		 */
		[[nodiscard]] bool HasFollower(const ActorHandle& a_follower)
		{
			using func_t = decltype(&ExtraDataList::HasFollower);
			static REL::Relocation<func_t> func{ REL::RelocationID(1579808, 2190160) };  // VR: tested
			return func(this, a_follower);
		}

		/**
		 * Whether ExtraLocationRefType lists a_type; false for null or without the extra.
		 */
		[[nodiscard]] bool HasLocationRefType(BGSLocationRefType* a_type)
		{
			using func_t = decltype(&ExtraDataList::HasLocationRefType);
			static REL::Relocation<func_t> func{ REL::RelocationID(1445395, 2190293) };  // VR: tested
			return func(this, a_type);
		}

		/**
		 * Whether ExtraActivateRef's flag makes the reference activatable only through its activate parents.
		 */
		[[nodiscard]] bool IsActivateParentOnly()
		{
			using func_t = decltype(&ExtraDataList::IsActivateParentOnly);
			static REL::Relocation<func_t> func{ REL::RelocationID(956326, 2190321) };  // VR: tested
			return func(this);
		}

		/**
		 * Whether ExtraEnableStateParent's flags make the reference's enable state the opposite of its parent's.
		 */
		[[nodiscard]] bool IsEnableStateInverse()
		{
			using func_t = decltype(&ExtraDataList::IsEnableStateInverse);
			static REL::Relocation<func_t> func{ REL::RelocationID(736312, 2190263) };  // VR: verified
			return func(this);
		}

		/**
		 * Whether a quest alias the reference fills (ExtraAliasInstanceArray) makes it essential.
		 */
		[[nodiscard]] bool IsEssentialFromAlias()
		{
			using func_t = decltype(&ExtraDataList::IsEssentialFromAlias);
			static REL::Relocation<func_t> func{ REL::RelocationID(14628, 2190570) };  // VR: tested
			return func(this);
		}

		/**
		 * Whether ExtraRunOncePacks lists a_package.
		 */
		[[nodiscard]] bool IsInRunOnceDayPackageList(TESPackage* a_package)
		{
			using func_t = decltype(&ExtraDataList::IsInRunOnceDayPackageList);
			static REL::Relocation<func_t> func{ REL::RelocationID(1202413, 2190259) };  // VR: tested
			return func(this, a_package);
		}

		/**
		 * Whether ExtraPowerLinks has a link to the reference of form ID a_formID.
		 */
		[[nodiscard]] bool IsPowerLink(TESFormID a_formID)
		{
			using func_t = decltype(&ExtraDataList::IsPowerLink);
			static REL::Relocation<func_t> func{ REL::RelocationID(786788, 2190314) };  // VR: tested
			return func(this, a_formID);
		}

		/**
		 * Whether a quest alias the reference fills (ExtraAliasInstanceArray) makes it protected.
		 */
		[[nodiscard]] bool IsProtectedFromAlias()
		{
			using func_t = decltype(&ExtraDataList::IsProtectedFromAlias);
			static REL::Relocation<func_t> func{ REL::RelocationID(1331205, 2190571) };  // VR: tested
			return func(this);
		}

		/**
		 * Takes a_child off ExtraEnableStateChildren.
		 */
		void RemoveEnableStateChild(const ObjectRefHandle& a_child)
		{
			using func_t = decltype(&ExtraDataList::RemoveEnableStateChild);
			static REL::Relocation<func_t> func{ REL::RelocationID(83283, 2190272) };  // VR: tested
			return func(this, a_child);
		}

		/**
		 * Takes the link to a_ref off ExtraPowerLinks.
		 */
		void RemovePowerLink(TESObjectREFR& a_ref)
		{
			using func_t = decltype(&ExtraDataList::RemovePowerLink);
			static REL::Relocation<func_t> func{ REL::RelocationID(1066211, 2190313) };  // VR: tested
			return func(this, a_ref);
		}

		/**
		 * Takes a_room off the rooms ExtraRoomRefData links this room marker to.
		 */
		void RemoveRoomLinkedRoomRef(const ObjectRefHandle& a_room)
		{
			using func_t = decltype(&ExtraDataList::RemoveRoomLinkedRoomRef);
			static REL::Relocation<func_t> func{ REL::VariantID(1245503, 2190387, 0x92450) };  // VR: tested
			return func(this, a_room);
		}

		/**
		 * Takes a_package off ExtraRunOncePacks.
		 */
		void RemoveRunOnceDayPackage(TESPackage* a_package)
		{
			using func_t = decltype(&ExtraDataList::RemoveRunOnceDayPackage);
			static REL::Relocation<func_t> func{ REL::VariantID(898057, 2190257, 0x8C680) };  // VR: tested
			return func(this, a_package);
		}

		/**
		 * Sets ExtraActivateRef's activate-parents-only flag, adding the extra when a_only is set.
		 */
		void SetActivateParentOnly(bool a_only)
		{
			using func_t = decltype(&ExtraDataList::SetActivateParentOnly);
			static REL::Relocation<func_t> func{ REL::VariantID(690589, 2190322, 0x8FB70) };  // VR: tested
			return func(this, a_only);
		}

		/**
		 * Sets ExtraActivateText's message, adding the extra; null removes it.
		 */
		void SetActivateText(BGSMessage* a_message)
		{
			using func_t = decltype(&ExtraDataList::SetActivateText);
			static REL::Relocation<func_t> func{ REL::VariantID(101427, 2190171, 0x8A300) };  // VR: tested
			return func(this, a_message);
		}

		/**
		 * Sets ExtraAshPileRef's reference, adding the extra; a handle that names no live reference removes it.
		 */
		void SetAshPileRef(const ObjectRefHandle& a_ref)
		{
			using func_t = decltype(&ExtraDataList::SetAshPileRef);
			static REL::Relocation<func_t> func{ REL::RelocationID(1110623, 2190302) };  // VR: tested
			return func(this, a_ref);
		}

		/**
		 * Sets ExtraDetachTime's time, adding the extra; 0 removes it.
		 */
		void SetDetachTime(std::uint32_t a_time)
		{
			using func_t = decltype(&ExtraDataList::SetDetachTime);
			static REL::Relocation<func_t> func{ REL::RelocationID(739572, 2190341) };  // VR: tested
			return func(this, a_time);
		}

		/**
		 * Sets ExtraStartingPosition's location; adds the extra only for a location.
		 */
		void SetEditorLocation(BGSLocation* a_location)
		{
			using func_t = decltype(&ExtraDataList::SetEditorLocation);
			static REL::Relocation<func_t> func{ REL::VariantID(1133608, 2190361, 0x910B0) };  // VR: tested
			return func(this, a_location);
		}

		/**
		 * Sets ExtraEmittanceSource's light or region, adding the extra; null removes it.
		 */
		void SetEmittanceSource(TESForm* a_source)
		{
			using func_t = decltype(&ExtraDataList::SetEmittanceSource);
			static REL::Relocation<func_t> func{ REL::RelocationID(1292660, 2190363) };  // VR: tested
			return func(this, a_source);
		}

		/**
		 * Sets ExtraFromAlias's quest and alias, adding the extra; a null quest removes it.
		 */
		void SetFromAlias(TESQuest* a_quest, std::uint32_t a_aliasID)
		{
			using func_t = decltype(&ExtraDataList::SetFromAlias);
			static REL::Relocation<func_t> func{ REL::RelocationID(1131726, 2190193) };  // VR: tested
			return func(this, a_quest, a_aliasID);
		}

		/**
		 * Sets ExtraInputEnableLayer's layer, adding the extra; an empty pointer removes it.
		 */
		void SetInputEnableLayer(const BSTSmartPointer<BSInputEnableLayer>& a_layer)
		{
			using func_t = decltype(&ExtraDataList::SetInputEnableLayer);
			static REL::Relocation<func_t> func{ REL::RelocationID(1464630, 2190627) };  // VR: verified
			return func(this, a_layer);
		}

		/**
		 * Sets ExtraInstanceData's data for a_object under the write lock, adding the extra.
		 */
		void SetInstanceData(TBO_InstanceData* a_data, TESBoundObject* a_object)
		{
			using func_t = decltype(&ExtraDataList::SetInstanceData);
			static REL::Relocation<func_t> func{ REL::RelocationID(548112, 2190187) };  // VR: tested
			return func(this, a_data, a_object);
		}

		/**
		 * Sets ExtraItemDropper's reference, adding the extra; a handle that names no live reference removes it.
		 */
		void SetItemDropper(const ObjectRefHandle& a_dropper)
		{
			using func_t = decltype(&ExtraDataList::SetItemDropper);
			static REL::Relocation<func_t> func{ REL::RelocationID(518989, 2190281) };  // VR: tested
			return func(this, a_dropper);
		}

		/**
		 * Sets ExtraLeveledItemBase's leveled list, adding the extra; null removes it.
		 */
		void SetLeveledItemBase(TESLevItem* a_list)
		{
			using func_t = decltype(&ExtraDataList::SetLeveledItemBase);
			static REL::Relocation<func_t> func{ REL::RelocationID(871974, 2190299) };  // VR: tested
			return func(this, a_list);
		}

		/**
		 * Sets ExtraLightData to a_data, adding it; data equal to the defaults removes it.
		 */
		void SetLightData(const ExtraLightDataStruct& a_data)
		{
			using func_t = decltype(&ExtraDataList::SetLightData);
			static REL::Relocation<func_t> func{ REL::RelocationID(148775, 2190148) };  // VR: tested
			return func(this, a_data);
		}

		/**
		 * Sets ExtraLightData's field of view, adding the extra; the extra goes when all its values are the defaults.
		 */
		void SetLightFOV(float a_fov)
		{
			using func_t = decltype(&ExtraDataList::SetLightFOV);
			static REL::Relocation<func_t> func{ REL::RelocationID(244080, 2190404) };  // VR: tested
			return func(this, a_fov);
		}

		/**
		 * Sets ExtraLightData's shadow depth bias, adding the extra; the extra goes when all its values are the defaults.
		 */
		void SetLightShadowDepthBias(float a_bias)
		{
			using func_t = decltype(&ExtraDataList::SetLightShadowDepthBias);
			static REL::Relocation<func_t> func{ REL::RelocationID(1571321, 2190410) };  // VR: tested
			return func(this, a_bias);
		}

		/**
		 * Sets ExtraLightData's volumetric intensity, adding the extra; the extra goes when all its values are the defaults.
		 */
		void SetLightVolumetricIntensity(float a_intensity)
		{
			using func_t = decltype(&ExtraDataList::SetLightVolumetricIntensity);
			static REL::Relocation<func_t> func{ REL::RelocationID(638712, 2190414) };  // VR: tested
			return func(this, a_intensity);
		}

		/**
		 * Sets or clears ExtraLinkedRef's transientRefs, adding the extra when a_transient is set: while it is set, the extra
		 * keeps new links by form ID and reads every entry as one. The entries already there are not converted.
		 */
		void SetLinkedRefsTransient(bool a_transient)
		{
			using func_t = decltype(&ExtraDataList::SetLinkedRefsTransient);
			static REL::Relocation<func_t> func{ REL::RelocationID(416382, 2190308) };  // VR: tested
			return func(this, a_transient);
		}

		/**
		 * Sets ExtraOcclusionShape's shape (holding a reference), adding the extra; null removes it.
		 */
		void SetOcclusionShape(BSOcclusionShape* a_shape)
		{
			using func_t = decltype(&ExtraDataList::SetOcclusionShape);
			static REL::Relocation<func_t> func{ REL::RelocationID(173914, 2190371) };  // VR: tested
			return func(this, a_shape);
		}

		/**
		 * Sets ExtraOriginalReference's handle, adding the extra.
		 */
		void SetOriginalReferenceExtra(const ObjectRefHandle& a_ref)
		{
			using func_t = decltype(&ExtraDataList::SetOriginalReferenceExtra);
			static REL::Relocation<func_t> func{ REL::RelocationID(1076786, 2190201) };  // VR: tested
			return func(this, a_ref);
		}

		/**
		 * Sets ExtraOutfitItem's outfit, adding the extra.
		 */
		void SetOutfitItemExtra(BGSOutfit* a_outfit)
		{
			using func_t = decltype(&ExtraDataList::SetOutfitItemExtra);
			static REL::Relocation<func_t> func{ REL::RelocationID(1009278, 2190157) };  // VR: tested
			return func(this, a_outfit);
		}

		/**
		 * Sets ExtraPackage's actionComplete, what GetPackageExtraComplete reads; nothing without the extra
		 * (og and VR inline it).
		 */
		void SetPackageExtraActionComplete(bool a_complete)
		{
			if (const auto extra = GetByType<ExtraPackage>()) {
				extra->actionComplete = a_complete;
			}
		}

		/**
		 * Sets ExtraPackage's index; nothing without the extra (og and VR inline it).
		 */
		void SetPackageExtraIndex(std::int32_t a_index)
		{
			if (const auto extra = GetByType<ExtraPackage>()) {
				extra->index = a_index;
			}
		}

		/**
		 * Sets ExtraPackage's target; nothing without the extra (og and VR inline it).
		 */
		void SetPackageExtraTarget(const ObjectRefHandle& a_target)
		{
			if (const auto extra = GetByType<ExtraPackage>()) {
				extra->target = a_target;
			}
		}

		/**
		 * Sets ExtraPortal's portal (holding a reference), adding the extra; null removes it.
		 */
		void SetPortal(BSPortal* a_portal)
		{
			using func_t = decltype(&ExtraDataList::SetPortal);
			static REL::Relocation<func_t> func{ REL::RelocationID(1116830, 2190373) };  // VR: tested
			return func(this, a_portal);
		}

		/**
		 * Sets ExtraRagDollData to a copy of a_data, adding the extra; null removes it.
		 */
		void SetRagDollDataFromCopy(RagDollData* a_data)
		{
			using func_t = decltype(&ExtraDataList::SetRagDollDataFromCopy);
			static REL::Relocation<func_t> func{ REL::RelocationID(984752, 2190150) };  // VR: tested
			return func(this, a_data);
		}

		/**
		 * Sets ExtraRefractionProperty's amount, adding the extra; a_enable false removes it.
		 */
		void SetRefractionPropertyExtra(bool a_enable, float a_amount)
		{
			using func_t = decltype(&ExtraDataList::SetRefractionPropertyExtra);
			static REL::Relocation<func_t> func{ REL::RelocationID(385757, 2190199) };  // VR: tested
			return func(this, a_enable, a_amount);
		}

		/**
		 * Sets the lighting template of the room marker's room data (ExtraRoomRefData), adding it.
		 */
		void SetRoomLightingTemplate(BGSLightingTemplate* a_template)
		{
			using func_t = decltype(&ExtraDataList::SetRoomLightingTemplate);
			static REL::Relocation<func_t> func{ REL::RelocationID(1124471, 2190394) };  // VR: tested
			return func(this, a_template);
		}

		/**
		 * Records a_package as run once on day a_day in ExtraRunOncePacks, adding the extra.
		 */
		void SetRunOnceExtraPackage(TESPackage* a_package, std::int8_t a_day)
		{
			using func_t = decltype(&ExtraDataList::SetRunOnceExtraPackage);
			static REL::Relocation<func_t> func{ REL::RelocationID(266544, 2190151) };  // VR: tested
			return func(this, a_package, a_day);
		}

		/**
		 * Copies a_light into ExtraMagicLight, adding the extra.
		 */
		void SetSpellEffectLight(const REFR_LIGHT& a_light)
		{
			using func_t = decltype(&ExtraDataList::SetSpellEffectLight);
			static REL::Relocation<func_t> func{ REL::RelocationID(1561989, 2190351) };  // VR: tested
			return func(this, a_light);
		}

		/**
		 * Sets ExtraStartingPosition (SetStartingPositionPtr for a_ref) to a_position, a_angle (radians) and a_location.
		 */
		void SetStartingLocation(TESObjectREFR* a_ref, const NiPoint3& a_position, const NiPoint3& a_angle, BGSLocation* a_location)
		{
			using func_t = decltype(&ExtraDataList::SetStartingLocation);
			static REL::Relocation<func_t> func{ REL::RelocationID(962704, 2190505) };  // VR: tested
			return func(this, a_ref, a_position, a_angle, a_location);
		}

		/**
		 * Sets ExtraTeleportName's message, adding the extra; null removes it.
		 */
		void SetTeleportNameMessage(BGSMessage* a_message)
		{
			using func_t = decltype(&ExtraDataList::SetTeleportNameMessage);
			static REL::Relocation<func_t> func{ REL::RelocationID(1350321, 2190255) };  // VR: tested
			return func(this, a_message);
		}

		/**
		 * Sets ExtraTextDisplayData's message and owner quest (with its instance), adding the extra.
		 */
		void SetTextData(BGSMessage* a_message, TESQuest* a_quest, std::uint32_t a_instance)
		{
			using func_t = decltype(&ExtraDataList::SetTextData);
			static REL::Relocation<func_t> func{ REL::VariantID(940618, 2190166, 0x89F10) };  // VR: tested
			return func(this, a_message, a_quest, a_instance);
		}

		/**
		 * Sets ExtraTresPassPackage's package, deleting the one it had; adds the extra.
		 */
		void SetTrespassPackageExtra(TrespassPackage* a_package)
		{
			using func_t = decltype(&ExtraDataList::SetTrespassPackageExtra);
			static REL::Relocation<func_t> func{ REL::RelocationID(987783, 2190144) };  // VR: tested
			return func(this, a_package);
		}

		/**
		 * Whether ExtraEnableStateParent's flags make the reference pop in, not fade, when its parent enables it.
		 */
		[[nodiscard]] bool ShouldPopInWhenEnabledByParent()
		{
			using func_t = decltype(&ExtraDataList::ShouldPopInWhenEnabledByParent);
			static REL::Relocation<func_t> func{ REL::RelocationID(642961, 2190265) };  // VR: tested
			return func(this);
		}

		/**
		 * Whether ExtraEnableStateParent's flags make the reference pop out, not fade, when its parent disables it.
		 */
		[[nodiscard]] bool ShouldPopOutWhenDisabledByParent()
		{
			using func_t = decltype(&ExtraDataList::ShouldPopOutWhenDisabledByParent);
			static REL::Relocation<func_t> func{ REL::RelocationID(549709, 2190267) };  // VR: tested
			return func(this);
		}

		/**
		 * Adds a_cell to ExtraLargeRefOwnerCells (adding the extra) under the large references' global lock; null does
		 * nothing. BGSLargeRefData::PromoteLargeRefsForCell calls it.
		 */
		void AddLargeRefOwnerCell(TESObjectCELL* a_cell)
		{
			using func_t = decltype(&ExtraDataList::AddLargeRefOwnerCell);
			static REL::Relocation<func_t> func{ REL::RelocationID(792634, 2190172) };  // VR: tested
			return func(this, a_cell);
		}

		/**
		 * Counts down ExtraTransitionCellCount (not below 0) and removes the extra when it reaches 0; gives the count after,
		 * 0 without the extra. TESObjectDOOR::ReleaseTransitionCell calls it.
		 */
		std::uint32_t DecTransCellCount()
		{
			using func_t = decltype(&ExtraDataList::DecTransCellCount);
			static REL::Relocation<func_t> func{ REL::RelocationID(775868, 2190182) };  // VR: tested
			return func(this);
		}

		/**
		 * ExtraDistantData's normal, (0, 0, 0.97) without the extra.
		 */
		[[nodiscard]] NiPoint3 GetDistantDataNormal()
		{
			using func_t = decltype(&ExtraDataList::GetDistantDataNormal);
			static REL::Relocation<func_t> func{ REL::VariantID(231603, 2190260, 0x8CAB0) };  // VR: tested
			return func(this);
		}

		/**
		 * ExtraMissingRefIDs, added (empty) when the list has none.
		 */
		ExtraMissingRefIDs* GetOrCreateMissingIDExtra()
		{
			using func_t = decltype(&ExtraDataList::GetOrCreateMissingIDExtra);
			static REL::Relocation<func_t> func{ REL::RelocationID(685958, 2190300) };  // VR: tested
			return func(this);
		}

		/**
		 * ExtraTransitionCellCount's count (the transition cells held through this door), 0 without the extra.
		 */
		[[nodiscard]] std::uint32_t GetTransCellCount()
		{
			using func_t = decltype(&ExtraDataList::GetTransCellCount);
			static REL::Relocation<func_t> func{ REL::VariantID(855089, 2190183, 0x8AD40) };  // VR: verified
			return func(this);
		}

		/**
		 * Counts up ExtraTransitionCellCount, adding the extra at 0; gives the count before. TESObjectDOOR::RequestTransitionCell
		 * calls it.
		 */
		std::uint32_t IncTransCellCount()
		{
			using func_t = decltype(&ExtraDataList::IncTransCellCount);
			static REL::Relocation<func_t> func{ REL::RelocationID(84685, 2190181) };  // VR: tested
			return func(this);
		}

		/**
		 * Finishes the list after a save has been read, when every form is there: it ties what was dropped to who dropped it
		 * and crimes to the actor who knows them, has the package, the action list and the object instance do their own part,
		 * and takes out an extra whose form is gone (TESObjectREFR::InitLoadGame and BGSInventoryItem::InitLoadGame call it).
		 * a_buffer tells it the reference and which extras the save has.
		 */
		void InitLoadGame(BGSLoadFormBuffer* a_buffer)
		{
			using func_t = decltype(&ExtraDataList::InitLoadGame);
			static REL::Relocation<func_t> func{ REL::RelocationID(1556712, 2190665) };  // VR: checked
			return func(this, a_buffer);
		}

		/**
		 * Reads the extra data of a_form's record from a_file's open record into the list: TESObjectREFR::Load calls it on
		 * the reference's list, the cell's record loader on the cell's.
		 */
		void Load(TESFile* a_file, TESForm* a_form)
		{
			using func_t = decltype(&ExtraDataList::Load);
			static REL::Relocation<func_t> func{ REL::VariantID(39694, 2190101, 0x83500) };  // VR: checked
			return func(this, a_file, a_form);
		}

		/**
		 * Takes a_cell off ExtraLargeRefOwnerCells, and the extra when its list is left empty; null does nothing.
		 * BGSLargeRefData::DemoteLargeRefsForCell calls it.
		 */
		void RemoveLargeRefOwnerCell(TESObjectCELL* a_cell)
		{
			using func_t = decltype(&ExtraDataList::RemoveLargeRefOwnerCell);
			static REL::Relocation<func_t> func{ REL::RelocationID(778868, 2190173) };  // VR: tested
			return func(this, a_cell);
		}

		/**
		 * Restores the physics state ExtraSavedHavokData keeps onto a_ref as its 3D loads (TESObjectREFR::UpdateReference3D,
		 * Actor::ResetHavokPhysics call it); the callers ignore the result.
		 */
		bool RestoreSavedHavokData(TESObjectREFR* a_ref)
		{
			using func_t = decltype(&ExtraDataList::RestoreSavedHavokData);
			static REL::Relocation<func_t> func{ REL::RelocationID(219894, 2190495) };  // VR: tested
			return func(this, a_ref);
		}

		/**
		 * Writes the list's extra data into a save: a count, then each extra's type and its data (the extras' own SaveGame
		 * for most). TESObjectREFR::SaveGame and BGSInventoryItem's SaveGame call it.
		 */
		void SaveGame(BGSSaveFormBuffer* a_buffer)
		{
			using func_t = decltype(&ExtraDataList::SaveGame);
			static REL::Relocation<func_t> func{ REL::RelocationID(605470, 2190663) };  // VR: tested
			return func(this, a_buffer);
		}

		/**
		 * Sets ExtraDistantData's normal, adding the extra.
		 */
		void SetDistantDataNormal(NiPoint3& a_normal)
		{
			using func_t = decltype(&ExtraDataList::SetDistantDataNormal);
			static REL::Relocation<func_t> func{ REL::RelocationID(1130094, 2190154) };  // VR: verified
			return func(this, a_normal);
		}

		/**
		 * Adds ExtraOcclusionPlaneRefData with an empty (zeroed) data when the list has none and a_ref isn't empty. On every
		 * runtime it stores neither a_ref nor a_index: GetLinkedPlaneRef keeps giving empty handles.
		 */
		void SetLinkedPlaneRef(const ObjectRefHandle& a_ref, std::int32_t a_index)
		{
			using func_t = decltype(&ExtraDataList::SetLinkedPlaneRef);
			static REL::Relocation<func_t> func{ REL::VariantID(809807, 2190377, 0x91CD0) };  // VR: tested
			return func(this, a_ref, a_index);
		}

		/**
		 * Updates ExtraDistantData from a_land at a_point, adding the extra; a null a_land removes the extra.
		 */
		void UpdateDistantData(TESObjectLAND* a_land, NiPoint3& a_point)
		{
			using func_t = decltype(&ExtraDataList::UpdateDistantData);
			static REL::Relocation<func_t> func{ REL::VariantID(943684, 2190155, 0x897A0) };  // VR: tested
			return func(this, a_land, a_point);
		}

		/**
		* Whether a_ref may use this patrol point.
		*/
		[[nodiscard]] bool GetPatrolRefCanBeUsedBy(TESObjectREFR* a_ref)
		{
			using func_t = decltype(&ExtraDataList::GetPatrolRefCanBeUsedBy);
			static REL::Relocation<func_t> func{ REL::RelocationID(17487, 2190441) };  // VR: tested
			return func(this, a_ref);
		}

		/**
		 * Sets ExtraObjectHealth, the health a destructible has left.
		 */
		void SetObjectHealth(float a_health)
		{
			using func_t = decltype(&ExtraDataList::SetObjectHealth);
			static REL::Relocation<func_t> func{ REL::RelocationID(759738, 2190519) };  // VR: tested
			return func(this, a_health);
		}

		/**
		 * Sets ExtraMapMarker's data, which the list then owns. Null takes the extra away.
		 */
		void SetMapMarkerPtr(MapMarkerData* a_data)
		{
			using func_t = decltype(&ExtraDataList::SetMapMarkerPtr);
			static REL::Relocation<func_t> func{ REL::RelocationID(800062, 2190113) };  // VR: tested
			return func(this, a_data);
		}

		/**
		 * Whether an item with this extra data and one with a_other's differ to the player, so the inventory shows them apart.
		 */
		[[nodiscard]] bool CompareListForUI(const ExtraDataList& a_other)
		{
			using func_t = decltype(&ExtraDataList::CompareListForUI);
			static REL::Relocation<func_t> func{ REL::RelocationID(744864, 2190100) };  // VR: tested
			return func(this, a_other);
		}

		/**
		 * Whether a bit of ExtraFlags is set.
		 */
		[[nodiscard]] bool GetExtraFlag(std::uint32_t a_flag)
		{
			using func_t = decltype(&ExtraDataList::GetExtraFlag);
			static REL::Relocation<func_t> func{ REL::RelocationID(177349, 2190561) };  // VR: tested
			return func(this, a_flag);
		}

		/**
		 * Sets or clears bits of ExtraFlags; makes the extra data for the first and drops it with the last.
		 */
		void SetExtraFlag(std::uint32_t a_flag, bool a_set)
		{
			using func_t = decltype(&ExtraDataList::SetExtraFlag);
			static REL::Relocation<func_t> func{ REL::RelocationID(723287, 2190560) };  // VR: tested
			return func(this, a_flag, a_set);
		}

		/**
		 * The material swap of ExtraMaterialSwap, null without one.
		 */
		[[nodiscard]] BGSMaterialSwap* GetMaterialSwap()
		{
			using func_t = decltype(&ExtraDataList::GetMaterialSwap);
			static REL::Relocation<func_t> func{ REL::RelocationID(148262, 2190626) };  // VR: tested
			return func(this);
		}

		/**
		 * Has the reference show a_model instead of its base's: ExtraModelSwap, with the form the model is a part of.
		 */
		void SetModelSwap(TESModel* a_model, TESForm* a_source)
		{
			using func_t = decltype(&ExtraDataList::SetModelSwap);
			static REL::Relocation<func_t> func{ REL::RelocationID(900091, 2190483) };  // VR: tested
			return func(this, a_model, a_source);
		}

		/**
		 * Makes ExtraPowerArmor, or empties the one there is: no frame, no race.
		 */
		void CreatePowerArmorExtraData()
		{
			using func_t = decltype(&ExtraDataList::CreatePowerArmorExtraData);
			static REL::Relocation<func_t> func{ REL::RelocationID(181988, 2190597) };  // VR: tested
			return func(this);
		}

		/**
		 * Sets the frame of ExtraPowerArmor; false without one.
		 */
		bool SetPowerArmorHandle(const ObjectRefHandle& a_frame)
		{
			using func_t = decltype(&ExtraDataList::SetPowerArmorHandle);
			static REL::Relocation<func_t> func{ REL::RelocationID(433771, 2190599) };  // VR: tested
			return func(this, a_frame);
		}

		/**
		 * Sets the race of ExtraPowerArmor, which GetPowerArmorRace gives; nothing without one.
		 */
		void SetPowerArmorRace(TESRace* a_race)
		{
			using func_t = decltype(&ExtraDataList::SetPowerArmorRace);
			static REL::Relocation<func_t> func{ REL::RelocationID(247559, 2190603) };  // VR: tested
			return func(this, a_race);
		}

		/**
		 * Who opened or closed this door or container last, while it still moves; an empty handle otherwise.
		 */
		[[nodiscard]] ObjectRefHandle GetOpenCloseActivateRef()
		{
			using func_t = decltype(&ExtraDataList::GetOpenCloseActivateRef);
			static REL::Relocation<func_t> func{ REL::RelocationID(980558, 2190328) };  // VR: tested
			return func(this);
		}

		/**
		 * What a placed leveled actor makes of the encounter's level: 1 and 0 without the extra data.
		 */
		void GetLevCreaMultiplier(float& a_multiplier, std::uint32_t& a_allBelowForce)
		{
			using func_t = decltype(&ExtraDataList::GetLevCreaMultiplier);
			static REL::Relocation<func_t> func{ REL::RelocationID(1578631, 2190331) };  // VR: tested
			return func(this, a_multiplier, a_allBelowForce);
		}

		/**
		 * The actor's bone scales by bone name (ExtraBoneScaleMap), null without them.
		 */
		[[nodiscard]] BSTHashMap<BSFixedString, NiPoint3>* GetBoneScaleMap()
		{
			using func_t = decltype(&ExtraDataList::GetBoneScaleMap);
			static REL::Relocation<func_t> func{ REL::RelocationID(7079, 2190661) };  // VR: checked
			return func(this);
		}

		/**
		 * The interaction the reference takes part in, a piece of furniture or a paired animation. Without one
		 * a_interaction stays as it was: pass a null pointer.
		 */
		void GetInteraction(BSTSmartPointer<RefrInteraction>& a_interaction)
		{
			using func_t = decltype(&ExtraDataList::GetInteraction);
			static REL::Relocation<func_t> func{ REL::VariantID(488964, 2190593, 0x9A2E0) };  // VR: checked
			return func(this, a_interaction);
		}

		/**
		 * The model the reference has in place of its base object's (ExtraModelSwap), null without one.
		 */
		[[nodiscard]] TESModel* GetModelSwap()
		{
			using func_t = decltype(&ExtraDataList::GetModelSwap);
			static REL::Relocation<func_t> func{ REL::RelocationID(8292, 2190484) };  // VR: checked
			return func(this);
		}

		/**
		 * Where the actor was as its package began: ExtraPackageStartLocation::StartLocation, null when it isn't kept.
		 */
		[[nodiscard]] void* GetPackageStartLocation()
		{
			using func_t = decltype(&ExtraDataList::GetPackageStartLocation);
			static REL::Relocation<func_t> func{ REL::RelocationID(953086, 2190239) };  // VR: checked
			return func(this);
		}

		/**
		 * Reads a reference's extra data out of a save.
		 */
		void LoadGame(BGSLoadFormBuffer* a_buffer)
		{
			using func_t = decltype(&ExtraDataList::LoadGame);
			static REL::Relocation<func_t> func{ REL::RelocationID(516776, 2190664) };  // VR: tested
			return func(this, a_buffer);
		}

		// members
		BaseExtraList           extraData;    // 08
		mutable BSReadWriteLock extraRWLock;  // 20

	private:
		ExtraDataList* ctor()
		{
			using func_t = decltype(&ExtraDataList::ctor);
			static REL::Relocation<func_t> func{ REL::RelocationID(1329859, 2190088) };  // VR: checked
			return func(this);
		}

		/**
		 * The engine's destructor: frees every extra and the presence bits. Not called by any CL destructor (a mod's
		 * list built on the stack keeps its extras at scope end, and a mod may have handed them to the engine).
		 */
		void dtor()
		{
			using func_t = decltype(&ExtraDataList::dtor);
			static REL::Relocation<func_t> func{ REL::RelocationID(1503170, 2190089) };  // VR: tested
			return func(this);
		}
	};
	static_assert(sizeof(ExtraDataList) == 0x28);

	// The engine's qualifiers for ExtraDataList::CompareList: the functions themselves, as CompareList knows the UI's by
	// its address.
	namespace ComparisonQualifiers
	{
		// What tells two stacks in a container apart: all but three types, the favorite mark among them.
		[[nodiscard]] inline ExtraDataList::ComparisonQualifier GetContainerQualifier()
		{
			static REL::Relocation<ExtraDataList::ComparisonQualifier> func{ REL::VariantID(883895, 2190674, 0xA2F20) };  // VR: tested
			return func.get();
		}

		// What tells two items apart in a menu's list.
		[[nodiscard]] inline ExtraDataList::ComparisonQualifier GetUIQualifier()
		{
			static REL::Relocation<ExtraDataList::ComparisonQualifier> func{ REL::RelocationID(179412, 2190675) };  // VR: tested
			return func.get();
		}
	}

	/**
	 * The reference whose acoustic space this one is heard in.
	 */
	class __declspec(novtable) ExtraAcousticParent :
		public BSExtraData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ExtraAcousticParent };
		static constexpr auto VTABLE{ VTABLE::ExtraAcousticParent };
		static constexpr auto TYPE{ EXTRA_DATA_TYPE::kAcousticParent };

		// members
		ObjectRefHandle acousticParent;  // 18
	};
	static_assert(sizeof(ExtraAcousticParent) == 0x20);

	/**
	 * The sound that loops while the reference is activated.
	 */
	class __declspec(novtable) ExtraActivateLoopSound :
		public BSExtraData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ExtraActivateLoopSound };
		static constexpr auto VTABLE{ VTABLE::ExtraActivateLoopSound };
		static constexpr auto TYPE{ EXTRA_DATA_TYPE::kActivateLoopSound };

		// members
		BSSoundHandle soundHandle;  // 18
	};
	static_assert(sizeof(ExtraActivateLoopSound) == 0x20);

	/**
	 * The `kActivateRef` extra data.
	 */
	class __declspec(novtable) ExtraActivateRef :
		public BSExtraData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ExtraActivateRef };
		static constexpr auto VTABLE{ VTABLE::ExtraActivateRef };
		static constexpr auto TYPE{ EXTRA_DATA_TYPE::kActivateRef };

		// members
		std::uint8_t        flags;    // 18
		BSSimpleList<void*> parents;  // 20
	};
	static_assert(sizeof(ExtraActivateRef) == 0x30);

	/**
	 * The references that are activated when this one is.
	 */
	class __declspec(novtable) ExtraActivateRefChildren :
		public BSExtraData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ExtraActivateRefChildren };
		static constexpr auto VTABLE{ VTABLE::ExtraActivateRefChildren };
		static constexpr auto TYPE{ EXTRA_DATA_TYPE::kActivateRefChildren };

		// members
		BSSimpleList<REF_ACTIVATE_DATA*> children;               // 18 - each with its delay; owned
		float                            activateChildrenTimer;  // 28 - the seconds since the activation, while a child still waits for its delay
	};
	static_assert(sizeof(ExtraActivateRefChildren) == 0x30);

	/**
	 * The message whose text the reference shows in place of the activation's own.
	 */
	class __declspec(novtable) ExtraActivateText :
		public BSExtraData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ExtraActivateText };
		static constexpr auto VTABLE{ VTABLE::ExtraActivateText };
		static constexpr auto TYPE{ EXTRA_DATA_TYPE::kActivateText };

		// members
		BGSMessage* activateText;  // 18
	};
	static_assert(sizeof(ExtraActivateText) == 0x20);

	/**
	 * The actor who set the reference off, and where he stood.
	 */
	class __declspec(novtable) ExtraActorCause :
		public BSExtraData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ExtraActorCause };
		static constexpr auto VTABLE{ VTABLE::ExtraActorCause };
		static constexpr auto TYPE{ EXTRA_DATA_TYPE::kActorCause };

		// members
		NiPointer<ActorCause> actorCause;  // 18
	};
	static_assert(sizeof(ExtraActorCause) == 0x20);

	/**
	 * The `kActorValueStorage` extra data. Its fields are not mapped.
	 */
	class __declspec(novtable) ExtraActorValueStorage :
		public BSExtraData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ExtraActorValueStorage };
		static constexpr auto VTABLE{ VTABLE::ExtraActorValueStorage };
		static constexpr auto TYPE{ EXTRA_DATA_TYPE::kActorValueStorage };

		// members
		std::uint8_t unk18[0x38];  // 18
	};
	static_assert(sizeof(ExtraActorValueStorage) == 0x50);

	/**
	 * The alpha below which the reference's 3D isn't drawn.
	 */
	class __declspec(novtable) ExtraAlphaCutoff :
		public BSExtraData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ExtraAlphaCutoff };
		static constexpr auto VTABLE{ VTABLE::ExtraAlphaCutoff };
		static constexpr auto TYPE{ EXTRA_DATA_TYPE::kAlphaCutoff };

		// members
		std::uint8_t cutoff;   // 18
		std::uint8_t enabled;  // 19 - other than 0 when the cutoff holds
	};
	static_assert(sizeof(ExtraAlphaCutoff) == 0x20);

	/**
	 * The animation graphs of a reference that isn't an actor.
	 */
	class __declspec(novtable) ExtraAnimGraphManager :
		public BSExtraData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ExtraAnimGraphManager };
		static constexpr auto VTABLE{ VTABLE::ExtraAnimGraphManager };
		static constexpr auto TYPE{ EXTRA_DATA_TYPE::kHavokAnim };

		// members
		BSTSmartPointer<BSAnimationGraphManager> graphManager;            // 18
		float                                    timeUntilInactiveCheck;  // 20 - in seconds; at 0 the graphs are asked whether they are still
		bool                                     removeFromAnimatedRefs;  // 24 - the next update takes the reference off its cell's list of animated ones
	};
	static_assert(sizeof(ExtraAnimGraphManager) == 0x28);

	/**
	 * A BSExtraData of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) ExtraAnimSounds :
		public BSExtraData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ExtraAnimSounds };
		static constexpr auto VTABLE{ VTABLE::ExtraAnimSounds };
		static constexpr auto TYPE{ EXTRA_DATA_TYPE::kAnimSounds };

		// members
		std::uint8_t unk18[0x30];  // 18
	};
	static_assert(sizeof(ExtraAnimSounds) == 0x48);

	/**
	 * A BSExtraData of the engine's.
	 */
	class __declspec(novtable) ExtraAttachedArrows3D :
		public BSExtraData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ExtraAttachedArrows3D };
		static constexpr auto VTABLE{ VTABLE::ExtraAttachedArrows3D };
		static constexpr auto TYPE{ EXTRA_DATA_TYPE::kAttachArrows3D };

		// members
		std::uint8_t  arrows[0x18];   // 18 - an array of 0x18 bytes for each
		std::uint16_t nextStorage;    // 30
		std::uint16_t oldestStorage;  // 32
	};
	static_assert(sizeof(ExtraAttachedArrows3D) == 0x38);

	/**
	 * The parts worn on a body that isn't an actor's.
	 */
	class __declspec(novtable) ExtraBiped :
		public BSExtraData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ExtraBiped };
		static constexpr auto VTABLE{ VTABLE::ExtraBiped };
		static constexpr auto TYPE{ EXTRA_DATA_TYPE::kBiped };

		// members
		BSTSmartPointer<BipedAnim> biped;  // 18
	};
	static_assert(sizeof(ExtraBiped) == 0x20);

	/**
	 * How an actor's bones are scaled, kept while his 3D isn't loaded.
	 */
	class __declspec(novtable) ExtraBoneScaleMap :
		public BSExtraData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ExtraBoneScaleMap };
		static constexpr auto VTABLE{ VTABLE::ExtraBoneScaleMap };
		static constexpr auto TYPE{ EXTRA_DATA_TYPE::kActorBoneScaleMap };

		// members
		BSTHashMap<BSFixedString, NiPoint3>* boneScaleMap;  // 18 - by the bone's name; owned
	};
	static_assert(sizeof(ExtraBoneScaleMap) == 0x20);

	/**
	 * The scales of a reference, kept so that its 3D needn't be asked.
	 */
	class __declspec(novtable) ExtraCachedScale :
		public BSExtraData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ExtraCachedScale };
		static constexpr auto VTABLE{ VTABLE::ExtraCachedScale };
		static constexpr auto TYPE{ EXTRA_DATA_TYPE::kCachedScale };

		// members
		float scale3D;   // 18 - the 3D's own
		float refScale;  // 1C - the reference's
	};
	static_assert(sizeof(ExtraCachedScale) == 0x20);

	/**
	 * Whether the actor may talk to the player.
	 */
	class __declspec(novtable) ExtraCanTalkToPlayer :
		public BSExtraData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ExtraCanTalkToPlayer };
		static constexpr auto VTABLE{ VTABLE::ExtraCanTalkToPlayer };
		static constexpr auto TYPE{ EXTRA_DATA_TYPE::kTalkToPlayer };

		// members
		bool canTalk;  // 18
	};
	static_assert(sizeof(ExtraCanTalkToPlayer) == 0x20);

	/**
	 * The `kCannotWear` extra data. It adds no fields to BSExtraData.
	 */
	class __declspec(novtable) ExtraCannotWear :
		public BSExtraData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ExtraCannotWear };
		static constexpr auto VTABLE{ VTABLE::ExtraCannotWear };
		static constexpr auto TYPE{ EXTRA_DATA_TYPE::kCannotWear };
	};
	static_assert(sizeof(ExtraCannotWear) == 0x18);

	/**
	 * The `kCell3D` extra data.
	 */
	class __declspec(novtable) ExtraCell3D :
		public BSExtraData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ExtraCell3D };
		static constexpr auto VTABLE{ VTABLE::ExtraCell3D };
		static constexpr auto TYPE{ EXTRA_DATA_TYPE::kCell3D };

		// members
		NiPointer<NiNode> cellNode;  // 18
	};
	static_assert(sizeof(ExtraCell3D) == 0x20);

	/**
	 * The `kCellAcousticSpace` extra data.
	 */
	class __declspec(novtable) ExtraCellAcousticSpace :
		public BSExtraData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ExtraCellAcousticSpace };
		static constexpr auto VTABLE{ VTABLE::ExtraCellAcousticSpace };
		static constexpr auto TYPE{ EXTRA_DATA_TYPE::kCellAcousticSpace };

		// members
		BGSAcousticSpace* acousticSpace;  // 18
	};
	static_assert(sizeof(ExtraCellAcousticSpace) == 0x20);

	/**
	 * The `kGodRays` extra data.
	 */
	class __declspec(novtable) ExtraCellGodRays :
		public BSExtraData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ExtraCellGodRays };
		static constexpr auto VTABLE{ VTABLE::ExtraCellGodRays };
		static constexpr auto TYPE{ EXTRA_DATA_TYPE::kGodRays };

		// members
		BGSGodRays* godRays;  // 18
	};
	static_assert(sizeof(ExtraCellGodRays) == 0x20);

	/**
	 * A cell's grass.
	 */
	class __declspec(novtable) ExtraCellGrassData :
		public BSExtraData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ExtraCellGrassData };
		static constexpr auto VTABLE{ VTABLE::ExtraCellGrassData };
		static constexpr auto TYPE{ EXTRA_DATA_TYPE::kCellGrassData };

		/**
		 * One kind of grass in a cell.
		 */
		struct CellGrassData
		{
		public:
			// members
			std::uint64_t                 grassTypeKey;   // 00
			BSFixedString                 grassModelKey;  // 08
			NiPointer<BSInstanceTriShape> triShape;       // 10
			BSTArray<std::uint32_t>       handles;        // 18 - of the shape's instances
		};
		static_assert(sizeof(CellGrassData) == 0x30);

		// members
		BSTArray<CellGrassData*>    grassHandles;  // 18
		NiPointer<AddCellGrassTask> addGrassTask;  // 30 - while the grass is being made
	};
	static_assert(sizeof(ExtraCellGrassData) == 0x38);

	/**
	 * The `kImageSpace` extra data.
	 */
	class __declspec(novtable) ExtraCellImageSpace :
		public BSExtraData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ExtraCellImageSpace };
		static constexpr auto VTABLE{ VTABLE::ExtraCellImageSpace };
		static constexpr auto TYPE{ EXTRA_DATA_TYPE::kImageSpace };

		// members
		TESImageSpace* imageSpace;  // 18
	};
	static_assert(sizeof(ExtraCellImageSpace) == 0x20);

	/**
	 * The `kCellMusicType` extra data.
	 */
	class __declspec(novtable) ExtraCellMusicType :
		public BSExtraData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ExtraCellMusicType };
		static constexpr auto VTABLE{ VTABLE::ExtraCellMusicType };
		static constexpr auto TYPE{ EXTRA_DATA_TYPE::kCellMusicType };

		// members
		BGSMusicType* musicType;  // 18
	};
	static_assert(sizeof(ExtraCellMusicType) == 0x20);

	/**
	 * How a collision volume or marker collides.
	 */
	class __declspec(novtable) ExtraCollisionData :
		public BSExtraData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ExtraCollisionData };
		static constexpr auto VTABLE{ VTABLE::ExtraCollisionData };
		static constexpr auto TYPE{ EXTRA_DATA_TYPE::kCollisionData };

		// members
		CollisionData* collisionData;  // 18 - owned
	};
	static_assert(sizeof(ExtraCollisionData) == 0x20);

	/**
	 * The combat style an actor has in place of his base's.
	 */
	class __declspec(novtable) ExtraCombatStyle :
		public BSExtraData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ExtraCombatStyle };
		static constexpr auto VTABLE{ VTABLE::ExtraCombatStyle };
		static constexpr auto TYPE{ EXTRA_DATA_TYPE::kCombatStyle };

		// members
		TESCombatStyle* combatStyle;  // 18
	};
	static_assert(sizeof(ExtraCombatStyle) == 0x20);

	/**
	 * A cell's precombined meshes and the references in them.
	 */
	class __declspec(novtable) ExtraCombinedRefs :
		public BSExtraData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ExtraCombinedRefs };
		static constexpr auto VTABLE{ VTABLE::ExtraCombinedRefs };
		static constexpr auto TYPE{ EXTRA_DATA_TYPE::kCellCombinedRefs };

		/**
		 * The form IDs of the references merged into the cell's combined meshes: what TESObjectCELL::IsCombinedObjectRef looks in.
		 */
		[[nodiscard]] const BSTSet<std::uint32_t>& GetReferences() const noexcept { return REL::RelocateMember<const BSTSet<std::uint32_t>>(this, 0x18); }

		/**
		 * The constructor, with how many references and combined meshes to make room for. 1.10.984 and later have it inlined.
		 */
		[[nodiscard]] ExtraCombinedRefs* ctor(std::uint32_t a_refs, std::uint32_t a_objects)
		{
			using func_t = decltype(&ExtraCombinedRefs::ctor);
			static REL::Relocation<func_t> func{ REL::RelocationID(520544, 0) };  // VR: tested
			return func(this, a_refs, a_objects);
		}

		// members
		BSTHashMap<std::uint32_t, std::uint32_t> combinedRefIDs;   // 18 - the form IDs of the references whose meshes were combined, with their flags
		BSTArray<std::uint32_t>                  combinedObjects;  // 48 - the IDs of the combined meshes
		BSTSet<TESObjectREFR*>                   refs;             // 60 - the loaded references among them
	};
	static_assert(sizeof(ExtraCombinedRefs) == 0x90);

	/**
	 * The sound a creature moves with.
	 */
	class __declspec(novtable) ExtraCreatureMovementSound :
		public BSExtraData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ExtraCreatureMovementSound };
		static constexpr auto VTABLE{ VTABLE::ExtraCreatureMovementSound };
		static constexpr auto TYPE{ EXTRA_DATA_TYPE::kCreatureMovementSound };

		// members
		BSSoundHandle soundHandle;  // 18
	};
	static_assert(sizeof(ExtraCreatureMovementSound) == 0x20);

	/**
	 * The bones of a reference that are hidden.
	 */
	class __declspec(novtable) ExtraCulledBone :
		public BSExtraData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ExtraCulledBone };
		static constexpr auto VTABLE{ VTABLE::ExtraCulledBone };
		static constexpr auto TYPE{ EXTRA_DATA_TYPE::kCulledBone };

		// members
		BSTArray<BSTTuple<BSFixedString, BSFixedString>> culledBones;  // 18 - a bone's name and its parent's
	};
	static_assert(sizeof(ExtraCulledBone) == 0x30);

	/**
	 * What the reference's DirectAt modifier aims at.
	 */
	class __declspec(novtable) ExtraDirectAtTarget :
		public BSExtraData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ExtraDirectAtTarget };
		static constexpr auto VTABLE{ VTABLE::ExtraDirectAtTarget };
		static constexpr auto TYPE{ EXTRA_DATA_TYPE::kDirectAtTarget };

		// members
		ObjectRefHandle target;  // 18
	};
	static_assert(sizeof(ExtraDirectAtTarget) == 0x20);

	/**
	 * The limbs a body has lost.
	 */
	class __declspec(novtable) ExtraDismemberedLimbs :
		public BSExtraData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ExtraDismemberedLimbs };
		static constexpr auto VTABLE{ VTABLE::ExtraDismemberedLimbs };
		static constexpr auto TYPE{ EXTRA_DATA_TYPE::kDismemberedLimbs };

		/**
		 * A limb that was cut or shot off, with what the actor wore on it.
		 */
		struct DismemberedLimb
		{
		public:
			// members
			BSTArray<BGSObjectInstance> objects;               // 00 - what is left on the severed part
			BSFixedString               dismemberRoot;         // 18 - the node the limb comes off at
			float                       offset;                // 20
			std::uint8_t                limb;                  // 24 - a BGSBodyPartDefs::LIMB_ENUM
			bool                        exploded;              // 25
			bool                        objectsIdentical;      // 26
			bool                        limbRemoved;           // 27
			bool                        disintegrationEffect;  // 28
		};
		static_assert(sizeof(DismemberedLimb) == 0x30);

		// members
		std::uint16_t              limbs;             // 18 - a bit for each lost limb, by BGSBodyPartDefs::LIMB_ENUM
		std::uint16_t              appliedTo3D;       // 1A - the same of those the 3D shows
		bool                       eaten;             // 1C
		BSTArray<DismemberedLimb*> dismemberedLimbs;  // 20 - owned
		TESForm*                   deathObject;       // 38 - what killed the actor
		std::int32_t               causeOfDeath;      // 40 - a BGSBodyPartDefs::CAUSE_OF_DEATH
		std::int32_t               lastHitLimb;       // 44 - a BGSBodyPartDefs::LIMB_ENUM, or -1
	};
	static_assert(sizeof(ExtraDismemberedLimbs) == 0x48);

	/**
	 * Which way the reference's level of detail faces.
	 */
	class __declspec(novtable) ExtraDistantData :
		public BSExtraData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ExtraDistantData };
		static constexpr auto VTABLE{ VTABLE::ExtraDistantData };
		static constexpr auto TYPE{ EXTRA_DATA_TYPE::kDistantData };

		// members
		NiPoint3 normal;  // 18
	};
	static_assert(sizeof(ExtraDistantData) == 0x28);

	/**
	 * What gives the reference's 3D its emitted colour.
	 */
	class __declspec(novtable) ExtraEmittanceSource :
		public BSExtraData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ExtraEmittanceSource };
		static constexpr auto VTABLE{ VTABLE::ExtraEmittanceSource };
		static constexpr auto TYPE{ EXTRA_DATA_TYPE::kEmittanceSource };

		// members
		TESForm* source;  // 18 - a light or a region
	};
	static_assert(sizeof(ExtraEmittanceSource) == 0x20);

	/**
	 * The references that are enabled and disabled with this one.
	 */
	class __declspec(novtable) ExtraEnableStateChildren :
		public BSExtraData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ExtraEnableStateChildren };
		static constexpr auto VTABLE{ VTABLE::ExtraEnableStateChildren };
		static constexpr auto TYPE{ EXTRA_DATA_TYPE::kEnableStateChildren };

		// members
		BSSimpleList<ObjectRefHandle> children;  // 18
	};
	static_assert(sizeof(ExtraEnableStateChildren) == 0x28);

	/**
	 * The reference that enables and disables this one.
	 */
	class __declspec(novtable) ExtraEnableStateParent :
		public BSExtraData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ExtraEnableStateParent };
		static constexpr auto VTABLE{ VTABLE::ExtraEnableStateParent };
		static constexpr auto TYPE{ EXTRA_DATA_TYPE::kEnableStateParent };

		// members
		std::uint8_t    parentFlags;  // 18 - as in the plugin: 1 for the opposite of the parent's state, 2 to appear at once
		ObjectRefHandle parent;       // 1C
	};
	static_assert(sizeof(ExtraEnableStateParent) == 0x20);

	/**
	 * A BSExtraData of the engine's.
	 */
	class __declspec(novtable) ExtraEnchantment :
		public BSExtraData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ExtraEnchantment };
		static constexpr auto VTABLE{ VTABLE::ExtraEnchantment };
		static constexpr auto TYPE{ EXTRA_DATA_TYPE::kEnchantment };

		// members
		std::uint16_t    charge;           // 18
		bool             removeOnUnequip;  // 1A
		EnchantmentItem* enchantment;      // 20
	};
	static_assert(sizeof(ExtraEnchantment) == 0x28);

	/**
	 * Whether an actor is essential or protected, in place of what his base says.
	 */
	class __declspec(novtable) ExtraEssentialProtected :
		public BSExtraData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ExtraEssentialProtected };
		static constexpr auto VTABLE{ VTABLE::ExtraEssentialProtected };
		static constexpr auto TYPE{ EXTRA_DATA_TYPE::kEssentialProtected };

		// members
		std::uint8_t essential;       // 18 - 0 as the actor's base has it, 1 essential, 2 not
		std::uint8_t protectedState;  // 19 - the same for protected
	};
	static_assert(sizeof(ExtraEssentialProtected) == 0x20);

	/**
	 * The nodes of an actor that a pick goes out from each frame, for the effects in his behavior graph.
	 */
	class __declspec(novtable) ExtraFXPickNodes :
		public BSExtraData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ExtraFXPickNodes };
		static constexpr auto VTABLE{ VTABLE::ExtraFXPickNodes };
		static constexpr auto TYPE{ EXTRA_DATA_TYPE::kActorFXPickNodes };

		// members
		BSTArray<NiAVObject*> nodes;      // 18
		BSTArray<bool>        hits;       // 30 - by the node: whether its last pick hit something of the wanted kind
		BSTArray<float>       fractions;  // 48 - by the node: how near the last hit was, 1 at the node and 0 at the pick's end
		BSTArray<float>       lengths;    // 60 - by the node: of the pick, 256 as constructed
	};
	static_assert(sizeof(ExtraFXPickNodes) == 0x78);

	/**
	 * What a favor of the actor's costs.
	 */
	class __declspec(novtable) ExtraFavorCost :
		public BSExtraData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ExtraFavorCost };
		static constexpr auto VTABLE{ VTABLE::ExtraFavorCost };
		static constexpr auto TYPE{ EXTRA_DATA_TYPE::kFavorCost };

		// members
		float cost;  // 18
	};
	static_assert(sizeof(ExtraFavorCost) == 0x20);

	/**
	 * A BSExtraData of the engine's.
	 */
	class __declspec(novtable) ExtraFlags :
		public BSExtraData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ExtraFlags };
		static constexpr auto VTABLE{ VTABLE::ExtraFlags };
		static constexpr auto TYPE{ EXTRA_DATA_TYPE::kFlags };

		// members
		std::uint32_t flags;  // 18
	};
	static_assert(sizeof(ExtraFlags) == 0x20);

	/**
	 * Where the actor this one follows went into the water and came out of it.
	 */
	class __declspec(novtable) ExtraFollowerSwimBreadcrumbs :
		public BSExtraData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ExtraFollowerSwimBreadcrumbs };
		static constexpr auto VTABLE{ VTABLE::ExtraFollowerSwimBreadcrumbs };
		static constexpr auto TYPE{ EXTRA_DATA_TYPE::kFollowerSwimBreadcrumbs };

		/**
		 * A place where the leader went into the water or came out of it.
		 */
		struct Breadcrumb
		{
		public:
			// members
			NiPoint3      startLocation;   // 00
			std::uint32_t startNavMeshID;  // 0C
			NiPoint3      endLocation;     // 10
			std::uint32_t endNavMeshID;    // 1C
			bool          enteringWater;   // 20
		};
		static_assert(sizeof(Breadcrumb) == 0x24);

		// members
		std::int32_t              leaderState;      // 18 - on land or in the water; 0 before the first report
		NiPoint3                  leaderLocation;   // 1C
		std::uint32_t             leaderNavMeshID;  // 28 - the form ID of the navmesh he was on
		BSSimpleList<Breadcrumb*> crumbs;           // 30 - the oldest first; owned
	};
	static_assert(sizeof(ExtraFollowerSwimBreadcrumbs) == 0x40);

	/**
	 * Where a flying actor has to land.
	 */
	class __declspec(novtable) ExtraForcedLandingMarker :
		public BSExtraData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ExtraForcedLandingMarker };
		static constexpr auto VTABLE{ VTABLE::ExtraForcedLandingMarker };
		static constexpr auto TYPE{ EXTRA_DATA_TYPE::kForcedLandingMarker };

		// members
		ObjectRefHandle landingMarker;  // 18
	};
	static_assert(sizeof(ExtraForcedLandingMarker) == 0x20);

	/**
	 * Whom an actor has to fight.
	 */
	class __declspec(novtable) ExtraForcedTarget :
		public BSExtraData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ExtraForcedTarget };
		static constexpr auto VTABLE{ VTABLE::ExtraForcedTarget };
		static constexpr auto TYPE{ EXTRA_DATA_TYPE::kForcedTarget };

		// members
		ObjectRefHandle target;  // 18
	};
	static_assert(sizeof(ExtraForcedTarget) == 0x20);

	/**
	 * When a friend hit the actor. Old hits are taken off.
	 */
	class __declspec(novtable) ExtraFriendHits :
		public BSExtraData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ExtraFriendHits };
		static constexpr auto VTABLE{ VTABLE::ExtraFriendHits };
		static constexpr auto TYPE{ EXTRA_DATA_TYPE::kFriendHits };

		// members
		BSTArray<AITimeStamp> hits;  // 18
	};
	static_assert(sizeof(ExtraFriendHits) == 0x30);

	/**
	 * The quest alias that made the reference.
	 */
	class __declspec(novtable) ExtraFromAlias :
		public BSExtraData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ExtraFromAlias };
		static constexpr auto VTABLE{ VTABLE::ExtraFromAlias };
		static constexpr auto TYPE{ EXTRA_DATA_TYPE::kFromAlias };

		// members
		TESQuest*     quest;    // 18
		std::uint32_t aliasID;  // 20
	};
	static_assert(sizeof(ExtraFromAlias) == 0x28);

	/**
	 * The global variable an owned object asks for.
	 */
	class __declspec(novtable) ExtraGlobal :
		public BSExtraData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ExtraGlobal };
		static constexpr auto VTABLE{ VTABLE::ExtraGlobal };
		static constexpr auto TYPE{ EXTRA_DATA_TYPE::kGlobal };

		// members
		TESGlobal* global;  // 18
	};
	static_assert(sizeof(ExtraGlobal) == 0x20);

	/**
	 * The other reference whose body is held to this one's by a constraint.
	 */
	class __declspec(novtable) ExtraGroupConstraint :
		public BSExtraData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ExtraGroupConstraint };
		static constexpr auto VTABLE{ VTABLE::ExtraGroupConstraint };
		static constexpr auto TYPE{ EXTRA_DATA_TYPE::kGroupConstraint };

		// members
		std::int32_t    constraintType;           // 18
		ObjectRefHandle entityB;                  // 1C - the reference this one is held to
		BSFixedString   attachNodeA;              // 20 - of this one
		BSFixedString   attachNodeB;              // 28
		NiPoint3        constraintOffsetA;        // 30
		NiPoint3        constraintOffsetB;        // 3C
		std::uint32_t   originalCollisionGroupB;  // 48 - what the other gets back when it is let go
		float           dynamicMassScaleB;        // 4C
	};
	static_assert(sizeof(ExtraGroupConstraint) == 0x50);

	/**
	 * The actors who guard the reference.
	 */
	class __declspec(novtable) ExtraGuardedRefData :
		public BSExtraData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ExtraGuardedRefData };
		static constexpr auto VTABLE{ VTABLE::ExtraGuardedRefData };
		static constexpr auto TYPE{ EXTRA_DATA_TYPE::kGuardedRefData };

		/**
		 * One actor who guards the reference.
		 */
		struct GuardInfo
		{
		public:
			// members
			std::uint32_t guardFormID;           // 00
			std::uint64_t activeTimeStamp;       // 08
			bool          oldStyleGuardPackage;  // 10
		};
		static_assert(sizeof(GuardInfo) == 0x18);

		// members
		BSTArray<GuardInfo> guards;  // 18
	};
	static_assert(sizeof(ExtraGuardedRefData) == 0x30);

	/**
	 * Whether the actor has no rumors to tell.
	 */
	class __declspec(novtable) ExtraHasNoRumors :
		public BSExtraData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ExtraHasNoRumors };
		static constexpr auto VTABLE{ VTABLE::ExtraHasNoRumors };
		static constexpr auto TYPE{ EXTRA_DATA_TYPE::kNoRumors };

		// members
		bool noRumors;  // 18
	};
	static_assert(sizeof(ExtraHasNoRumors) == 0x20);

	/**
	 * How strongly others look at the reference.
	 */
	class __declspec(novtable) ExtraHeadTrackingWeight :
		public BSExtraData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ExtraHeadTrackingWeight };
		static constexpr auto VTABLE{ VTABLE::ExtraHeadTrackingWeight };
		static constexpr auto TYPE{ EXTRA_DATA_TYPE::kHeadTrackingWeight };

		// members
		float weight;  // 18
	};
	static_assert(sizeof(ExtraHeadTrackingWeight) == 0x20);

	/**
	 * The actor's mount.
	 */
	class __declspec(novtable) ExtraHorse :
		public BSExtraData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ExtraHorse };
		static constexpr auto VTABLE{ VTABLE::ExtraHorse };
		static constexpr auto TYPE{ EXTRA_DATA_TYPE::kHorse };

		// members
		ObjectRefHandle horse;  // 18
	};
	static_assert(sizeof(ExtraHorse) == 0x20);

	/**
	 * The keywords by which nothing attracts the actor.
	 */
	class __declspec(novtable) ExtraIgnoredAttractKeywords :
		public BSExtraData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ExtraIgnoredAttractKeywords };
		static constexpr auto VTABLE{ VTABLE::ExtraIgnoredAttractKeywords };
		static constexpr auto TYPE{ EXTRA_DATA_TYPE::kIgnoredAttractKeywords };

		// members
		BSTArray<const BGSKeyword*> ignoredKeywords;  // 18
	};
	static_assert(sizeof(ExtraIgnoredAttractKeywords) == 0x30);

	/**
	 * The `kIgnoredBySandbox` extra data. It adds no fields to BSExtraData.
	 */
	class __declspec(novtable) ExtraIgnoredBySandbox :
		public BSExtraData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ExtraIgnoredBySandbox };
		static constexpr auto VTABLE{ VTABLE::ExtraIgnoredBySandbox };
		static constexpr auto TYPE{ EXTRA_DATA_TYPE::kIgnoredBySandbox };
	};
	static_assert(sizeof(ExtraIgnoredBySandbox) == 0x18);

	/**
	 * What is still to be done to the reference when its 3D is loaded.
	 */
	class __declspec(novtable) ExtraInitActions :
		public BSExtraData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ExtraInitActions };
		static constexpr auto VTABLE{ VTABLE::ExtraInitActions };
		static constexpr auto TYPE{ EXTRA_DATA_TYPE::kInitActions };

		// members
		InitActionI* head;  // 18 - the first action of a chain; owned
	};
	static_assert(sizeof(ExtraInitActions) == 0x20);

	/**
	 * The input layer a script object holds.
	 */
	class __declspec(novtable) ExtraInputEnableLayer :
		public BSExtraData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ExtraInputEnableLayer };
		static constexpr auto VTABLE{ VTABLE::ExtraInputEnableLayer };
		static constexpr auto TYPE{ EXTRA_DATA_TYPE::kInputEnableLayer };

		// members
		BSTSmartPointer<BSInputEnableLayer> layer;  // 18
	};
	static_assert(sizeof(ExtraInputEnableLayer) == 0x20);

	/**
	 * What the actor does together with another: riding, being carried.
	 */
	class __declspec(novtable) ExtraInteraction :
		public BSExtraData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ExtraInteraction };
		static constexpr auto VTABLE{ VTABLE::ExtraInteraction };
		static constexpr auto TYPE{ EXTRA_DATA_TYPE::kActorInteraction };

		// members
		BSTArray<BSTSmartPointer<RefrInteraction>> interactions;  // 18
	};
	static_assert(sizeof(ExtraInteraction) == 0x30);

	/**
	 * The worldspace whose distant land shows outside an interior's windows.
	 */
	class __declspec(novtable) ExtraInteriorLODWorldspace :
		public BSExtraData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ExtraInteriorLODWorldspace };
		static constexpr auto VTABLE{ VTABLE::ExtraInteriorLODWorldspace };
		static constexpr auto TYPE{ EXTRA_DATA_TYPE::kInteriorLODWorldspace };

		// members
		TESWorldSpace* lodWorldspace;  // 18
		NiPoint3       offset;         // 20 - where the cell stands in it
	};
	static_assert(sizeof(ExtraInteriorLODWorldspace) == 0x30);

	/**
	 * What the player invested with the vendor.
	 */
	class __declspec(novtable) ExtraInvestedGold :
		public BSExtraData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ExtraInvestedGold };
		static constexpr auto VTABLE{ VTABLE::ExtraInvestedGold };
		static constexpr auto TYPE{ EXTRA_DATA_TYPE::kRefInvestedGold };

		// members
		std::int32_t gold;  // 18
	};
	static_assert(sizeof(ExtraInvestedGold) == 0x20);

	/**
	 * The cells a large reference is kept loaded by.
	 */
	class __declspec(novtable) ExtraLargeRefOwnerCells :
		public BSExtraData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ExtraLargeRefOwnerCells };
		static constexpr auto VTABLE{ VTABLE::ExtraLargeRefOwnerCells };
		static constexpr auto TYPE{ EXTRA_DATA_TYPE::kLargeRefOwnerCells };

		// members
		BSTArray<TESForm*> cells;  // 18
	};
	static_assert(sizeof(ExtraLargeRefOwnerCells) == 0x30);

	/**
	 * The animation sequence that ended last.
	 */
	class __declspec(novtable) ExtraLastFinishedSequence :
		public BSExtraData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ExtraLastFinishedSequence };
		static constexpr auto VTABLE{ VTABLE::ExtraLastFinishedSequence };
		static constexpr auto TYPE{ EXTRA_DATA_TYPE::kLastFinishedSequence };

		// members
		BSFixedString sequenceName;  // 18
	};
	static_assert(sizeof(ExtraLastFinishedSequence) == 0x20);

	/**
	 * The leveled list the reference was made from.
	 */
	class __declspec(novtable) ExtraLeveledItemBase :
		public BSExtraData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ExtraLeveledItemBase };
		static constexpr auto VTABLE{ VTABLE::ExtraLeveledItemBase };
		static constexpr auto TYPE{ EXTRA_DATA_TYPE::kLeveledItemBase };

		// members
		TESLevItem* leveledItem;  // 18
	};
	static_assert(sizeof(ExtraLeveledItemBase) == 0x20);

	/**
	 * The water a light shines on.
	 */
	class __declspec(novtable) ExtraLitWaterRefs :
		public BSExtraData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ExtraLitWaterRefs };
		static constexpr auto VTABLE{ VTABLE::ExtraLitWaterRefs };
		static constexpr auto TYPE{ EXTRA_DATA_TYPE::kLitWaterRefs };

		// members
		BSSimpleList<TESObjectREFR*> refs;  // 18
	};
	static_assert(sizeof(ExtraLitWaterRefs) == 0x28);

	/**
	 * The `kLocationRefType` extra data.
	 */
	class __declspec(novtable) ExtraLocationRefType :
		public BSExtraData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ExtraLocationRefType };
		static constexpr auto VTABLE{ VTABLE::ExtraLocationRefType };
		static constexpr auto TYPE{ EXTRA_DATA_TYPE::kLocationRefType };

		// members
		BSTArray<BGSLocationRefType*> locationRefTypes;  // 18
	};
	static_assert(sizeof(ExtraLocationRefType) == 0x30);

	/**
	 * The `kLockList` extra data. Its fields are not mapped.
	 */
	class __declspec(novtable) ExtraLockList :
		public BSExtraData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ExtraLockList };
		static constexpr auto VTABLE{ VTABLE::ExtraLockList };
		static constexpr auto TYPE{ EXTRA_DATA_TYPE::kLockList };

		// members
		std::uint8_t unk18[0x8];  // 18
	};
	static_assert(sizeof(ExtraLockList) == 0x20);

	/**
	 * The form IDs of references this one is tied to and that weren't loaded with it.
	 */
	class __declspec(novtable) ExtraMissingRefIDs :
		public BSExtraData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ExtraMissingRefIDs };
		static constexpr auto VTABLE{ VTABLE::ExtraMissingRefIDs };
		static constexpr auto TYPE{ EXTRA_DATA_TYPE::kMissingRefIDs };

		// members
		BSTSmallArray<std::uint32_t, 2> activateParents;    // 18
		std::uint32_t                   enableStateParent;  // 30
		std::uint32_t                   attachRef;          // 34
	};
	static_assert(sizeof(ExtraMissingRefIDs) == 0x38);

	/**
	 * A BSExtraData of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) ExtraModelSwap :
		public BSExtraData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ExtraModelSwap };
		static constexpr auto VTABLE{ VTABLE::ExtraModelSwap };
		static constexpr auto TYPE{ EXTRA_DATA_TYPE::kModelSwap };

		// members
		TESModel* model;  // 18
		TESForm*  form;   // 20 - the form the model belongs to
	};
	static_assert(sizeof(ExtraModelSwap) == 0x28);

	/**
	 * The bounds of a room or an occluder.
	 */
	class __declspec(novtable) ExtraMultiBound :
		public BSExtraData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ExtraMultiBound };
		static constexpr auto VTABLE{ VTABLE::ExtraMultiBound };
		static constexpr auto TYPE{ EXTRA_DATA_TYPE::kMultibound };

		// members
		NiPointer<BSMultiBound> multiBound;  // 18
	};
	static_assert(sizeof(ExtraMultiBound) == 0x20);

	/**
	 * The `kMultiboundData` extra data. Its fields are not mapped.
	 */
	class __declspec(novtable) ExtraMultiBoundData :
		public BSExtraData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ExtraMultiBoundData };
		static constexpr auto VTABLE{ VTABLE::ExtraMultiBoundData };
		static constexpr auto TYPE{ EXTRA_DATA_TYPE::kMultiboundData };

		// members
		std::uint8_t unk18[0x8];  // 18
	};
	static_assert(sizeof(ExtraMultiBoundData) == 0x20);

	/**
	 * Where a door stands on the navmesh behind it.
	 */
	class __declspec(novtable) ExtraNavMeshPortal :
		public BSExtraData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ExtraNavMeshPortal };
		static constexpr auto VTABLE{ VTABLE::ExtraNavMeshPortal };
		static constexpr auto TYPE{ EXTRA_DATA_TYPE::kNavmeshPortal };

		// members
		std::uint64_t navMeshID;  // 18 - the form ID of the navmesh, in the lower half, as the plugin's file has it
		std::uint16_t triangle;   // 20
	};
	static_assert(sizeof(ExtraNavMeshPortal) == 0x28);

	/**
	 * How far a cell's north is turned.
	 */
	class __declspec(novtable) ExtraNorthRotation :
		public BSExtraData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ExtraNorthRotation };
		static constexpr auto VTABLE{ VTABLE::ExtraNorthRotation };
		static constexpr auto TYPE{ EXTRA_DATA_TYPE::kNorthRotation };

		// members
		float northRotation;  // 18 - in radians
	};
	static_assert(sizeof(ExtraNorthRotation) == 0x20);

	/**
	 * The health of the parts that can break off the object.
	 */
	class __declspec(novtable) ExtraObjectBreakable :
		public BSExtraData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ExtraObjectBreakable };
		static constexpr auto VTABLE{ VTABLE::ExtraObjectBreakable };
		static constexpr auto TYPE{ EXTRA_DATA_TYPE::kObjectBreakable };

		// members
		BSTArray<float> bodyHealth;  // 18 - by the body's place in the 3D's physics system
	};
	static_assert(sizeof(ExtraObjectBreakable) == 0x30);

	/**
	 * The `kSavedDynamicIdles` extra data.
	 */
	class __declspec(novtable) ExtraObjectSavedDynamicIdles :
		public BSExtraData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ExtraObjectSavedDynamicIdles };
		static constexpr auto VTABLE{ VTABLE::ExtraObjectSavedDynamicIdles };
		static constexpr auto TYPE{ EXTRA_DATA_TYPE::kSavedDynamicIdles };

		// members
		std::uint8_t  savedIdles[0x18];  // 18 - an array
		BSFixedString projectName;       // 30
	};
	static_assert(sizeof(ExtraObjectSavedDynamicIdles) == 0x38);

	/**
	 * The `kSavedUnrecoverableSubgraphs` extra data. Its fields are not mapped.
	 */
	class __declspec(novtable) ExtraObjectSavedUnrecoverableSubgraphs :
		public BSExtraData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ExtraObjectSavedUnrecoverableSubgraphs };
		static constexpr auto VTABLE{ VTABLE::ExtraObjectSavedUnrecoverableSubgraphs };
		static constexpr auto TYPE{ EXTRA_DATA_TYPE::kSavedUnrecoverableSubgraphs };

		// members
		std::uint8_t unk18[0x118];  // 18
	};
	static_assert(sizeof(ExtraObjectSavedUnrecoverableSubgraphs) == 0x130);

	/**
	 * The planes next to an occlusion plane.
	 */
	class OcclusionPlaneLinkedRefData
	{
	public:
		F4_HEAP_REDEFINE_NEW(OcclusionPlaneLinkedRefData);

		// members
		ObjectRefHandle linkedRefs[4];  // 00 - by the edge they touch
	};
	static_assert(sizeof(OcclusionPlaneLinkedRefData) == 0x10);

	/**
	 * The occlusion planes joined to this one.
	 */
	class __declspec(novtable) ExtraOcclusionPlaneRefData :
		public BSExtraData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ExtraOcclusionPlaneRefData };
		static constexpr auto VTABLE{ VTABLE::ExtraOcclusionPlaneRefData };
		static constexpr auto TYPE{ EXTRA_DATA_TYPE::kOcclusionPlaneRefData };

		// members
		OcclusionPlaneLinkedRefData* data;  // 18 - owned
	};
	static_assert(sizeof(ExtraOcclusionPlaneRefData) == 0x20);

	/**
	 * What hides the things behind the reference.
	 */
	class __declspec(novtable) ExtraOcclusionShape :
		public BSExtraData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ExtraOcclusionShape };
		static constexpr auto VTABLE{ VTABLE::ExtraOcclusionShape };
		static constexpr auto TYPE{ EXTRA_DATA_TYPE::kOcclusionShape };

		// members
		NiPointer<BSOcclusionShape> occlusionShape;  // 18
	};
	static_assert(sizeof(ExtraOcclusionShape) == 0x20);

	/**
	 * What is told when the door has opened or closed.
	 */
	class __declspec(novtable) ExtraOpenCloseActivateRef :
		public BSExtraData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ExtraOpenCloseActivateRef };
		static constexpr auto VTABLE{ VTABLE::ExtraOpenCloseActivateRef };
		static constexpr auto TYPE{ EXTRA_DATA_TYPE::kOpenCloseActivateRef };

		// members
		ObjectRefHandle activateRef;  // 18
	};
	static_assert(sizeof(ExtraOpenCloseActivateRef) == 0x20);

	/**
	 * The reference this one was copied from.
	 */
	class __declspec(novtable) ExtraOriginalReference :
		public BSExtraData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ExtraOriginalReference };
		static constexpr auto VTABLE{ VTABLE::ExtraOriginalReference };
		static constexpr auto TYPE{ EXTRA_DATA_TYPE::kOriginalReference };

		// members
		ObjectRefHandle originalReference;  // 18
	};
	static_assert(sizeof(ExtraOriginalReference) == 0x20);

	/**
	 * How far the actor is with his package.
	 */
	class __declspec(novtable) ExtraPackageData :
		public BSExtraData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ExtraPackageData };
		static constexpr auto VTABLE{ VTABLE::ExtraPackageData };
		static constexpr auto TYPE{ EXTRA_DATA_TYPE::kPackageData };

		// members
		ActorPackageData* packageData;  // 18 - owned
	};
	static_assert(sizeof(ExtraPackageData) == 0x20);

	/**
	 * Where the actor stood when his package began.
	 */
	class __declspec(novtable) ExtraPackageStartLocation :
		public BSExtraData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ExtraPackageStartLocation };
		static constexpr auto VTABLE{ VTABLE::ExtraPackageStartLocation };
		static constexpr auto TYPE{ EXTRA_DATA_TYPE::kPackagesStartLoc };

		/**
		 * A place in the world.
		 */
		struct StartLocation
		{
		public:
			// members
			TESForm*      parent;    // 00 - the world space, or the interior cell
			NiPoint3      position;  // 08
			std::uint32_t unk14;     // 14
		};
		static_assert(sizeof(StartLocation) == 0x18);

		// members
		TESForm* worldOrCell;  // 18 - the worldspace, or the interior cell
		NiPoint3 position;     // 20
		float    rotationZ;    // 2C - in radians
	};
	static_assert(sizeof(ExtraPackageStartLocation) == 0x30);

	/**
	 * What an actor does at a patrol marker.
	 */
	class __declspec(novtable) ExtraPatrolRefData :
		public BSExtraData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ExtraPatrolRefData };
		static constexpr auto VTABLE{ VTABLE::ExtraPatrolRefData };
		static constexpr auto TYPE{ EXTRA_DATA_TYPE::kPatrolRefData };

		// members
		PatrolRefData* patrolRefData;  // 18
	};
	static_assert(sizeof(ExtraPatrolRefData) == 0x20);

	/**
	 * The `kPatrolRefInUseData` extra data: a patrol point reserved for one actor.
	 */
	class __declspec(novtable) ExtraPatrolRefInUseData :
		public BSExtraData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ExtraPatrolRefInUseData };
		static constexpr auto VTABLE{ VTABLE::ExtraPatrolRefInUseData };
		static constexpr auto TYPE{ EXTRA_DATA_TYPE::kPatrolRefInUseData };

		// members
		std::uint32_t userID;  // 18 - the form ID of the actor using the point; GetCanBeUsedBy compares and clears it
		std::uint32_t pad1C;   // 1C
	};
	static_assert(sizeof(ExtraPatrolRefInUseData) == 0x20);

	/**
	 * The opening between two rooms.
	 */
	class __declspec(novtable) ExtraPortal :
		public BSExtraData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ExtraPortal };
		static constexpr auto VTABLE{ VTABLE::ExtraPortal };
		static constexpr auto TYPE{ EXTRA_DATA_TYPE::kPortal };

		// members
		NiPointer<BSPortal> portal;  // 18
	};
	static_assert(sizeof(ExtraPortal) == 0x20);

	/**
	 * The rooms a portal joins.
	 */
	class PortalLinkedRefData
	{
	public:
		// members
		ObjectRefHandle linkedRooms[2];  // 00
	};
	static_assert(sizeof(PortalLinkedRefData) == 0x8);

	/**
	 * The two rooms on either side of a portal.
	 */
	class __declspec(novtable) ExtraPortalRefData :
		public BSExtraData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ExtraPortalRefData };
		static constexpr auto VTABLE{ VTABLE::ExtraPortalRefData };
		static constexpr auto TYPE{ EXTRA_DATA_TYPE::kPortalRefData };

		// members
		PortalLinkedRefData* data;  // 18 - owned
	};
	static_assert(sizeof(ExtraPortalRefData) == 0x20);

	/**
	 * The models that are loaded before an actor steps into or out of a power armor.
	 */
	class __declspec(novtable) ExtraPowerArmorPreload :
		public BSExtraData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ExtraPowerArmorPreload };
		static constexpr auto VTABLE{ VTABLE::ExtraPowerArmorPreload };
		static constexpr auto TYPE{ EXTRA_DATA_TYPE::kPowerArmorPreload };

		// members
		BSTSmartPointer<QueuedFile> queuedFile;    // 18
		bool                        queuedAddons;  // 20 - set once the parts were asked for
	};
	static_assert(sizeof(ExtraPowerArmorPreload) == 0x28);

	/**
	 * A BSExtraData of the engine's.
	 */
	class __declspec(novtable) ExtraPrimitive :
		public BSExtraData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ExtraPrimitive };
		static constexpr auto VTABLE{ VTABLE::ExtraPrimitive };
		static constexpr auto TYPE{ EXTRA_DATA_TYPE::kPrimitive };

		// members
		BGSPrimitive* primitive;  // 18
	};
	static_assert(sizeof(ExtraPrimitive) == 0x20);

	/**
	 * The `kCellMidLowProcess` extra data. Its fields are not mapped.
	 */
	class __declspec(novtable) ExtraProcessMiddleLow :
		public BSExtraData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ExtraProcessMiddleLow };
		static constexpr auto VTABLE{ VTABLE::ExtraProcessMiddleLow };
		static constexpr auto TYPE{ EXTRA_DATA_TYPE::kCellMidLowProcess };

		// members
		std::uint8_t unk18[0x8];  // 18
	};
	static_assert(sizeof(ExtraProcessMiddleLow) == 0x20);

	/**
	 * How a projected decal is stretched.
	 */
	class __declspec(novtable) ExtraProjectedDecalData :
		public BSExtraData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ExtraProjectedDecalData };
		static constexpr auto VTABLE{ VTABLE::ExtraProjectedDecalData };
		static constexpr auto TYPE{ EXTRA_DATA_TYPE::kProjectedDecalRef };

		// members
		float widthScale;   // 18
		float heightScale;  // 1C
	};
	static_assert(sizeof(ExtraProjectedDecalData) == 0x20);

	/**
	 * The `kPromotedRef` extra data.
	 */
	class __declspec(novtable) ExtraPromotedRef :
		public BSExtraData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ExtraPromotedRef };
		static constexpr auto VTABLE{ VTABLE::ExtraPromotedRef };
		static constexpr auto TYPE{ EXTRA_DATA_TYPE::kPromotedRef };

		// members
		BSTArray<TESForm*> promotedRefOwners;  // 18
	};
	static_assert(sizeof(ExtraPromotedRef) == 0x30);

	/**
	 * The files of a race the actor will change to.
	 */
	class __declspec(novtable) ExtraRaceData :
		public BSExtraData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ExtraRaceData };
		static constexpr auto VTABLE{ VTABLE::ExtraRaceData };
		static constexpr auto TYPE{ EXTRA_DATA_TYPE::kRaceData };

		// members
		BSTSmartPointer<QueuedFile> queuedFile;  // 18
	};
	static_assert(sizeof(ExtraRaceData) == 0x20);

	/**
	 * The marker a door with a random destination leads to.
	 */
	class __declspec(novtable) ExtraRandomTeleportMarker :
		public BSExtraData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ExtraRandomTeleportMarker };
		static constexpr auto VTABLE{ VTABLE::ExtraRandomTeleportMarker };
		static constexpr auto TYPE{ EXTRA_DATA_TYPE::kTeleportMarker };

		// members
		TESObjectREFR* marker;  // 18
	};
	static_assert(sizeof(ExtraRandomTeleportMarker) == 0x20);

	/**
	 * How near and how far the actor fights with a gun, in place of his combat style's distances.
	 */
	class __declspec(novtable) ExtraRangedDistOverride :
		public BSExtraData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ExtraRangedDistOverride };
		static constexpr auto VTABLE{ VTABLE::ExtraRangedDistOverride };
		static constexpr auto TYPE{ EXTRA_DATA_TYPE::kRangeDistOverride };

		// members
		float minDistance;  // 18
		float maxDistance;  // 1C
	};
	static_assert(sizeof(ExtraRangedDistOverride) == 0x20);

	/**
	 * A BSExtraData of the engine's.
	 */
	class __declspec(novtable) ExtraRank :
		public BSExtraData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ExtraRank };
		static constexpr auto VTABLE{ VTABLE::ExtraRank };
		static constexpr auto TYPE{ EXTRA_DATA_TYPE::kRank };

		// members
		std::uint32_t rank;  // 18
	};
	static_assert(sizeof(ExtraRank) == 0x20);

	/**
	 * What a water plane reflects.
	 */
	class __declspec(novtable) ExtraReflectedRefs :
		public BSExtraData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ExtraReflectedRefs };
		static constexpr auto VTABLE{ VTABLE::ExtraReflectedRefs };
		static constexpr auto TYPE{ EXTRA_DATA_TYPE::kReflectedRefs };

		// members
		BSTArray<ObjectRefHandle> refs;  // 18
	};
	static_assert(sizeof(ExtraReflectedRefs) == 0x30);

	/**
	 * The water planes that reflect the reference.
	 */
	class __declspec(novtable) ExtraReflectorRefs :
		public BSExtraData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ExtraReflectorRefs };
		static constexpr auto VTABLE{ VTABLE::ExtraReflectorRefs };
		static constexpr auto TYPE{ EXTRA_DATA_TYPE::kReflectorRefs };

		// members
		BSTArray<ObjectRefHandle> refs;  // 18
	};
	static_assert(sizeof(ExtraReflectorRefs) == 0x30);

	/**
	 * The `kRefrPath` extra data. Its fields are not mapped.
	 */
	class __declspec(novtable) ExtraRefrPath :
		public BSExtraData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ExtraRefrPath };
		static constexpr auto VTABLE{ VTABLE::ExtraRefrPath };
		static constexpr auto TYPE{ EXTRA_DATA_TYPE::kRefrPath };

		enum class PathType : std::uint32_t
		{
			kTranslation = 0,
			kSpline = 1
		};

		// members (angles in radians)
		NiPoint3      startPosition;     // 18
		NiPoint3      startTangent;      // 24
		NiPoint3      startAngles;       // 30
		NiPoint3      endPosition;       // 3C
		NiPoint3      endTangent;        // 48
		NiPoint3      endAngles;         // 54 - a translation keeps the turn from startAngles here
		float         speed;             // 60
		float         maxRotationSpeed;  // 64
		float         progress;          // 68 - along the spline
		std::uint32_t pathType;          // 6C - a PathType
	};
	static_assert(sizeof(ExtraRefrPath) == 0x70);

	/**
	 * How strongly the reference bends the light behind it: a stealth field's strength.
	 */
	class __declspec(novtable) ExtraRefractionProperty :
		public BSExtraData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ExtraRefractionProperty };
		static constexpr auto VTABLE{ VTABLE::ExtraRefractionProperty };
		static constexpr auto TYPE{ EXTRA_DATA_TYPE::kRefractionProperty };

		// members
		float refraction;  // 18
	};
	static_assert(sizeof(ExtraRefractionProperty) == 0x20);

	/**
	 * The `kRegionList` extra data.
	 */
	class __declspec(novtable) ExtraRegionList :
		public BSExtraData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ExtraRegionList };
		static constexpr auto VTABLE{ VTABLE::ExtraRegionList };
		static constexpr auto TYPE{ EXTRA_DATA_TYPE::kRegionList };

		// members
		TESRegionList* regionList;  // 18
	};
	static_assert(sizeof(ExtraRegionList) == 0x20);

	/**
	 * A furniture's marker and who uses it.
	 */
	struct MarkerUsedData
	{
	public:
		// members
		ActorHandle   actor;        // 00
		std::uint32_t markerIndex;  // 04
		AITimeStamp   expiration;   // 08 - of a reservation
	};
	static_assert(sizeof(MarkerUsedData) == 0xC);

	/**
	 * The places of a furniture that somebody is on his way to.
	 */
	class __declspec(novtable) ExtraReservedMarkers :
		public BSExtraData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ExtraReservedMarkers };
		static constexpr auto VTABLE{ VTABLE::ExtraReservedMarkers };
		static constexpr auto TYPE{ EXTRA_DATA_TYPE::kReservedMarkers };

		// members
		BSTArray<MarkerUsedData> reservedMarkers;  // 18
	};
	static_assert(sizeof(ExtraReservedMarkers) == 0x30);

	/**
	 * The room a room marker makes.
	 */
	class __declspec(novtable) ExtraRoom :
		public BSExtraData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ExtraRoom };
		static constexpr auto VTABLE{ VTABLE::ExtraRoom };
		static constexpr auto TYPE{ EXTRA_DATA_TYPE::kRoom };

		// members
		NiPointer<BSMultiBoundRoom> room;  // 18
	};
	static_assert(sizeof(ExtraRoom) == 0x20);

	/**
	 * A package that was run, and the day.
	 */
	struct RunOncePackage
	{
	public:
		// members
		TESPackage* package;  // 00
		std::int8_t day;      // 08
	};
	static_assert(sizeof(RunOncePackage) == 0x10);

	/**
	 * The once a day packages the actor has run.
	 */
	class __declspec(novtable) ExtraRunOncePacks :
		public BSExtraData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ExtraRunOncePacks };
		static constexpr auto VTABLE{ VTABLE::ExtraRunOncePacks };
		static constexpr auto TYPE{ EXTRA_DATA_TYPE::kRunOncePackages };

		// members
		BSSimpleList<RunOncePackage*>* packages;  // 18 - owned
	};
	static_assert(sizeof(ExtraRunOncePacks) == 0x20);

	/**
	 * An animation graph's state from a save, until there is a graph to give it to.
	 */
	class __declspec(novtable) ExtraSavedAnimation :
		public BSExtraData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ExtraSavedAnimation };
		static constexpr auto VTABLE{ VTABLE::ExtraSavedAnimation };
		static constexpr auto TYPE{ EXTRA_DATA_TYPE::kSavedAnimation };

		// members
		void* buffer;  // 18 - owned
	};
	static_assert(sizeof(ExtraSavedAnimation) == 0x20);

	/**
	 * The line a talking activator says.
	 */
	class __declspec(novtable) ExtraSayToTopicInfo :
		public BSExtraData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ExtraSayToTopicInfo };
		static constexpr auto VTABLE{ VTABLE::ExtraSayToTopicInfo };
		static constexpr auto TYPE{ EXTRA_DATA_TYPE::kSayToTopicInfo };

		// members
		TESTopic*               topic;            // 18
		DialogueItem*           dialogueItem;     // 20 - owned
		BGSDialogueBranch*      exclusiveBranch;  // 28
		BSSoundHandle           soundHandle;      // 30 - the voice
		const BGSSoundOutput*   soundOutput;      // 38 - in place of the voice's own
		const BGSSoundCategory* soundCategory;    // 40 - in place of the voice's own
		float                   voiceTimer;       // 48 - in seconds
		float                   voiceLength;      // 4C - in seconds
		bool                    voicePaused;      // 50
		bool                    voiceDone;        // 51
		std::uint32_t           soundID;          // 54
		NiControllerSequence*   talkingSequence;  // 58
		void*                   lipFile;          // 60 - a handle of the lip file, which FO4-CommonLib has no type for
	};
	static_assert(sizeof(ExtraSayToTopicInfo) == 0x68);

	/**
	 * A line that is said once a day, and when it was said last.
	 */
	struct SayOnceTopicInfos
	{
	public:
		// members
		TESTopicInfo* info;       // 00
		std::int32_t  dateStamp;  // 08 - the game's day
		float         hourStamp;  // 0C - its hour
	};
	static_assert(sizeof(SayOnceTopicInfos) == 0x10);

	/**
	 * The once a day lines the actor has said.
	 */
	class __declspec(novtable) ExtraSayTopicInfoOnceADay :
		public BSExtraData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ExtraSayTopicInfoOnceADay };
		static constexpr auto VTABLE{ VTABLE::ExtraSayTopicInfoOnceADay };
		static constexpr auto TYPE{ EXTRA_DATA_TYPE::kSayOnceADayTopicInfo };

		// members
		BSSimpleList<SayOnceTopicInfos*>* saidInfos;  // 18 - owned
	};
	static_assert(sizeof(ExtraSayTopicInfoOnceADay) == 0x20);

	/**
	 * A BSExtraData of the engine's.
	 */
	class __declspec(novtable) ExtraScale :
		public BSExtraData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ExtraScale };
		static constexpr auto VTABLE{ VTABLE::ExtraScale };
		static constexpr auto TYPE{ EXTRA_DATA_TYPE::kScale };

		// members
		float scale;  // 18
	};
	static_assert(sizeof(ExtraScale) == 0x20);

	/**
	 * The scene the actor is in.
	 */
	class __declspec(novtable) ExtraSceneData :
		public BSExtraData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ExtraSceneData };
		static constexpr auto VTABLE{ VTABLE::ExtraSceneData };
		static constexpr auto TYPE{ EXTRA_DATA_TYPE::kScene };

		// members
		BGSScene* scene;  // 18
	};
	static_assert(sizeof(ExtraSceneData) == 0x20);

	/**
	 * The references whose animations wait for this one's.
	 */
	class __declspec(novtable) ExtraScriptedAnimDependence :
		public BSExtraData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ExtraScriptedAnimDependence };
		static constexpr auto VTABLE{ VTABLE::ExtraScriptedAnimDependence };
		static constexpr auto TYPE{ EXTRA_DATA_TYPE::kScriptedAnimDependence };

		// members
		BSTArray<BSTTuple<ObjectRefHandle, std::uint32_t>> dependents;  // 18 - each with how often it was added
	};
	static_assert(sizeof(ExtraScriptedAnimDependence) == 0x30);

	/**
	 * The seed the plugin gives the reference, a tree's.
	 */
	class __declspec(novtable) ExtraSeed :
		public BSExtraData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ExtraSeed };
		static constexpr auto VTABLE{ VTABLE::ExtraSeed };
		static constexpr auto TYPE{ EXTRA_DATA_TYPE::kSeed };

		// members
		std::uint8_t seed;  // 18
	};
	static_assert(sizeof(ExtraSeed) == 0x20);

	/**
	 * Which parts of a cell the local map has uncovered.
	 */
	class __declspec(novtable) ExtraSeenData :
		public BSExtraData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ExtraSeenData };
		static constexpr auto VTABLE{ VTABLE::ExtraSeenData };
		static constexpr auto TYPE{ EXTRA_DATA_TYPE::kSeenData };

		// members
		SeenData* seenData;  // 18 - owned
	};
	static_assert(sizeof(ExtraSeenData) == 0x20);

	/**
	 * The `kShouldWear` extra data. It adds no fields to BSExtraData.
	 */
	class __declspec(novtable) ExtraShouldWear :
		public BSExtraData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ExtraShouldWear };
		static constexpr auto VTABLE{ VTABLE::ExtraShouldWear };
		static constexpr auto TYPE{ EXTRA_DATA_TYPE::kShouldWear };
	};
	static_assert(sizeof(ExtraShouldWear) == 0x18);

	/**
	 * The soul in a gem. Left from the games before.
	 */
	class __declspec(novtable) ExtraSoul :
		public BSExtraData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ExtraSoul };
		static constexpr auto VTABLE{ VTABLE::ExtraSoul };
		static constexpr auto TYPE{ EXTRA_DATA_TYPE::kSoul };

		// members
		std::uint8_t soul;  // 18 - a SOUL_LEVEL
	};
	static_assert(sizeof(ExtraSoul) == 0x20);

	/**
	 * The sound output the reference is heard through in place of its sound's own.
	 */
	class __declspec(novtable) ExtraSoundOutputOverride :
		public BSExtraData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ExtraSoundOutputOverride };
		static constexpr auto VTABLE{ VTABLE::ExtraSoundOutputOverride };
		static constexpr auto TYPE{ EXTRA_DATA_TYPE::kSoundOutput };

		// members
		BGSSoundOutput* soundOutput;  // 18
	};
	static_assert(sizeof(ExtraSoundOutputOverride) == 0x20);

	/**
	 * The container the reference was spawned for.
	 */
	class __declspec(novtable) ExtraSpawnContainer :
		public BSExtraData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ExtraSpawnContainer };
		static constexpr auto VTABLE{ VTABLE::ExtraSpawnContainer };
		static constexpr auto TYPE{ EXTRA_DATA_TYPE::kSpawnCount };

		// members
		ObjectRefHandle container;  // 18
	};
	static_assert(sizeof(ExtraSpawnContainer) == 0x20);

	/**
	 * The message that names where a door leads.
	 */
	class __declspec(novtable) ExtraTeleportName :
		public BSExtraData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ExtraTeleportName };
		static constexpr auto VTABLE{ VTABLE::ExtraTeleportName };
		static constexpr auto TYPE{ EXTRA_DATA_TYPE::kTeleportName };

		// members
		BGSMessage* message;  // 18
	};
	static_assert(sizeof(ExtraTeleportName) == 0x20);

	/**
	 * How often the player has come into the cell from another.
	 */
	class __declspec(novtable) ExtraTransitionCellCount :
		public BSExtraData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ExtraTransitionCellCount };
		static constexpr auto VTABLE{ VTABLE::ExtraTransitionCellCount };
		static constexpr auto TYPE{ EXTRA_DATA_TYPE::kCellTransCount };

		// members
		std::uint32_t count;  // 18
	};
	static_assert(sizeof(ExtraTransitionCellCount) == 0x20);

	/**
	 * The places of a furniture that are taken.
	 */
	class __declspec(novtable) ExtraUsedMarkers :
		public BSExtraData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ExtraUsedMarkers };
		static constexpr auto VTABLE{ VTABLE::ExtraUsedMarkers };
		static constexpr auto TYPE{ EXTRA_DATA_TYPE::kUsedMarkers };

		// members
		BSTArray<MarkerUsedData> usedMarkers;  // 18
	};
	static_assert(sizeof(ExtraUsedMarkers) == 0x30);

	/**
	 * The voice the actor has in place of his base's.
	 */
	class __declspec(novtable) ExtraVoiceType :
		public BSExtraData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ExtraVoiceType };
		static constexpr auto VTABLE{ VTABLE::ExtraVoiceType };
		static constexpr auto TYPE{ EXTRA_DATA_TYPE::kVoiceType };

		// members
		BGSVoiceType* voiceType;  // 18
	};
	static_assert(sizeof(ExtraVoiceType) == 0x20);

	/**
	 * The `kWaterCurrentZoneData` extra data.
	 */
	class __declspec(novtable) ExtraWaterCurrentZoneData :
		public BSExtraData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ExtraWaterCurrentZoneData };
		static constexpr auto VTABLE{ VTABLE::ExtraWaterCurrentZoneData };
		static constexpr auto TYPE{ EXTRA_DATA_TYPE::kWaterCurrentZoneData };

		// members
		std::uint8_t  currents[0x30];  // 18 - a hash map
		std::uint64_t unk48;           // 48
		void*         zone;            // 50
		NiPoint3      minimum;         // 58
		NiPoint3      maximum;         // 64
	};
	static_assert(sizeof(ExtraWaterCurrentZoneData) == 0x70);

	/**
	 * The `kWaterData` extra data.
	 */
	class __declspec(novtable) ExtraWaterData :
		public BSExtraData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ExtraWaterData };
		static constexpr auto VTABLE{ VTABLE::ExtraWaterData };
		static constexpr auto TYPE{ EXTRA_DATA_TYPE::kWaterData };

		// members
		std::uint64_t unk18;           // 18
		void*         currentActions;  // 20 - an array: what the water's current does to what floats in it
	};
	static_assert(sizeof(ExtraWaterData) == 0x28);

	/**
	 * The lights that shine on the water.
	 */
	class __declspec(novtable) ExtraWaterLightRefs :
		public BSExtraData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ExtraWaterLightRefs };
		static constexpr auto VTABLE{ VTABLE::ExtraWaterLightRefs };
		static constexpr auto TYPE{ EXTRA_DATA_TYPE::kWaterLightRefs };

		// members
		BSSimpleList<TESObjectREFR*> refs;  // 18
	};
	static_assert(sizeof(ExtraWaterLightRefs) == 0x28);

	/**
	 * A cell's physics world.
	 */
	class __declspec(novtable) ExtraHavok :
		public BSExtraData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ExtraHavok };
		static constexpr auto VTABLE{ VTABLE::ExtraHavok };
		static constexpr auto TYPE{ EXTRA_DATA_TYPE::kHavok };

		// members
		NiPointer<bhkWorld>        world;                 // 18
		NiPointer<CellHfCollision> heightFieldCollision;  // 20 - of the cell's land
	};
	static_assert(sizeof(ExtraHavok) == 0x28);

	/**
	 * The physics bodies' state from a save, until the 3D is loaded.
	 */
	class __declspec(novtable) ExtraSavedHavokData :
		public BSExtraData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ExtraSavedHavokData };
		static constexpr auto VTABLE{ VTABLE::ExtraSavedHavokData };
		static constexpr auto TYPE{ EXTRA_DATA_TYPE::kSavedHavokData };

		// members
		void* buffer;  // 18 - owned
	};
	static_assert(sizeof(ExtraSavedHavokData) == 0x20);

	/**
	 * Whether nothing can hit the actor.
	 */
	class __declspec(novtable) ExtraGhost :
		public BSExtraData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ExtraGhost };
		static constexpr auto VTABLE{ VTABLE::ExtraGhost };
		static constexpr auto TYPE{ EXTRA_DATA_TYPE::kGhost };

		// members
		bool ghost;  // 18
	};
	static_assert(sizeof(ExtraGhost) == 0x20);

	/**
	 * The `kCellWaterEnvMap` extra data.
	 */
	class __declspec(novtable) ExtraCellWaterEnvMap :
		public BSExtraData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ExtraCellWaterEnvMap };
		static constexpr auto VTABLE{ VTABLE::ExtraCellWaterEnvMap };
		static constexpr auto TYPE{ EXTRA_DATA_TYPE::kCellWaterEnvMap };

		// members
		TESTexture waterEnvMap;  // 18
	};
	static_assert(sizeof(ExtraCellWaterEnvMap) == 0x28);

	/**
	 * A BSExtraData of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) ExtraEditorRef3DData :
		public BSExtraData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ExtraEditorRef3DData };
		static constexpr auto VTABLE{ VTABLE::ExtraEditorRef3DData };

		// members
		std::uint8_t unk18[0x10];  // 18
	};
	static_assert(sizeof(ExtraEditorRef3DData) == 0x28);

	/**
	 * The `kRefFurnitureEntryData` extra data. Its fields are not mapped.
	 */
	class __declspec(novtable) ExtraFurnitureEntryData :
		public BSExtraData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ExtraFurnitureEntryData };
		static constexpr auto VTABLE{ VTABLE::ExtraFurnitureEntryData };
		static constexpr auto TYPE{ EXTRA_DATA_TYPE::kRefFurnitureEntryData };

		// members
		std::uint8_t unk18[0x8];  // 18
	};
	static_assert(sizeof(ExtraFurnitureEntryData) == 0x20);

	/**
	 * What a room marker is joined to and lit with.
	 */
	class RoomRefData
	{
	public:
		// members
		BSSimpleList<ObjectRefHandle> portals;           // 00
		BSSimpleList<ObjectRefHandle> rooms;             // 10
		bool                          master;            // 20 - the room the joined ones take their light and image space from
		BGSLightingTemplate*          lightingTemplate;  // 28
		TESImageSpace*                imageSpace;        // 30
	};
	static_assert(sizeof(RoomRefData) == 0x38);

	/**
	 * A room marker's room.
	 */
	class __declspec(novtable) ExtraRoomRefData :
		public BSExtraData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ExtraRoomRefData };
		static constexpr auto VTABLE{ VTABLE::ExtraRoomRefData };
		static constexpr auto TYPE{ EXTRA_DATA_TYPE::kRoomRefData };

		// members
		RoomRefData* data;  // 18 - owned
	};
	static_assert(sizeof(ExtraRoomRefData) == 0x20);

	/**
	 * The animation sequences the reference is playing.
	 */
	class __declspec(novtable) ExtraAnimationSequencer :
		public BSExtraData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ExtraAnimationSequencer };
		static constexpr auto VTABLE{ VTABLE::ExtraAnimationSequencer };
		static constexpr auto TYPE{ EXTRA_DATA_TYPE::kAnimSequencer };

		// members
		BGSAnimationSequencer* animationSequencer;  // 18 - owned
	};
	static_assert(sizeof(ExtraAnimationSequencer) == 0x20);

	/**
	 * The `kEditorRefMoveData` extra data. Its fields are not mapped.
	 */
	class __declspec(novtable) ExtraEditorRefMoveData :
		public BSExtraData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ExtraEditorRefMoveData };
		static constexpr auto VTABLE{ VTABLE::ExtraEditorRefMoveData };
		static constexpr auto TYPE{ EXTRA_DATA_TYPE::kEditorRefMoveData };

		// members
		std::uint8_t unk18[0x28];  // 18
	};
	static_assert(sizeof(ExtraEditorRefMoveData) == 0x40);

	/**
	 * The sounds of a weapon that isn't an actor's.
	 */
	class __declspec(novtable) ExtraRefWeaponSounds :
		public BSExtraData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ExtraRefWeaponSounds };
		static constexpr auto VTABLE{ VTABLE::ExtraRefWeaponSounds };
		static constexpr auto TYPE{ EXTRA_DATA_TYPE::kRefWeaponSounds };

		// members
		const BGSSoundKeywordMapping* soundMapping;  // 18
		BSSoundHandle                 fireSound;     // 20
		BSSoundHandle                 fireSound2D;   // 28 - the tail, heard from no place
	};
	static_assert(sizeof(ExtraRefWeaponSounds) == 0x30);

	/**
	 * A BSExtraData of the engine's.
	 */
	class __declspec(novtable) ExtraGIDBuffer :
		public BSExtraData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ExtraGIDBuffer };
		static constexpr auto VTABLE{ VTABLE::ExtraGIDBuffer };

		// members
		char*         buffer;  // 18 - owned
		std::uint64_t unk20;   // 20
	};
	static_assert(sizeof(ExtraGIDBuffer) == 0x28);

	/**
	 * A BSExtraData of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) ExtraMasterFileCell :
		public BSExtraData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ExtraMasterFileCell };
		static constexpr auto VTABLE{ VTABLE::ExtraMasterFileCell };

		// override (BSExtraData)
		~ExtraMasterFileCell() override;  // 00

		// members
		std::uint8_t unk18[0x8];  // 18
	};
	static_assert(sizeof(ExtraMasterFileCell) == 0x20);

	/**
	 * A BSExtraData of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) ExtraMasterLocation :
		public BSExtraData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ExtraMasterLocation };
		static constexpr auto VTABLE{ VTABLE::ExtraMasterLocation };

		// override (BSExtraData)
		~ExtraMasterLocation() override;  // 00

		// members
		std::uint8_t unk18[0x8];  // 18
	};
	static_assert(sizeof(ExtraMasterLocation) == 0x20);

	/**
	 * A BSExtraData of the engine's.
	 */
	class __declspec(novtable) ExtraPreVisRefs :
		public BSExtraData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ExtraPreVisRefs };
		static constexpr auto VTABLE{ VTABLE::ExtraPreVisRefs };

		// override (BSExtraData)
		~ExtraPreVisRefs() override;  // 00

		// members
		BSTSet<std::uint32_t> refs;  // 18 - the form IDs of the references in the precomputed visibility, as the plugin's file has them
	};
	static_assert(sizeof(ExtraPreVisRefs) == 0x48);
}
