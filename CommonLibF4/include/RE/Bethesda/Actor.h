#pragma once

#include "RE/Bethesda/AITimeStamp.h"
#include "RE/Bethesda/BGSDefaultObjectManager.h"
#include "RE/Bethesda/BGSInventoryItem.h"
#include "RE/Bethesda/BSContainer.h"
#include "RE/Bethesda/BSFixedString.h"
#include "RE/Bethesda/BSLock.h"
#include "RE/Bethesda/BSPointerHandle.h"
#include "RE/Bethesda/BSSoundHandle.h"
#include "RE/Bethesda/BSSpring.h"
#include "RE/Bethesda/BSTArray.h"
#include "RE/Bethesda/BSTEvent.h"
#include "RE/Bethesda/BSTHashMap.h"
#include "RE/Bethesda/BSTSingleton.h"
#include "RE/Bethesda/BSTSmartPointer.h"
#include "RE/Bethesda/BSTTuple.h"
#include "RE/Bethesda/Detection.h"
#include "RE/Bethesda/IMovementInterface.h"
#include "RE/Bethesda/IOTask.h"
#include "RE/Bethesda/Movement.h"
#include "RE/Bethesda/TESBoundObjects.h"
#include "RE/Bethesda/TESObjectREFRs.h"
#include "RE/NetImmerse/NiFlags.h"
#include "RE/NetImmerse/NiPoint.h"
#include "RE/NetImmerse/NiSmartPointer.h"

namespace RE
{
	class TESEscortPackageData;

	class Actor;
	class NiAVObject;
	class TESIdleForm;
	class TESObjectREFR;
	class ActorValueInfo;
	class TESForm;
	class TESBoundObject;
	class TESRace;
	struct SubgraphIdentifier;
	class TESFaction;

	class BGSImpactDataSet;
	class BGSTextureSet;
	class DetectionListener;

	class PackageTarget;
	class IAIWorldLocation;
	enum class DIALOGUE_SUBTYPE;

	class BGSBodyPart;
	class BGSMaterialType;
	class BGSAttackDataMap;

	class Projectile;

	class LipSynchAnim;
	namespace MagicSystem
	{
		enum class CastingSource;
	}

	namespace PackageNS
	{
		enum class CRIME_TYPE;
	}

	enum class ACTOR_CRITICAL_STAGE;
	enum class ACTOR_LIFE_STATE;
	enum class ATTACK_STATE_ENUM;
	enum class COMMAND_TYPE;
	enum class DEFAULT_OBJECT;
	enum class PACKAGE_OBJECT_TYPE;
	enum class POWER_ATTACK_TYPE;
	enum class RESET_3D_FLAGS;
	enum class SEX : std::uint32_t;

	template <class>
	class AnimationStanceFireLocationData;

	template <class>
	class BSPointerHandleSmartPointer;

	template <class, class, class, template <class> class>
	class BSResponse;

	template <class>
	class DoNothingUnhandledPolicy;

	class ActiveEffect;
	class ActorMagicCaster;
	class ActorMover;
	class ActorPackageLoadFormBuffer;
	class AimModel;
	class AIProcess;
	class AlchemyItem;
	class BGSAction;
	class BGSAttackData;
	class BSPathingAvoidNodeArray;
	class EnchantmentItem;
	class BGSSaveFormBuffer;
	class bhkCharacterController;
	class bhkCharacterMoveFinishEvent;
	class bhkCharacterStateChangeEvent;
	class bhkNonSupportContactEvent;
	class bhkNPCollisionObject;
	class bhkRagdollPenetrationUtil;
	class BipedAnim;
	class BSCloneReserver;
	class BSClothExtraData;
	class BSFaceGenAnimationData;
	class BSLightingShaderProperty;
	class BSPathingRequest;
	class CombatController;
	class CombatGroup;
	class EffectItem;
	class EquippedItem;
	class EquippedItemData;
	class HitData;
	class IAnimationStanceData;
	class IProcedureTreeExecState;
	class MovementControllerNPC;
	class MovementMessageActorCollision;
	class MovementMessageNewPath;
	class MovementMessageUpdateRequestImmediate;
	class MuzzleFlash;
	class PackageLocation;
	class PerkEntryVisitor;
	class PerkRankVisitor;
	class QueuedFile;
	class QueuedItem;

	struct ActorCPMEvent;
	struct ActorInventoryEvent;
	struct ActorMotionFeedbackData;
	struct ActorMotionFeedbackOutput;
	struct AIPerkData;
	struct BSAnimationGraphVariableCache;
	struct BSMovementDataChangedEvent;
	struct BSTransformDeltaEvent;
	struct BSSubGraphActivationUpdate;
	struct CastPowerItem;
	struct DeferredHideLimb;
	struct HighProcessData;
	struct ObjectstoAcquire;
	struct Perks;

	namespace ActorEquipManagerEvent
	{
		struct Event;
	}

	namespace MagicSystem
	{
		enum class CannotCastReason;
		// What a ward does.
		enum class WardState
		{
			kNone = 0,
			kAbsorb = 1,
			kBreak = 2,
		};

	}

	namespace PerkValueEvents
	{
		struct PerkValueChangedEvent;
		struct PerkEntryUpdatedEvent;
	}

	enum class PTYPE : std::int32_t
	{
		kExplore = 0,
		kFollow = 1,
		kEscore = 2,  // kEscort, misspelt
		kEscort = 2,
		kEat = 3,
		kSleep = 4,
		kWander = 5,
		kTravel = 6,
		kAccompany = 7,
		kUseItemAt = 8,
		kAmbush = 9,
		kFleeNonCombat = 10,
		kCastMagic = 11,
		kSandbox = 12,
		kPatrol = 13,
		kGuard = 14,
		kDialogue = 15,
		kUseWeapon = 16,
		kFind = 17,
		kCustom = 18,
		kTemplate = 19,
		kActivate = 20,
		kAlarm = 21,
		kFlee = 22,
		kTrespass = 23,
		kSpectator = 24,
		kGreet = 25,
		kGetUp = 26,
		kDoNothing = 27,
		kInGameDialogue = 28,
		kSurface = 29,
		kSearchForAttacker = 30,
		kAvoidReference = 31,
		kBumpReaction = 32,
		kGrenadeMineReaction = 33,
		kStealWarning = 34,
		kPickpocketWarning = 35,
		kMovementBlocked = 36,
		kVampireFeed = 37,
		kCannibal = 38,
		kLand = 39,
		kUnused = 40,
		kMountActor = 41,
		kDismountActor = 42,
		kClearMountPosition = 43,
		kClearPowerArmorExit = 44,
		kCount = 45,
	};

	enum class ACTOR_AGGRESSION : std::int32_t
	{
		kCalmed = -1,
		kUnaggressive = 0,
		kAggressive = 1,
		kVeryAggressive = 2,
		kFrenzied = 3,
		kMax = kFrenzied,
	};

	enum class ACTOR_AGGRO_RADIUS : std::uint32_t
	{
		kWarn = 0,
		kWarnAndAttack = 1,
		kAttack = 2,
		kCount = 3,
	};

	enum class ACTOR_ASSISTANCE : std::uint32_t
	{
		kHelpsNobody = 0,
		kHelpsAllies = 1,
		kHelpsFriends = 2,
		kCount = 3,
	};

	enum class ACTOR_COMBAT_STATE : std::int32_t
	{
		kNone = 0,
		kCombat = 1,
		kSearching = 2,
	};

	enum class ACTOR_CONFIDENCE : std::uint32_t
	{
		kCowardly = 0,
		kCautious = 1,
		kAverage = 2,
		kBrave = 3,
		kFoolhardy = 4,
		kCount = 5,
	};

	enum class ACTOR_CRITICAL_STAGE
	{
		kNone = 0,
		kGooStart = 1,
		kGooEnd = 2,
		kDisintegrateStart = 3,
		kDisintegrateEnd = 4,
		kFreezeStart = 5,
		kFreezeEnd = 6,
	};

	// LIFE_STATE by the engine's name.
	enum class ACTOR_LIFE_STATE
	{
		kAlive = 0,
		kDying = 1,
		kDead = 2,
		kUnconscious = 3,
		kReanimate = 4,
		kRecycle = 5,
		kRestrained = 6,
		kEssentialDown = 7,
		kBleedout = 8,
	};

	enum class ACTOR_MOVEMENT_TYPE : std::uint32_t
	{
		kWalk = 0,
		kRun = 1,
		kSneak = 2,
		kBleedout = 3,
		kSwim = 4,
	};

	// ActorState::stance.
	enum class ACTOR_STANCE : std::uint32_t
	{
		kNormal = 0,
		kSneaking = 1,
		kCoverVeryLow = 2,
		kCoverLow = 3,
		kCoverMid = 4,
		kCoverHigh = 5,
		kCount = 6,
	};

	// The first seven states, the melee ones of ActorState::meleeAttackState. A gun's go on from there.
	enum class ATTACK_STATE_ENUM
	{
		kNone = 0,
		kDraw = 1,
		kSwing = 2,
		kHit = 3,
		kNextAttack = 4,
		kFollowThrough = 5,
		kBash = 6,
	};

	// ActorState::knockState.
	enum class KNOCK_STATE_ENUM : std::uint32_t
	{
		kNormal = 0,
		kExplode = 1,
		kExplodeLeadIn = 2,
		kOut = 3,
		kOutLeadIn = 4,
		kQueued = 5,
		kGetUp = 6,
		kDown = 7,
		kWaitForTaskQueue = 8,
	};

	enum class SIT_SLEEP_STATE : std::uint32_t
	{
		kNormal = 0,
		kWantToSit = 1,
		kWaitingForSitAnim = 2,

		kIsSitting = 3,
		kRidingMount = static_cast<std::underlying_type_t<SIT_SLEEP_STATE>>(kIsSitting),

		kWantToStand = 4,

		kWantToSleep = 5,
		kWaitingForSleepAnim = 6,
		kIsSleeping = 7,
		kWantToWake = 8
	};

	// How far the actor was meant to move and did, in a frame: what Actor::ComputeMotionFeedbackSpeedAndDirection reads.
	struct ActorMotionFeedbackData
	{
	public:
		// members
		NiPoint3 desiredWorldDelta;  // 00
		NiPoint3 actualWorldDelta;   // 0C
		float    previousSpeed;      // 18
		float    previousDirection;  // 1C
		float    currentHeading;     // 20
	};
	static_assert(sizeof(ActorMotionFeedbackData) == 0x24);

	struct ActorStance
	{
	public:
		// members
		std::uint8_t stance;          // 00
		std::uint8_t stanceModifier;  // 01
		bool         mirrored;        // 02
	};
	static_assert(sizeof(ActorStance) == 0x03);

	// A limb that came off and waits to be hidden, in a list (MiddleHighProcessData::headDeferredHideLimb).
	struct DeferredHideLimb
	{
	public:
		// members
		float                      dismemberTimer;       // 00
		BGSBodyPartDefs::LIMB_ENUM limbIndex;            // 04
		NiPointer<NiNode>          dismemberedLimbRoot;  // 08
		NiPointer<NiNode>          replacementLimb;      // 10
		DeferredHideLimb*          next;                 // 18
		bool                       explosion;            // 20
	};
	static_assert(sizeof(DeferredHideLimb) == 0x28);

	struct MiddleLowProcessData
	{
	public:
		// members
		std::int32_t hourPackageEvaluated;  // 0
	};
	static_assert(sizeof(MiddleLowProcessData) == 0x4);

	// Where on an actor CalculateLOSLocation answers: the bones its race names for the head and the torso, else a share of
	// its height.
	enum class ACTOR_LOS_LOCATION
	{
		kNone = 0,
		kEye = 1,
		kHead = 2,
		kTorso = 3,
		kFeet = 4,
		kCount = 5,
	};

	class __declspec(novtable) ActorPackageData
	{
	public:
		static constexpr auto RTTI{ RTTI::ActorPackageData };
		static constexpr auto VTABLE{ VTABLE::ActorPackageData };

		virtual ~ActorPackageData();  // 00

		// add
		virtual PTYPE                    GetPackageType() = 0;                                                                              // 01
		virtual IProcedureTreeExecState* GetProcedureExecState() { return nullptr; }                                                        // 02
		virtual void                     SetProcedureExecState([[maybe_unused]] IProcedureTreeExecState& a_procedureExecState) { return; }  // 03
		virtual void                     ClearProcedureExecState() { return; }                                                              // 04
		virtual void                     SaveGame(BGSSaveFormBuffer* a_saveGameBuffer) = 0;                                                 // 05
		virtual void                     LoadGame(ActorPackageLoadFormBuffer* a_loadGameBuffer) = 0;                                        // 06
		virtual void                     InitLoadGame([[maybe_unused]] ActorPackageLoadFormBuffer* a_loadGameBuffer) { return; }            // 07
		virtual void                     ResetPackData([[maybe_unused]] TESPackage* a_pack) { return; }                                     // 08
	};
	static_assert(sizeof(ActorPackageData) == 0x8);

	class ActorPackage
	{
	public:
		/**
		 * Ends the package a_actor runs, with its procedures' clean-up, and empties this.
		 */
		void Clear(Actor* a_actor)
		{
			using func_t = decltype(&ActorPackage::Clear);
			static REL::Relocation<func_t> func{ REL::VariantID(578998, 2231436, 0xE75A20) };  // VR: tested
			return func(this, a_actor);
		}

		// members
		BSSpinLock        packageLock;            // 00
		TESPackage*       package;                // 08
		ActorPackageData* data;                   // 10
		ObjectRefHandle   target;                 // 18
		std::int32_t      currentProcedureIndex;  // 1C
		float             packageStartTime;       // 20
		std::uint32_t     modifiedPackageFlag;    // 24
		std::uint16_t     modifiedInterruptFlag;  // 28
		std::int8_t       actorPackageFlags;      // 2A
		std::int8_t       preferredSpeed;         // 2B
	};
	static_assert(sizeof(ActorPackage) == 0x30);

	struct CommandedActorData
	{
	public:
		// members
		ActorHandle   commandedActor;  // 00
		ActiveEffect* activeEffect;    // 08
	};
	static_assert(sizeof(CommandedActorData) == 0x10);

	class ActiveEffectList
	{
	public:
		// members
		BSTArray<BSTSmartPointer<ActiveEffect>> data;       // 00
		std::int8_t                             iterating;  // 18
	};
	static_assert(sizeof(ActiveEffectList) == 0x20);

	struct SubGraphIdleRootData
	{
	public:
		// members
		SubgraphIdentifier subGraphID;      // 00
		BSFixedString      idleRootName;    // 08
		std::int8_t        count;           // 10
		std::int8_t        activeCount;     // 11
		bool               forFirstPerson;  // 12
	};
	static_assert(sizeof(SubGraphIdleRootData) == 0x18);

	class __declspec(novtable) AimModel
	{
	public:
		class Component;
		BGSAimModel::Data               aimModelData;          // 00
		BSSpring::SpringState<NiPoint2> recoilSpring;          // 40
		BSSpring::SpringState<NiPoint2> recoilDiminishSpring;  // 54
		NiPoint2                        targetRecoilHead;      // 68
		NiPoint2                        currentRecoilHead;     // 70
		NiPoint2                        prevRecoilRad;         // 78
		NiPoint2                        preShotAimRad;         // 80
		Actor*                          actor;                 // 88
		float                           fireConeSize;          // 90
		float                           lastShotDeltaMs;       // 94
		unsigned int                    continuousShots;       // 98

		/**
		 * One shot: widens the fire cone and adds the recoil. Hook it to change either.
		 */
		void OnFire()
		{
			using func_t = decltype(&AimModel::OnFire);
			static REL::Relocation<func_t> func{ REL::VariantID(369173, 2214972, 0x835500) };  // VR: tested
			return func(this);
		}

		/**
		 * The largest and the smallest radius the fire cone can have as the actor stands and aims, in radians. fireConeSize says where
		 * between them it is now, from 0 for the smallest to 1.
		 */
		void GetFireConeRadiusExtents(float& a_max, float& a_min)
		{
			using func_t = decltype(&AimModel::GetFireConeRadiusExtents);
			static REL::Relocation<func_t> func{ REL::RelocationID(1391756, 2214973) };  // VR: tested
			return func(this, a_max, a_min);
		}
	};
	static_assert(sizeof(AimModel) == 0xA0);

	class __declspec(novtable) EquippedItemData :
		public NiRefObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::EquippedItemData };
		static constexpr auto VTABLE{ VTABLE::EquippedItemData };

		// add
		virtual void          SaveGame(BGSSaveFormBuffer* a_saveGameBuffer, const EquippedItem& a_equippedItem) const = 0;  // 02
		virtual void          LoadGame(BGSLoadFormBuffer* a_loadGameBuffer, const EquippedItem& a_equippedItem) = 0;        // 03
		virtual std::uint32_t GetObjectType() const = 0;                                                                    // 04
	};
	static_assert(sizeof(EquippedItemData) == 0x10);

	// A weapon's muzzle flash, which EquippedWeaponData keeps while the weapon fires. Read from MuzzleFlash::MuzzleFlash
	// (Projectile*, TESObjectREFR*) in Fallout4VR.exe 1.2.72 and Fallout4.exe 1.10.163, which build it alike.
	class MuzzleFlash
	{
	public:
		/**
		 * Makes the projectile's muzzle flash light at flash3D and keeps it in light, unless muzzle flash lights are off.
		 */
		void AttachLight()
		{
			using func_t = decltype(&MuzzleFlash::AttachLight);
			static REL::Relocation<func_t> func{ REL::RelocationID(1163239, 2236920) };  // VR: tested
			return func(this);
		}

		/**
		 * Adds the light to the scene while the flash is enabled, with a dimmer of 1, and sets the dimmer to 0 else. With a_moveWithOrigin
		 * it first moves the light by the last shift of the world's origin.
		 */
		void UpdateLight(bool a_moveWithOrigin)
		{
			using func_t = decltype(&MuzzleFlash::UpdateLight);
			static REL::Relocation<func_t> func{ REL::RelocationID(976501, 2236921) };  // VR: tested
			return func(this, a_moveWithOrigin);
		}

		/**
		 * Makes the muzzle flash of a projectile on its fire node and keeps it in the shooter's equipped weapon data. Hook it to
		 * leave the flash out.
		 */
		static void SpawnMuzzleFlash(TESObjectREFR* a_shooter, Projectile* a_projectile)
		{
			using func_t = decltype(&MuzzleFlash::SpawnMuzzleFlash);
			static REL::Relocation<func_t> func{ REL::RelocationID(962811, 2236923) };  // VR: tested
			return func(a_shooter, a_projectile);
		}

		/**
		 * Moves the flash to the muzzle of the weapon a reference holds.
		 */
		void Position3D(TESObjectREFR* a_ref, bool a_updateWorld)
		{
			using func_t = decltype(&MuzzleFlash::Position3D);
			static REL::Relocation<func_t> func{ REL::RelocationID(1311341, 2236918) };  // VR: tested
			return func(this, a_ref, a_updateWorld);
		}

		// members
		bool               enabled;         // 00
		std::uint8_t       unk01;           // 01
		bool               updateLight;     // 02
		float              enableTimer;     // 04
		float              durationTimer;   // 08
		std::uint32_t      unk0C;           // 0C
		NiPointer<NiNode>  flash3D;         // 10 - the flash's own 3D, placed at fireNode
		NiPointer<NiNode>  fireNode;        // 18 - the projectile's fire node (Projectile::GetFireNode), where the weapon fires from
		NiPointer<NiLight> light;           // 20
		BGSProjectile*     projectileBase;  // 28 - Projectile::GetProjectileBase
		TESObjectWEAP*     weaponSource;    // 30
		ObjectRefHandle    shooter;         // 38 - the reference that fired
	};
	static_assert(sizeof(MuzzleFlash) == 0x40);

	class __declspec(novtable) EquippedWeaponData :
		public EquippedItemData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::EquippedWeaponData };
		static constexpr auto VTABLE{ VTABLE::EquippedWeaponData };

		void SetupFireSounds(Actor& a_actor, BGSObjectInstanceT<TESObjectWEAP>& a_weapon)
		{
			using func_t = decltype(&EquippedWeaponData::SetupFireSounds);
			static REL::Relocation<func_t> func{ REL::RelocationID(1468462, 2232275) };
			return func(this, a_actor, a_weapon);
		}

		/**
		* Stops the weapon's attack and reverb sounds when they loop.
		*/
		void StopLoopingFireSounds()
		{
			using func_t = decltype(&EquippedWeaponData::StopLoopingFireSounds);
			static REL::Relocation<func_t> func{ REL::RelocationID(815659, 2232277) };  // VR: tested
			return func(this);
		}

		// members
		TESAmmo*                                                                     ammo;                     // 10
		std::uint32_t                                                                ammoCount;                // 18
		AimModel*                                                                    aimModel;                 // 20
		MuzzleFlash*                                                                 muzzleFlash;              // 28
		NiAVObject*                                                                  fireNode;                 // 30
		ATTACK_STATE_ENUM                                                            attackState;              // 38
		BSTArray<BSTTuple<std::uint32_t, AnimationStanceFireLocationData<NiPoint3>>> fireLocations;            // 40
		NiPointer<QueuedFile>                                                        weaponPreload;            // 58
		NiPointer<QueuedFile>                                                        projectilePreload;        // 60
		NiPointer<BSCloneReserver>                                                   reserveProjectileClones;  // 68
		BSSoundHandle                                                                idleSound;                // 70
		BSSoundHandle                                                                attackSound;              // 78
		BSSoundHandle                                                                reverbSound;              // 80
		BSSoundHandle                                                                prevAttack;               // 88
		BSSoundHandle                                                                prevReverb;               // 90
		const BGSSoundKeywordMapping*                                                attackSoundData;          // 98
		bool                                                                         reverbSoundIsTail;        // A0
	};
	static_assert(sizeof(EquippedWeaponData) == 0xA8);

	// What ActorEquipManager's EquipObject and UnequipObject make of their arguments.
	struct ObjectEquipParams
	{
	public:
		// members
		std::uint32_t       stackID{ static_cast<std::uint32_t>(-1) };  // 00 - -1 for any
		std::uint32_t       number{ 1 };                                // 04
		const BGSEquipSlot* equipSlot{ nullptr };                       // 08
		const BGSEquipSlot* slotBeingReplaced{ nullptr };               // 10
		bool                queueEquip{ false };                        // 18
		bool                forceEquip{ false };                        // 19 - passes over kEquipStateLocked
		bool                playEquipSounds{ true };                    // 1A
		bool                applyNow{ false };                          // 1B
		bool                locked{ false };                            // 1C
		bool                extraWasDeleted{ false };                   // 1D - set by the engine
	};
	static_assert(sizeof(ObjectEquipParams) == 0x20);

	/**
	 * An equip or unequip the actor's process holds until the item's files are in: AIProcess::AddQueuedItem
	 * (Actor::QueueEquipObject / QueueUnequipObject) makes one and links it into the middle-high data's list.
	 */
	class QueuedItem
	{
	public:
		F4_HEAP_REDEFINE_NEW(QueuedItem);

		/**
		 * Starts loading the item's models for a_actor, for an equip of an armor, a weapon or one of a few other
		 * bound object types. False, with nothing queued, for an unequip, another type or a null actor.
		 */
		bool QueueFiles(Actor* a_actor)
		{
			using func_t = decltype(&QueuedItem::QueueFiles);
			static REL::Relocation<func_t> func{ REL::RelocationID(390151, 2232597) };  // VR: tested
			return func(this, a_actor);
		}

		// members
		QueuedItem*       next;        // 00
		TESBoundObject*   object;      // 08
		ObjectEquipParams params;      // 10
		QueuedFile*       queuedFile;  // 30 - reference counted at its own +30, made by QueueFiles
		bool              equip;       // 38 - false for an unequip
	};
	static_assert(sizeof(QueuedItem) == 0x40);

	// What unequips every copy of an item from an actor. It has no vtable.
	struct UnequipObjectFunctor
	{
	public:
		// members
		Actor* actor;  // 00
	};
	static_assert(sizeof(UnequipObjectFunctor) == 0x8);

	class EquippedItem
	{
	public:
		// members
		BGSObjectInstance           item;        // 00
		const BGSEquipSlot*         equipSlot;   // 10
		BGSEquipIndex               equipIndex;  // 18
		NiPointer<EquippedItemData> data;        // 20
	};
	static_assert(sizeof(EquippedItem) == 0x28);

	struct SubgraphHandle
	{
	public:
		// members
		std::uint64_t handle;  // 0
	};
	static_assert(sizeof(SubgraphHandle) == 0x8);

	template <class T>
	class AnimationStanceNodeLocationData
	{
	public:
		// members
		T nodeLocationArray[3];  // 00
	};

	/**
	 * VR's offsets from clothExtraDataCache on are 8 above the flat ones in the comments. currentIdle is the running package's
	 * pick from its idle collection, not the idle that plays: PlayIdle leaves it alone. During play nothing writes
	 * lastIdlePlayed: a process starts with null, and a loaded save sets it.
	 */
	struct MiddleHighProcessData
	{
	public:
		// members
		BSTEventSource<ActorInventoryEvent>                                                        inventoryEventSource;  // 000
		NiPointer<bhkNPCollisionObject>                                                            poseBound;             // 058
		ActorPackage                                                                               runOncePackage;        // 060
		BSTArray<ActorHandle>                                                                      deadDetectList;        // 090
		BSSimpleList<TESObjectREFR*>                                                               refListChairBed;       // 0A8
		NiPoint3                                                                                   rotation;              // 0B8
		NiPoint3                                                                                   rotationSpeed;         // 0C4
		NiPoint3                                                                                   actorMountPosition;    // 0D0
		NiPoint3                                                                                   furniturePathPoint;    // 0DC
		NiPoint3                                                                                   lastSeenPosition;      // 0E8
		ActorHandle                                                                                bleedoutAttacker;      // 0F4
		REX::EnumSet<MagicSystem::WardState, std::int32_t>                                         wardState;             // 0F8
		BSTSmartPointer<BSResponse<BSFixedString, Actor, BSFixedString, DoNothingUnhandledPolicy>> animResponse;          // 100
		BSTArray<CommandedActorData>                                                               commandedActors;       // 108
		NiNode*                                                                                    damageRootNode[26];    // 120
		NiNode*                                                                                    weaponBone;            // 1F0
#ifdef ENABLE_FALLOUT_VR
		// A pointer VR adds (AIProcess has a getter of it at 0xEC5320), so every field below is 8 further on than flat's:
		// read off the game's own getters of headNode, torsoNode and faceTargetSourceNode, the constructor and the
		// destructor.
		void* vrUnk1F8;  // 1F8 (VR only)
#endif
		NiAVObject*                                                                  headNode;                                       // flat: 1F8  vr: 200
		NiAVObject*                                                                  torsoNode;                                      // flat: 200  vr: 208
		NiAVObject*                                                                  faceTargetSourceNode;                           // flat: 208  vr: 210
		BSFaceGenNiNode*                                                             faceNodeSkinned;                                // flat: 210  vr: 218
		NiPointer<BSLightingShaderProperty>                                          lightingProperty;                               // flat: 218  vr: 220
		QueuedItem*                                                                  listItemstoEquipUnequip;                        // flat: 220  vr: 228
		HitData*                                                                     lastHitData;                                    // flat: 228  vr: 230
		DeferredHideLimb*                                                            headDeferredHideLimb;                           // flat: 230  vr: 238
		ActiveEffectList                                                             activeEffects;                                  // flat: 238  vr: 240
		BSTSmartPointer<BSAnimationGraphManager>                                     animationGraphManager;                          // flat: 258  vr: 260
		BSAnimationGraphVariableCache*                                               animationVariableCache;                         // flat: 260  vr: 268
		BSTArray<SubGraphIdleRootData>                                               subGraphIdleManagerRoots;                       // flat: 268  vr: 270
		BSSpinLock                                                                   equippedItemsLock;                              // flat: 280  vr: 288
		BSTArray<EquippedItem>                                                       equippedItems;                                  // flat: 288  vr: 290
		BSTArray<BSClothExtraData*>                                                  clothExtraDataCache;                            // 2A0
		BSTArray<BSTSmallArray<SubgraphHandle, 2>>                                   subGraphHandles;                                // 2B8
		BSTSmallArray<SubgraphIdentifier, 2>                                         currentDefaultSubGraphID;                       // 2D0
		BSTSmallArray<SubgraphIdentifier, 2>                                         requestedDefaultSubGraphID;                     // 2F0
		BSTSmallArray<SubgraphIdentifier, 2>                                         currentWeaponSubGraphID;                        // 310
		BSTSmallArray<SubgraphIdentifier, 2>                                         requestedWeaponSubGraphID;                      // 330
		BSTSmartPointer<IAnimationStanceData>                                        stanceData;                                     // 350
		BSTArray<BSTTuple<std::uint32_t, AnimationStanceNodeLocationData<NiPoint3>>> nodeLocationArray;                              // 358
		float                                                                        stanceHeightArray[6][2];                        // 370
		float                                                                        headHeightOffset;                               // 3A0
		ObjectRefHandle                                                              currentFurniture;                               // 3A4
		ObjectRefHandle                                                              occupiedFurniture;                              // 3A8
		TESIdleForm*                                                                 currentIdle;                                    // 3B0
		ActorHandle                                                                  commandingActor;                                // 3B8
		const TESIdleForm*                                                           furnitureIdle;                                  // 3C0
		BSFaceGenAnimationData*                                                      faceAnimationData;                              // 3C8
		MagicItem*                                                                   currentPackageSpell;                            // 3D0
		TESObjectWEAP*                                                               lastBoundWeapon;                                // 3D8
		NiPointer<bhkCharacterController>                                            charController;                                 // 3E0
		BSTSmartPointer<bhkRagdollPenetrationUtil>                                   penetrationDetectUtil;                          // 3E8
		NiPointer<QueuedFile>                                                        bodyPartPreload;                                // 3F0
		TESIdleForm*                                                                 lastIdlePlayed;                                 // 3F8
		AIPerkData*                                                                  perkData;                                       // 400
		NiPoint3                                                                     lookAtLocation;                                 // 408
		float                                                                        pursueTimer;                                    // 414
		float                                                                        furnitureAngle;                                 // 418
		float                                                                        furnitureEntryFootstepDeltaTarget;              // 41C
		float                                                                        packageIdleTimer;                               // 420
		float                                                                        equippedWeight;                                 // 424
		float                                                                        desiredSpeed;                                   // 428
		float                                                                        animationSpeed;                                 // 42C
		float                                                                        bleedoutTimer;                                  // 430
		float                                                                        bleedoutRate;                                   // 434
		float                                                                        bleedoutMaxHealth;                              // 438
		float                                                                        maxWardPower;                                   // 43C
		float                                                                        animGraphEventTimeout;                          // 440
		float                                                                        torchEvalTimer;                                 // 444
		float                                                                        alphaMult;                                      // 448
		float                                                                        scriptRefractPower;                             // 44C
		float                                                                        sleepingTimer;                                  // 450
		float                                                                        deferredKillTimer;                              // 454
		float                                                                        killMoveTimer;                                  // 458
		float                                                                        staggerTimer;                                   // 45C
		float                                                                        mountDismountSafetyTimer;                       // 460
		AITimeStamp                                                                  rangeWaypointIdleTimer;                         // 464
		std::int32_t                                                                 packageIdleNumber;                              // 468
		std::int32_t                                                                 reservationSlot;                                // 46C
		SubgraphIdentifier                                                           currentFurnitureSubgraphID;                     // 470
		std::uint32_t                                                                currentFurnitureMarkerID;                       // 478
		std::uint32_t                                                                occupiedFurnitureMarkerID;                      // 47C
		std::uint64_t                                                                nextExtraArrow3DUpdate;                         // 480
		std::uint32_t                                                                deferredKill;                                   // 488
		std::uint32_t                                                                flareFlags;                                     // 48C
		REX::EnumSet<PACKAGE_OBJECT_TYPE, std::int32_t>                              useItem;                                        // 490
		std::int16_t                                                                 animActionSuccess;                              // 494
		std::uint16_t                                                                update3DModel;                                  // 496
		std::int8_t                                                                  weaponCullCounter;                              // 498
		std::int8_t                                                                  archetypeChangeType;                            // 499
		bool                                                                         animWeaponCull;                                 // 49A
		bool                                                                         aimingTarget;                                   // 49B
		bool                                                                         doneClothesChange;                              // 49C
		bool                                                                         pickPackIdle;                                   // 49D
		bool                                                                         doneOnce;                                       // 49E
		bool                                                                         refreshFlareFlags;                              // 49F
		bool                                                                         pickPocketed;                                   // 4A0
		bool                                                                         summonedCreature;                               // 4A1
		bool                                                                         forceNextUpdate;                                // 4A2
		bool                                                                         playedBeginIdles;                               // 4A3
		bool                                                                         playedEndIdles;                                 // 4A4
		bool                                                                         quickPlacement;                                 // 4A5
		bool                                                                         beenAttacked;                                   // 4A6
		bool                                                                         alwaysHit;                                      // 4A7
		bool                                                                         doNoDamage;                                     // 4A8
		bool                                                                         soulTrapped;                                    // 4A9
		bool                                                                         lookAt;                                         // 4AA
		bool                                                                         eating;                                         // 4AB
		bool                                                                         calcLight;                                      // 4AC
		bool                                                                         preventCombat;                                  // 4AD
		bool                                                                         dyingFromBleedout;                              // 4AE
		bool                                                                         fleeing;                                        // 4AF
		bool                                                                         instantGetOut;                                  // 4B0
		bool                                                                         hostileGuard;                                   // 4B1
		bool                                                                         stopIdleFailed;                                 // 4B2
		bool                                                                         killQueued;                                     // 4B3
		bool                                                                         ragdollInstant;                                 // 4B4
		bool                                                                         scriptDeferredKill;                             // 4B5
		bool                                                                         furnitureEntryLeftFootFirst;                    // 4B6
		bool                                                                         furnitureAnimationPlayed;                       // 4B7
		bool                                                                         queuedInstantInteractionAnimation;              // 4B8
		bool                                                                         queuedModifyInitialAnimationPose;               // 4B9
		bool                                                                         avoidPlayer;                                    // 4BA
		bool                                                                         usingPathingFaceTargetWhileTrackingOutOfRange;  // 4BB
	};
#ifdef ENABLE_FALLOUT_VR
	// VR adds 8 bytes after weaponBone (vrUnk1F8, 0x1F8): everything from headNode onward shifts by +8.
	static_assert(sizeof(MiddleHighProcessData) == 0x4C8);
	static_assert(offsetof(MiddleHighProcessData, headNode) == 0x200);
	static_assert(offsetof(MiddleHighProcessData, activeEffects) == 0x240);
	static_assert(offsetof(MiddleHighProcessData, animationGraphManager) == 0x260);
	static_assert(offsetof(MiddleHighProcessData, subGraphIdleManagerRoots) == 0x270);
	static_assert(offsetof(MiddleHighProcessData, equippedItemsLock) == 0x288);
	static_assert(offsetof(MiddleHighProcessData, equippedItems) == 0x290);
	static_assert(offsetof(MiddleHighProcessData, clothExtraDataCache) == 0x2A8);
	// PlayerCharacter::GetLinearVelocity (0xDC80F0) reads the controller at middleHigh + 0x3E8.
	static_assert(offsetof(MiddleHighProcessData, charController) == 0x3E8);
#else
	static_assert(sizeof(MiddleHighProcessData) == 0x4C0);
	static_assert(offsetof(MiddleHighProcessData, headNode) == 0x1F8);
#endif

	class CachedValueData
	{
	public:
		// members
		float value;  // 0
		bool  dirty;  // 4
	};
	static_assert(sizeof(CachedValueData) == 0x8);

	class CachedValues
	{
	public:
		// members
		float                     cachedRadius;              // 00
		float                     cachedWidth;               // 04
		float                     cachedLength;              // 08
		float                     cachedForwardLength;       // 0C
		float                     cachedDPS;                 // 10
		float                     cachedEyeLevel;            // 14
		float                     cachedWalkSpeed;           // 18
		float                     cachedRunSpeed;            // 1C
		float                     cachedJogSpeed;            // 20
		float                     cachedFastWalkSpeed;       // 24
		std::uint32_t             booleanValues;             // 28
		std::uint32_t             flags;                     // 2C
		BSTArray<CachedValueData> actorValueCache;           // 30
		BSTArray<CachedValueData> permanentActorValueCache;  // 48
	};
	static_assert(sizeof(CachedValues) == 0x60);

	enum class WEAPON_CULL_TYPE
	{
		kGeneral,
		kAnimation,
		kWeaponSwitch,
	};

	class AITimer
	{
	public:
		// The clock of every AITimer and AITimeStamp, in seconds.
		[[nodiscard]] static float fTimer()
		{
			static REL::Relocation<float*> singleton{ REL::RelocationID(936770, 2698609) };  // VR: tested
			return *singleton;
		}

		// members
		float startTime;   // 0
		float targetTime;  // 4
	};
	static_assert(sizeof(AITimer) == 0x8);

	class AIProcess
	{
	public:
		class PendingActorHeadData;
		enum class FADE_STATE : std::uint32_t
		{
			kNormal = 0,
			kIn = 1,
			kOut = 2,
			kTeleportIn = 3,
			kTeleportOut = 4,
			kOutDisable = 5,
			kOutDelete = 6
		};

		// What can have an actor turn its head, the strongest last.
		enum class HEAD_TRACK_TYPE
		{
			kDefault = 0,
			kAction = 1,
			kCombat = 2,
			kDialog = 3,
			kScript = 4,
			kProcedure = 5,
			kTotal = 6
		};

		// Moves the running package on by a number of procedures. It stays within the package's; at the last one, the end, the
		// package is done.
		void AddToProcedureIndexRunning(Actor* a_actor, std::int32_t a_number)
		{
			using func_t = decltype(&AIProcess::AddToProcedureIndexRunning);
			static REL::Relocation<func_t> func{ REL::RelocationID(134486, 2718412) };  // VR: verified
			return func(this, a_actor, a_number);
		}

		// Stamps the process with the calendar's hour and date, which the catch-up of an actor out of sight counts from.
		void ComputeLastTimeProcessed()
		{
			using func_t = decltype(&AIProcess::ComputeLastTimeProcessed);
			static REL::Relocation<func_t> func{ REL::RelocationID(941571, 2231541) };  // VR: verified
			return func(this);
		}

		/**
		 * Steps a_actor's knock state (down, getting up) as the AI update does; a standing actor is left as it is.
		 */
		void UpdateKnockState(Actor& a_actor)
		{
			using func_t = decltype(&AIProcess::UpdateKnockState);
			static REL::Relocation<func_t> func{ REL::RelocationID(706171, 2232385) };  // VR: tested
			return func(this, a_actor);
		}

		void ClearMuzzleFlashes()
		{
			using func_t = decltype(&AIProcess::ClearMuzzleFlashes);
			static REL::Relocation<func_t> func{ REL::RelocationID(53070, 2232457) };  // VR: checked
			return func(this);
		}

		// Makes the muzzle flash of a_projectile on the EquippedWeaponData of its equip index, or gives the one there.
		MuzzleFlash* CreateMuzzleFlash(Projectile* a_projectile, TESObjectREFR* a_shooter)
		{
			using func_t = decltype(&AIProcess::CreateMuzzleFlash);
			static REL::Relocation<func_t> func{ REL::RelocationID(1303576, 2232454) };  // VR: checked
			return func(this, a_projectile, a_shooter);
		}

		// Makes the actor owning this process enter combat with the target, at once; the last actor is passed
		// null. The engine's own Papyrus SendAssaultAlarm calls it right after Actor::AttackAlarm. Does nothing to
		// an actor already in combat with the target. Needs the actor's high process data. Returns whether the actor
		// fights the target, true too when it already did.
		bool EnterCombat(Actor* a_actor, Actor* a_target, Actor* a_ally = nullptr)
		{
			using func_t = decltype(&AIProcess::EnterCombat);
			static REL::Relocation<func_t> func{ REL::RelocationID(1514649, 2231840) };  // VR: tested
			return func(this, a_actor, a_target, a_ally);
		}

		// The actor's cached illumination (HighProcessData +0x490), what the engine's detection formula reads
		// (GatherDetectionFormulaData) and Actor::CalculateNormalizedLightLevel; 0 without high process data.
		[[nodiscard]] float GetActorLightLevel() const
		{
			using func_t = decltype(&AIProcess::GetActorLightLevel);
			static REL::Relocation<func_t> func{ REL::RelocationID(898888, 2231981) };  // VR: tested
			return func(this);
		}

		// The last noise the actor made (SetActorsDetectionEvent), or null.
		[[nodiscard]] DetectionEvent* GetActorsDetectionEvent() const
		{
			using func_t = decltype(&AIProcess::GetActorsDetectionEvent);
			static REL::Relocation<func_t> func{ REL::RelocationID(499000, 2231737) };  // VR: tested
			return func(this);
		}

		// Copies the graph manager of the process's middle-high data (+0x260) into a_out.
		void GetAnimationGraphManager(BSTSmartPointer<BSAnimationGraphManager>& a_out) const
		{
			using func_t = decltype(&AIProcess::GetAnimationGraphManager);
			static REL::Relocation<func_t> func{ REL::VariantID(751660, 2232316, 0xEC5400) };  // VR: checked
			return func(this, a_out);
		}

		[[nodiscard]] TESAmmo* GetCurrentAmmo(BGSEquipIndex a_equipIndex) const
		{
			using func_t = decltype(&AIProcess::GetCurrentAmmo);
			static REL::Relocation<func_t> func{ REL::RelocationID(1154936, 2232300) };
			return func(this, a_equipIndex);
		}

		[[nodiscard]] std::uint32_t GetCurrentAmmoCount(BGSEquipIndex a_equipIndex)
		{
			using func_t = decltype(&AIProcess::GetCurrentAmmoCount);
			static REL::Relocation<func_t> func{ REL::RelocationID(184463, 2232301) };  // VR: tested
			return func(this, a_equipIndex);
		}

		[[nodiscard]] bhkCharacterController* GetCharController() const
		{
			using func_t = decltype(&AIProcess::GetCharController);
			static REL::Relocation<func_t> func{ REL::RelocationID(1191821, 2232351) };  // VR: verified
			return func(this);
		}

		/**
		* The package the actor runs: the middle-high process's running package (+0x60 there) while it has one, else
		* the process's own (+0x18).
		*/
		[[nodiscard]] ActorPackage* GetActorPackageThatIsRunning()
		{
			using func_t = decltype(&AIProcess::GetActorPackageThatIsRunning);
			static REL::Relocation<func_t> func{ REL::RelocationID(314318, 2232350) };  // VR: tested
			return func(this);
		}

		COMMAND_TYPE GetCommandType()
		{
			using func_t = decltype(&AIProcess::GetCommandType);
			static REL::Relocation<func_t> func{ REL::RelocationID(678523, 2231825) };
			return func(this);
		}

		// Where the actor last saw its target; null without high process data.
		[[nodiscard]] const NiPoint3* GetLastSeenLocation() const
		{
			using func_t = decltype(&AIProcess::GetLastSeenLocation);
			static REL::Relocation<func_t> func{ REL::RelocationID(777469, 2231724) };  // VR: tested
			return func(this);
		}

		[[nodiscard]] ObjectRefHandle GetOccupiedFurniture()
		{
			using func_t = decltype(&AIProcess::GetOccupiedFurniture);
			static REL::Relocation<func_t> func{ REL::RelocationID(1162965, 2232401) };  // VR: tested
			return func(this);
		}

		bool IsWeaponSubgraphFinishedLoading(const Actor& a_actor)
		{
			using func_t = decltype(&AIProcess::IsWeaponSubgraphFinishedLoading);
			static REL::Relocation<func_t> func{ REL::VariantID(320183, 2231757, 0xE8D010) };
			return func(this, a_actor);
		}

		void KnockExplosion(Actor* a_actor, const NiPoint3& a_location, float a_magnitude)
		{
			using func_t = decltype(&AIProcess::KnockExplosion);
			static REL::Relocation<func_t> func{ REL::RelocationID(533106, 2232384) };
			return func(this, a_actor, a_location, a_magnitude);
		}

		bool PlayIdle(Actor& a_actor, TESIdleForm* a_idle, TESObjectREFR* a_target)
		{
			return SetupSpecialIdle(a_actor, DEFAULT_OBJECT::kActionIdle, a_idle, true, a_target);
		}

		bool ProcessGreet(Actor* a_actor, DIALOGUE_TYPE a_type, DIALOGUE_SUBTYPE a_subType, TESObjectREFR* a_target, BGSDialogueBranch* a_branch, bool a_forceSub, bool a_stop, bool a_que, bool a_sayCallback)
		{
			using func_t = bool(AIProcess*, Actor*, DIALOGUE_TYPE, DIALOGUE_SUBTYPE, TESObjectREFR*, BGSDialogueBranch*, bool, bool, bool, bool);
			static REL::Relocation<func_t> func{ REL::RelocationID(1174935, 2231808) };
			return func(this, a_actor, a_type, a_subType, a_target, a_branch, a_forceSub, a_stop, a_que, a_sayCallback);
		}

		/**
		 * Has a_actor say a_info of a_topic (GameScript's SayTopic calls it for a high-process speaker). The engine names
		 * it ProcessGreet, an overload of the dialogue-type one above; ProcessGreetTopic is our name, so each has its own.
		 */
		bool ProcessGreetTopic(Actor* a_actor, TESTopic* a_topic, TESTopicInfo* a_info, bool a_forceSub, bool a_stop, bool a_queue, bool a_sayCallback)
		{
			using func_t = decltype(&AIProcess::ProcessGreetTopic);
			static REL::Relocation<func_t> func{ REL::RelocationID(1157296, 2231595) };  // VR: tested
			return func(this, a_actor, a_topic, a_info, a_forceSub, a_stop, a_queue, a_sayCallback);
		}

		bool RequestLoadAnimationsForWeaponChange(Actor& a_actor)
		{
			using func_t = decltype(&AIProcess::RequestLoadAnimationsForWeaponChange);
			static REL::Relocation<func_t> func{ REL::RelocationID(666002, 2231758) };
			return func(this, a_actor);
		}

		// Sets bits of MiddleHighProcessData's 3D update flags (+0x49E), which the process applies on its next update.
		void Set3DUpdateFlag(RESET_3D_FLAGS a_flags)
		{
			using func_t = decltype(&AIProcess::Set3DUpdateFlag);
			static REL::Relocation<func_t> func{ REL::RelocationID(236542, 2232389) };  // VR: tested
			return func(this, a_flags);
		}

		// Overwrites the actor's cached illumination (see GetActorLightLevel). The engine's lighting refresh owns
		// the field and rewrites it, so a value set here holds until then: re-apply it every frame to keep it.
		// Does nothing without high process data.
		void SetActorLightLevel(float a_level)
		{
			using func_t = decltype(&AIProcess::SetActorLightLevel);
			static REL::Relocation<func_t> func{ REL::VariantID(194422, 2231982, 0xE9A3C0) };  // VR: tested
			return func(this, a_level);
		}

		/**
		 * Sets HighProcessData::detectionModifier to a_modifier and its timer to 1.2 seconds. Nothing but the save reads
		 * the value (see Actor::RequestDetectionLevel). Does nothing without high process data.
		 */
		void SetDetectionModifier(float a_modifier)
		{
			using func_t = decltype(&AIProcess::SetDetectionModifier);
			static REL::Relocation<func_t> func{ REL::VariantID(759482, 2231893, 0xE910D0) };  // VR: tested
			return func(this, a_modifier);
		}

		/**
		 * Takes the engine's frame time off HighProcessData::detectionModifierTimer. Does nothing without high process data.
		 */
		void ModDetectionModifierTimer()
		{
			using func_t = decltype(&AIProcess::ModDetectionModifierTimer);
			static REL::Relocation<func_t> func{ REL::VariantID(397314, 2231961, 0xE99A50) };  // VR: tested
			return func(this);
		}

		// Has the actor make a noise at a place, which others hear until it expires. The level is the sound's reach, as
		// AiFormulas::GetSoundLevelValue gives it.
		void SetActorsDetectionEvent(Actor* a_actor, const NiPoint3& a_location, std::int32_t a_soundLevel, TESObjectREFR* a_refr)
		{
			using func_t = decltype(&AIProcess::SetActorsDetectionEvent);
			static REL::Relocation<func_t> func{ REL::RelocationID(1376336, 2231738) };
			return func(this, a_actor, a_location, a_soundLevel, a_refr);
		}

		void SetCurrentAmmo(BGSEquipIndex a_equipIndex, TESAmmo* a_ammo)
		{
			using func_t = decltype(&AIProcess::SetCurrentAmmo);
			static REL::Relocation<func_t> func{ REL::RelocationID(795983, 2232302) };
			return func(this, a_equipIndex, a_ammo);
		}

		void SetCurrentAmmoCount(BGSEquipIndex a_equipIndex, std::uint32_t a_count)
		{
			using func_t = decltype(&AIProcess::SetCurrentAmmoCount);
			static REL::Relocation<func_t> func{ REL::RelocationID(940905, 2232303) };  // VR: tested
			return func(this, a_equipIndex, a_count);
		}

		void SetDesiredSpeed(float a_speed)
		{
			using func_t = decltype(&AIProcess::SetDesiredSpeed);
			static REL::Relocation<func_t> func{ REL::RelocationID(163114, 2232365) };  // VR: tested
			return func(this, a_speed);
		}

		// Sets the heading of MiddleHighProcessData::rotation, in radians.
		void SetDirection(float a_angle)
		{
			using func_t = decltype(&AIProcess::SetDirection);
			static REL::Relocation<func_t> func{ REL::RelocationID(1385763, 2232369) };  // VR: tested
			return func(this, a_angle);
		}

		void SetCommandType(COMMAND_TYPE a_type)
		{
			using func_t = decltype(&AIProcess::SetCommandType);
			static REL::Relocation<func_t> func{ REL::RelocationID(1555789, 2231826) };
			return func(this, a_type);
		}

		void SetCommandPackage(TESPackage* a_package)
		{
			using func_t = decltype(&AIProcess::SetCommandPackage);
			static REL::Relocation<func_t> func{ REL::RelocationID(505377, 2231824) };  // VR: tested
			return func(this, a_package);
		}

		void SetDoingCommand(bool a_doing)
		{
			using func_t = decltype(&AIProcess::SetDoingCommand);
			static REL::Relocation<func_t> func{ REL::RelocationID(1422281, 2231768) };  // VR: tested
			return func(this, a_doing);
		}

		/**
		 * Sets whether the player commands the actor, and with a_inWorkshopCommandState whether it is in the workshop's command
		 * state (HighProcessData::inWorkShopCommandState, not doingCommand). Ending the command while it is in that state clears
		 * what it was told to do and has a_commandingActor look for a package again. Nothing without high process data.
		 */
		void SetCommandState(bool a_commanded, bool a_inWorkshopCommandState, Actor* a_commandingActor)
		{
			using func_t = decltype(&AIProcess::SetCommandState);
			static REL::Relocation<func_t> func{ REL::RelocationID(957860, 2231820) };  // VR: tested
			return func(this, a_commanded, a_inWorkshopCommandState, a_commandingActor);
		}

		// Has the actor's process look for a package to run again; true when it took a new one.
		bool CheckForNewPackage(Actor* a_actor, bool a_force)
		{
			using func_t = decltype(&AIProcess::CheckForNewPackage);
			static REL::Relocation<func_t> func{ REL::RelocationID(609985, 2231539) };  // VR: tested
			return func(this, a_actor, a_force);
		}

		// Sets the time to the next package evaluation, in seconds.
		void SetEvalTimer(float a_seconds)
		{
			using func_t = decltype(&AIProcess::SetEvalTimer);
			static REL::Relocation<func_t> func{ REL::RelocationID(499227, 2231850) };  // VR: tested
			return func(this, a_seconds);
		}

		// Sets the time to the next procedure evaluation, in seconds.
		void SetProcedureEvalTimer(float a_seconds)
		{
			using func_t = decltype(&AIProcess::SetProcedureEvalTimer);
			static REL::Relocation<func_t> func{ REL::RelocationID(1283531, 2231853) };  // VR: tested
			return func(this, a_seconds);
		}

		// Sets ignoringCombat from the running package's flags, or from a_package's when none runs.
		void CalculateIgnoreCombatState(Actor* a_actor, TESPackage* a_package = nullptr)
		{
			using func_t = decltype(&AIProcess::CalculateIgnoreCombatState);
			static REL::Relocation<func_t> func{ REL::RelocationID(1416988, 2231614) };  // VR: tested
			return func(this, a_actor, a_package);
		}

		/**
		 * Shows the round (##NifRound) in a_biped's 3D while the hand that a_slot belongs to has ammunition, else hides it, and hides the
		 * light (##LightOn). It draws or sheathes nothing. Nothing at all without that hand's weapon bone there, or without a middle-high
		 * process.
		 * RENAMED: was ForceWeaponDrawnSheathed, without a_slot.
		 */
		void ResetWeaponRoundAndLight(BSTSmartPointer<BipedAnim>& a_biped, Actor* a_actor, BIPED_OBJECT a_slot)
		{
			using func_t = decltype(&AIProcess::ResetWeaponRoundAndLight);
			static REL::Relocation<func_t> func{ REL::RelocationID(701511, 2232341) };  // VR: tested
			return func(this, a_biped, a_actor, a_slot);
		}

		void SetEquippedItem(Actor* a_actor, const BGSObjectInstance& a_instance, const BGSEquipSlot* a_slot)
		{
			using func_t = decltype(&AIProcess::SetEquippedItem);
			static REL::Relocation<func_t> func{ REL::RelocationID(1200276, 2231627) };
			return func(this, a_actor, a_instance, a_slot);
		}

		// Does nothing without high process data.
		void SetLastSeenLocation(const NiPoint3& a_location)
		{
			using func_t = decltype(&AIProcess::SetLastSeenLocation);
			static REL::Relocation<func_t> func{ REL::RelocationID(1043144, 2231723) };  // VR: tested
			return func(this, a_location);
		}

		// Has the actor run a package once, before its own; null ends the one it has.
		void SetRunOncePackage(TESPackage* a_package, Actor* a_actor)
		{
			using func_t = decltype(&AIProcess::SetRunOncePackage);
			static REL::Relocation<func_t> func{ REL::RelocationID(155445, 2232344) };  // VR: verified
			return func(this, a_package, a_actor);
		}

		void SetSitSleepState(Actor* a_actor, SIT_SLEEP_STATE a_state)
		{
			using func_t = decltype(&AIProcess::SetSitSleepState);
			static REL::Relocation<func_t> func{ REL::RelocationID(1459515, 2232394) };  // VR: tested
			return func(this, a_actor, a_state);
		}

		void SetStaggerDirection(float a_direction)
		{
			using func_t = decltype(&AIProcess::SetStaggerDirection);
			static REL::Relocation<func_t> func{ REL::RelocationID(647750, 2231844) };  // VR: tested
			return func(this, a_direction);
		}

		void SetTarget(Actor* a_actor, const ObjectRefHandle& a_target)
		{
			using func_t = decltype(&AIProcess::SetTarget);
			static REL::Relocation<func_t> func{ REL::RelocationID(376043, 2231565) };  // VR: tested
			return func(this, a_actor, a_target);
		}

		bool SetupSpecialIdle(Actor& a_actor, RE::DEFAULT_OBJECT a_defaultObject, TESIdleForm* a_idle, bool a_testConditions, TESObjectREFR* a_targetOverride)
		{
			using func_t = decltype(&AIProcess::SetupSpecialIdle);
			static REL::Relocation<func_t> func{ REL::RelocationID(1446774, 2231704) };  // VR: tested
			return func(this, a_actor, a_defaultObject, a_idle, a_testConditions, a_targetOverride);
		}

		bool SetWeaponBonesCulled(const Actor& a_actor, bool a_stateToSet, WEAPON_CULL_TYPE a_weaponCullType)
		{
			using func_t = decltype(&AIProcess::SetWeaponBonesCulled);
			static REL::Relocation<func_t> func{ REL::RelocationID(397172, 2232535) };
			return func(this, a_actor, a_stateToSet, a_weaponCullType);
		}

		TESPackage* GetPackageThatIsRunning()
		{
			using func_t = decltype(&AIProcess::GetPackageThatIsRunning);
			static REL::Relocation<func_t> func{ REL::VariantID(148295, 2231586, 0xE7E9B0) };  // VR: checked
			return func(this);
		}

		[[nodiscard]] std::int32_t GetProcedureIndexRunning()
		{
			using func_t = decltype(&AIProcess::GetProcedureIndexRunning);
			static REL::Relocation<func_t> func{ REL::RelocationID(1198688, 2231588) };  // VR: tested
			return func(this);
		}

		// The node of the biped's skeleton that the weapon at the equip index hangs on.
		[[nodiscard]] NiAVObject* GetWeaponBone(const Actor& a_actor, const BSTSmartPointer<BipedAnim>& a_biped, BGSEquipIndex a_equipIndex)
		{
			using func_t = decltype(&AIProcess::GetWeaponBone);
			static REL::Relocation<func_t> func{ REL::RelocationID(1563455, 2232310) };  // VR: tested
			return func(this, a_actor, a_biped, a_equipIndex);
		}

		void StopCurrentIdle(Actor* a_actor, bool a_instant, bool a_killFlavor)
		{
			using func_t = decltype(&AIProcess::StopCurrentIdle);
			static REL::Relocation<func_t> func{ REL::RelocationID(434460, 2231705) };  // VR: tested
			return func(this, a_actor, a_instant, a_killFlavor);
		}

		// Does what Set3DUpdateFlag asked for: at once, or with a_queue as a task where it can.
		void Update3dModel(Actor* a_actor, bool a_queue)
		{
			using func_t = decltype(&AIProcess::Update3dModel);
			static REL::Relocation<func_t> func{ REL::RelocationID(986782, 2231882) };  // VR: tested
			return func(this, a_actor, a_queue);
		}

		void ClearDialogHeadTrackTarget(Actor* a_actor, bool a_resetTimer)
		{
			using func_t = decltype(&AIProcess::ClearDialogHeadTrackTarget);
			static REL::Relocation<func_t> func{ REL::VariantID(65678, 2231957, 0xE998B0) };  // VR: tested
			return func(this, a_actor, a_resetTimer);
		}

		void ClearDefaultHeadTrackTarget(Actor* a_actor)
		{
			using func_t = decltype(&AIProcess::ClearDefaultHeadTrackTarget);
			static REL::Relocation<func_t> func{ REL::RelocationID(172925, 2231953) };  // VR: tested
			return func(this, a_actor);
		}

		// Clears the script head-track target (high process data); nothing without high process data.
		void ClearScriptHeadTrackTarget(Actor* a_actor)
		{
			using func_t = decltype(&AIProcess::ClearScriptHeadTrackTarget);
			static REL::Relocation<func_t> func{ REL::RelocationID(691250, 2231955) };  // VR: tested
			return func(this, a_actor);
		}

		void ClearTarget_MiddleHigh()
		{
			using func_t = decltype(&AIProcess::ClearTarget_MiddleHigh);
			static REL::Relocation<func_t> func{ REL::RelocationID(477623, 2232298) };  // VR: tested
			return func(this);
		}

		// The 3D update Update3dModel runs: brings the actor's equipped 3D up to date with its equipment. a_flags adds to
		// the updates the process has pending (0 for none). F4SE's MiddleProcess::UpdateEquipment.
		void DoUpdate3dModel(Actor* a_actor, std::uint16_t a_flags)
		{
			using func_t = decltype(&AIProcess::DoUpdate3dModel);
			static REL::Relocation<func_t> func{ REL::RelocationID(114457, 2232144) };  // VR: tested
			return func(this, a_actor, a_flags);
		}

		// High process data +0x575; false without high process data.
		[[nodiscard]] bool GetCommandState() const
		{
			using func_t = decltype(&AIProcess::GetCommandState);
			static REL::Relocation<func_t> func{ REL::RelocationID(1037243, 2231821) };  // VR: tested
			return func(this);
		}

		// Middle-high process data +0x4B3; false without it.
		[[nodiscard]] bool GetEating() const
		{
			using func_t = decltype(&AIProcess::GetEating);
			static REL::Relocation<func_t> func{ REL::RelocationID(840255, 2232380) };  // VR: tested
			return func(this);
		}

		// High process data +0x58E and +0x58F; both false without high process data.
		void GetLastGraphMotionVariables(bool& a_first, bool& a_second) const
		{
			using func_t = decltype(&AIProcess::GetLastGraphMotionVariables);
			static REL::Relocation<func_t> func{ REL::RelocationID(1366462, 2232026) };  // VR: tested
			return func(this, a_first, a_second);
		}

		void InitActorAnimPose(Actor* a_actor)
		{
			using func_t = decltype(&AIProcess::InitActorAnimPose);
			static REL::Relocation<func_t> func{ REL::RelocationID(903402, 2231537) };  // VR: verified
			return func(this, a_actor);
		}

		void PackageDone(Actor* a_actor, TESPackage* a_package)
		{
			using func_t = decltype(&AIProcess::PackageDone);
			static REL::Relocation<func_t> func{ REL::RelocationID(568686, 2231917) };  // VR: tested
			return func(this, a_actor, a_package);
		}

		// Sets the running procedure: the run-once package's when there is one, else the current package's.
		void SetProcedureIndexRunning(std::int32_t a_index)
		{
			using func_t = decltype(&AIProcess::SetProcedureIndexRunning);
			static REL::Relocation<func_t> func{ REL::RelocationID(932449, 2231589) };  // VR: tested
			return func(this, a_index);
		}

		/**
		 * Clears the package the process runs (its currentPackage) for a_actor, the process's owner.
		 */
		void ClearCurrentPackage(Actor& a_actor)
		{
			using func_t = decltype(&AIProcess::ClearCurrentPackage);
			static REL::Relocation<func_t> func{ REL::RelocationID(241540, 2231582) };  // VR: tested
			return func(this, a_actor);
		}

		/**
		 * Drops what the running package left on the process for a_actor: its target, furniture and reservation, the idle,
		 * the look-at and head-track targets, the objects to acquire.
		 */
		void ClearCurrentDataforProcess(Actor* a_actor)
		{
			using func_t = decltype(&AIProcess::ClearCurrentDataforProcess);
			static REL::Relocation<func_t> func{ REL::RelocationID(577581, 2232435) };  // VR: tested
			return func(this, a_actor);
		}

		[[nodiscard]] bool GetIgnoringCombat() const
		{
			using func_t = decltype(&AIProcess::GetIgnoringCombat);
			static REL::Relocation<func_t> func{ REL::RelocationID(151433, 2231553) };  // VR: tested
			return func(this);
		}

		void SetIgnoringCombat(bool a_ignore)
		{
			using func_t = decltype(&AIProcess::SetIgnoringCombat);
			static REL::Relocation<func_t> func{ REL::RelocationID(590281, 2231554) };  // VR: tested
			return func(this, a_ignore);
		}

		/**
		 * The actor's fade state, kept in the high process data; kNormal without it.
		 */
		[[nodiscard]] FADE_STATE GetFadeState() const
		{
			using func_t = decltype(&AIProcess::GetFadeState);
			static REL::Relocation<func_t> func{ REL::RelocationID(375977, 2231935) };  // VR: tested
			return func(this);
		}

		/**
		 * The actor's fade alpha, kept in the high process data; 1.0 without it.
		 */
		[[nodiscard]] float GetFadeAlpha() const
		{
			using func_t = decltype(&AIProcess::GetFadeAlpha);
			static REL::Relocation<func_t> func{ REL::RelocationID(652936, 2231942) };  // VR: tested
			return func(this);
		}

		/**
		 * Ends any fade: alpha 1.0 and kNormal in the high process data, then a_actor's UpdateAlpha. Does nothing without
		 * high process data; a_actor, the process's owner, must not be null otherwise.
		 */
		void ForceFadeToNormal(Actor* a_actor)
		{
			using func_t = decltype(&AIProcess::ForceFadeToNormal);
			static REL::Relocation<func_t> func{ REL::RelocationID(997955, 2231944) };  // VR: tested
			return func(this, a_actor);
		}

		/**
		 * Forgets the process's combat target: MiddleHighProcessData's through ClearTarget_MiddleHigh when the process
		 * has one, else the low process's target handle.
		 */
		void ClearTarget()
		{
			using func_t = decltype(&AIProcess::ClearTarget);
			static REL::Relocation<func_t> func{ REL::RelocationID(282719, 2231569) };  // VR: tested
			return func(this);
		}

		/**
		 * True when any of a_flags is among the 3D updates Set3DUpdateFlag queued; false without middle-high process data.
		 */
		[[nodiscard]] bool Get3DUpdateFlag(RESET_3D_FLAGS a_flags) const
		{
			using func_t = decltype(&AIProcess::Get3DUpdateFlag);
			static REL::Relocation<func_t> func{ REL::RelocationID(1286688, 2232392) };  // VR: tested
			return func(this, a_flags);
		}

		/**
		 * True when the greeting the actor is saying (HighProcessData::greetTopic) is to skip the rest of its lines;
		 * false without high process data or a greeting.
		 */
		[[nodiscard]] bool GetSkippingRestofGreeting() const
		{
			using func_t = decltype(&AIProcess::GetSkippingRestofGreeting);
			static REL::Relocation<func_t> func{ REL::RelocationID(1531323, 2231818) };  // VR: tested
			return func(this);
		}

		/**
		 * Whether a_actor, the process's owner, may start a conversation with a_target: false without high process data,
		 * when the two are one actor or a_target is the player, and on the engine's further checks of both. a_unk adds
		 * one more check.
		 */
		[[nodiscard]] bool ComputeCanInitiateDialogueWithNPC(Actor* a_actor, Actor* a_target, bool a_unk)
		{
			using func_t = decltype(&AIProcess::ComputeCanInitiateDialogueWithNPC);
			static REL::Relocation<func_t> func{ REL::RelocationID(169184, 2231788) };  // VR: tested
			return func(this, a_actor, a_target, a_unk);
		}

		/**
		 * The form currentSpeakingTopicID names (TESForm::GetFormByNumericID), or null when it is 0.
		 */
		[[nodiscard]] TESForm* GetSpeakingTopic() const
		{
			using func_t = decltype(&AIProcess::GetSpeakingTopic);
			static REL::Relocation<func_t> func{ REL::RelocationID(380617, 2231606) };  // VR: tested
			return func(this);
		}

		/**
		 * Queues an equip (a_equip true) or unequip of a_object for a_actor, the process's owner, which the process
		 * carries out on a later update; Actor::QueueEquipObject and QueueUnequipObject call it.
		 */
		void AddQueuedItem(Actor* a_actor, bool a_equip, TESBoundObject* a_object, ObjectEquipParams& a_params)
		{
			using func_t = decltype(&AIProcess::AddQueuedItem);
			static REL::Relocation<func_t> func{ REL::RelocationID(1338223, 2232307) };  // VR: tested
			return func(this, a_actor, a_equip, a_object, a_params);
		}

		/**
		* The lip animation of the line the actor speaks; null until its lip file is loaded.
		*/
		[[nodiscard]] const LipSynchAnim* GetLipAnim() const
		{
			using func_t = decltype(&AIProcess::GetLipAnim);
			static REL::Relocation<func_t> func{ REL::RelocationID(378523, 2231859) };  // VR: tested
			return func(this);
		}

		void SetPitch(float a_pitch)
		{
			using func_t = decltype(&AIProcess::SetPitch);
			static REL::Relocation<func_t> func{ REL::RelocationID(1558929, 2232370) };  // VR: tested
			return func(this, a_pitch);
		}

		void SetPitchRotationSpeed(float a_speed)
		{
			using func_t = decltype(&AIProcess::SetPitchRotationSpeed);
			static REL::Relocation<func_t> func{ REL::RelocationID(494583, 2232376) };  // VR: tested
			return func(this, a_speed);
		}

		void SetRoll(float a_roll)
		{
			using func_t = decltype(&AIProcess::SetRoll);
			static REL::Relocation<func_t> func{ REL::RelocationID(149300, 2232372) };  // VR: tested
			return func(this, a_roll);
		}

		void SetRollRotationSpeed(float a_speed)
		{
			using func_t = decltype(&AIProcess::SetRollRotationSpeed);
			static REL::Relocation<func_t> func{ REL::RelocationID(667688, 2232378) };  // VR: tested
			return func(this, a_speed);
		}

		void SetHeadingRotationSpeed(float a_speed)
		{
			using func_t = decltype(&AIProcess::SetHeadingRotationSpeed);
			static REL::Relocation<func_t> func{ REL::RelocationID(321930, 2232374) };  // VR: tested
			return func(this, a_speed);
		}

		void SetStaggerMagnitude(float a_magnitude)
		{
			using func_t = decltype(&AIProcess::SetStaggerMagnitude);
			static REL::Relocation<func_t> func{ REL::RelocationID(820386, 2231846) };  // VR: tested
			return func(this, a_magnitude);
		}

		/**
		* Collects the cloth extra data of the actor's 3D again.
		*/
		void RefreshClothExtraDataCache(const Actor& a_actor)
		{
			using func_t = decltype(&AIProcess::RefreshClothExtraDataCache);
			static REL::Relocation<func_t> func{ REL::RelocationID(340568, 2232486) };  // VR: tested
			return func(this, a_actor);
		}

		/**
		* The face animation data of the actor's head; null without one.
		*/
		[[nodiscard]] BSFaceGenAnimationData* GetFaceAnimationData(Actor* a_actor)
		{
			using func_t = decltype(&AIProcess::GetFaceAnimationData);
			static REL::Relocation<func_t> func{ REL::RelocationID(557396, 2232299) };  // VR: tested
			return func(this, a_actor);
		}

		/**
		* The reference the actor's head tracks now; the null handle for none.
		*/
		[[nodiscard]] ObjectRefHandle GetCurrentHeadTrackTarget() const
		{
			using func_t = decltype(&AIProcess::GetCurrentHeadTrackTarget);
			static REL::Relocation<func_t> func{ REL::RelocationID(940055, 2231966) };  // VR: tested
			return func(this);
		}

		/**
		 * Makes a_package the one the process runs; a_actor is the actor of the process.
		 */
		void SetCurrentPackage(TESPackage* a_package, Actor* a_actor)
		{
			using func_t = decltype(&AIProcess::SetCurrentPackage);
			static REL::Relocation<func_t> func{ REL::RelocationID(1478598, 2231581) };  // VR: tested
			return func(this, a_package, a_actor);
		}

		/**
		 * The package that runs once and before the scheduled ones, null when there is none.
		 */
		[[nodiscard]] TESPackage* GetRunOncePackage()
		{
			using func_t = decltype(&AIProcess::GetRunOncePackage);
			static REL::Relocation<func_t> func{ REL::RelocationID(859968, 2232343) };  // VR: tested
			return func(this);
		}

		void ClearRunOncePackage(Actor& a_actor)
		{
			using func_t = decltype(&AIProcess::ClearRunOncePackage);
			static REL::Relocation<func_t> func{ REL::RelocationID(500728, 2232345) };  // VR: tested
			return func(this, a_actor);
		}

		/**
		 * Holds back an actor value's regeneration. It only raises the delay, up to the value's own limit; 0 clears it. Does nothing
		 * without high process data.
		 */
		void SetRegenDelay(ActorValueInfo& a_info, float a_seconds)
		{
			using func_t = decltype(&AIProcess::SetRegenDelay);
			static REL::Relocation<func_t> func{ REL::RelocationID(1224786, 2232004) };  // VR: tested
			return func(this, a_info, a_seconds);
		}

		/**
		 * The seconds until the value regenerates again.
		 */
		[[nodiscard]] float GetRegenDelay(ActorValueInfo& a_info)
		{
			using func_t = decltype(&AIProcess::GetRegenDelay);
			static REL::Relocation<func_t> func{ REL::RelocationID(14813, 2232002) };  // VR: tested
			return func(this, a_info);
		}

		/**
		 * The seconds an essential actor that is down has left.
		 */
		[[nodiscard]] float GetEssentialDownTimer()
		{
			using func_t = decltype(&AIProcess::GetEssentialDownTimer);
			static REL::Relocation<func_t> func{ REL::RelocationID(1001115, 2231557) };  // VR: tested
			return func(this);
		}

		/**
		 * Calculates the light on the actor; a_excludeOwnLight leaves out the light it carries.
		 */
		void CalculateLightValue(Actor* a_actor, bool a_excludeOwnLight)
		{
			using func_t = decltype(&AIProcess::CalculateLightValue);
			static REL::Relocation<func_t> func{ REL::RelocationID(1060452, 2232431) };  // VR: tested
			return func(this, a_actor, a_excludeOwnLight);
		}

		/**
		 * Whether an interaction that skips its animation still waits for its pose (the middle-high data's
		 * queuedInstantInteractionAnimation); false without that data.
		 */
		[[nodiscard]] bool IsInstantInteractionInProgress() const
		{
			using func_t = decltype(&AIProcess::IsInstantInteractionInProgress);
			static REL::Relocation<func_t> func{ REL::RelocationID(1656, 2231751) };  // VR: tested
			return func(this);
		}

		/**
		 * Clears bits Set3DUpdateFlag set, so the process's next update leaves that part of the 3D alone.
		 */
		void Clear3DUpdateFlag(RESET_3D_FLAGS a_flags)
		{
			using func_t = decltype(&AIProcess::Clear3DUpdateFlag);
			static REL::Relocation<func_t> func{ REL::RelocationID(1113891, 2232390) };  // VR: tested
			return func(this, a_flags);
		}

		/**
		 * Clears every 3D update flag.
		 */
		void ClearAll3DUpdateFlags()
		{
			using func_t = decltype(&AIProcess::ClearAll3DUpdateFlags);
			static REL::Relocation<func_t> func{ REL::RelocationID(409001, 2232391) };  // VR: tested
			return func(this);
		}

		/**
		 * The 3D update flags that wait, bits of RESET_3D_FLAGS; 0 without middle-high data.
		 */
		[[nodiscard]] std::uint16_t GetAll3DUpdateFlags() const
		{
			using func_t = decltype(&AIProcess::GetAll3DUpdateFlags);
			static REL::Relocation<func_t> func{ REL::RelocationID(582098, 2232393) };  // VR: tested
			return func(this);
		}

		/**
		 * Whether the actor's animation sub-graphs for its weapon are requested and not in yet (requestedWeaponSubGraphID isn't
		 * empty); false without middle-high data.
		 */
		[[nodiscard]] bool CurrentlyLoadingWeaponSet() const
		{
			using func_t = decltype(&AIProcess::CurrentlyLoadingWeaponSet);
			static REL::Relocation<func_t> func{ REL::RelocationID(824807, 2231760) };  // VR: tested
			return func(this);
		}

		/**
		 * Whether an equip waits for the weapon's animations to load; false without high process data.
		 */
		[[nodiscard]] bool IsItemEquipQueued() const
		{
			using func_t = decltype(&AIProcess::IsItemEquipQueued);
			static REL::Relocation<func_t> func{ REL::RelocationID(199713, 2231763) };  // VR: tested
			return func(this);
		}

		/**
		 * The speed the actor's AI wants, MiddleHighProcessData::desiredSpeed; 0 without that data.
		 */
		[[nodiscard]] float GetDesiredSpeed() const
		{
			using func_t = decltype(&AIProcess::GetDesiredSpeed);
			static REL::Relocation<func_t> func{ REL::RelocationID(867517, 2232364) };  // VR: tested
			return func(this);
		}

		/**
		 * The breath an actor under water has left, in seconds; 20 without high process data.
		 */
		[[nodiscard]] float GetBreathTimer() const
		{
			using func_t = decltype(&AIProcess::GetBreathTimer);
			static REL::Relocation<func_t> func{ REL::RelocationID(1355138, 2231834) };  // VR: tested
			return func(this);
		}

		/**
		 * Ends the actor's knock-down at once: its ragdoll removed, its 3D and character controller back at its place. With
		 * a_checkCrippled an NPC that can't stand for its crippled legs is left kDown. Nothing for a standing actor.
		 */
		void ClearKnockState(Actor& a_actor, bool a_checkCrippled)
		{
			using func_t = decltype(&AIProcess::ClearKnockState);
			static REL::Relocation<func_t> func{ REL::RelocationID(1355205, 2232386) };  // VR: tested
			return func(this, a_actor, a_checkCrippled);
		}

		/**
		 * Has a_actor, the process's own, stop looking at a_target for every reason it looked (HEAD_TRACK_TYPE). Does nothing
		 * without high process data.
		 */
		void RemoveHeadTrackTarget(Actor* a_actor, TESObjectREFR* a_target)
		{
			using func_t = decltype(&AIProcess::RemoveHeadTrackTarget);
			static REL::Relocation<func_t> func{ REL::RelocationID(1579247, 2231964) };  // VR: tested
			return func(this, a_actor, a_target);
		}

		/**
		 * Moves the actor's fade (FADE_STATE, fadeAlpha) on. True while a fade for a door, a disable or a delete runs, and when the
		 * call took the actor through the door. a_time is how long a whole fade takes in seconds, 0 for the game's own setting.
		 */
		bool FadeUpdate(Actor* a_actor, float a_time)
		{
			using func_t = decltype(&AIProcess::FadeUpdate);
			static REL::Relocation<func_t> func{ REL::RelocationID(175926, 2231941) };  // VR: tested
			return func(this, a_actor, a_time);
		}

		/**
		 * Has a_actor run from a_threat instead of fighting it: its combat override package where the NPC has one, else a flee
		 * package. A flee package it runs already gets a_threat to avoid. Needs middle-high data.
		 */
		void StartCombatFleePackage(Actor* a_actor, Actor* a_threat)
		{
			using func_t = decltype(&AIProcess::StartCombatFleePackage);
			static REL::Relocation<func_t> func{ REL::RelocationID(1566641, 2231841) };  // VR: tested
			return func(this, a_actor, a_threat);
		}

		/**
		 * One step of the flee procedure of the package that runs, as the process's level has it; without high or middle-high
		 * data it ends the package once its place is reached.
		 */
		void ProcessFlee(Actor* a_actor)
		{
			using func_t = decltype(&AIProcess::ProcessFlee);
			static REL::Relocation<func_t> func{ REL::RelocationID(1250668, 2231594) };  // VR: checked
			return func(this, a_actor);
		}

		/**
		 * Takes the package a_actor's list has for now, and sets it up when it isn't the one it has already; whether it changed.
		 * A teammate, or an escort near the player in a dialogue, may get a follow package instead.
		 */
		bool SetCurrentPackageFromSchedule(Actor* a_actor)
		{
			using func_t = decltype(&AIProcess::SetCurrentPackageFromSchedule);
			static REL::Relocation<func_t> func{ REL::RelocationID(1325339, 2231643) };  // VR: tested
			return func(this, a_actor);
		}

		/**
		 * Catches a_actor up on the packages it should have run while it was unloaded, and puts it where the last of them left it.
		 * a_endCurrent ends the package it has (PackageDone) before each of them. Nothing for an actor with 3D.
		 */
		void UpdateMissedPackages(Actor* a_actor, bool a_endCurrent)
		{
			using func_t = decltype(&AIProcess::UpdateMissedPackages);
			static REL::Relocation<func_t> func{ REL::RelocationID(415459, 2231535) };  // VR: checked
			return func(this, a_actor, a_endCurrent);
		}

		/**
		 * The process's part of an actor's update: its timers, dialogue, target, packages and their procedure, on the thread that
		 * updates the actor.
		 */
		void Update(Actor* a_actor)
		{
			using func_t = decltype(&AIProcess::Update);
			static REL::Relocation<func_t> func{ REL::VariantID(941936, 2232097, 0xE9FD90) };  // VR: checked
			return func(this, a_actor);
		}

		/**
		 * Asks for a_actor's detection of every loaded actor with 3D and of the player, as the actor's update does. Nothing for the
		 * player, without high process data or with detection off (ProcessLists).
		 */
		void UpdateDetection(Actor* a_actor)
		{
			using func_t = decltype(&AIProcess::UpdateDetection);
			static REL::Relocation<func_t> func{ REL::VariantID(45687, 2231992, 0xE9A8B0) };  // VR: checked
			return func(this, a_actor);
		}

		/**
		 * Copies what is equipped at a_index into a_item, under the process's lock. False for nothing.
		 */
		[[nodiscard]] bool GetEquippedItem(BGSEquipIndex a_index, EquippedItem& a_item)
		{
			using func_t = decltype(&AIProcess::GetEquippedItem);
			static REL::Relocation<func_t> func{ REL::RelocationID(4042, 2231625) };  // VR: tested
			return func(this, a_index, a_item);
		}

		/**
		 * Finds the attack a_event starts in Actor::GetAttackDataMap, makes it the process's current attack and gives it out. a_data
		 * is the current attack also when none is found.
		 */
		bool FindAttackData(Actor* a_actor, const BSFixedString& a_event, NiPointer<BGSAttackData>& a_data)
		{
			using func_t = decltype(&AIProcess::FindAttackData);
			static REL::Relocation<func_t> func{ REL::RelocationID(1024106, 2232006) };  // VR: tested
			return func(this, a_actor, a_event, a_data);
		}

		/**
		 * Takes the actor out of the furniture the process holds, frees its marker and leaves him in a_state. 9, which has no
		 * enumerator, leaves his state as it is.
		 */
		void ClearFurniture(Actor& a_actor, SIT_SLEEP_STATE a_state)
		{
			using func_t = decltype(&AIProcess::ClearFurniture);
			static REL::Relocation<func_t> func{ REL::RelocationID(1358018, 2232291) };  // VR: verified
			return func(this, a_actor, a_state);
		}

		/**
		 * Makes a_furniture the one the actor is in; an empty handle, or an actor who can't, clears it (ClearFurniture).
		 */
		void SetFurniture(Actor& a_actor, const ObjectRefHandle& a_furniture)
		{
			using func_t = decltype(&AIProcess::SetFurniture);
			static REL::Relocation<func_t> func{ REL::RelocationID(374187, 2232440) };  // VR: tested
			return func(this, a_actor, a_furniture);
		}

		/**
		 * Has the actor sit down or lie down in the furniture the process holds. False when he can't.
		 */
		bool SitOrSleep(Actor& a_actor)
		{
			using func_t = decltype(&AIProcess::SitOrSleep);
			static REL::Relocation<func_t> func{ REL::RelocationID(646262, 2232356) };  // VR: checked
			return func(this, a_actor);
		}

		/**
		 * Asks for the animations of the furniture the actor was put into, or of his own instant pose. False while they load.
		 */
		bool LoadInstantInteractionAnimations(Actor& a_actor)
		{
			using func_t = decltype(&AIProcess::LoadInstantInteractionAnimations);
			static REL::Relocation<func_t> func{ REL::RelocationID(920947, 2231749) };  // VR: tested
			return func(this, a_actor);
		}

		/**
		 * Puts the actor into the furniture's pose without its enter animation, once the animations are there. With a_force also
		 * when none was asked for.
		 */
		bool PerformInstantInteractionAnimationIfQueued(Actor& a_actor, bool a_force)
		{
			using func_t = decltype(&AIProcess::PerformInstantInteractionAnimationIfQueued);
			static REL::Relocation<func_t> func{ REL::RelocationID(468342, 2231750) };  // VR: tested
			return func(this, a_actor, a_force);
		}

		/**
		 * Adds to the damage the player did to the actor, which decides who gets the kill. Any other attacker counts for nothing.
		 */
		void ModTrackedDamage(Actor* a_attacker, float a_damage)
		{
			using func_t = decltype(&AIProcess::ModTrackedDamage);
			static REL::Relocation<func_t> func{ REL::RelocationID(1082362, 2231622) };  // VR: tested
			return func(this, a_attacker, a_damage);
		}

		/**
		 * Runs the actor's unequip package procedure: takes off what the running package says.
		 */
		void ProcessRemoveWorn(Actor* a_actor, bool a_iterateIndex)
		{
			using func_t = decltype(&AIProcess::ProcessRemoveWorn);
			static REL::Relocation<func_t> func{ REL::RelocationID(771423, 2232294) };  // VR: tested
			return func(this, a_actor, a_iterateIndex);
		}

		/**
		 * Plays the fire sound of the weapon equipped at a_index.
		 */
		void PlayFireSound(Actor& a_actor, BGSEquipIndex a_index)
		{
			using func_t = decltype(&AIProcess::PlayFireSound);
			static REL::Relocation<func_t> func{ REL::VariantID(831387, 2232492, 0xECD680) };  // VR: tested
			return func(this, a_actor, a_index);
		}

		/**
		 * Counts down to a_actor's next idle line and has him say it, or start a conversation, when he may.
		 */
		void UpdateIdleChatter(Actor* a_actor)
		{
			using func_t = decltype(&AIProcess::UpdateIdleChatter);
			static REL::Relocation<func_t> func{ REL::VariantID(415818, 2232088, 0xE9EF10) };  // VR: checked
			return func(this, a_actor);
		}

		/**
		 * Whether the animations of a_actor's default set are loaded, those of his idle and his walk. False when he has no default set, as the player.
		 */
		[[nodiscard]] bool IsDefaultSubGraphLoaded(Actor* a_actor)
		{
			using func_t = decltype(&AIProcess::IsDefaultSubGraphLoaded);
			static REL::Relocation<func_t> func{ REL::VariantID(1225473, 2231753, 0xE8CDF0) };  // VR: checked
			return func(this, a_actor);
		}

		/**
		 * Ends what holds the actor's death back while a paired animation kills him.
		 */
		void ResetDeferredKillStatus()
		{
			using func_t = decltype(&AIProcess::ResetDeferredKillStatus);
			static REL::Relocation<func_t> func{ REL::RelocationID(1318960, 2232523) };  // VR: checked
			return func(this);
		}

		/**
		 * Lets the actor's face go over to the emotion of a face archetype, "AnimFaceArchetypeHappy" and the like. False when it can't
		 * now; true for an actor without a face.
		 */
		bool TransitionToExpression(Actor& a_actor, const BSFixedString& a_archetype)
		{
			using func_t = decltype(&AIProcess::TransitionToExpression);
			static REL::Relocation<func_t> func{ REL::RelocationID(288458, 2232478) };  // VR: tested
			return func(this, a_actor, a_archetype);
		}

		/**
		 * Ends what CloseEyes did.
		 */
		void OpenEyes(Actor& a_actor)
		{
			using func_t = decltype(&AIProcess::OpenEyes);
			static REL::Relocation<func_t> func{ REL::RelocationID(913854, 2232475) };  // VR: tested
			return func(this, a_actor);
		}

		/**
		 * Closes the actor's eyes and keeps them so, as asleep or dead. Actor::Update opens those of one who is awake again.
		 */
		void CloseEyes(Actor& a_actor)
		{
			using func_t = decltype(&AIProcess::CloseEyes);
			static REL::Relocation<func_t> func{ REL::RelocationID(1086609, 2232476) };  // VR: tested
			return func(this, a_actor);
		}

		/**
		 * CloseEyes without the movement.
		 */
		void CloseEyesInstantly(Actor& a_actor)
		{
			using func_t = decltype(&AIProcess::CloseEyesInstantly);
			static REL::Relocation<func_t> func{ REL::RelocationID(1259491, 2232477) };  // VR: tested
			return func(this, a_actor);
		}

		/**
		 * Whether the animations an actor needs to stand and fight have loaded; asks for them with that priority otherwise.
		 */
		[[nodiscard]] bool AreInitialSubGraphsLoaded(Actor& a_actor, IO_TASK_PRIORITY a_priority)
		{
			using func_t = decltype(&AIProcess::AreInitialSubGraphsLoaded);
			static REL::Relocation<func_t> func{ REL::RelocationID(1280327, 2231748) };  // VR: tested
			return func(this, a_actor, a_priority);
		}

		/**
		 * Puts an actor on its furniture's marker and adds the update that finishes sitting down or lying down once
		 * the animation has ended.
		 */
		void AlignToFurnitureAndAddPostAnimSitSleep(Actor& a_actor)
		{
			using func_t = decltype(&AIProcess::AlignToFurnitureAndAddPostAnimSitSleep);
			static REL::Relocation<func_t> func{ REL::RelocationID(1468710, 2232357) };  // VR: checked
			return func(this, a_actor);
		}

		/**
		 * The inner part of CheckForNewPackage: picks the package the actor should run now. The engine's name is
		 * CheckforNewPackage_Priv. a_force asks even when the actor may not change its package now.
		 */
		[[nodiscard]] bool CheckForNewPackagePriv(Actor* a_actor, bool a_force)
		{
			using func_t = decltype(&AIProcess::CheckForNewPackagePriv);
			static REL::Relocation<func_t> func{ REL::RelocationID(463097, 2231649) };  // VR: tested
			return func(this, a_actor, a_force);
		}

		/**
		 * An actor's bone scales by bone name, null when it has none. a_update fills the map again from the NPC's
		 * weight (TESNPC::FillBoneScaleMap) and stores it in the actor's extra data; a_root is the 3D the bones are
		 * looked up in, the actor's own when null.
		 */
		[[nodiscard]] BSTHashMap<BSFixedString, NiPoint3>* GetBoneScaleMap(Actor& a_actor, bool a_update, NiAVObject* a_root)
		{
			using func_t = decltype(&AIProcess::GetBoneScaleMap);
			static REL::Relocation<func_t> func{ REL::RelocationID(628510, 2231575) };  // VR: tested
			return func(this, a_actor, a_update, a_root);
		}

		/**
		 * MiddleHighProcessData's direction, the one the animation graph gets; 0 when the actor isn't in high or
		 * middle high process.
		 */
		[[nodiscard]] float GetDirection()
		{
			using func_t = decltype(&AIProcess::GetDirection);
			static REL::Relocation<func_t> func{ REL::RelocationID(508460, 2232368) };  // VR: tested
			return func(this);
		}

		/**
		 * The furniture idle MiddleHighProcessData holds, null without one. 1.10.984 and later have this inlined.
		 */
		[[nodiscard]] TESIdleForm* GetFurnitureIdle()
		{
			using func_t = decltype(&AIProcess::GetFurnitureIdle);
			static REL::Relocation<func_t> func{ REL::RelocationID(206000, 0) };  // VR: tested
			return func(this);
		}

		/**
		 * Whether a change of the first animation pose waits for the actor's next update.
		 */
		[[nodiscard]] bool GetQueuedModifyInitialAnimationPose()
		{
			using func_t = decltype(&AIProcess::GetQueuedModifyInitialAnimationPose);
			static REL::Relocation<func_t> func{ REL::RelocationID(355418, 2232337) };  // VR: tested
			return func(this);
		}

		/**
		 * Makes the data of the high process, as Actor::MoveToHigh asks for. Use Actor's. a_actor isn't read.
		 */
		void MoveToHigh(Actor& a_actor)
		{
			using func_t = decltype(&AIProcess::MoveToHigh);
			static REL::Relocation<func_t> func{ REL::RelocationID(226946, 2231697) };  // VR: tested
			return func(this, a_actor);
		}

		// members
		MiddleLowProcessData*           middleLow;                   // 00
		MiddleHighProcessData*          middleHigh;                  // 08
		HighProcessData*                high;                        // 10
		ActorPackage                    currentPackage;              // 18
		float                           hourLastProcessed;           // 48
		float                           timeAdjustmentsMade;         // 4C
		std::uint32_t                   dateLastProcessed;           // 50
		CachedValues*                   cachedValues;                // 58
		std::int32_t                    numberItemsActivate;         // 60
		BSSimpleList<ObjectstoAcquire*> objectList;                  // 68
		BSSimpleList<TESObjectREFR*>    genericLocationsList;        // 78
		ObjectstoAcquire*               acquireObject;               // 88
		ObjectstoAcquire*               savedAcquireObject;          // 90
		float                           essentialDownTimer;          // 98
		float                           deathTime;                   // 9C
		float                           trackedDamage;               // A0
		TESBoundObject*                 itemBeingUsed;               // A8
		AITimer                         combatDelayTimer;            // B0
		ObjectRefHandle                 followTarget;                // B8
		ObjectRefHandle                 target;                      // BC
		ObjectRefHandle                 genericLocation;             // C0
		ObjectRefHandle                 genericSecondLocation;       // C4
		BGSListForm*                    targetFormList;              // C8
		std::uint32_t                   currentSpeakingTopicID;      // D0
		ObjectRefHandle                 patrolLocation;              // D4
		ObjectRefHandle                 idleTarget;                  // D8
		std::int16_t                    formListNumb;                // DC
		char                            lowProcessFlags;             // DE
		char                            processLevel;                // DF
		bool                            skippedTimeStampForPathing;  // E0
		bool                            ignoringCombat;              // E1
		bool                            endAlarmOnActor;             // E2
		bool                            escortingPlayer;             // E3
		bool                            updateEditorDeadModel;       // E4
		bool                            editorDeadActive;            // E5
		bool                            initializingPosition;        // E6
	};
	static_assert(sizeof(AIProcess) == 0xE8);

	class __declspec(novtable) MagicTarget
	{
	public:
		static constexpr auto RTTI{ RTTI::MagicTarget };
		static constexpr auto VTABLE{ VTABLE::MagicTarget };
		struct IPostCreationModification;

		struct AddTargetData;
		struct ResultsCollector;
		struct SpellDispelData;

		/**
		 * Whether an effect of that setting is on the target.
		 */
		[[nodiscard]] bool HasEffect(EffectSetting* a_effect)
		{
			using func_t = decltype(&MagicTarget::HasEffect);
			static REL::Relocation<func_t> func{ REL::RelocationID(668117, 2226394) };  // VR: tested
			return func(this, a_effect);
		}

		/**
		 * Dispels the target's effects of a_item, only a_caster's unless the handle is empty, and only those that match a_effect
		 * when it isn't null. Returns whether there was one.
		 */
		bool Dispel(MagicItem* a_item, const ActorHandle& a_caster, ActiveEffect* a_effect)
		{
			using func_t = decltype(&MagicTarget::Dispel);
			static REL::Relocation<func_t> func{ REL::RelocationID(418532, 2226382) };  // VR: tested
			return func(this, a_item, a_caster, a_effect);
		}

		/**
		 * Dispels the active effects that came from a_source, as an enchanted item's when it is taken off. They leave the list at
		 * its next update; a_force is ActiveEffect::Dispel's.
		 */
		void DispelFromSource(TESBoundObject* a_source, bool a_force)
		{
			using func_t = decltype(&MagicTarget::DispelFromSource);
			static REL::Relocation<func_t> func{ REL::RelocationID(619076, 2226380) };  // VR: tested
			return func(this, a_source, a_force);
		}

		/**
		 * Whether one of the target's active effects comes from a_spell.
		 */
		[[nodiscard]] bool IsSpellTarget(MagicItem* a_spell)
		{
			using func_t = decltype(&MagicTarget::IsSpellTarget);
			static REL::Relocation<func_t> func{ REL::RelocationID(270548, 2226390) };  // VR: tested
			return func(this, a_spell);
		}

		/**
		 * Dispels the target's active effects but those of permanent items (abilities, constant enchantments). a_now ends them in the call and
		 * not at the next update.
		 */
		void DispelAllSpells(bool a_now)
		{
			using func_t = decltype(&MagicTarget::DispelAllSpells);
			static REL::Relocation<func_t> func{ REL::RelocationID(629902, 2226389) };  // VR: tested
			return func(this, a_now);
		}

		/**
		 * Whether the target has the addiction that a_item can give.
		 */
		[[nodiscard]] bool IsAddicted(AlchemyItem* a_item)
		{
			using func_t = decltype(&MagicTarget::IsAddicted);
			static REL::Relocation<func_t> func{ REL::RelocationID(1045548, 2226414) };  // VR: tested
			return func(this, a_item);
		}

		/**
		 * Whether an active effect has a keyword, and the magic item it comes from.
		 */
		[[nodiscard]] bool HasEffectWithKeyword(const BGSKeyword* a_keyword, MagicItem** a_item = nullptr)
		{
			using func_t = decltype(&MagicTarget::HasEffectWithKeyword);
			static REL::Relocation<func_t> func{ REL::RelocationID(747676, 2226395) };  // VR: tested
			return func(this, a_keyword, a_item);
		}

		// members
		virtual ~MagicTarget();  // 00

		// add
		virtual bool              AddTarget(AddTargetData& a_data);                                                                                                                              // 01
		virtual TESObjectREFR*    GetTargetStatsObject() { return nullptr; }                                                                                                                     // 02
		virtual bool              MagicTargetIsActor() { return false; }                                                                                                                         // 03
		virtual bool              IsInvulnerable() const { return false; }                                                                                                                       // 04
		virtual void              InvalidateCommandedActorEffect([[maybe_unused]] ActiveEffect* a_effect) { return; }                                                                            // 05
		virtual bool              CanAddActiveEffect() const = 0;                                                                                                                                // 06
		virtual ActiveEffectList* GetActiveEffectList() = 0;                                                                                                                                     // 07
		virtual float             CheckResistance([[maybe_unused]] MagicItem* a_spell, [[maybe_unused]] EffectItem* a_effect, [[maybe_unused]] TESBoundObject* a_source) const { return 1.0F; }  // 08
		virtual void              EffectAdded([[maybe_unused]] ActiveEffect* a_effect) { return; }                                                                                               // 09
		virtual void              EffectRemoved([[maybe_unused]] ActiveEffect* a_effect) { return; }                                                                                             // 0A
		virtual void              EffectActiveStatusChanged([[maybe_unused]] ActiveEffect* a_effect) { return; }                                                                                 // 0B
		virtual bool              CheckAbsorb([[maybe_unused]] Actor* a_caster, [[maybe_unused]] MagicItem* a_spell, [[maybe_unused]] const EffectItem* a_effectItem) { return false; }          // 0C

		[[nodiscard]] bool IsTakingHealthDamageFromActiveEffect()
		{
			using func_t = decltype(&MagicTarget::IsTakingHealthDamageFromActiveEffect);
			static REL::Relocation<func_t> func{ REL::RelocationID(999442, 2226397) };
			return func(this);
		}

		[[nodiscard]] bool IsTakingRadDamageFromActiveEffect()
		{
			using func_t = decltype(&MagicTarget::IsTakingRadDamageFromActiveEffect);
			static REL::Relocation<func_t> func{ REL::RelocationID(1079111, 2226398) };
			return func(this);
		}

		// members
		SpellDispelData* postUpdateDispelList;  // 08
		std::int8_t      flags;                 // 10
	};
	static_assert(sizeof(MagicTarget) == 0x18);

	enum class LIFE_STATE : std::uint32_t
	{
		kAlive,
		kDying,
		kDead,
		kUnconscious,
		kReanimate,
		kRecycle,
		kRestrained,
		kEssentialDown,
		kBleedout
	};

	enum class WEAPON_STATE : std::uint32_t
	{
		kSheathed,
		kWantToDraw,
		kDrawing,
		kDrawn,
		kWantToSheathe,
		kSheathing
	};

	/**
	* The player's weapon state, sent when it changes (the sender reads it from the player's actor state as
	* ActorState::GetWeaponState does).
	*/
	class PlayerSetWeaponStateEvent :
		public BSTValueEvent<WEAPON_STATE>  // 00
	{
	private:
		using EventSource_t = BSTGlobalEvent::EventSource<PlayerSetWeaponStateEvent>;

	public:
		[[nodiscard]] static EventSource_t* GetEventSource()
		{
			static REL::Relocation<EventSource_t**> singleton{ REL::RelocationID(88091, 2694519, 88091, 4801810) };  // VR: tested
			if (!*singleton) {
				*singleton = new EventSource_t(&BSTGlobalEvent::GetSingleton()->eventSourceSDMKiller);
			}
			return *singleton;
		}
	};
	static_assert(sizeof(PlayerSetWeaponStateEvent) == 0x08);

	enum class GUN_STATE : std::uint32_t
	{
		kDrawn,
		kRelaxed,
		kBlocked,
		kAlert,
		kReloading,
		kThrowing,
		kSighted,
		kFire,
		kFireSighted
	};

	enum class INTERACTING_STATE : std::uint32_t
	{
		kNotInteracting,
		kWaitingToInteract,
		kInteracting,
		kWaitingToStopInteracting
	};

	// How an actor leaves what it interacts with, such as furniture.
	enum class INTERACTION_EXIT : std::int32_t
	{
		kNormal = 0,
		kQuick = 1,
		kInstant = 2
	};

	enum class LANDING_TYPE : std::uint32_t
	{
		kDefault = 0,
		kHasty = 1,
		kCrash = 2
	};

	enum class RECOIL_ENUM : std::uint32_t
	{
		kNone = 0,
		kSmall = 1,
		kLarge = 2
	};

	class __declspec(novtable) ActorState :
		public IMovementState  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ActorState };
		static constexpr auto VTABLE{ VTABLE::ActorState };

		// add (FO4VR: one slot higher, after IMovementState::DoGetVRMoveModeFlag)
		virtual bool            SetWeaponMagicDrawn(bool a_drawn);                // 21
		virtual bool            SetWeaponState(WEAPON_STATE a_state);             // 22
		virtual bool            DoSetSitSleepState(SIT_SLEEP_STATE a_state) = 0;  // 23
		virtual SIT_SLEEP_STATE DoGetSitSleepState() const = 0;                   // 24
		virtual bool            SetInIronSightsImpl(bool a_sighted) = 0;          // 25
		virtual void            SetReloadingImpl(bool a_reloading);               // 26

		[[nodiscard]] bool GetWeaponMagicDrawn() const noexcept { return GetWeaponState() >= WEAPON_STATE::kDrawn; }

		// The movement bits are the same on flat and VR.
		[[nodiscard]] bool DoGetMoveModeBits(std::uint16_t a_bits) const noexcept { return (a_bits & moveMode) == a_bits; }

		// The actor's animation swims. Actor::IsSwimming asks its character controller.
		[[nodiscard]] bool IsSwimming() const noexcept { return DoGetMoveModeBits(0x400); }

		// weaponState on every runtime: 0C:01 on flat, 0C:02 on VR (see vrMoveModeFlag). A build for flat and VR at
		// once lays the bits out as flat, so its weaponState bit-field is right on flat only.
		[[nodiscard]] WEAPON_STATE GetWeaponState() const noexcept
		{
			std::uint32_t flags = 0;
			std::memcpy(&flags, reinterpret_cast<const std::byte*>(this) + 0x0C, sizeof(flags));
			return static_cast<WEAPON_STATE>((flags >> (REL::Module::IsVR() ? 2 : 1)) & 7);
		}

		// lifeState on every runtime: 08:17 on flat, 08:18 on VR (see vrMoveModeFlag).
		[[nodiscard]] LIFE_STATE GetLifeState() const noexcept
		{
			std::uint32_t flags = 0;
			std::memcpy(&flags, reinterpret_cast<const std::byte*>(this) + 0x08, sizeof(flags));
			return static_cast<LIFE_STATE>((flags >> (REL::Module::IsVR() ? 18 : 17)) & 0xF);
		}

		/**
		 * Replaces all the movement bits (moveMode). Always true.
		 */
		bool DoSetMoveMode(std::uint16_t a_mode)
		{
			using func_t = decltype(&ActorState::DoSetMoveMode);
			static REL::Relocation<func_t> func{ REL::RelocationID(196994, 2231463) };  // VR: tested
			return func(this, a_mode);
		}

		/**
		 * Sets movement bits and leaves the others. Always true.
		 */
		bool DoSetMoveModeBits(std::uint16_t a_bits)
		{
			using func_t = decltype(&ActorState::DoSetMoveModeBits);
			static REL::Relocation<func_t> func{ REL::RelocationID(1074248, 2231464) };  // VR: tested
			return func(this, a_bits);
		}

		/**
		 * Clears movement bits and leaves the others. Always true.
		 */
		bool DoClearMoveModeBits(std::uint16_t a_bits)
		{
			using func_t = decltype(&ActorState::DoClearMoveModeBits);
			static REL::Relocation<func_t> func{ REL::RelocationID(369439, 2231465) };  // VR: tested
			return func(this, a_bits);
		}

		/**
		 * Whether the actor's stance is one of the cover ones and it doesn't aim down its sights.
		 */
		[[nodiscard]] bool IsHidingBehindCover() const
		{
			using func_t = decltype(&ActorState::IsHidingBehindCover);
			static REL::Relocation<func_t> func{ REL::RelocationID(1072562, 2245530) };  // VR: tested
			return func(this);
		}

		// members
		std::uint32_t moveMode: 14;  // 08:00
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
		// FO4VR has one more movement bit here, so every field after it sits one bit higher
		// than the flat position in its comment: flyState is 08:15, headTracking 0C:00,
		// weaponState 0C:02, gunState 0C:15. Read from Fallout4VR.exe: SetWeaponState 0xE77090
		// (mask 0x1C), the gun state setter 0xE77100 (mask 0x78000), and the readers of
		// flyState, lifeState, knockState, stance and interactingState, each one bit up.
		std::uint32_t vrMoveModeFlag: 1;  // 08:14
#endif
		std::uint32_t     flyState: 3;             // 08:14
		std::uint32_t     lifeState: 4;            // 08:17
		std::uint32_t     knockState: 4;           // 08:21
		std::uint32_t     meleeAttackState: 3;     // 08:25
		std::uint32_t     talkingToPlayer: 1;      // 08:28
		std::uint32_t     forceRun: 1;             // 08:29
		std::uint32_t     forceSneak: 1;           // 08:30
		std::uint32_t     headTracking: 1;         // 08:31
		std::uint32_t     reanimating: 1;          // 0C:00
		WEAPON_STATE      weaponState: 3;          // 0C:01
		std::uint32_t     wantBlocking: 1;         // 0C:04
		std::uint32_t     flightBlocked: 1;        // 0C:05
		std::uint32_t     recoil: 2;               // 0C:06
		std::uint32_t     allowFlying: 1;          // 0C:08
		std::uint32_t     staggered: 1;            // 0C:09
		std::uint32_t     inWrongProcessLevel: 1;  // 0C:10
		std::uint32_t     stance: 3;               // 0C:11
		GUN_STATE         gunState: 4;             // 0C:14
		INTERACTING_STATE interactingState: 2;     // 0C:18
		std::uint32_t     headTrackRotation: 1;    // 0C:20
		std::uint32_t     inSyncAnim: 1;           // 0C:21
	};
	static_assert(sizeof(ActorState) == 0x10);

	class __declspec(novtable) IPostAnimationChannelUpdateFunctor
	{
	public:
		static constexpr auto RTTI{ RTTI::IPostAnimationChannelUpdateFunctor };
		static constexpr auto VTABLE{ VTABLE::IPostAnimationChannelUpdateFunctor };

		virtual ~IPostAnimationChannelUpdateFunctor() = default;  // 00

		// add
		virtual void DoPostAnimationChannelUpdate() = 0;  // 01
	};
	static_assert(sizeof(IPostAnimationChannelUpdateFunctor) == 0x8);

	struct Modifiers
	{
	public:
		// members
		float modifiers[3];  // 0
	};
	static_assert(sizeof(Modifiers) == 0xC);

	class ActorValueStorage
	{
	public:
		// Drops a value's stored base. A derived value (CarryWeight) keeps the result of its derivation there, so
		// it is computed again on its next read once its cached value is dropped too (Actor::ClearCachedActorValues),
		// as Actor::ResetDerivedActorValues does for every derived value.
		void RemoveBaseActorValue(const ActorValueInfo& a_info)
		{
			using func_t = decltype(&ActorValueStorage::RemoveBaseActorValue);
			static REL::Relocation<func_t> func{ REL::RelocationID(1401423, 2231494) };  // VR: tested
			return func(this, a_info);
		}

		/**
		 * Writes the storage to a save under avLock: the base values (a count, then each value's form ID and float),
		 * then the modifiers (a count, then each form ID and its three floats). Counts are variable-size values.
		 */
		void SaveGame(BGSSaveFormBuffer* a_buffer)
		{
			using func_t = decltype(&ActorValueStorage::SaveGame);
			static REL::Relocation<func_t> func{ REL::RelocationID(375837, 2231499) };  // VR: tested
			return func(this, a_buffer);
		}

		// members
		BSTArray<BSTTuple<std::uint32_t, float>>     baseValues;  // 00
		BSTArray<BSTTuple<std::uint32_t, Modifiers>> modifiers;   // 18
		BSReadWriteLock                              avLock;      // 30
	};
	static_assert(sizeof(ActorValueStorage) == 0x38);

	enum class ACTOR_VISIBILITY_MASK : std::uint32_t
	{
		kFrustrum = 1 << 0,
		kOcclusion = 1 << 1,
		kFaded = 1 << 2,
		kAll = kFrustrum | kOcclusion | kFaded,
	};

	/**
	 * What the furniture and combat code asks the animation data for.
	 */
	namespace InteractionUtils
	{
		/**
		 * One attack or idle found in the animation data. Its fields are not mapped.
		 */
		struct InteractionCombatData;

		/**
		 * Collects the attacks a race's subgraph has, from its animation data. False when there are none.
		 */
		[[nodiscard]] inline bool CollectCombatData(TESRace& a_race, SEX a_sex, const SubgraphIdentifier& a_subgraph, BSScrapArray<InteractionUtils::InteractionCombatData>& a_data)
		{
			using func_t = decltype(&CollectCombatData);
			static REL::Relocation<func_t> func{ REL::RelocationID(52100, 2193925) };  // VR: checked
			return func(a_race, a_sex, a_subgraph, a_data);
		}
	}

	class __declspec(novtable) Actor :
		public TESObjectREFR,                                           // 000
		public MagicTarget,                                             // 110
		public ActorState,                                              // 128
		public BSTEventSink<BSMovementDataChangedEvent>,                // 138
		public BSTEventSink<BSTransformDeltaEvent>,                     // 140
		public BSTEventSink<BSSubGraphActivationUpdate>,                // 148
		public BSTEventSink<bhkCharacterMoveFinishEvent>,               // 150
		public BSTEventSink<bhkNonSupportContactEvent>,                 // 158
		public BSTEventSink<bhkCharacterStateChangeEvent>,              // 160
		public IPostAnimationChannelUpdateFunctor,                      // 168
		public BSTEventSource<MovementMessageUpdateRequestImmediate>,   // 170
		public BSTEventSource<PerkValueEvents::PerkValueChangedEvent>,  // 1C8
		public BSTEventSource<PerkValueEvents::PerkEntryUpdatedEvent>,  // 220
		public BSTEventSource<ActorCPMEvent>                            // 278
	{
	public:
		static constexpr auto RTTI{ RTTI::Actor };
		static constexpr auto VTABLE{ VTABLE::Actor };
		class ForEachSpellVisitor;
		static constexpr auto FORM_ID{ ENUM_FORM_ID::kACHR };

		enum class BOOL_FLAGS
		{
			kNone = 0,
			kScenePackage = 1 << 0,
			kIsAMount = 1 << 1,
			kIsMountPointClear = 1 << 2,
			kIsGettingOnOffMount = 1 << 3,
			kInRandomScene = 1 << 4,
			kNoBleedoutRecovery = 1 << 5,
			kInBleedoutAnimation = 1 << 6,
			kCanDoFavor = 1 << 7,
			kShouldAnimGraphUpdate = 1 << 8,
			kCanSpeakToEssentialDown = 1 << 9,
			kBribedByPlayer = 1 << 10,
			kAngryWithPlayer = 1 << 11,
			kIsTresspassing = 1 << 12,
			kCanSpeak = 1 << 13,
			kIsInKillMove = 1 << 14,
			kAttackOnSight = 1 << 15,
			kIsCommandedActor = 1 << 16,
			kForceOneAnimGraphUpdate = 1 << 17,
			kEssential = 1 << 18,
			kProtected = 1 << 19,
			kAttackingDisabled = 1 << 20,
			kCastingDisabled = 1 << 21,
			kSceneHeadtrackRotation = 1 << 22,
			kForceIncMinBoneUpdate = 1 << 23,
			kCrimeSearch = 1 << 24,
			kMovingIntoLoadedArea = 1 << 25,
			kDoNotShowOnStealthMeter = 1 << 26,
			kMovementBlocked = 1 << 27,
			kAllowInstantFurniturePopInPlayerCell = 1 << 28,
			kForceAnimGraphUpdate = 1 << 29,
			kCheckAddEffectDualCast = 1 << 30,
			kUnderwater = 1 << 31,
		};

		enum class DETECTION_PRIORITY
		{
			kNone = 0,
			kVeryLow = 1,
			kLow = 2,
			kNormal = 3,
			kHigh = 4,
			kCritical = 5,
		};

		// add
		virtual void  PlayPickUpSound(TESBoundObject* a_boundObj, bool a_pickUp, bool a_use);      // 0C6
		virtual float GetHeading() const { return data.angle.z; }                                  // 0C7
		virtual void  SetAvoidanceDisabled([[maybe_unused]] bool a_tf) { return; }                 // 0C8
		virtual void  DrawWeaponMagicHands(bool a_draw);                                           // 0C9 (VR: PlayerCharacter's 0xF78D10), VR: tested
		virtual void  SetPosition(const NiPoint3& a_pos, bool a_updateCharController);             // 0CA
		virtual void  KillDying();                                                                 // 0CB
		virtual void  Resurrect(bool a_resetInventory, bool a_attach3D);                           // 0CC
		virtual bool  PutActorInChairBedQuick(TESObjectREFR* a_furniture, std::uint32_t a_index);  // 0CD
		virtual bool  PutActorOnMountQuick();                                                      // 0CE
		virtual void  Update(float a_delta);                                                       // 0CF
		virtual void  UpdateNoAI(float);                                                           // 0D0
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
		// FO4VR has three more virtuals in this class: here, after ApplyPerksFromBase and
		// after SetSneaking. The flat slot numbers in the comments below are therefore one,
		// two and then three too low for FO4VR. Their parameters are not mapped.
		virtual void VRUnk0D1();  // VR 0D1 (0xDCD200)
#endif
		virtual void            UpdateMotionDrivenState();                                                                                                                                                       // 0D1
		virtual void            UpdateCharacterControllerSimulationSettings(bhkCharacterController& a_charController);                                                                                           // 0D2
		virtual void            PotentiallyFixRagdollState();                                                                                                                                                    // 0D3
		virtual void            UpdateNonRenderSafe(float);                                                                                                                                                      // 0D4
		virtual bool            ShouldHandleEquipNow() const;                                                                                                                                                    // 0D5
		virtual void            SetCrimeGoldValue(TESFaction* a_faction, bool a_violent, std::uint32_t a_value);                                                                                                 // 0D6
		virtual std::uint32_t   ModCrimeGoldValue(TESFaction* a_faction, bool a_violent, std::int32_t a_value);                                                                                                  // 0D7
		virtual void            RemoveCrimeGoldValue(TESFaction* a_faction, bool a_violent, std::int32_t a_value);                                                                                               // 0D8
		virtual std::uint32_t   GetCrimeGoldValue(const TESFaction* a_faction) const;                                                                                                                            // 0D9
		virtual void            GoToPrison([[maybe_unused]] TESFaction* a_faction, [[maybe_unused]] bool a_removeItems, [[maybe_unused]] bool a_realJail) { return; }                                            // 0DA
		virtual void            ServePrisonTime() { return; }                                                                                                                                                    // 0DB
		virtual void            PayFine([[maybe_unused]] TESFaction* a_faction, [[maybe_unused]] bool a_movetoMarker, [[maybe_unused]] bool a_removeStolenItems) { return; }                                     // 0DC
		virtual float           GetCurrentEyeLevel() const;                                                                                                                                                      // 0DD
		virtual void            SetInDialoguewithPlayer(bool a_flag);                                                                                                                                            // 0DE
		virtual bool            GetCannibal() { return false; }                                                                                                                                                  // 0DF
		virtual void            SetCannibal(bool) { return; }                                                                                                                                                    // 0E0
		virtual bool            GetVampireFeed() { return false; }                                                                                                                                               // 0E1
		virtual void            SetVampireFeed(bool) { return; }                                                                                                                                                 // 0E2
		virtual void            InitiateVampireFeedPackage(Actor* a_target, TESObjectREFR* a_furniture);                                                                                                         // 0E3
		virtual void            InitiateCannibalPackage(Actor* a_target);                                                                                                                                        // 0E4
		virtual float           GetEyeHeading() const;                                                                                                                                                           // 0E5
		virtual void            GetEyeAngles(float& a_eyeHeading, float& a_eyeLooking) const;                                                                                                                    // 0E6
		virtual void            GetEyeVector(NiPoint3& a_origin, NiPoint3& a_direction, bool a_includeCameraOffset) const;                                                                                       // 0E7
		virtual void            SetRefraction(bool a_enable, float a_refractionPower);                                                                                                                           // 0E8
		virtual float           GetAcrobatics() const { return 1.0F; }                                                                                                                                           // 0E9
		virtual bool            Get3DUpdateFlag(RESET_3D_FLAGS a_flag) const;                                                                                                                                    // 0EA
		virtual ObjectRefHandle DropObject(const BGSObjectInstance& a_object, BSTSmallArray<std::uint32_t, 4>* a_stackData, std::int32_t a_number, const NiPoint3* a_point, const NiPoint3* a_rotate);           // 0EB
		virtual void            PickUpObject(TESObjectREFR* a_objREFR, std::int32_t a_count, bool a_playPickUpSounds);                                                                                           // 0EC
		virtual void            AttachArrow(const BSTSmartPointer<BipedAnim>& a_biped, BGSEquipIndex a_equipIndex);                                                                                              // 0ED
		virtual void            DetachArrow(const BSTSmartPointer<BipedAnim>& a_biped, BGSEquipIndex a_equipIndex);                                                                                              // 0EE
		virtual bool            ReloadWeapon(const BGSObjectInstanceT<TESObjectWEAP>& a_weapon, BGSEquipIndex a_equipIndex);                                                                                     // 0EF
		virtual std::uint32_t   UseAmmo(const BGSObjectInstanceT<TESObjectWEAP>& a_weapon, BGSEquipIndex a_equipIndex, std::uint32_t a_shotCount);                                                               // 0F0
		virtual bool            CalculateCachedOwnerIsInCombatantFaction() const;                                                                                                                                // 0F1
		virtual CombatGroup*    GetCombatGroup() const;                                                                                                                                                          // 0F2
		virtual void            SetCombatGroup(CombatGroup* a_group);                                                                                                                                            // 0F3
		virtual bool            CheckValidTarget(TESObjectREFR& a_ref) const;                                                                                                                                    // 0F4
		virtual bool            InitiateDialogue(Actor* a_target, PackageLocation* a_packLoc, PackageLocation* a_packSecondLoc);                                                                                 // 0F5
		virtual void            EndDialogue();                                                                                                                                                                   // 0F6
		virtual Actor*          SetUpTalkingActivatorActor(Actor* a_target, Actor*& a_talkingactivator);                                                                                                         // 0F7
		virtual void            InitiateFlee(TESObjectREFR* a_fleeRef, bool a_runonce, bool a_knows, bool a_combatMode, TESObjectCELL* a_cell, TESObjectREFR* a_ref, float a_fleeFromDist, float a_fleeToDist);  // 0F8
		virtual void            InitiateGetUpPackage();                                                                                                                                                          // 0F9
		virtual void            PutCreatedPackage(TESPackage* a_pack, bool a_tempPack, bool a_isACreatedPackage, bool a_allowFromFurniture);                                                                     // 0FA
		virtual void            UpdateAlpha();                                                                                                                                                                   // 0FB
		virtual void            SetAlpha(float a_newAlpha);                                                                                                                                                      // 0FC
		virtual float           GetAlpha();                                                                                                                                                                      // 0FD
		virtual bool            IsInCombat() const;                                                                                                                                                              // 0FE
		virtual void            UpdateCombat();                                                                                                                                                                  // 0FF
		virtual void            StopCombat();                                                                                                                                                                    // 100
		virtual bool            GetUsesAttackPercents() { return false; }                                                                                                                                        // 101
		virtual std::uint8_t    GetPowerAttackPercent(POWER_ATTACK_TYPE) { return 0; }                                                                                                                           // 102
		virtual void            WeaponSwingCallBack(BGSEquipIndex a_equipIndex);                                                                                                                                 // 103
		virtual void            SetActorStartingPosition();                                                                                                                                                      // 104
		virtual void            SetLifeState(ACTOR_LIFE_STATE a_lifeState);                                                                                                                                      // 105
		virtual bool            HasBeenAttacked();                                                                                                                                                               // 106
		virtual void            SetBeenAttacked(bool a_flag);                                                                                                                                                    // 107
		virtual void            UseSkill(ActorValueInfo*, float, TESForm*) { return; }                                                                                                                           // 108
		virtual bool            IsAtPoint(const NiPoint3& a_point, float a_radius, bool a_expandRadius, bool a_alwaysTestHeight);                                                                                // 109
		virtual bool            IsInFaction(const TESFaction* a_faction) const;                                                                                                                                  // 10A
		virtual bool            HasPerkEntries(std::uint8_t a_entryPoint) const;                                                                                                                                 // 10B
		virtual void            ForEachPerkEntry(std::uint8_t a_entryPoint, PerkEntryVisitor& a_visitor) const;                                                                                                  // 10C
		virtual void            ApplyPerksFromBase();                                                                                                                                                            // 10D
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
		virtual void VRUnk10F();  // VR 10F (0xDF75D0)
#endif
		virtual void StartPowerAttackCoolDown()
		{
			return;
		}                                                                                                                     // 10E
		virtual bool        IsPowerAttackCoolingDown() const { return false; }                                                // 10F
		virtual void        HandleHealthDamage(Actor* a_attacker, float a_damage);                                            // 110
		virtual bool        QSpeakingDone() const;                                                                            // 111
		virtual void        SetSpeakingDone(bool a_done);                                                                     // 112
		virtual NiPoint3    CalculateLOSLocation(ACTOR_LOS_LOCATION a_location) const;                                        // 113
		virtual void        CreateMovementController();                                                                       // 114
		virtual bool        ShouldPivotToFaceCamera() const { return false; }                                                 // 115
		virtual BGSKeyword* GetSpeakingAnimArchType() { return speakingAnimArchType; }                                        // 116
		virtual void        KillImpl(Actor* a_attacker, float a_damage, bool a_sendEvent, bool a_ragdollInstant);             // 117
		virtual void        DoReparentWeapon(const TESObjectWEAP* a_weapon, BGSEquipIndex a_equipIndex, bool a_weaponDrawn);  // 118
		virtual bool        DrinkPotion(AlchemyItem* a_potion, std::uint32_t a_stackID);                                      // 119
		virtual bool        CheckCast(MagicItem* a_spell, bool a_dualCast, MagicSystem::CannotCastReason* a_reason);          // 11A
		virtual void        CheckTempModifiers() { return; }                                                                  // 11B
		virtual void        SetLastRiddenMount([[maybe_unused]] const ActorHandle& a_mount) { return; }                       // 11C
		virtual ActorHandle QLastRiddenMount() const;                                                                         // 11D
		virtual bool        CalculateCachedOwnerIsUndead() const;                                                             // 11E
		virtual bool        CalculateCachedOwnerIsNPC() const;                                                                // 11F
		virtual bool        SetSneaking(bool a_sneaking);                                                                     // 120
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
		virtual void VRUnk123();  // VR 123 (0xE09400)
#endif
		virtual void                 ResetHavokPhysics();                                                                                                                                                                // 121
		virtual bool                 ShouldDoCharacterUpdate() const { return true; }                                                                                                                                    // 122
		virtual bool                 GetAnimationCanBeInterpolated() const;                                                                                                                                              // 123
		virtual const BSFixedString& GetResponseString() const;                                                                                                                                                          // 124
		virtual void                 ModifyMovementData(float a_delta, NiPoint3& a_moveDelta, NiPoint3& a_angleDelta);                                                                                                   // 125
		virtual void                 UpdateCombatControllerSettings();                                                                                                                                                   // 126
		virtual void                 UpdateFadeSettings(bhkCharacterController* a_charController);                                                                                                                       // 127
		virtual bool                 ComputeMotionFeedbackSpeedAndDirection(const ActorMotionFeedbackData& a_data, float a_delta, ActorMotionFeedbackOutput& a_retData);                                                 // 128
		virtual bool                 UpdateFeedbackGraphSpeedAndDirection(const ActorMotionFeedbackOutput& a_data);                                                                                                      // 129
		virtual void                 UpdateActor3DPosition();                                                                                                                                                            // 12A
		virtual void                 PrecacheData();                                                                                                                                                                     // 12B
		virtual void                 WornArmorChanged(const BGSObjectInstance& a_object);                                                                                                                                // 12C
		virtual void                 ProcessTracking(float a_delta, NiAVObject* a_ob3D);                                                                                                                                 // 12D
		virtual void                 CreateActorMover();                                                                                                                                                                 // 12E
		virtual void                 DestroyActorMover();                                                                                                                                                                // 12F
		virtual bool                 ShouldRespondToActorCollision(const MovementMessageActorCollision&, const BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Actor, HandleManager>>& a_otherActor) const;  // 130
		virtual float                CheckClampDamageModifier(ActorValueInfo& a_info, float a_delta);                                                                                                                    // 131
		virtual void                 ValidateNewPath([[maybe_unused]] const MovementMessageNewPath& a_newPathMessage) { return; }                                                                                        // 132

		void AddPerk(BGSPerk* a_perk, std::uint8_t a_rank = 0)
		{
			using func_t = decltype(&Actor::AddPerk);
			static REL::Relocation<func_t> func{ REL::RelocationID(187096, 2230121) };  // VR: tested
			return func(this, a_perk, a_rank);
		}

		// Drops the values the actor's process cached, so each is computed again when next read: a derived value
		// whose game setting changed (CarryWeight after fAVDCarryWeightBase) keeps its old result until then.
		// With a_clearBase, the base values are cleared too.
		void ClearCachedActorValues(bool a_clearBase)
		{
			using func_t = decltype(&Actor::ClearCachedActorValues);
			static REL::Relocation<func_t> func{ REL::RelocationID(1093259, 2230993) };  // VR: tested
			return func(this, a_clearBase);
		}

		bool CanThrow(BGSEquipIndex a_equipIndex)
		{
			using func_t = decltype(&Actor::CanThrow);
			static REL::Relocation<func_t> func{ REL::RelocationID(1136501, 2231132) };  // VR: checked
			return func(this, a_equipIndex);
		}

		bool CanUseIdle(TESIdleForm* a_idle) const
		{
			using func_t = decltype(&Actor::CanUseIdle);
			static REL::Relocation<func_t> func{ REL::RelocationID(1223707, 2229592) };
			return func(this, a_idle);
		}

		// Checks at once how this actor detects the target, as the detection threads do, and fills a_data with the result and
		// what went into it; the actor's own knowledge stays as it is. Start from DetectionData{}. Both need an AI process.
		void CalculateDetectionFormula(Actor& a_target, DetectionData& a_data)
		{
			using func_t = decltype(&Actor::CalculateDetectionFormula);
			static REL::Relocation<func_t> func{ REL::RelocationID(589441, 2230213) };  // VR: tested
			return func(this, a_target, a_data);
		}

		void ClearAttackStates()
		{
			using func_t = decltype(&Actor::ClearAttackStates);
			static REL::Relocation<func_t> func{ REL::VariantID(1525555, 2229773, 0xDCEB40) };
			return func(this);
		}

		// Has the actor take a hit: its damage, stagger, reaction and alarm. See HitData::InitializeHitData.
		void DoHitMe(const HitData& a_hitData)
		{
			using func_t = decltype(&Actor::DoHitMe);
			static REL::Relocation<func_t> func{ REL::RelocationID(881215, 2231148) };  // VR: tested
			return func(this, a_hitData);
		}

		/**
		 * Queues a_hitData for the actor on the task queue (TaskQueueInterface::QueueActorHitMe); DoHitMe applies it now.
		 */
		void HitMe(HitData& a_hitData)
		{
			using func_t = decltype(&Actor::HitMe);
			static REL::Relocation<func_t> func{ REL::RelocationID(103180, 2231111) };  // VR: tested
			return func(this, a_hitData);
		}

		void EndInterruptPackage(bool a_notRunOnceDialogue)
		{
			using func_t = decltype(&Actor::EndInterruptPackage);
			static REL::Relocation<func_t> func{ REL::RelocationID(575188, 2229892) };
			return func(this, a_notRunOnceDialogue);
		}

		void ExitCover()
		{
			using func_t = decltype(&Actor::ExitCover);
			static REL::Relocation<func_t> func{ REL::RelocationID(770035, 2231166) };
			return func(this);
		}

		ActorHandle GetActorHandle()
		{
			using func_t = decltype(&Actor::GetActorHandle);
			static REL::Relocation<func_t> func{ REL::RelocationID(1145222, 2229894) };  // VR: tested
			return func(this);
		}

		void GetAimVector(NiPoint3& a_aimVector)
		{
			using func_t = decltype(&Actor::GetAimVector);
			static REL::Relocation<func_t> func{ REL::RelocationID(554863, 2230378) };
			return func(this, a_aimVector);
		}

		// Has the actor and its friends take a_attacker's blow as a crime. Papyrus SendAssaultAlarm calls it.
		void AttackAlarm(Actor* a_attacker, bool a_minor)
		{
			using func_t = decltype(&Actor::AttackAlarm);
			static REL::Relocation<func_t> func{ REL::RelocationID(756976, 2229832) };  // VR: tested
			return func(this, a_attacker, a_minor);
		}

		// The damage resistance the worn armor gives; worked out again after a change of it, else armorRating.
		[[nodiscard]] float CalcArmorRating()
		{
			using func_t = float (*)(Actor*);
			static REL::Relocation<func_t> func{ REL::RelocationID(1295757, 2230008) };  // VR: verified
			return func(this);
		}

		// The rating one stack of an item would give the actor, with its armor perks; -1 for the worn stack. The condition, and
		// the instance data the perks see, are those of the item's first stack, whatever a_stackID.
		[[nodiscard]] float CalcArmorRating(const BGSInventoryItem& a_item, std::uint32_t a_stackID)
		{
			using func_t = float (*)(Actor*, const BGSInventoryItem&, std::uint32_t);
			static REL::Relocation<func_t> func{ REL::RelocationID(843406, 2230009) };  // VR: verified
			return func(this, a_item, a_stackID);
		}

		/**
		 * Fills a_request with a path to a_goal for the actor that controls this one, as SetPathfindingGoal does before it sends
		 * it. a_request must hold a request already (the engine makes a PathingRequest, 0x140 bytes, 1.10.163 ID 233037): a
		 * null one crashes. a_avoidNodes may be null. a_furnitureExits: false leaves out the furniture's exits as start points.
		 */
		void BuildRequest(BSTSmartPointer<BSPathingRequest>& a_request, const NiPoint3& a_goal, TESObjectCELL* a_cell, TESWorldSpace* a_worldSpace, float a_radius, BSPathingAvoidNodeArray* a_avoidNodes, bool a_furnitureExits)
		{
			using func_t = decltype(&Actor::BuildRequest);
			static REL::Relocation<func_t> func{ REL::RelocationID(820290, 2230266) };  // VR: verified
			return func(this, a_request, a_goal, a_cell, a_worldSpace, a_radius, a_avoidNodes, a_furnitureExits);
		}

		// Stops the look-at that SetLookAtTarget gave the actor's mover.
		void ClearLookAtTarget()
		{
			using func_t = decltype(&Actor::ClearLookAtTarget);
			static REL::Relocation<func_t> func{ REL::RelocationID(1345971, 2230291) };  // VR: tested
			return func(this);
		}

		// Hits a_target with the weapon at the equip index, as a swing does that reaches it; a_projectile is null for a melee hit.
		void CombatHit(Actor* a_target, BGSEquipIndex a_equipIndex, Projectile* a_projectile)
		{
			using func_t = decltype(&Actor::CombatHit);
			static REL::Relocation<func_t> func{ REL::RelocationID(401356, 2231181) };  // VR: tested
			return func(this, a_target, a_equipIndex, a_projectile);
		}

		// Damage to the actor times the difficulty's factor, which differs for the player.
		[[nodiscard]] float DifficultyLevelAdjustHealthModifier(float a_damage)
		{
			using func_t = decltype(&Actor::DifficultyLevelAdjustHealthModifier);
			static REL::Relocation<func_t> func{ REL::RelocationID(1269359, 2229933) };  // VR: tested
			return func(this, a_damage);
		}

		/**
		 * Takes off or explodes the hit's limb, as a killing hit does, by the body part's chances. a_bloodyMess uses the Bloody Mess
		 * chances (iMess*) as if the attacker had the perk; a_dismember and a_explode force that outcome where the part allows it.
		 */
		void DismemberLimbs(HitData& a_hitData, const BGSObjectInstance& a_weapon, BGSBodyPartDefs::CAUSE_OF_DEATH a_causeOfDeath, bool a_bloodyMess, bool a_dismember, bool a_explode)
		{
			using func_t = decltype(&Actor::DismemberLimbs);
			static REL::Relocation<func_t> func{ REL::RelocationID(348276, 2230058) };  // VR: tested
			return func(this, a_hitData, a_weapon, a_causeOfDeath, a_bloodyMess, a_dismember, a_explode);
		}

		/**
		 * Queues the actor's critical stage (TaskQueueInterface::QueueActorApplyCriticalStage) when its 3D is loaded;
		 * nothing without one.
		 */
		void ApplyCriticalStage()
		{
			using func_t = decltype(&Actor::ApplyCriticalStage);
			static REL::Relocation<func_t> func{ REL::RelocationID(1376749, 2230035) };  // VR: checked
			return func(this);
		}

		/**
		 * The dismemberment's step that creates the limbs the actor lost (one caller).
		 */
		void CreateDismemberedLimbs()
		{
			using func_t = decltype(&Actor::CreateDismemberedLimbs);
			static REL::Relocation<func_t> func{ REL::RelocationID(1033243, 2230063) };  // VR: checked
			return func(this);
		}

		/**
		 * What dying runs once: the death's effects on the actor and its process.
		 */
		void DoDeathStuff()
		{
			using func_t = decltype(&Actor::DoDeathStuff);
			static REL::Relocation<func_t> func{ REL::RelocationID(1035287, 2230161) };  // VR: tested
			return func(this);
		}

		/**
		 * The force a killing hit of a_killer's weapon puts on the body (CombatFormulas::GetDeathForce), when the
		 * process allows a death force. The floats and points are as the actor's death passes them, unnamed here.
		 */
		void DoWeaponKillForce(Actor* a_killer, float a_damage, float a_forceMultiplier, NiPoint3& a_hitDirection, NiPoint3& a_hitLocation, bool a_ranged, HitData* a_hitData)
		{
			using func_t = decltype(&Actor::DoWeaponKillForce);
			static REL::Relocation<func_t> func{ REL::RelocationID(1481263, 2231184) };  // VR: tested
			return func(this, a_killer, a_damage, a_forceMultiplier, a_hitDirection, a_hitLocation, a_ranged, a_hitData);
		}

		/**
		 * Changes a_type, the movement type the actor's update picks, by the state of its animation graph. Once a frame.
		 */
		void ModifyMovementTypeBasedOnAnimationState(Movement::TypeData& a_type)
		{
			using func_t = decltype(&Actor::ModifyMovementTypeBasedOnAnimationState);
			static REL::Relocation<func_t> func{ REL::RelocationID(986686, 2230293) };  // VR: tested
			return func(this, a_type);
		}

		/**
		 * The actor update's check of the equips its process has queued (three callers, the actor update's); with
		 * a_forceEquip they are done even while the process still waits for an item to be ready.
		 */
		void PollItemEquip(bool a_forceEquip)
		{
			using func_t = decltype(&Actor::PollItemEquip);
			static REL::Relocation<func_t> func{ REL::RelocationID(612104, 2230558) };  // VR: checked
			return func(this, a_forceEquip);
		}

		/**
		 * Actor::UnequipObject's step for the worn item a_handle (its only caller, once per form-type branch). a_number
		 * items of the stack a_stackID are taken off; with a_forceEquip it doesn't ask whether the stack is worn.
		 */
		void RemoveActorWornItem(InventoryInterface::Handle& a_handle, std::int32_t a_number, std::uint32_t a_stackID, BGSEquipIndex a_equipIndex, bool a_forceEquip)
		{
			using func_t = decltype(&Actor::RemoveActorWornItem);
			static REL::Relocation<func_t> func{ REL::VariantID(1275286, 2230483, 0xE11E00) };  // VR: tested
			return func(this, a_handle, a_number, a_stackID, a_equipIndex, a_forceEquip);
		}

		/**
		 * Moves the bodies of the actor's dismembered limbs with it: the actor update's step, once a frame.
		 */
		void UpdateDismemberedLimbVel()
		{
			using func_t = decltype(&Actor::UpdateDismemberedLimbVel);
			static REL::Relocation<func_t> func{ REL::RelocationID(23919, 2230061) };  // VR: checked
			return func(this);
		}

		/**
		 * Takes the actor's character controller out of the simulation (its kNoSim flag) and, on the controller's layer,
		 * queues its collision filter with the no-collision bit. EnableCollision undoes it.
		 */
		void DisableCollision()
		{
			using func_t = decltype(&Actor::DisableCollision);
			static REL::Relocation<func_t> func{ REL::RelocationID(475952, 2229653) };  // VR: tested
			return func(this);
		}

		// Takes health from the actor, with the difficulty's factor when the player is in it. True when that killed it.
		bool DoDamage(float a_damage, Actor* a_attacker)
		{
			using func_t = decltype(&Actor::DoDamage);
			static REL::Relocation<func_t> func{ REL::RelocationID(1539010, 2229735) };  // VR: tested
			return func(this, a_damage, a_attacker);
		}

		/**
		 * Puts the actor's character controller back into the simulation and clears the no-collision bit of its filter.
		 */
		void EnableCollision()
		{
			using func_t = decltype(&Actor::EnableCollision);
			static REL::Relocation<func_t> func{ REL::VariantID(1274117, 2229652, 0xDC4300) };  // VR: tested
			return func(this);
		}

		// Has the actor choose its package again, as the console's evp does.
		void EvaluatePackage(bool a_immediate = false, bool a_resetAI = false)
		{
			using func_t = decltype(&Actor::EvaluatePackage);
			static REL::Relocation<func_t> func{ REL::RelocationID(1395257, 2229805) };  // VR: tested
			return func(this, a_immediate, a_resetAI);
		}

		// Moves the actor's process to another level (the value AIProcess::processLevel holds).
		void ChangeProcessLevel(std::int32_t a_level)
		{
			using func_t = decltype(&Actor::ChangeProcessLevel);
			static REL::Relocation<func_t> func{ REL::RelocationID(408476, 2229929) };  // VR: tested
			return func(this, a_level);
		}

		void ForceUpdateCachedMovementType()
		{
			using func_t = decltype(&Actor::ForceUpdateCachedMovementType);
			static REL::Relocation<func_t> func{ REL::RelocationID(496525, 2230395) };  // VR: tested
			return func(this);
		}

		// The body parts the game goes by for the actor: its race's, else the game's default. Null for neither.
		[[nodiscard]] BGSBodyPartData* GetBodyPartData() const
		{
			using func_t = decltype(&Actor::GetBodyPartData);
			static REL::Relocation<func_t> func{ REL::RelocationID(1485196, 2229571) };  // VR: tested
			return func(this);
		}

		// The node of a limb in the actor's 3D: its body part's nodeName, where the limb comes off, which for a human's
		// head is the neck. Null for no such part or node, or an actor with no 3D.
		[[nodiscard]] NiNode* GetNodeFromBodyPart(BGSBodyPartDefs::LIMB_ENUM a_limb) const
		{
			using func_t = decltype(&Actor::GetNodeFromBodyPart);
			static REL::Relocation<func_t> func{ REL::RelocationID(952858, 2229572) };  // VR: tested
			return func(this, a_limb);
		}

		// HandleHealthDamage's slot in the vtables of Actor and PlayerCharacter, which hold the same function there, for a
		// mod that hooks it. The game calls it on its worker threads, after Health dropped, with the amount negative, for
		// each loss of health: a hit's, an effect's each frame. Healing does not come here.  // VR: tested
		[[nodiscard]] static std::size_t HandleHealthDamageSlot() { return REL::Relocate<std::size_t>(0x110, 0x110, 0x112); }

		[[nodiscard]] float GetAmmoClipPercentage(BGSEquipIndex a_equipIndex)
		{
			using func_t = decltype(&Actor::GetAmmoClipPercentage);
			static REL::Relocation<func_t> func{ REL::RelocationID(1350255, 2229951) };  // VR: checked
			return func(this, a_equipIndex);
		}

		/**
		 * The node of the actor's 3D that a ray along a_movementDirection through a_impactLocation hits, else the closest biped
		 * node, however far away it is; null without one. a_impactLocation becomes the point that was hit, or that node's position.
		 */
		NiAVObject* GetClosestBone(NiPoint3& a_impactLocation, const NiPoint3& a_movementDirection)
		{
			using func_t = decltype(&Actor::GetClosestBone);
			static REL::Relocation<func_t> func{ REL::RelocationID(1180004, 2230051) };  // VR: tested
			return func(this, a_impactLocation, a_movementDirection);
		}

		CFilter GetCollisionFilter()
		{
			using func_t = decltype(&Actor::GetCollisionFilter);
			static REL::Relocation<func_t> func{ REL::RelocationID(1474995, 2229991) };  // VR: tested
			return func(this);
		}

		TESCombatStyle* GetCombatStyle()
		{
			using func_t = decltype(&Actor::GetCombatStyle);
			static REL::Relocation<func_t> func{ REL::RelocationID(1270929, 2231053) };
			return func(this);
		}

		[[nodiscard]] TESAmmo* GetCurrentAmmo(BGSEquipIndex a_equipIndex) const
		{
			return currentProcess ? currentProcess->GetCurrentAmmo(a_equipIndex) : nullptr;
		}

		// The loaded ammo count through the actor's process; 0 without one.
		/**
		 * The attack the actor's AI process runs; without a process, a static empty pointer.
		 */
		[[nodiscard]] NiPointer<BGSAttackData>& GetCurrentAttackData()
		{
			using func_t = decltype(&Actor::GetCurrentAttackData);
			static REL::Relocation<func_t> func{ REL::RelocationID(769817, 2231102) };  // VR: tested
			return func(this);
		}

		[[nodiscard]] std::uint32_t GetCurrentAmmoCount(BGSEquipIndex a_equipIndex)
		{
			using func_t = decltype(&Actor::GetCurrentAmmoCount);
			static REL::Relocation<func_t> func{ REL::RelocationID(33890, 2229950) };  // VR: tested
			return func(this, a_equipIndex);
		}

		// Null without high process data. The game has one for all equip indices.
		[[nodiscard]] AimModel* GetAimModel(BGSEquipIndex a_equipIndex)
		{
			using func_t = decltype(&Actor::GetAimModel);
			static REL::Relocation<func_t> func{ REL::RelocationID(1147239, 2231147) };  // VR: tested
			return func(this, a_equipIndex);
		}

		[[nodiscard]] bhkCharacterController* GetCharController() const
		{
			using func_t = decltype(&Actor::GetCharController);
			static REL::Relocation<func_t> func{ REL::RelocationID(396460, 2229651) };  // VR: tested
			return func(this);
		}

		[[nodiscard]] AlchemyItem* GetCurrentWeaponPoison(BGSEquipIndex a_equipIndex)
		{
			using func_t = decltype(&Actor::GetCurrentWeaponPoison);
			static REL::Relocation<func_t> func{ REL::RelocationID(1430779, 2231262) };  // VR: tested
			return func(this, a_equipIndex);
		}

		[[nodiscard]] EnchantmentItem* GetCurrentWeaponEnchantment(BGSEquipIndex a_equipIndex)
		{
			using func_t = decltype(&Actor::GetCurrentWeaponEnchantment);
			static REL::Relocation<func_t> func{ REL::RelocationID(1178773, 2231261) };  // VR: tested
			return func(this, a_equipIndex);
		}

		// The limb that a node of the actor's 3D belongs to, looking up its parents.
		[[nodiscard]] BGSBodyPartDefs::LIMB_ENUM GetDamageLocation(NiAVObject* a_node)
		{
			using func_t = decltype(&Actor::GetDamageLocation);
			static REL::Relocation<func_t> func{ REL::RelocationID(1245898, 2230052) };  // VR: tested
			return func(this, a_node);
		}

		// How much the actor wants an inventory object of its own (a_form); 0 for one it doesn't have.
		[[nodiscard]] float GetDesirability(TBO_InstanceData* a_instanceData, TESForm* a_form)
		{
			using func_t = decltype(&Actor::GetDesirability);
			static REL::Relocation<func_t> func{ REL::RelocationID(1325769, 2229946) };  // VR: checked
			return func(this, a_instanceData, a_form);
		}

		std::uint32_t GetCurrentCollisionGroup()
		{
			using func_t = decltype(&Actor::GetCurrentCollisionGroup);
			static REL::Relocation<func_t> func{ REL::RelocationID(410500, 2229993) };
			return func(this);
		}

		bool GetCurrentFireLocation(BGSEquipIndex a_index, NiPoint3& a_fireLocation)
		{
			using func_t = decltype(&Actor::GetCurrentFireLocation);
			static REL::Relocation<func_t> func{ REL::RelocationID(663107, 2231167) };
			return func(this, a_index, a_fireLocation);
		}

		// On 1.10.984 and 1.11.x the ID is the function 1.10.163's forwards to (1074514 there): the same arguments and
		// result, and those builds inline the forwarder away.
		[[nodiscard]] BGSObjectInstanceT<TESObjectWEAP> GetCurrentWeapon(BGSEquipIndex a_equipIndex)
		{
			using func_t = decltype(&Actor::GetCurrentWeapon);
			static REL::Relocation<func_t> func{ REL::RelocationID(1277201, 2231092) };  // VR: tested
			return func(this, a_equipIndex);
		}

		float GetDesiredSpeed()
		{
			using func_t = decltype(&Actor::GetDesiredSpeed);
			static REL::Relocation<func_t> func{ REL::RelocationID(106892, 2230410) };
			return func(this);
		}

		/**
		 * The angle in degrees between where the actor faces and the direction to a world point, measured
		 * horizontally: 0 dead ahead, +/-180 behind, the sign following the engine's yaw. 0 for a point the actor
		 * stands on. Facing is the actor's own heading (data.angle.z, radians from +Y toward +X), the one the AI
		 * turns toward a target; Actor::GetEyeVector returns unusable values on VR.
		 */
		[[nodiscard]] float GetFacingAngleTo(const NiPoint3& a_point) const
		{
			const float dx = a_point.x - data.location.x;
			const float dy = a_point.y - data.location.y;
			if (std::abs(dx) < 0.01f && std::abs(dy) < 0.01f) {
				return 0.0f;
			}
			// atan2(x, y), not (y, x), for the engine's zero-along-+Y yaw
			constexpr float pi = 3.14159265358979f;
			float           delta = std::fmod(std::atan2(dx, dy) - data.angle.z + pi, 2.0f * pi);
			if (delta < 0.0f) {
				delta += 2.0f * pi;
			}
			return (delta - pi) * (180.0f / pi);
		}

		// What the actor's process has equipped there, of any kind; its object is null for nothing.
		[[nodiscard]] BGSObjectInstance GetEquippedItem(BGSEquipIndex a_equipIndex)
		{
			using func_t = decltype(&Actor::GetEquippedItem);
			static REL::Relocation<func_t> func{ REL::RelocationID(1318331, 2231089) };  // VR: tested
			return func(this, a_equipIndex);
		}

		// The health of the weapon equipped there, 0 to 1 and 1 for one that has none; 0 without a weapon.
		[[nodiscard]] float GetEquippedItemHealth(BGSEquipIndex a_equipIndex)
		{
			using func_t = decltype(&Actor::GetEquippedItemHealth);
			static REL::Relocation<func_t> func{ REL::RelocationID(783643, 2231099) };  // VR: tested
			return func(this, a_equipIndex);
		}

		/**
		* What Actor::EquipObject does for an equipped weapon's enchantment: makes it the actor's selected spell of the
		* right hand, with the charge of the equipped stack. Nothing for an item that isn't a weapon. The name is FO4-CommonLib's.
		*/
		void SetupWeaponEnchantment(const BGSObjectInstance& a_item, BGSEquipIndex a_equipIndex)
		{
			using func_t = decltype(&Actor::SetupWeaponEnchantment);
			static REL::Relocation<func_t> func{ REL::VariantID(703865, 2231286, 0xE66960) };  // VR: tested
			return func(this, a_item, a_equipIndex);
		}

		// Where the weapon at the equip index fires from: its projectile node, else the bone it hangs on.
		[[nodiscard]] NiAVObject* GetFireNode(BGSEquipIndex a_equipIndex)
		{
			using func_t = decltype(&Actor::GetFireNode);
			static REL::Relocation<func_t> func{ REL::RelocationID(654154, 2230017) };  // VR: tested
			return func(this, a_equipIndex);
		}

		// The actor's rank in a faction, -1 for not a member: its own faction changes (ExtraFactionChanges) where they
		// name the faction, else its base record's. a_isPlayer is passed on to the base record's read.
		[[nodiscard]] std::int32_t GetFactionRank(TESFaction* a_faction, bool a_isPlayer)
		{
			using func_t = decltype(&Actor::GetFactionRank);
			static REL::Relocation<func_t> func{ REL::RelocationID(761698, 2230100) };  // VR: tested
			return func(this, a_faction, a_isPlayer);
		}

		// Has this actor detect the target at level 100 for a time in seconds, or the game's own for a negative one; a_forceLOS
		// counts the target as in sight too.
		void ForceDetect(Actor* a_target, bool a_forceLOS, float a_time)
		{
			using func_t = decltype(&Actor::ForceDetect);
			static REL::Relocation<func_t> func{ REL::RelocationID(131995, 2230194) };  // VR: tested
			return func(this, a_target, a_forceLOS, a_time);
		}

		float GetHealthPercent()
		{
			using func_t = decltype(&Actor::GetHealthPercent);
			static REL::Relocation<func_t> func{ REL::RelocationID(260817, 2229740) };  // VR: checked
			return func(this);
		}

		// Can't be hit. An ExtraGhost (SetGhost) decides alone, for or against the record: the flag the process keeps of it, or
		// the extra's own without a process. Without an ExtraGhost it is the base's flag.
		[[nodiscard]] bool GetGhost()
		{
			using func_t = decltype(&Actor::GetGhost);
			static REL::Relocation<func_t> func{ REL::RelocationID(1298473, 2229668) };  // VR: tested
			return func(this);
		}

		[[nodiscard]] bool GetHostileToActor(Actor* a_actor)
		{
			using func_t = decltype(&Actor::GetHostileToActor);
			static REL::Relocation<func_t> func{ REL::RelocationID(1148686, 2229968) };  // VR: tested
			return func(this, a_actor);
		}

		// How many of the legs are crippled, 0 to 2. An actor in power armor counts the frame's.
		[[nodiscard]] std::uint8_t GetMobilityCrippled()
		{
			using func_t = decltype(&Actor::GetMobilityCrippled);
			static REL::Relocation<func_t> func{ REL::RelocationID(281477, 2230996) };  // VR: tested
			return func(this);
		}

		[[nodiscard]] ActorHandle GetMountHandle()
		{
			using func_t = decltype(&Actor::GetMountHandle);
			static REL::Relocation<func_t> func{ REL::RelocationID(313362, 2231230) };
			return func(this);
		}

		[[nodiscard]] std::int16_t GetLevel()
		{
			using func_t = decltype(&Actor::GetLevel);
			static REL::Relocation<func_t> func{ REL::RelocationID(661617, 2229734) };  // VR: tested
			return func(this);
		}

		[[nodiscard]] TESNPC* GetNPC() const noexcept;

		bool GetOfferBarter()
		{
			using func_t = decltype(&Actor::GetOfferBarter);
			static REL::Relocation<func_t> func{ REL::VariantID(1482717, 2230005, 0xDE7BB0) };  // VR: checked
			return func(this);
		}

		[[nodiscard]] std::uint8_t GetPerkRank(BGSPerk* a_perk)
		{
			using func_t = decltype(&Actor::GetPerkRank);
			static REL::Relocation<func_t> func{ REL::RelocationID(1368313, 2230125) };  // VR: tested
			return func(this, a_perk);
		}

		/**
		 * Hands a_visitor each perk the actor has with its rank, under the actor's perk lock. AIProcess::GetPerkRank
		 * goes through it.
		 */
		void ForEachPerk(PerkRankVisitor& a_visitor)
		{
			using func_t = decltype(&Actor::ForEachPerk);
			static REL::Relocation<func_t> func{ REL::RelocationID(1423413, 2230120) };  // VR: verified
			return func(this, a_visitor);
		}

		[[nodiscard]] SEX GetSex()
		{
			using func_t = decltype(&Actor::GetSex);
			static REL::Relocation<func_t> func{ REL::RelocationID(1216256, 2229674) };  // VR: verified
			return func(this);
		}

		// Whether the actor's animation moves it, rather than its movement.
		[[nodiscard]] bool GetTransformFromGraph()
		{
			using func_t = decltype(&Actor::GetTransformFromGraph);
			static REL::Relocation<func_t> func{ REL::RelocationID(39187, 2229765) };  // VR: tested
			return func(this);
		}

		[[nodiscard]] BGSEquipIndex GetWeaponEquipIndex(const BGSObjectInstanceT<TESObjectWEAP>& a_weapon)
		{
			using func_t = decltype(&Actor::GetWeaponEquipIndex);
			static REL::Relocation<func_t> func{ REL::RelocationID(652104, 2231095) };  // VR: checked
			return func(this, a_weapon);
		}

		void HandleDefaultAnimationSwitch()
		{
			using func_t = decltype(&Actor::HandleDefaultAnimationSwitch);
			static REL::Relocation<func_t> func{ REL::RelocationID(1163130, 2229780) };
			return func(this);
		}

		void HandleItemEquip(bool bCullBone)
		{
			using func_t = decltype(&Actor::HandleItemEquip);
			static REL::Relocation<func_t> func{ REL::RelocationID(164912, 2229781) };
			return func(this, bCullBone);
		}

		void InitiateDoNothingPackage()
		{
			using func_t = decltype(&Actor::InitiateDoNothingPackage);
			static REL::Relocation<func_t> func{ REL::RelocationID(89993, 2229807) };
			return func(this);
		}

		bool IsCrippled()
		{
			using func_t = decltype(&Actor::IsCrippled);
			static REL::Relocation<func_t> func{ REL::RelocationID(1238666, 2230998) };
			return func(this);
		}

		// Whether the actor faces the world point within a_halfAngleDegrees to either side (see GetFacingAngleTo).
		// 180 accepts any facing.
		[[nodiscard]] bool IsFacing(const NiPoint3& a_point, float a_halfAngleDegrees) const
		{
			return a_halfAngleDegrees >= 180.0f || std::abs(GetFacingAngleTo(a_point)) <= a_halfAngleDegrees;
		}

		[[nodiscard]] bool IsAngryWithPlayer()
		{
			using func_t = decltype(&Actor::IsAngryWithPlayer);
			static REL::Relocation<func_t> func{ REL::RelocationID(1433187, 2229998) };  // VR: tested
			return func(this);
		}

		bool IsFollowing()
		{
			using func_t = decltype(&Actor::IsFollowing);
			static REL::Relocation<func_t> func{ REL::RelocationID(629579, 2230013) };
			return func(this);
		}

		// Whether the actor carries at least a_number of an object, or of a package's type of object without one. a_matchedType is
		// read and written.
		[[nodiscard]] bool HasObjects(TESBoundObject* a_object, PACKAGE_OBJECT_TYPE a_type, std::int32_t a_number, std::uint32_t a_id, PACKAGE_OBJECT_TYPE& a_matchedType)
		{
			using func_t = decltype(&Actor::HasObjects);
			static REL::Relocation<func_t> func{ REL::RelocationID(861256, 2229961) };  // VR: tested
			return func(this, a_object, a_type, a_number, a_id, a_matchedType);
		}

		// Sends a commanded companion to a reference.
		void InitiateCommandModeTravelPackage(TESObjectREFR* a_target, COMMAND_TYPE a_command)
		{
			using func_t = decltype(&Actor::InitiateCommandModeTravelPackage);
			static REL::Relocation<func_t> func{ REL::RelocationID(8493, 2229825) };  // VR: tested
			return func(this, a_target, a_command);
		}

		// Has a companion do something with a reference, such as loot it.
		void InitiateFavorPackage(TESObjectREFR* a_target, COMMAND_TYPE a_command)
		{
			using func_t = decltype(&Actor::InitiateFavorPackage);
			static REL::Relocation<func_t> func{ REL::RelocationID(1020961, 2229824) };  // VR: tested
			return func(this, a_target, a_command);
		}

		// In combat, and the combat group has not ended. Use instead of the IsInCombat virtual, which reads false on
		// VR and stays true for an ended combat where it works. currentCombatTarget is only meaningful while this holds.
		[[nodiscard]] bool IsInActiveCombat()
		{
			using func_t = decltype(&Actor::IsInActiveCombat);
			static REL::Relocation<func_t> func{ REL::RelocationID(84790, 2231080) };  // VR: tested
			return func(this);
		}

		[[nodiscard]] bool IsJumping()
		{
			using func_t = decltype(&Actor::IsJumping);
			static REL::Relocation<func_t> func{ REL::RelocationID(1041558, 2229640) };  // VR: tested
			return func(this);
		}

		// Jumps, or jumps on landing: a_height in game units, 0 for the actor's own. Needs a character controller.
		void Jump(float a_height)
		{
			using func_t = decltype(&Actor::Jump);
			static REL::Relocation<func_t> func{ REL::RelocationID(1394576, 2229650) };  // VR: tested
			return func(this, a_height);
		}

		bool IsPathValid()
		{
			using func_t = decltype(&Actor::IsPathValid);
			static REL::Relocation<func_t> func{ REL::RelocationID(1522194, 2230273) };  // VR: checked
			return func(this);
		}

		bool IsPathing()
		{
			using func_t = decltype(&Actor::IsPathing);
			static REL::Relocation<func_t> func{ REL::RelocationID(989661, 2230276) };
			return func(this);
		}

		bool IsPathingComplete()
		{
			using func_t = decltype(&Actor::IsPathingComplete);
			static REL::Relocation<func_t> func{ REL::RelocationID(817283, 2230274) };
			return func(this);
		}

		bool IsQuadruped()
		{
			using func_t = decltype(&Actor::IsQuadruped);
			static REL::Relocation<func_t> func{ REL::RelocationID(1552322, 2229614) };
			return func(this);
		}

		bool IsSneaking()
		{
			using func_t = decltype(&Actor::IsSneaking);
			static REL::Relocation<func_t> func{ REL::RelocationID(1173627, 2207655) };  // VR: tested
			return func(this);
		}

		/**
		 * The point the engine measures the actor's depth in water from: the centre of the box of its pose bounds where
		 * it has them (AIProcess::GetPoseBound), else its position.
		 */
		[[nodiscard]] NiPoint3A GetUnderWaterLocationOnReference()
		{
			using func_t = decltype(&Actor::GetUnderWaterLocationOnReference);
			static REL::Relocation<func_t> func{ REL::RelocationID(444999, 2229578) };  // VR: checked
			return func(this);
		}

		// Swimming, on the surface or under it: the character controller's state is kSwimming
		// (hknpCharacterState::hknpCharacterStateType, 5).
		[[nodiscard]] bool IsSwimming() const
		{
			return static_cast<std::int32_t>(DoGetCharacterState()) == 5;
		}

		// Under water: the under-water timer runs.
		[[nodiscard]] bool IsUnderwater() const
		{
			return underWaterTimer > 0.0f;
		}

		bool IsVisible() const
		{
			constexpr auto all = std::to_underlying(ACTOR_VISIBILITY_MASK::kAll);
			return ((visFlags & all) & 0xF) == all;
		}

		bhkCharacterController* Move(float a_deltaTime, NiPoint3 a_deltaPos, bool a_defer)
		{
			using func_t = decltype(&Actor::Move);
			static REL::Relocation<func_t> func{ REL::RelocationID(737625, 2229934) };
			return func(this, a_deltaTime, a_deltaPos, a_defer);
		}

		// Stops the attack of the weapon equipped there, or of all weapons for an index of -1.
		// The address database calls it StopAttack.
		void OnMagazineEmpty(BGSEquipIndex a_equipIndex)
		{
			using func_t = decltype(&Actor::OnMagazineEmpty);
			static REL::Relocation<func_t> func{ REL::RelocationID(763822, 2231137) };  // VR: tested
			return func(this, a_equipIndex);
		}

		bool PerformAction(BGSAction* a_action, TESObjectREFR* a_target)
		{
			using func_t = bool (*)(Actor*, BGSAction*, TESObjectREFR*);
			static REL::Relocation<func_t> func{ REL::RelocationID(1057231, 2231177) };
			return func(this, a_action, a_target);
		}

		// The sound of an item this actor picks up or puts down, or, with a_use, of an aid item being consumed.
		[[nodiscard]] BGSSoundDescriptorForm* GetItemSound(TESBoundObject* a_item, bool a_pickup, bool a_use)
		{
			using func_t = decltype(&Actor::GetItemSound);
			static REL::Relocation<func_t> func{ REL::VariantID(535667, 2229587, 0xDC13D0) };  // VR: tested
			return func(this, a_item, a_pickup, a_use);
		}

		// Plays the sound with this editor ID where the actor is, following its 3D. a_handle gets the sound, and is returned.
		BSSoundHandle& PlaySoundByEditorName(BSSoundHandle& a_handle, const char* a_editorName, bool a_loop, std::uint32_t a_usageFlags) const
		{
			using func_t = decltype(&Actor::PlaySoundByEditorName);
			static REL::Relocation<func_t> func{ REL::VariantID(763587, 2230172, 0xDFA470) };  // VR: tested
			return func(this, a_handle, a_editorName, a_loop, a_usageFlags);
		}

		using ActorValueOwner::ModActorValue;

		// ActorValueOwner's, with who caused it.
		void ModActorValue(ACTOR_VALUE_MODIFIER a_modifier, const ActorValueInfo& a_info, float a_delta, Actor* a_source)
		{
			using func_t = void (*)(Actor*, ACTOR_VALUE_MODIFIER, const ActorValueInfo&, float, Actor*);
			static REL::Relocation<func_t> func{ REL::RelocationID(1227917, 2230987) };  // VR: tested
			return func(this, a_modifier, a_info, a_delta, a_source);
		}

		// Has a_victim and whoever sees it take this actor's pickpocketing as a crime.
		void PickpocketAlarm(TESObjectREFR* a_victim, BGSObjectInstance* a_object, std::int32_t a_count)
		{
			using func_t = decltype(&Actor::PickpocketAlarm);
			static REL::Relocation<func_t> func{ REL::RelocationID(1105203, 2229831) };  // VR: tested
			return func(this, a_victim, a_object, a_count);
		}

		void ReEquipAll()
		{
			using func_t = decltype(&Actor::ReEquipAll);
			static REL::Relocation<func_t> func{ REL::RelocationID(461874, 2229945) };  // VR: tested
			return func(this);
		}

		// Has the process of a loaded actor rebuild its model: RESET_3D_FLAGS kModel and kInitDefault, and kDontAddOutfit if asked.
		void RedressIfNeeded(bool a_dontAddOutfit)
		{
			using func_t = decltype(&Actor::RedressIfNeeded);
			static REL::Relocation<func_t> func{ REL::RelocationID(323782, 2230394) };  // VR: tested
			return func(this, a_dontAddOutfit);
		}

		void RemovePerk(BGSPerk* a_perk)
		{
			using func_t = decltype(&Actor::RemovePerk);
			static REL::Relocation<func_t> func{ REL::VariantID(1316475, 2230122, 0xDF7000) };  // VR: tested (takes effect on a later frame)
			return func(this, a_perk);
		}

		// How well this actor detects the target, light, distance, facing and sneak included, as a continuous scale.
		// Measured on VR 1.2.72: below 0 unaware, 0 to about 20 suspicious, about 20 and up has seen the target
		// (50-60 at point blank); the higher of RequestDetectionLevels' two. Creates this actor's knowledge entry for
		// the target, which needs its high process data. AIProcess::SetDetectionModifier (ID 759482) is no way to
		// change it: on VR and flat alike nothing reads its value but the save.
		int32_t RequestDetectionLevel(Actor* a_target, DETECTION_PRIORITY a_priority = DETECTION_PRIORITY::kNormal)
		{
			using func_t = decltype(&Actor::RequestDetectionLevel);
			static REL::Relocation<func_t> func{ REL::RelocationID(943772, 2230190) };  // VR: tested
			return func(this, a_target, a_priority);
		}

		// How well this actor sees and how well it hears the target. The GetDetected condition asks this: the target is
		// detected when either is above 0. See RequestDetectionLevel.
		DetectionLevels RequestDetectionLevels(Actor* a_target, DETECTION_PRIORITY a_priority = DETECTION_PRIORITY::kNormal)
		{
			using func_t = decltype(&Actor::RequestDetectionLevels);
			static REL::Relocation<func_t> func{ REL::RelocationID(1368522, 2230193) };  // VR: tested
			return func(this, a_target, a_priority);
		}

		void Reset3D(bool a_reloadAll, std::uint32_t a_additionalFlags, bool a_queueReset, std::uint32_t a_excludeFlags)
		{
			using func_t = decltype(&Actor::Reset3D);
			static REL::Relocation<func_t> func{ REL::RelocationID(302888, 2229913) };
			return func(this, a_reloadAll, a_additionalFlags, a_queueReset, a_excludeFlags);
		}

		/**
		 * Adds a_amount to the actor's experience, as it is with a_direct; else its intelligence and its perks change it first.
		 * The perks see a_actionTarget and a_killWeapon, the weapon's form and not a reference to one. Both may be null.
		 */
		void RewardExperience(float a_amount, bool a_direct, TESObjectREFR* a_actionTarget, TESObjectWEAP* a_killWeapon)
		{
			using func_t = decltype(&Actor::RewardExperience);
			static REL::Relocation<func_t> func{ REL::RelocationID(262786, 2230428) };  // VR: tested
			return func(this, a_amount, a_direct, a_actionTarget, a_killWeapon);
		}

		// Puts the limbs of the actor's 3D off again that it has lost, after it is loaded.
		void RestoreDismembermentData()
		{
			using func_t = decltype(&Actor::RestoreDismembermentData);
			static REL::Relocation<func_t> func{ REL::RelocationID(1294595, 2230057) };  // VR: tested
			return func(this);
		}

		/**
		 * Queues the actor's kill, by a_attacker or by none, unless one is queued: the actor dies a frame later, one that
		 * is essential or protected goes down. A script's Kill gives a_damage 0, a_sendEvent true and a_ragdollInstant
		 * false; TESDeathEvent is sent with a_sendEvent false too.
		 */
		void Kill(Actor* a_attacker, float a_damage, bool a_sendEvent, bool a_ragdollInstant)
		{
			using func_t = decltype(&Actor::Kill);
			static REL::Relocation<func_t> func{ REL::RelocationID(1523716, 2229715) };  // VR: verified
			return func(this, a_attacker, a_damage, a_sendEvent, a_ragdollInstant);
		}

		// Health back to its maximum and every crippled limb healed, as the console's resethealth does.
		void RestoreFullHealthAndConditions()
		{
			using func_t = decltype(&Actor::RestoreFullHealthAndConditions);
			static REL::Relocation<func_t> func{ REL::RelocationID(74409, 2229742) };  // VR: tested
			return func(this);
		}

		void SetAttackState(BGSEquipIndex a_equipIndex, ATTACK_STATE_ENUM a_state)
		{
			using func_t = decltype(&Actor::SetAttackState);
			static REL::Relocation<func_t> func{ REL::RelocationID(873525, 2231116) };  // VR: tested
			return func(this, a_equipIndex, a_state);
		}

		void SetCurrentAmmo(BGSEquipIndex a_equipIndex, TESAmmo* a_ammo)
		{
			if (currentProcess) {
				currentProcess->SetCurrentAmmo(a_equipIndex, a_ammo);
			}
		}

		/**
		 * Makes the actor a ghost, which can't be hit, or not, whatever its record says (ExtraGhost), as a script's
		 * SetGhost. The game saves it.
		 */
		void SetGhost(bool a_ghost)
		{
			using func_t = decltype(&Actor::SetGhost);
			static REL::Relocation<func_t> func{ REL::RelocationID(1377793, 2229669) };  // VR: verified
			return func(this, a_ghost);
		}

		void SetGunState(GUN_STATE a_gunState, bool a_val = true)
		{
			using func_t = decltype(&Actor::SetGunState);
			static REL::Relocation<func_t> func{ REL::RelocationID(977675, 2231175) };
			return func(this, a_gunState, a_val);
		}

		void SetCurrentAmmoCount(BGSEquipIndex a_equipIndex, std::uint32_t a_count)
		{
			using func_t = decltype(&Actor::SetCurrentAmmoCount);
			static REL::Relocation<func_t> func{ REL::RelocationID(725546, 2229952) };  // VR: tested
			return func(this, a_equipIndex, a_count);
		}

		// Sets the actor's rank in a faction, -1 for not a member (Papyrus Actor.SetFactionRank, AddToFaction and
		// RemoveFromFaction). A Unique actor with no leveled template has it set on its base record, which every
		// reference of it shares; any other actor in its own faction changes (ExtraFactionChanges).
		void SetFactionRank(TESFaction* a_faction, std::int8_t a_rank)
		{
			using func_t = decltype(&Actor::SetFactionRank);
			static REL::Relocation<func_t> func{ REL::RelocationID(1545897, 2230101) };  // VR: tested
			return func(this, a_faction, a_rank);
		}

		// Sets the relationship rank between this actor and a_other, -4 (archnemesis) to 4 (lover), as Papyrus
		// Actor.SetRelationshipRank does: the relationship of their base records, the player's ownership factions where
		// one of them is the player, their cached fight reaction cleared, and the story manager's change rank event. It
		// calls the Papyrus native itself, with no virtual machine, which the native reads only to report a missing actor.
		void SetRelationshipRank(Actor* a_other, std::int32_t a_rank)
		{
			if (!a_other) {
				return;
			}
			using func_t = void(void*, std::uint32_t, Actor*, Actor*, std::int32_t);
			static REL::Relocation<func_t*> func{ REL::VariantID(263839, 2251652, 0x140FD20) };  // VR: tested
			return func(nullptr, 0, this, a_other, a_rank);
		}

		// The faction that tracks crimes against the actor: the one a quest or script set on the reference, else its base
		// record's; null where the actor has none or is flagged to have none. A companion's is its own
		// (CompanionCrimeFaction_<name>), which the player's assault on it marks an enemy of the player.
		[[nodiscard]] TESFaction* GetCrimeTrackingFaction()
		{
			using func_t = decltype(&Actor::GetCrimeTrackingFaction);
			static REL::Relocation<func_t> func{ REL::RelocationID(1108024, 2229787) };  // VR: tested
			return func(this);
		}

		// Sets or clears the actor's kAngryWithPlayer flag, which the player's assault on it sets and which keeps it
		// hostile to the player after combat ends; a change tells the engine to read the actor's hostility again. Papyrus
		// Actor.StopCombatAlarm clears it last.
		void SetAngryAtPlayer(bool a_angry)
		{
			using func_t = decltype(&Actor::SetAngryAtPlayer);
			static REL::Relocation<func_t> func{ REL::RelocationID(107262, 2229876) };  // VR: tested
			return func(this, a_angry);
		}

		/**
		 * Has the actor's mover turn its look to a_heading (radians) at a_rate; FLT_MIN takes the race's rate, or 5 without one.
		 * The engine passes 1.0 for a_unk3 and a_unk4, which go to the movement controller unread here.
		 */
		void SetLookAtTarget(float a_heading, float a_rate, float a_unk3, float a_unk4)
		{
			using func_t = void (*)(Actor*, float, float, float, float);
			static REL::Relocation<func_t> func{ REL::RelocationID(1387228, 2230285) };  // VR: tested
			return func(this, a_heading, a_rate, a_unk3, a_unk4);
		}

		/**
		 * Hands a_request to the actor's movement controller. Returns whether the controller took it; false when the actor
		 * has none.
		 */
		bool SetPathfindingGoal(const BSTSmartPointer<BSPathingRequest>& a_request)
		{
			using func_t = bool (*)(Actor*, const BSTSmartPointer<BSPathingRequest>&);
			static REL::Relocation<func_t> func{ REL::RelocationID(1158070, 2230244) };  // VR: tested
			return func(this, a_request);
		}

		// Has the actor's mover path to a place. a_avoidNodes may be null. The running package sets its own goals over it.
		// Returns whether the movement controller took the request.
		bool SetPathfindingGoal(const NiPoint3& a_goal, TESObjectCELL* a_cell, TESWorldSpace* a_worldSpace, float a_radius, BSPathingAvoidNodeArray* a_avoidNodes)
		{
			using func_t = bool (*)(Actor*, const NiPoint3&, TESObjectCELL*, TESWorldSpace*, float, BSPathingAvoidNodeArray*);
			static REL::Relocation<func_t> func{ REL::RelocationID(971401, 2230245) };  // VR: verified
			return func(this, a_goal, a_cell, a_worldSpace, a_radius, a_avoidNodes);
		}

		// Papyrus SetPlayerTeammate's.
		void SetPlayerTeammate(bool a_teammate, bool a_canDoFavor, bool a_givePlayerXP)
		{
			using func_t = decltype(&Actor::SetPlayerTeammate);
			static REL::Relocation<func_t> func{ REL::RelocationID(964994, 2230143) };  // VR: verified
			return func(this, a_teammate, a_canDoFavor, a_givePlayerXP);
		}

		void SetHeading(float a_angle)
		{
			using func_t = decltype(&Actor::SetHeading);
			static REL::Relocation<func_t> func{ REL::RelocationID(353571, 2229625) };
			return func(this, a_angle);
		}

		// Papyrus Actor.SetRestrained: a restrained actor stops moving and can't move, turn or shoot.
		void SetRestrained(bool a_restrained)
		{
			using func_t = decltype(&Actor::SetRestrained);
			static REL::Relocation<func_t> func{ REL::RelocationID(316742, 2229910) };  // VR: tested
			return func(this, a_restrained);
		}

		// Whether a shot with the weapon takes ammo from the actor.
		[[nodiscard]] bool ShouldUseAmmo(const BGSObjectInstanceT<TESObjectWEAP>& a_weapon)
		{
			using func_t = decltype(&Actor::ShouldUseAmmo);
			static REL::Relocation<func_t> func{ REL::RelocationID(771253, 2231062) };  // VR: tested
			return func(this, a_weapon);
		}

		// What the game runs when one of the SPECIAL values changes: the values that depend on it follow.
		static void SPECIALModifiedCallback(Actor* a_actor, const ActorValueInfo& a_info, float a_originalValue, float a_delta, Actor* a_source)
		{
			using func_t = decltype(&Actor::SPECIALModifiedCallback);
			static REL::Relocation<func_t> func{ REL::RelocationID(234305, 2231020) };  // VR: tested
			return func(a_actor, a_info, a_originalValue, a_delta, a_source);
		}

		// Plays a stagger: magnitude 1 to 4. a_action is the default object's stagger action, a_hit may be null.
		void Stagger(std::int32_t a_magnitude, BGSAction* a_action, HitData* a_hit)
		{
			using func_t = decltype(&Actor::Stagger);
			static REL::Relocation<func_t> func{ REL::RelocationID(1140790, 2230135) };  // VR: tested
			return func(this, a_magnitude, a_action, a_hit);
		}

		// Starts combat with the target at once, on the calling thread; a_commandingActor is the actor commanding the
		// attack, null for an actor attacking on its own account (Papyrus Actor.StartCombat). Does nothing to an
		// actor already in combat with the target. False when the actor refuses: the player, or one that is dead, down or
		// ignores combat.
		bool StartCombat(Actor* a_target, Actor* a_commandingActor = nullptr)
		{
			using func_t = decltype(&Actor::StartCombat);
			static REL::Relocation<func_t> func{ REL::RelocationID(765218, 2231078) };  // VR: tested
			return func(this, a_target, a_commandingActor);
		}

		// Takes the actor out of its furniture: at once with a_instant, else by an exit action. The other two count only with
		// a_instant: a_moveActor puts it at the furniture's exit, a_update3D brings its 3D there now.
		void StopInteractingQuick(bool a_instant, bool a_moveActor, bool a_update3D)
		{
			using func_t = decltype(&Actor::StopInteractingQuick);
			static REL::Relocation<func_t> func{ REL::RelocationID(129904, 2231227) };  // VR: tested
			return func(this, a_instant, a_moveActor, a_update3D);
		}

		// Ends the mover's path.
		void StopMoving(float a_decelerationMult)
		{
			using func_t = decltype(&Actor::StopMoving);
			static REL::Relocation<func_t> func{ REL::RelocationID(940952, 2230262) };  // VR: tested
			return func(this, a_decelerationMult);
		}

		/**
		 * Gives the actor another race; nothing when it has that race, is dead or is about to be killed. With a_temporary false
		 * the actor's values start anew from the race; a_castPermanentMagic casts the race's own abilities on it.
		 */
		void SwitchRace(TESRace* a_race, bool a_temporary, bool a_castPermanentMagic)
		{
			using func_t = decltype(&Actor::SwitchRace);
			static REL::Relocation<func_t> func{ REL::RelocationID(982494, 2230372) };  // VR: checked
			return func(this, a_race, a_temporary, a_castPermanentMagic);
		}

		// The part of unequipping that is the actor's own. ActorEquipManager::UnequipObject is the whole of it. It does nothing when
		// a_params.equipSlot isn't the slot of the equipped copy: BGSEquipType::GetEquipSlotForForm with the copy's instance data,
		// as a weapon's mods may change it.
		void UnequipObject(TESBoundObject* a_object, ObjectEquipParams& a_params)
		{
			using func_t = decltype(&Actor::UnequipObject);
			static REL::Relocation<func_t> func{ REL::RelocationID(1363509, 2230479) };  // VR: tested
			return func(this, a_object, a_params);
		}

		// Starts, keeps up or ends the sprint and takes its action points, each update.
		void UpdateSprinting()
		{
			using func_t = decltype(&Actor::UpdateSprinting);
			static REL::Relocation<func_t> func{ REL::VariantID(385539, 2230498, 0xE13B90) };  // VR: tested
			return func(this);
		}

		void UpdateVoiceTimer(bool a_force)
		{
			using func_t = decltype(&Actor::UpdateVoiceTimer);
			static REL::Relocation<func_t> func{ REL::RelocationID(1160883, 2230178) };  // VR: tested
			return func(this, a_force);
		}

		void TrespassAlarm(TESObjectREFR* a_refr, TESForm* a_owner, std::int32_t a_crime)
		{
			using func_t = decltype(&Actor::TrespassAlarm);
			static REL::Relocation<func_t> func{ REL::RelocationID(1109888, 2229834) };
			return func(this, a_refr, a_owner, a_crime);
		}

		[[nodiscard]] bool CanKillMe(Actor* a_attacker)
		{
			using func_t = decltype(&Actor::CanKillMe);
			static REL::Relocation<func_t> func{ REL::RelocationID(101434, 2229623) };  // VR: tested
			return func(this, a_attacker);
		}

		[[nodiscard]] bool CanFly() const
		{
			using func_t = decltype(&Actor::CanFly);
			static REL::Relocation<func_t> func{ REL::RelocationID(142647, 2229615) };  // VR: tested
			return func(this);
		}

		[[nodiscard]] bool CanRun() const
		{
			using func_t = decltype(&Actor::CanRun);
			static REL::Relocation<func_t> func{ REL::RelocationID(671915, 2229630) };  // VR: tested
			return func(this);
		}

		/**
		 * False for an actor with one keyword of the engine's. No code of the game sets which one, so it asks for null, and an actor
		 * may warp unless its HasKeyword is true for null.
		 */
		[[nodiscard]] bool CanWarpOnPathFailure() const
		{
			using func_t = decltype(&Actor::CanWarpOnPathFailure);
			static REL::Relocation<func_t> func{ REL::RelocationID(975724, 2229636) };  // VR: tested
			return func(this);
		}

		// Recomputes the eye level GetEyeLevel returns, and returns it.
		float CalculateCachedEyeLevel()
		{
			using func_t = decltype(&Actor::CalculateCachedEyeLevel);
			static REL::Relocation<func_t> func{ REL::RelocationID(901370, 2230315) };  // VR: tested
			return func(this);
		}

		// Recomputes the essential and protected flags GetEssential reads.
		void CalculateEssentialProtected()
		{
			using func_t = decltype(&Actor::CalculateEssentialProtected);
			static REL::Relocation<func_t> func{ REL::RelocationID(1085880, 2229621) };  // VR: tested
			return func(this);
		}

		// Clears the actor's path through its ActorMover.
		void ClearPath()
		{
			using func_t = decltype(&Actor::ClearPath);
			static REL::Relocation<func_t> func{ REL::RelocationID(927158, 2230263) };  // VR: verified
			return func(this);
		}

		// True when the race has flag 0x80 (TESRace +0x1A0) set.
		[[nodiscard]] bool DoesFly() const
		{
			using func_t = decltype(&Actor::DoesFly);
			static REL::Relocation<func_t> func{ REL::RelocationID(609044, 2229607) };  // VR: tested
			return func(this);
		}

		/**
		* Whether the race avoids roads when pathing: bit 31 of its flags (TESRace +0x1A0).
		*/
		[[nodiscard]] bool AvoidsRoads() const
		{
			using func_t = decltype(&Actor::AvoidsRoads);
			static REL::Relocation<func_t> func{ REL::RelocationID(861120, 2229611) };  // VR: tested
			return func(this);
		}

		/**
		* Whether the actor's behavior graph lets it strafe: asks the graph manager (through the graph holder at +0x48);
		* false without a graph.
		*/
		[[nodiscard]] bool DoesStrafe() const
		{
			using func_t = decltype(&Actor::DoesStrafe);
			static REL::Relocation<func_t> func{ REL::RelocationID(1486751, 2229608) };  // VR: tested
			return func(this);
		}

		/**
		* The pathing traversal flags the actor's race and state allow (bits 0x01 to 0x10, from the race's flags at
		* +0x1A0 and +0x1D8 and the actor's own checks).
		*/
		[[nodiscard]] std::uint8_t GetTraversalFlags() const
		{
			using func_t = decltype(&Actor::GetTraversalFlags);
			static REL::Relocation<func_t> func{ REL::RelocationID(1033871, 2229613) };  // VR: tested
			return func(this);
		}

		/**
		* Fills a_request for the actor that controls this one (GetControllingActor, og 1108337) through the pathing
		* setup (og 317800), for analysis only: no movement follows. The request gets the actor's GetTraversalFlags, its
		* place as the start, a_location as the goal and a_radius when above 0. a_request must hold a request already
		* (PathingRequest::Create): a null one crashes.
		*/
		void BuildRequestForAnalysisOnly(BSTSmartPointer<BSPathingRequest>& a_request, BSPathingLocation& a_location, float a_radius, BSPathingAvoidNodeArray* a_avoidNodes)
		{
			using func_t = decltype(&Actor::BuildRequestForAnalysisOnly);
			static REL::Relocation<func_t> func{ REL::RelocationID(1484073, 2230269) };  // VR: tested
			return func(this, a_request, a_location, a_radius, a_avoidNodes);
		}

		// Fades the actor in through its process; nothing without one.
		void FadeIn()
		{
			using func_t = decltype(&Actor::FadeIn);
			static REL::Relocation<func_t> func{ REL::RelocationID(511619, 2230006) };  // VR: tested
			return func(this);
		}

		// True when the race has flag 0x40 and not 0x800 (TESRace +0x1A0).
		[[nodiscard]] bool FightsInWater() const
		{
			using func_t = decltype(&Actor::FightsInWater);
			static REL::Relocation<func_t> func{ REL::RelocationID(1392947, 2229609) };  // VR: tested
			return func(this);
		}

		[[nodiscard]] float GetAimHeading() const
		{
			using func_t = decltype(&Actor::GetAimHeading);
			static REL::Relocation<func_t> func{ REL::RelocationID(768850, 2230376) };  // VR: tested
			return func(this);
		}

		[[nodiscard]] float GetAimLooking() const
		{
			using func_t = decltype(&Actor::GetAimLooking);
			static REL::Relocation<func_t> func{ REL::RelocationID(488827, 2230377) };  // VR: tested
			return func(this);
		}

		// The pathing location the actor's ActorMover keeps. Returns false when the actor has no process or no middle-high
		// process data; a_location is as it was then.
		bool GetCachedPathingLocation(BSPathingLocation& a_location) const
		{
			using func_t = decltype(&Actor::GetCachedPathingLocation);
			static REL::Relocation<func_t> func{ REL::RelocationID(205818, 2230272) };  // VR: tested
			return func(this, a_location);
		}

		// The actor that controls this one's movement, in a_actor: the actor itself when no other does (VR 0xE63A00).
		bool GetControllingActor(NiPointer<Actor>& a_actor)
		{
			using func_t = decltype(&Actor::GetControllingActor);
			static REL::Relocation<func_t> func{ REL::RelocationID(1108337, 2231238) };  // VR: tested
			return func(this, a_actor);
		}

		// The actor's ActorMover, or null.
		[[nodiscard]] ActorMover* GetCurrentActorMover() const
		{
			using func_t = decltype(&Actor::GetCurrentActorMover);
			static REL::Relocation<func_t> func{ REL::RelocationID(1199471, 2230241) };  // VR: tested
			return func(this);
		}

		// The pathing request of the actor's ActorMover, in a_request.
		void GetCurrentPathingRequest(BSTSmartPointer<BSPathingRequest>& a_request) const
		{
			using func_t = decltype(&Actor::GetCurrentPathingRequest);
			static REL::Relocation<func_t> func{ REL::RelocationID(823315, 2230254) };  // VR: tested
			return func(this, a_request);
		}

		// The essential flag (Actor +0x43C bit 18); with a_orProtected, the protected flag (bit 19) where it isn't essential.
		[[nodiscard]] bool GetEssential(bool a_orProtected) const
		{
			using func_t = decltype(&Actor::GetEssential);
			static REL::Relocation<func_t> func{ REL::RelocationID(367326, 2229622) };  // VR: tested
			return func(this, a_orProtected);
		}

		[[nodiscard]] float GetEyeLevel() const
		{
			using func_t = decltype(&Actor::GetEyeLevel);
			static REL::Relocation<func_t> func{ REL::RelocationID(174787, 2229895) };  // VR: tested
			return func(this);
		}

		/**
		 * Whether the actor's heading is fixed: by its flag 1 << 4 (niFlags) or while it is knocked about (not KNOCK_STATE_ENUM 0 or 7), unless
		 * its movement controller says that it isn't held.
		 */
		[[nodiscard]] bool GetHeadingFixed() const
		{
			using func_t = decltype(&Actor::GetHeadingFixed);
			static REL::Relocation<func_t> func{ REL::RelocationID(446602, 2229624) };  // VR: tested
			return func(this);
		}

		[[nodiscard]] bool GetInjured() const
		{
			using func_t = decltype(&Actor::GetInjured);
			static REL::Relocation<func_t> func{ REL::RelocationID(1099763, 2229617) };  // VR: tested
			return func(this);
		}

		[[nodiscard]] float GetLooking() const
		{
			using func_t = decltype(&Actor::GetLooking);
			static REL::Relocation<func_t> func{ REL::RelocationID(637234, 2230028) };  // VR: tested
			return func(this);
		}

		// The CarryWeight actor value, after the actor's perks' kGetMaxCarryWeight entry point.
		[[nodiscard]] float GetMaxCarryWeight() const
		{
			using func_t = decltype(&Actor::GetMaxCarryWeight);
			static REL::Relocation<func_t> func{ REL::RelocationID(362323, 2229868) };  // VR: tested
			return func(this);
		}

		// The reach of GetUnarmedWeapon's weapon: its instance data's, else the form's.
		[[nodiscard]] float GetReach() const
		{
			using func_t = decltype(&Actor::GetReach);
			static REL::Relocation<func_t> func{ REL::RelocationID(399181, 2229898) };  // VR: tested
			return func(this);
		}

		[[nodiscard]] bool GetRequiresIdleStop() const
		{
			using func_t = decltype(&Actor::GetRequiresIdleStop);
			static REL::Relocation<func_t> func{ REL::RelocationID(567828, 2229619) };  // VR: tested
			return func(this);
		}

		// The unarmed weapon the actor fights with, as an instance.
		[[nodiscard]] BGSObjectInstanceT<TESObjectWEAP> GetUnarmedWeapon() const
		{
			using func_t = decltype(&Actor::GetUnarmedWeapon);
			static REL::Relocation<func_t> func{ REL::RelocationID(40229, 2231094) };  // VR: tested
			return func(this);
		}

		// True when the race has flag 0x80 (TESRace +0x1A0) or bit 2 of its flags at +0x1D8.
		[[nodiscard]] bool GoesOverWater() const
		{
			using func_t = decltype(&Actor::GoesOverWater);
			static REL::Relocation<func_t> func{ REL::RelocationID(1127046, 2229610) };  // VR: tested
			return func(this);
		}

		[[nodiscard]] bool HasRequestedFlight() const
		{
			using func_t = decltype(&Actor::HasRequestedFlight);
			static REL::Relocation<func_t> func{ REL::RelocationID(185901, 2230221) };  // VR: tested
			return func(this);
		}

		// Sets up the lighting properties of the geometry below a_root; nothing without a process.
		void InitLightingPropertyPtr(NiAVObject* a_root)
		{
			using func_t = decltype(&Actor::InitLightingPropertyPtr);
			static REL::Relocation<func_t> func{ REL::RelocationID(563153, 2229585) };  // VR: tested
			return func(this, a_root);
		}

		[[nodiscard]] bool IsAllowedToSwim() const
		{
			using func_t = decltype(&Actor::IsAllowedToSwim);
			static REL::Relocation<func_t> func{ REL::RelocationID(817007, 2229634) };  // VR: tested
			return func(this);
		}

		[[nodiscard]] bool IsBlindFiring() const
		{
			using func_t = decltype(&Actor::IsBlindFiring);
			static REL::Relocation<func_t> func{ REL::RelocationID(991074, 2231127) };  // VR: tested
			return func(this);
		}

		// True when the race has flag 0x200 (TESRace +0x1A0).
		[[nodiscard]] bool IsImmobile() const
		{
			using func_t = decltype(&Actor::IsImmobile);
			static REL::Relocation<func_t> func{ REL::VariantID(298336, 2230150, 0xDF8290) };  // VR: tested
			return func(this);
		}

		// True when the package the actor runs is of type 0x1C (dialogue).
		[[nodiscard]] bool IsinDialogue() const
		{
			using func_t = decltype(&Actor::IsinDialogue);
			static REL::Relocation<func_t> func{ REL::RelocationID(873284, 2230165) };  // VR: tested
			return func(this);
		}

		[[nodiscard]] bool IsFalling() const
		{
			using func_t = decltype(&Actor::IsFalling);
			static REL::Relocation<func_t> func{ REL::RelocationID(1560076, 2229641) };  // VR: tested
			return func(this);
		}

		[[nodiscard]] bool IsOnMount() const
		{
			using func_t = decltype(&Actor::IsOnMount);
			static REL::Relocation<func_t> func{ REL::RelocationID(1266917, 2198759) };  // VR: tested
			return func(this);
		}

		[[nodiscard]] bool IsOnMovingObject(bool a_checkMinimumSpeed) const
		{
			using func_t = decltype(&Actor::IsOnMovingObject);
			static REL::Relocation<func_t> func{ REL::RelocationID(229980, 2229643) };  // VR: checked
			return func(this, a_checkMinimumSpeed);
		}

		/**
		 * Whether the speed the movement controller asks for is at least a blend of the actor's forward walk and run (its movement state's):
		 * the run counts for (fJogInterpolationBetweenWalkAndRun + 1) / 2, a game setting, and the walk for the rest.
		 */
		[[nodiscard]] bool IsRunning() const
		{
			using func_t = decltype(&Actor::IsRunning);
			static REL::Relocation<func_t> func{ REL::RelocationID(419247, 2229629) };  // VR: tested
			return func(this);
		}

		// Asks the actor's ActorMover.
		[[nodiscard]] bool IsStopping() const
		{
			using func_t = decltype(&Actor::IsStopping);
			static REL::Relocation<func_t> func{ REL::RelocationID(285112, 2230277) };  // VR: checked
			return func(this);
		}

		[[nodiscard]] bool IsWaiting() const
		{
			using func_t = decltype(&Actor::IsWaiting);
			static REL::Relocation<func_t> func{ REL::RelocationID(1494466, 2229638) };  // VR: tested
			return func(this);
		}

		[[nodiscard]] bool IsOverEncumbered() const
		{
			using func_t = decltype(&Actor::IsOverEncumbered);
			static REL::Relocation<func_t> func{ REL::RelocationID(973774, 2229869) };  // VR: tested
			return func(this);
		}

		bool RecalcLeveledActor(std::uint32_t a_flags)
		{
			using func_t = decltype(&Actor::RecalcLeveledActor);
			static REL::Relocation<func_t> func{ REL::RelocationID(107972, 2229724) };  // VR: tested
			return func(this, a_flags);
		}

		void RemoveFarSkinObject()
		{
			using func_t = decltype(&Actor::RemoveFarSkinObject);
			static REL::Relocation<func_t> func{ REL::RelocationID(974314, 2229681) };  // VR: tested
			return func(this);
		}

		// Asks the actor's ActorMover to turn to face a_point (a world position). False when its heading is already within
		// a_tolerance radians of it; FLT_MIN takes the race's. True, without a request, when the actor's state rules it out.
		bool RequestRotate(NiPoint3 a_point, float a_tolerance)
		{
			using func_t = decltype(&Actor::RequestRotate);
			static REL::Relocation<func_t> func{ REL::RelocationID(291076, 2230256) };  // VR: tested
			return func(this, a_point, a_tolerance);
		}

		void SetFaceToArchetypeExpression()
		{
			using func_t = decltype(&Actor::SetFaceToArchetypeExpression);
			static REL::Relocation<func_t> func{ REL::RelocationID(1444499, 2230435) };  // VR: tested
			return func(this);
		}

		// Sets the pitch GetLooking returns.
		void SetLooking(float a_pitch)
		{
			using func_t = decltype(&Actor::SetLooking);
			static REL::Relocation<func_t> func{ REL::RelocationID(982341, 2230029) };  // VR: tested
			return func(this, a_pitch);
		}

		[[nodiscard]] bool ShouldBeRagdolled() const
		{
			using func_t = decltype(&Actor::ShouldBeRagdolled);
			static REL::Relocation<func_t> func{ REL::RelocationID(1101101, 2229912) };  // VR: tested
			return func(this);
		}

		[[nodiscard]] bool ShouldQueueEquipObject(TESBoundObject* a_object) const
		{
			using func_t = decltype(&Actor::ShouldQueueEquipObject);
			static REL::Relocation<func_t> func{ REL::RelocationID(385387, 2230109) };  // VR: tested
			return func(this, a_object);
		}

		// a_behavior is an index of the engine's FALLOUT_BEHAVIORS.
		[[nodiscard]] bool ShouldSkipFallOutBehavior(std::uint32_t a_behavior) const
		{
			using func_t = decltype(&Actor::ShouldSkipFallOutBehavior);
			static REL::Relocation<func_t> func{ REL::RelocationID(1000182, 2229644) };  // VR: tested
			return func(this, a_behavior);
		}

		// a_flyState is the engine's FLY_STATE. Any but 0 and 5 is in the air: only for an actor that can fly, as a walker whose
		// movement is motion-driven then has no movement set, which ends the game.
		void StartFlight(std::uint32_t a_flyState)
		{
			using func_t = decltype(&Actor::StartFlight);
			static REL::Relocation<func_t> func{ REL::RelocationID(265212, 2230222) };  // VR: tested
			return func(this, a_flyState);
		}

		// When the actor sneaks, performs the action of default object 0x30 on it (VR 0xE56040).
		void StopSneaking()
		{
			using func_t = decltype(&Actor::StopSneaking);
			static REL::Relocation<func_t> func{ REL::RelocationID(564788, 2229631) };  // VR: tested
			return func(this);
		}

		void StopSprinting()
		{
			using func_t = decltype(&Actor::StopSprinting);
			static REL::Relocation<func_t> func{ REL::RelocationID(298499, 2229632) };  // VR: tested
			return func(this);
		}

		[[nodiscard]] bool UseScreenSpaceMovement() const
		{
			using func_t = decltype(&Actor::UseScreenSpaceMovement);
			static REL::Relocation<func_t> func{ REL::RelocationID(161564, 2230295) };  // VR: tested
			return func(this);
		}

		// True when bit 11 of the race's flags at +0x1D8 is set.
		[[nodiscard]] bool UsesLargeActorPathing() const
		{
			using func_t = decltype(&Actor::UsesLargeActorPathing);
			static REL::Relocation<func_t> func{ REL::RelocationID(156583, 2229612) };  // VR: tested
			return func(this);
		}

		/**
		 * True when the actor's original base (GetOriginalObjectReference) has actor flag 0x20, the unique flag.
		 */
		[[nodiscard]] bool IsUnique() const
		{
			using func_t = decltype(&Actor::IsUnique);
			static REL::Relocation<func_t> func{ REL::RelocationID(651675, 2230108) };  // VR: verified
			return func(this);
		}

		/**
		 * True when the actor is in combat (IsInCombat) or runs an alarm package (package type 0x15).
		 */
		[[nodiscard]] bool IsFightingOrAlarmed() const
		{
			using func_t = decltype(&Actor::IsFightingOrAlarmed);
			static REL::Relocation<func_t> func{ REL::RelocationID(910208, 2229633) };  // VR: tested
			return func(this);
		}

		/**
		 * Equips a_object, queued on the process (AIProcess::AddQueuedItem) when ShouldQueueEquipObject says so, else
		 * at once.
		 */
		void QueueEquipObject(TESBoundObject* a_object, ObjectEquipParams& a_params)
		{
			using func_t = decltype(&Actor::QueueEquipObject);
			static REL::Relocation<func_t> func{ REL::RelocationID(1342285, 2230110) };  // VR: tested
			return func(this, a_object, a_params);
		}

		/**
		 * Unequips a_object, queued on the process (AIProcess::AddQueuedItem) when ShouldQueueEquipObject says so, else
		 * at once through UnequipObject.
		 */
		void QueueUnequipObject(TESBoundObject* a_object, ObjectEquipParams& a_params)
		{
			using func_t = decltype(&Actor::QueueUnequipObject);
			static REL::Relocation<func_t> func{ REL::RelocationID(889982, 2230111) };  // VR: tested
			return func(this, a_object, a_params);
		}

		/**
		 * True when the actor tells no rumors: the value of its extra data 0x4D when it has one, else its base's actor
		 * flag 0x2000.
		 */
		[[nodiscard]] bool HasNoRumors() const
		{
			using func_t = decltype(&Actor::HasNoRumors);
			static REL::Relocation<func_t> func{ REL::RelocationID(740723, 2229620) };  // VR: tested
			return func(this);
		}

		/**
		 * Asks the actor's worldspace (GetWorldSpace) whether flying actors may fly there; false without one.
		 */
		[[nodiscard]] bool CanFlyHere() const
		{
			using func_t = decltype(&Actor::CanFlyHere);
			static REL::Relocation<func_t> func{ REL::RelocationID(1365365, 2229616) };  // VR: verified
			return func(this);
		}

		/**
		 * Sets the actor's injured state, the bool "Injured" of its animation graph (SetGraphVariableBool). No graph of the game
		 * has that variable: it does nothing there, and GetInjured says false.
		 */
		void SetInjured(bool a_injured)
		{
			using func_t = decltype(&Actor::SetInjured);
			static REL::Relocation<func_t> func{ REL::VariantID(1272484, 2229618, 0xDC26A0) };  // VR: tested
			return func(this, a_injured);
		}

		/**
		 * Turns the actor by a_delta radians: SetHeading(GetHeading(false) + a_delta).
		 */
		void ModHeading(float a_delta)
		{
			using func_t = decltype(&Actor::ModHeading);
			static REL::Relocation<func_t> func{ REL::VariantID(1217715, 2229627, 0xDC2B20) };  // VR: tested
			return func(this, a_delta);
		}

		/**
		 * True while the actor eats: AIProcess::GetEating, or a package of type 3 whose running procedure is of type 5.
		 * False without a process.
		 */
		[[nodiscard]] bool IsEating() const
		{
			using func_t = decltype(&Actor::IsEating);
			static REL::Relocation<func_t> func{ REL::RelocationID(257431, 2229639) };  // VR: tested
			return func(this);
		}

		/**
		 * Whether the actor's animation graph drives its movement, from the graph's state and the high process data's
		 * last graph motion values (AIProcess::GetLastGraphMotionVariables).
		 */
		[[nodiscard]] bool IsGraphSetGraphDriven() const
		{
			using func_t = decltype(&Actor::IsGraphSetGraphDriven);
			static REL::Relocation<func_t> func{ REL::RelocationID(664857, 2229764) };  // VR: tested
			return func(this);
		}

		/**
		 * True when the package the actor's process runs is of type 0x1D; false without a process.
		 */
		[[nodiscard]] bool IsSurfacing() const
		{
			using func_t = decltype(&Actor::IsSurfacing);
			static REL::Relocation<func_t> func{ REL::VariantID(1200761, 2229642, 0xDC3390) };  // VR: tested
			return func(this);
		}

		/**
		 * True when the actor has either of two keywords: a default object's (BGSDefaultObjectManager) or the engine's
		 * own swim-at-surface keyword.
		 */
		[[nodiscard]] bool ShouldSwimAtSurface() const
		{
			using func_t = decltype(&Actor::ShouldSwimAtSurface);
			static REL::Relocation<func_t> func{ REL::VariantID(1508182, 2229635, 0xDC3000) };  // VR: tested
			return func(this);
		}

		/**
		 * True when the package the actor runs has flag 0x80000 set; without one, or while an interrupt package runs
		 * (TESPackage::IsInterruptPackage), the one its extra data names counts. False without a process.
		 */
		[[nodiscard]] bool IsAllowedToFall() const
		{
			using func_t = decltype(&Actor::IsAllowedToFall);
			static REL::Relocation<func_t> func{ REL::VariantID(710389, 2229637, 0xDC3090) };  // VR: tested
			return func(this);
		}

		/**
		 * True when the actor's state flags (ActorState +0x08, bits 0x481) say it falls with double gravity; false
		 * without a process.
		 */
		[[nodiscard]] bool QDoubleGravity() const
		{
			using func_t = decltype(&Actor::QDoubleGravity);
			static REL::Relocation<func_t> func{ REL::VariantID(1389910, 2229628, 0xDC2B60) };  // VR: tested
			return func(this);
		}

		/**
		* Restores the actor's health over time by the elapsed game time, as its update does.
		*/
		void RestoreHealth(float a_delta)
		{
			using func_t = decltype(&Actor::RestoreHealth);
			static REL::Relocation<func_t> func{ REL::RelocationID(90360, 2230971) };  // VR: tested
			return func(this, a_delta);
		}

		/**
		* Updates the actor's magic: its casters, effects and magic item timers, for a_delta seconds. 0 stands for the time
		* since the last update.
		*/
		void UpdateMagic(float a_delta)
		{
			using func_t = decltype(&Actor::UpdateMagic);
			static REL::Relocation<func_t> func{ REL::RelocationID(1275301, 2231313) };  // VR: tested
			return func(this, a_delta);
		}

		/**
		* Takes the actor out of a_faction.
		*/
		void RemoveFaction(TESFaction* a_faction)
		{
			using func_t = decltype(&Actor::RemoveFaction);
			static REL::Relocation<func_t> func{ REL::VariantID(862355, 2230115, 0xDF5470) };  // VR: tested
			return func(this, a_faction);
		}

		/**
		* Adds a_spell to the actor's spell list; false when it has it already.
		*/
		[[nodiscard]] bool AddSpell(SpellItem* a_spell)
		{
			using func_t = decltype(&Actor::AddSpell);
			static REL::Relocation<func_t> func{ REL::RelocationID(1433810, 2231252) };  // VR: tested
			return func(this, a_spell);
		}

		/**
		* Removes a_spell from the actor's spell list; false when it didn't have it.
		*/
		[[nodiscard]] bool RemoveSpell(SpellItem* a_spell)
		{
			using func_t = decltype(&Actor::RemoveSpell);
			static REL::Relocation<func_t> func{ REL::RelocationID(1500183, 2231253) };  // VR: tested
			return func(this, a_spell);
		}

		/**
		* Whether the actor trades now: a vendor faction within its hours, conditions and location, with
		* something to buy or sell (the GetOffersServicesNow condition).
		*/
		[[nodiscard]] bool CalculateOffersServices()
		{
			using func_t = decltype(&Actor::CalculateOffersServices);
			static REL::Relocation<func_t> func{ REL::VariantID(870693, 2230004, 0xDE7B60) };  // VR: tested
			return func(this);
		}

		/**
		* Whether the actor can be knocked down now (its knock state, race and graph allow it).
		*/
		[[nodiscard]] bool CanKnockDown(bool a_allowDeadActors)
		{
			using func_t = decltype(&Actor::CanKnockDown);
			static REL::Relocation<func_t> func{ REL::RelocationID(1408026, 2229906) };  // VR: tested
			return func(this, a_allowDeadActors);
		}

		/**
		* Whether the actor can fire the weapon at a_index now: no attack in progress and the attack is ready.
		*/
		[[nodiscard]] bool CanRangedAttack(BGSEquipIndex a_index) const
		{
			using func_t = decltype(&Actor::CanRangedAttack);
			static REL::Relocation<func_t> func{ REL::RelocationID(525124, 2231131) };  // VR: tested
			return func(this, a_index);
		}

		/**
		* The weapon's fire location for a stance and aim angles, from the equipped weapon's fire location data;
		* false and a zero offset without one.
		*/
		[[nodiscard]] bool GetFireLocationOffset(BGSEquipIndex a_index, const ActorStance& a_stance, const NiPoint2& a_aimAngles, NiPoint3& a_offset)
		{
			using func_t = decltype(&Actor::GetFireLocationOffset);
			static REL::Relocation<func_t> func{ REL::RelocationID(210509, 2231168) };  // VR: tested
			return func(this, a_index, a_stance, a_aimAngles, a_offset);
		}

		/**
		* The casting source of an equip slot: always the right hand (1) in Fallout 4.
		*/
		[[nodiscard]] MagicSystem::CastingSource GetMagicCastingSource(const BGSEquipSlot* a_slot) const
		{
			using func_t = MagicSystem::CastingSource (Actor::*)(const BGSEquipSlot*) const;
			static REL::Relocation<func_t> func{ REL::RelocationID(1255266, 2718366) };  // VR: tested
			return func(this, a_slot);
		}

		/**
		* The casting source of an equip index: always the right hand (1) in Fallout 4.
		*/
		[[nodiscard]] MagicSystem::CastingSource GetMagicCastingSource(BGSEquipIndex a_index) const
		{
			using func_t = MagicSystem::CastingSource (Actor::*)(BGSEquipIndex) const;
			static REL::Relocation<func_t> func{ REL::RelocationID(111722, 2718367) };  // VR: tested
			return func(this, a_index);
		}

		/**
		* The equip slot spells of a casting source equip into: the default equip index's slot.
		*/
		[[nodiscard]] const BGSEquipSlot* GetMagicEquipSlot(MagicSystem::CastingSource a_source) const
		{
			using func_t = decltype(&Actor::GetMagicEquipSlot);
			static REL::Relocation<func_t> func{ REL::RelocationID(377702, 2231265) };  // VR: tested
			return func(this, a_source);
		}

		/**
		* Whether the actor is in a bash attack.
		*/
		[[nodiscard]] bool IsBashing() const
		{
			using func_t = decltype(&Actor::IsBashing);
			static REL::Relocation<func_t> func{ REL::RelocationID(113793, 2231126) };  // VR: tested
			return func(this);
		}

		/**
		 * Puts the actor into or out of the swimming movement mode and, on a change, runs the start or stop swim action.
		 * True when the action ran or the actor is in that mode already.
		 */
		bool SetSwimming(bool a_swimming)
		{
			using func_t = decltype(&Actor::SetSwimming);
			static REL::Relocation<func_t> func{ REL::RelocationID(987127, 2230399) };  // VR: tested
			return func(this, a_swimming);
		}

		/**
		 * The walk speed of the actor's movement data, in game units a second; 0 without movement data.
		 */
		[[nodiscard]] float GetWalkSpeed()
		{
			using func_t = decltype(&Actor::GetWalkSpeed);
			static REL::Relocation<func_t> func{ REL::RelocationID(108143, 2230019) };  // VR: tested
			return func(this);
		}

		/**
		 * The run speed of the actor's movement data, in game units a second; 0 without movement data.
		 */
		[[nodiscard]] float GetRunSpeed()
		{
			using func_t = decltype(&Actor::GetRunSpeed);
			static REL::Relocation<func_t> func{ REL::RelocationID(640308, 2230018) };  // VR: tested
			return func(this);
		}

		/**
		 * Teleports the actor to a place in a cell or worldspace, angles in radians. a_resetAI ends its path, combat and interrupt
		 * package. Without a_ignoreFollowerRules a player's follower stays put where followers may not warp.
		 */
		void WarpTo(const NiPoint3& a_location, float a_heading, float a_pitch, TESObjectCELL* a_cell, TESWorldSpace* a_worldSpace, bool a_resetAI, bool a_keepInteraction, bool a_ignoreFollowerRules)
		{
			using func_t = decltype(&Actor::WarpTo);
			static REL::Relocation<func_t> func{ REL::RelocationID(728864, 2229712) };  // VR: tested
			return func(this, a_location, a_heading, a_pitch, a_cell, a_worldSpace, a_resetAI, a_keepInteraction, a_ignoreFollowerRules);
		}

		/**
		 * Puts the actor into the faction at a_rank; a member's rank changes to it.
		 */
		void AddFaction(TESFaction* a_faction, std::int32_t a_rank)
		{
			using func_t = decltype(&Actor::AddFaction);
			static REL::Relocation<func_t> func{ REL::RelocationID(1407968, 2230113) };  // VR: tested
			return func(this, a_faction, a_rank);
		}

		/**
		 * The package the actor's AI process runs; null without a process.
		 */
		[[nodiscard]] TESPackage* GetCurrentPackage()
		{
			using func_t = decltype(&Actor::GetCurrentPackage);
			static REL::Relocation<func_t> func{ REL::RelocationID(1578278, 2230164) };  // VR: tested
			return func(this);
		}

		[[nodiscard]] bool CanAttackActor(Actor* a_target)
		{
			using func_t = decltype(&Actor::CanAttackActor);
			static REL::Relocation<func_t> func{ REL::RelocationID(222464, 2229964) };  // VR: tested
			return func(this, a_target);
		}

		/**
		 * Whether a_target is one of the targets of the actor's combat.
		 */
		[[nodiscard]] bool IsInCombatWithActor(Actor* a_target)
		{
			using func_t = decltype(&Actor::IsInCombatWithActor);
			static REL::Relocation<func_t> func{ REL::RelocationID(1145625, 2231088) };  // VR: tested
			return func(this, a_target);
		}

		/**
		 * How the actor's factions take a_other's. With an AI process the answer is kept in what the actor knows of a_other.
		 */
		[[nodiscard]] FIGHT_REACTION GetFactionFightReaction(Actor* a_other)
		{
			using func_t = decltype(&Actor::GetFactionFightReaction);
			static REL::Relocation<func_t> func{ REL::RelocationID(1417088, 2230089) };  // VR: tested
			return func(this, a_other);
		}

		/**
		 * Replaces the actor's face archetype keywords with a_archetype and sets its expression to it; null clears them. A keyword
		 * of another type is not added.
		 */
		void ChangeFaceArchetypeExpression(BGSKeyword* a_archetype)
		{
			using func_t = decltype(&Actor::ChangeFaceArchetypeExpression);
			static REL::Relocation<func_t> func{ REL::RelocationID(580944, 2230434) };  // VR: tested
			return func(this, a_archetype);
		}

		/**
		 * Whether the movement controller asks for a speed of 5 units a second or more. That isn't the same as changing place: it can be
		 * true for an actor that stands.
		 */
		[[nodiscard]] bool GetMoving()
		{
			using func_t = decltype(&Actor::GetMoving);
			static REL::Relocation<func_t> func{ REL::RelocationID(825392, 2230406) };  // VR: tested
			return func(this);
		}

		/**
		 * Whether the animation, not the movement controller, moves or turns the actor: the graph has bAnimationDriven or
		 * bAllowRotation set.
		 */
		[[nodiscard]] bool IsAnimationDriven()
		{
			using func_t = decltype(&Actor::IsAnimationDriven);
			static REL::Relocation<func_t> func{ REL::RelocationID(610409, 2229907) };  // VR: tested
			return func(this);
		}

		[[nodiscard]] bool CanMove()
		{
			using func_t = decltype(&Actor::CanMove);
			static REL::Relocation<func_t> func{ REL::RelocationID(810723, 2229901) };  // VR: tested
			return func(this);
		}

		/**
		 * The shield the actor has equipped, empty without one.
		 */
		[[nodiscard]] BGSObjectInstanceT<TESObjectARMO> GetCurrentShield()
		{
			using func_t = decltype(&Actor::GetCurrentShield);
			static REL::Relocation<func_t> func{ REL::RelocationID(1567941, 2231101) };  // VR: tested
			return func(this);
		}

		/**
		 * Calls a_visitor with each spell the actor has: its own added ones, then its base's and its race's.
		 */
		void ForEachSpell(ForEachSpellVisitor& a_visitor)
		{
			using func_t = decltype(&Actor::ForEachSpell);
			static REL::Relocation<func_t> func{ REL::RelocationID(79844, 2231310) };  // VR: tested
			return func(this, a_visitor);
		}

		/**
		 * Whether the actor has the spell from its base, its race or its own added ones.
		 */
		[[nodiscard]] bool HasSpell(SpellItem* a_spell)
		{
			using func_t = decltype(&Actor::HasSpell);
			static REL::Relocation<func_t> func{ REL::RelocationID(850247, 2231311) };  // VR: tested
			return func(this, a_spell);
		}

		/**
		 * Has the actor's mover path to within a_radius of a reference. a_avoidNodes may be null.
		 */
		bool SetPathfindingGoal(TESObjectREFR* a_goal, float a_radius, BSPathingAvoidNodeArray* a_avoidNodes)
		{
			using func_t = bool (*)(Actor*, TESObjectREFR*, float, BSPathingAvoidNodeArray*);
			static REL::Relocation<func_t> func{ REL::RelocationID(612394, 2230246) };  // VR: tested
			return func(this, a_goal, a_radius, a_avoidNodes);
		}

		/**
		 * What the actor regains of the value a second. Asking for health can set the actor's bleedout rate.
		 */
		[[nodiscard]] float GetRestoreActorValueRate(ActorValueInfo& a_info)
		{
			using func_t = decltype(&Actor::GetRestoreActorValueRate);
			static REL::Relocation<func_t> func{ REL::RelocationID(301180, 2230977) };  // VR: verified
			return func(this, a_info);
		}

		/**
		 * The value over its permanent value, 1 when the permanent value is 0.
		 */
		[[nodiscard]] float GetActorValuePercentage(ActorValueInfo& a_info)
		{
			using func_t = decltype(&Actor::GetActorValuePercentage);
			static REL::Relocation<func_t> func{ REL::RelocationID(367786, 2229737) };  // VR: tested
			return func(this, a_info);
		}

		/**
		 * The direction the AI process has the actor move in, in radians; 0 without a process.
		 */
		[[nodiscard]] float GetDirection()
		{
			using func_t = decltype(&Actor::GetDirection);
			static REL::Relocation<func_t> func{ REL::RelocationID(279535, 2230411) };  // VR: tested
			return func(this);
		}

		/**
		 * The attack state of the weapon in that slot; without a weapon, the actor's melee attack state.
		 */
		[[nodiscard]] ATTACK_STATE_ENUM GetAttackState(BGSEquipIndex a_equipIndex)
		{
			using func_t = decltype(&Actor::GetAttackState);
			static REL::Relocation<func_t> func{ REL::RelocationID(794373, 2231115) };  // VR: tested
			return func(this, a_equipIndex);
		}

		/**
		 * Turns the actor's AI on or off (kActorFlag_ProcessMe), as Papyrus' EnableAI does. Off, a_pauseVoice pauses its
		 * dialogue too, until the AI is on again.
		 */
		void SetProcessMe(bool a_processMe, bool a_pauseVoice)
		{
			using func_t = decltype(&Actor::SetProcessMe);
			static REL::Relocation<func_t> func{ REL::RelocationID(7551, 2229931) };  // VR: verified
			return func(this, a_processMe, a_pauseVoice);
		}

		/**
		 * Brings an essential actor down, which ends its dialogue; false gets one that is down up again, its health and
		 * conditions restored.
		 */
		void SetEssentialDown(bool a_down)
		{
			using func_t = decltype(&Actor::SetEssentialDown);
			static REL::Relocation<func_t> func{ REL::RelocationID(513258, 2230033) };  // VR: tested
			return func(this, a_down);
		}

		/**
		 * Has the actor's mover turn its look to a point at a_rate, as the overload that takes a heading.
		 */
		void SetLookAtTarget(const NiPoint3& a_point, float a_rate, float a_unk3, float a_unk4)
		{
			using func_t = void (*)(Actor*, const NiPoint3&, float, float, float);
			static REL::Relocation<func_t> func{ REL::RelocationID(164535, 2230283) };  // VR: verified
			return func(this, a_point, a_rate, a_unk3, a_unk4);
		}

		/**
		 * The target of the actor's look; without one it returns false and leaves a_point alone.
		 */
		[[nodiscard]] bool GetLookAtTarget(NiPoint3& a_point)
		{
			using func_t = decltype(&Actor::GetLookAtTarget);
			static REL::Relocation<func_t> func{ REL::RelocationID(1201082, 2230288) };  // VR: tested
			return func(this, a_point);
		}

		/**
		 * Whether the actor talks to the player: what its ExtraCanTalkToPlayer says, else its race.
		 */
		[[nodiscard]] bool CanTalk()
		{
			using func_t = decltype(&Actor::CanTalk);
			static REL::Relocation<func_t> func{ REL::RelocationID(246421, 2229888) };  // VR: tested
			return func(this);
		}

		/**
		 * Runs the action a default object names on the actor, as the overload that takes the action.
		 */
		bool PerformAction(DEFAULT_OBJECT a_action, TESObjectREFR* a_target)
		{
			using func_t = bool (*)(Actor*, DEFAULT_OBJECT, TESObjectREFR*);
			static REL::Relocation<func_t> func{ REL::RelocationID(445541, 2231176) };  // VR: checked
			return func(this, a_action, a_target);
		}

		/**
		 * The bounty of a crime against a_faction, null for the actor's own crime faction; a_value is what was stolen.
		 */
		[[nodiscard]] std::uint32_t CalculateCrimeGold(PackageNS::CRIME_TYPE a_crime, TESFaction* a_faction, std::uint32_t a_value)
		{
			using func_t = decltype(&Actor::CalculateCrimeGold);
			static REL::Relocation<func_t> func{ REL::RelocationID(147024, 2230104) };  // VR: tested
			return func(this, a_crime, a_faction, a_value);
		}

		/**
		 * Applies the body morphs' bone scales to the skin under a_root. A null a_root takes the actor's own 3D, a null
		 * a_scales the actor's own scales.
		 */
		void ScaleSkinBones(NiAVObject* a_root, const BSTHashMap<BSFixedString, NiPoint3>* a_scales)
		{
			using func_t = decltype(&Actor::ScaleSkinBones);
			static REL::Relocation<func_t> func{ REL::RelocationID(574183, 2230242) };  // VR: checked
			return func(this, a_root, a_scales);
		}

		/**
		 * The light on the actor on the scale detection uses; 0 without an AI process.
		 */
		[[nodiscard]] float CalculateNormalizedLightLevel()
		{
			using func_t = decltype(&Actor::CalculateNormalizedLightLevel);
			static REL::Relocation<func_t> func{ REL::RelocationID(1463827, 2230217) };  // VR: tested
			return func(this);
		}

		/**
		 * Whether the actor would attack a_target on sight. a_targetInCombat takes the target as in combat with the actor (1) or
		 * not (0); -1 finds out and keeps the answer for the frame. False for itself, the dead and actors no one may fight.
		 */
		[[nodiscard]] bool GetShouldAttackActor(Actor* a_target, std::int8_t a_targetInCombat = -1)
		{
			using func_t = decltype(&Actor::GetShouldAttackActor);
			static REL::Relocation<func_t> func{ REL::RelocationID(35540, 2229965) };  // VR: tested
			return func(this, a_target, a_targetInCombat);
		}

		/**
		 * Whether the actor would join a_other's fight: its assistance and how it stands to a_other.
		 */
		[[nodiscard]] bool GetShouldHelp(Actor* a_other)
		{
			using func_t = decltype(&Actor::GetShouldHelp);
			static REL::Relocation<func_t> func{ REL::RelocationID(139735, 2229967) };  // VR: tested
			return func(this, a_other);
		}

		/**
		 * Whether an attack this actor starts now, with its best attack and its weapon, would kill a_victim. False for a dead
		 * one or one it can't kill. For the player in VATS it is what the queued shot at a_victim was worked out to do.
		 */
		[[nodiscard]] bool ShouldAttackKillActor(Actor* a_victim)
		{
			using func_t = decltype(&Actor::ShouldAttackKillActor);
			static REL::Relocation<func_t> func{ REL::RelocationID(885769, 2231076) };  // VR: tested
			return func(this, a_victim);
		}

		/**
		 * GetFactionFightReaction worked out again. With a_factionsOnly the player's crimes don't count.
		 */
		[[nodiscard]] FIGHT_REACTION CalculateFactionFightReaction(Actor* a_other, bool a_factionsOnly)
		{
			using func_t = decltype(&Actor::CalculateFactionFightReaction);
			static REL::Relocation<func_t> func{ REL::RelocationID(339469, 2230091) };  // VR: tested
			return func(this, a_other, a_factionsOnly);
		}

		/**
		 * Copies the fight's state to the actor: currentCombatTarget from the combat controller's target, and niFlags' bit 0x4000
		 * by whether that controller searches. Out of combat it clears both. It leaves the combat style alone.
		 */
		void UpdateCombatData()
		{
			using func_t = decltype(&Actor::UpdateCombatData);
			static REL::Relocation<func_t> func{ REL::RelocationID(1219317, 2229666) };  // VR: tested
			return func(this);
		}

		/**
		 * Whether the actor could walk now: not dead or down, not held by its movement controller or life state, and neither in
		 * furniture nor on a flying mount.
		 */
		[[nodiscard]] bool IsMobile()
		{
			using func_t = decltype(&Actor::IsMobile);
			static REL::Relocation<func_t> func{ REL::RelocationID(292085, 2229900) };  // VR: tested
			return func(this);
		}

		/**
		 * Whether the actor rides a mount as its passenger, not as the rider.
		 */
		[[nodiscard]] bool IsPassengerOnMount()
		{
			using func_t = decltype(&Actor::IsPassengerOnMount);
			static REL::Relocation<func_t> func{ REL::RelocationID(946278, 2231245) };  // VR: tested
			return func(this);
		}

		/**
		 * How closely the game runs the actor: 0 high, 1 middle-high, 2 middle-low, 3 low, -1 without a process.
		 */
		[[nodiscard]] std::int32_t GetProcessLevel() const
		{
			using func_t = decltype(&Actor::GetProcessLevel);
			static REL::Relocation<func_t> func{ REL::RelocationID(798055, 2230417) };  // VR: verified
			return func(this);
		}

		/**
		 * Has the actor go to a_state through that state's action (raise, lower, sight...), or by its graph's variables; false when
		 * it is in it already or the action was refused.
		 */
		bool ChangeGunState(GUN_STATE a_state)
		{
			using func_t = decltype(&Actor::ChangeGunState);
			static REL::Relocation<func_t> func{ REL::RelocationID(777817, 2231179) };  // VR: tested
			return func(this, a_state);
		}

		/**
		 * The AI half of the actor's update for a_delta seconds: voice timer, process, movement. ProcessLists runs it, on the job
		 * threads for most actors. Nothing for a disabled actor or one whose processing is off (SetProcessMe).
		 */
		void Process(float a_delta)
		{
			using func_t = decltype(&Actor::Process);
			static REL::Relocation<func_t> func{ REL::RelocationID(1176621, 2229750) };  // VR: checked
			return func(this, a_delta);
		}

		/**
		 * Moves an actor with no 3D along its path for a_delta seconds, and queues its movement messages.
		 */
		void UpdateLowMovement(float a_delta)
		{
			using func_t = decltype(&Actor::UpdateLowMovement);
			static REL::Relocation<func_t> func{ REL::RelocationID(404578, 2229754) };  // VR: checked
			return func(this, a_delta);
		}

		/**
		 * Has every high-process actor and the player stop looking at this one, and drops it as the player's auto-aim target. Its
		 * Predestroy runs it.
		 */
		void CleanUpOtherMobileObjects()
		{
			using func_t = decltype(&Actor::CleanUpOtherMobileObjects);
			static REL::Relocation<func_t> func{ REL::RelocationID(1367388, 2229994) };  // VR: tested
			return func(this);
		}

		/**
		 * What a queued Reset3D runs in the end: a_reloadAll takes every part off the biped first, the flags are RESET_3D_FLAGS bits.
		 * The engine calls it from its task queue; nothing without a process and 3D. The flags of 0x17 are always added, unless
		 * excluded.
		 */
		void DoReset3D(bool a_reloadAll, std::uint32_t a_additionalFlags, std::uint32_t a_excludeFlags)
		{
			using func_t = decltype(&Actor::DoReset3D);
			static REL::Relocation<func_t> func{ REL::RelocationID(1063535, 2230341) };  // VR: verified
			return func(this, a_reloadAll, a_additionalFlags, a_excludeFlags);
		}

		/**
		 * Puts the actor straight into the pose and place of the furniture it occupies, without the entry animation, as after a load
		 * or a rest. 1 when it is placed, an NPC through the task queue; 2 when the furniture has no 3D yet; 0 when it can't be: an
		 * actor of middle-low or low process, or without furniture.
		 */
		std::int32_t InitializeChairBedQuickPosition()
		{
			using func_t = decltype(&Actor::InitializeChairBedQuickPosition);
			static REL::Relocation<func_t> func{ REL::RelocationID(916591, 2229727) };  // VR: tested
			return func(this);
		}

		/**
		 * Gives a_crime the faction that tracks it: the one it has, else that of this actor, its victim, else of its owner. Only a
		 * crime of the player's gets a bounty with that faction, and the HUD message.
		 */
		void AddCrimeTrackingFactionCrimeGold(Crime* a_crime)
		{
			using func_t = decltype(&Actor::AddCrimeTrackingFactionCrimeGold);
			static REL::Relocation<func_t> func{ REL::RelocationID(893081, 2230103) };  // VR: tested
			return func(this, a_crime);
		}

		/**
		 * Has the actor open a dialogue with the player: its dialogue target set, a_topicInfo's line queued when given, its package
		 * evaluated again. a_force skips the checks whether it may greet now. Whether it does.
		 */
		bool StartGreetingPlayer(TESTopicInfo* a_topicInfo, bool a_force)
		{
			using func_t = decltype(&Actor::StartGreetingPlayer);
			static REL::Relocation<func_t> func{ REL::RelocationID(993108, 2229774) };  // VR: tested
			return func(this, a_topicInfo, a_force);
		}

		/**
		 * Whether the actor may be warped to where it couldn't walk in a dialogue; its movement controller keeps it.
		 */
		void SetAllowWarpOnFailureInDialogue(bool a_allow)
		{
			using func_t = decltype(&Actor::SetAllowWarpOnFailureInDialogue);
			static REL::Relocation<func_t> func{ REL::RelocationID(1060257, 2230317) };  // VR: tested
			return func(this, a_allow);
		}

		/**
		 * Updates the actor's 3D now when an update of it was put off (boolBits' first bit), and clears that; whether it did.
		 */
		bool UpdateQueuedScenegraph()
		{
			using func_t = decltype(&Actor::UpdateQueuedScenegraph);
			static REL::Relocation<func_t> func{ REL::RelocationID(1256380, 2229778) };  // VR: tested
			return func(this);
		}

		/**
		 * Decides by the part's data, the weapon and chance whether a hit cuts a limb off (a_dismember) or blows it up (a_explode).
		 * Both are read too: true on entry asks for it, and either is cleared for a limb that is gone. a_bloodyMess (the perk Bloody Mess)
		 * takes other chances.
		 */
		static void CheckLimbExplodeOrDismember(Actor* a_actor, BGSBodyPart* a_part, HitData& a_hit, BGSObjectInstance& a_weapon, bool a_bloodyMess, bool& a_dismember, bool& a_explode)
		{
			using func_t = decltype(&Actor::CheckLimbExplodeOrDismember);
			static REL::Relocation<func_t> func{ REL::RelocationID(568068, 2230574) };  // VR: verified
			return func(a_actor, a_part, a_hit, a_weapon, a_bloodyMess, a_dismember, a_explode);
		}

		/**
		 * Whether a_actor joins a_other's fight now: GetShouldHelp, and what the game checks around it (an alarm, a combat group
		 * that wants help, how long ago a_other died). Hook it to keep an actor out of a fight.
		 */
		[[nodiscard]] static bool CheckShouldHelp(Actor* a_actor, Actor* a_other)
		{
			using func_t = decltype(&Actor::CheckShouldHelp);
			static REL::Relocation<func_t> func{ REL::RelocationID(435500, 2232218) };  // VR: checked
			return func(a_actor, a_other);
		}

		/**
		 * Puts the death items in the actor's inventory: the actor base's leveled list and those of the quest aliases that hold him.
		 * A second call adds them again.
		 */
		void AddDeathItems()
		{
			using func_t = decltype(&Actor::AddDeathItems);
			static REL::Relocation<func_t> func{ REL::RelocationID(708753, 2229588) };  // VR: tested
			return func(this);
		}

		/**
		 * The sex whose animations the actor plays: the base's opposite sex animations flag turns GetSex round, and a race without
		 * a behavior of its own for women uses the male one.
		 */
		[[nodiscard]] SEX GetAnimationSex()
		{
			using func_t = decltype(&Actor::GetAnimationSex);
			static REL::Relocation<func_t> func{ REL::RelocationID(511244, 2229675) };  // VR: tested
			return func(this);
		}

		/**
		 * The attacks the actor can make: the race's of the power armor he wears, else his base's.
		 */
		[[nodiscard]] NiPointer<BGSAttackDataMap>* GetAttackDataMap()
		{
			using func_t = decltype(&Actor::GetAttackDataMap);
			static REL::Relocation<func_t> func{ REL::RelocationID(972778, 2231087) };  // VR: tested
			return func(this);
		}

		/**
		 * The impact material of a limb: its body part's, while it is crippled, from the data of the player's power armor, the race or
		 * the game's default; else, and for kNone, the race's own blood material.
		 */
		[[nodiscard]] BGSMaterialType* GetBloodImpactMaterial(BGSBodyPartDefs::LIMB_ENUM a_limb)
		{
			using func_t = decltype(&Actor::GetBloodImpactMaterial);
			static REL::Relocation<func_t> func{ REL::RelocationID(1088881, 2229599) };  // VR: tested
			return func(this, a_limb);
		}

		/**
		 * Whether the player can give the actor orders now: a commandable teammate who doesn't fight the player. One in a chair or
		 * a bed can't without a_ignoreSitSleep.
		 */
		[[nodiscard]] bool GetCanDoFavor(bool a_ignoreSitSleep)
		{
			using func_t = decltype(&Actor::GetCanDoFavor);
			static REL::Relocation<func_t> func{ REL::RelocationID(46113, 2230148) };  // VR: tested
			return func(this, a_ignoreSitSleep);
		}

		/**
		 * The target of the package the actor runs.
		 */
		[[nodiscard]] ObjectRefHandle GetCurrentPackageTarget()
		{
			using func_t = decltype(&Actor::GetCurrentPackageTarget);
			static REL::Relocation<func_t> func{ REL::RelocationID(279452, 2229800) };  // VR: tested
			return func(this);
		}

		/**
		 * What the actor uses: the furniture he is in, else his mount.
		 */
		[[nodiscard]] ObjectRefHandle GetInteractionHandle()
		{
			using func_t = decltype(&Actor::GetInteractionHandle);
			static REL::Relocation<func_t> func{ REL::RelocationID(562746, 2231240) };  // VR: tested
			return func(this);
		}

		/**
		 * Whether the actor lets a crime of a_criminal's pass, by his and the victim's factions. Hook it to change who reports what.
		 */
		[[nodiscard]] bool GetIgnoreCrime(PackageNS::CRIME_TYPE a_crime, Actor* a_criminal, TESObjectREFR* a_victim, std::uint32_t a_value)
		{
			using func_t = decltype(&Actor::GetIgnoreCrime);
			static REL::Relocation<func_t> func{ REL::RelocationID(1448516, 2229699) };  // VR: tested
			return func(this, a_crime, a_criminal, a_victim, a_value);
		}

		/**
		 * Whether a hit makes the actor bleed: false for ghosts, for a base or race without blood and with blood turned off.
		 */
		[[nodiscard]] bool HasBlood()
		{
			using func_t = decltype(&Actor::HasBlood);
			static REL::Relocation<func_t> func{ REL::RelocationID(318503, 2229596) };  // VR: tested
			return func(this);
		}

		/**
		 * Has the actor say a breath line of a_subtype. Nothing while he is in a player dialogue, or talks, but for a_whileTalking.
		 */
		void HeavyBreath(DIALOGUE_SUBTYPE a_subtype, bool a_whileTalking)
		{
			using func_t = decltype(&Actor::HeavyBreath);
			static REL::Relocation<func_t> func{ REL::RelocationID(1528256, 2229978) };  // VR: tested
			return func(this, a_subtype, a_whileTalking);
		}

		/**
		 * Whether a_rider rides this actor.
		 */
		[[nodiscard]] bool IsBeingRiddenBy(Actor* a_rider)
		{
			using func_t = decltype(&Actor::IsBeingRiddenBy);
			static REL::Relocation<func_t> func{ REL::RelocationID(1233399, 2230350) };  // VR: verified
			return func(this, a_rider);
		}

		/**
		 * Whether the actor can't die until EndDeferredKill (AIProcess::IsDeferredKill).
		 */
		[[nodiscard]] bool IsDeferredKill()
		{
			using func_t = decltype(&Actor::IsDeferredKill);
			static REL::Relocation<func_t> func{ REL::RelocationID(1529829, 2231157) };  // VR: tested
			return func(this);
		}

		/**
		 * What shows of a crippled limb: the body part's art object, explosion and impact on the actor's 3D. The condition is left
		 * alone.
		 */
		void OnCrippleLimb(BGSBodyPart* a_part)
		{
			using func_t = decltype(&Actor::OnCrippleLimb);
			static REL::Relocation<func_t> func{ REL::RelocationID(204903, 2230438) };  // VR: tested
			return func(this, a_part);
		}

		/**
		 * Whether the actor has a line of sight to a_target, whichever way he looks. Answers from the last check and asks for a new
		 * one when a_priority wants it. False too without a check, or with one that is too old for a_priority.
		 */
		bool Request360LOS(Actor* a_target, DETECTION_PRIORITY a_priority)
		{
			using func_t = decltype(&Actor::Request360LOS);
			static REL::Relocation<func_t> func{ REL::RelocationID(425371, 2230188) };  // VR: checked
			return func(this, a_target, a_priority);
		}

		/**
		 * Sets every actor value the game works out from others back to its formula's result.
		 */
		void ResetDerivedActorValues()
		{
			using func_t = decltype(&Actor::ResetDerivedActorValues);
			static REL::Relocation<func_t> func{ REL::RelocationID(1443411, 2231022) };  // VR: tested
			return func(this);
		}

		/**
		 * The crime of taking what is a_owner's: a_count of a_object from a_ref. a_value is what a
		 * reference taken without an a_object is worth. The player's crimeCounts[0] goes up by a_count when a_owner is a faction or a
		 * unique NPC.
		 */
		void StealAlarm(TESObjectREFR* a_ref, BGSObjectInstance* a_object, std::int32_t a_count, std::int32_t a_value, TESForm* a_owner, bool a_allowWarning)
		{
			using func_t = decltype(&Actor::StealAlarm);
			static REL::Relocation<func_t> func{ REL::RelocationID(552041, 2229830) };  // VR: tested
			return func(this, a_ref, a_object, a_count, a_value, a_owner, a_allowWarning);
		}

		/**
		 * Marks the actor as a guard when he is in the guards' faction (DEFAULT_OBJECT::kGuardFaction) and has a crime faction. Never
		 * takes the mark back.
		 */
		void CalculateGuard()
		{
			using func_t = decltype(&Actor::CalculateGuard);
			static REL::Relocation<func_t> func{ REL::RelocationID(308444, 2230365) };  // VR: tested
			return func(this);
		}

		/**
		 * Whether the player can start to talk to the actor now. False while he dies, for a base that can't be activated, and in a
		 * scene that doesn't let the player in, which a HUD message then says.
		 */
		[[nodiscard]] bool CanTalkToPlayerNow()
		{
			using func_t = decltype(&Actor::CanTalkToPlayerNow);
			static REL::Relocation<func_t> func{ REL::VariantID(611087, 2229990, 0xDE6CD0) };  // VR: tested
			return func(this);
		}

		/**
		 * Whether the actor's animation graph lets a hand cast now. Always true for an instant source; false for every one while
		 * casting is disabled.
		 */
		[[nodiscard]] bool CanCast(MagicSystem::CastingSource a_source)
		{
			using func_t = decltype(&Actor::CanCast);
			static REL::Relocation<func_t> func{ REL::RelocationID(1388635, 2231135) };  // VR: tested
			return func(this, a_source);
		}

		/**
		 * The package the actor should run now: a quest alias's or scene's, the first of his list whose conditions hold, or his
		 * default list's.
		 */
		[[nodiscard]] TESPackage* ChooseCurrentPackage()
		{
			using func_t = decltype(&Actor::ChooseCurrentPackage);
			static REL::Relocation<func_t> func{ REL::VariantID(1307309, 2229562, 0xDBF170) };  // VR: tested
			return func(this);
		}

		/**
		 * What the actor does about a hit of a_attacker, as DoHitMe asks for each: a friend's hit is counted, else he calls the alarm
		 * and goes to combat. It takes no health. a_effect is a spell's, null for a weapon's hit.
		 */
		void ReactToAttack(Actor* a_attacker, const BGSObjectInstance& a_weapon, EffectItem* a_effect)
		{
			using func_t = decltype(&Actor::ReactToAttack);
			static REL::Relocation<func_t> func{ REL::VariantID(577395, 2231180, 0xE563E0) };  // VR: checked
			return func(this, a_attacker, a_weapon, a_effect);
		}

		/**
		 * What the animation event weaponDraw does: shows the weapon's 3D in the hand, the player's shield too, and tells the camera.
		 */
		void OnWeaponDrawn()
		{
			using func_t = decltype(&Actor::OnWeaponDrawn);
			static REL::Relocation<func_t> func{ REL::VariantID(222070, 2229545, 0xDBE590) };  // VR: tested
			return func(this);
		}

		/**
		 * Puts blood of a_target on the actor's weapon after a hit of a_damage, for a weapon and a race that take it.
		 */
		void AddWeaponBlood(float a_damage, HitData& a_hit, Actor* a_target)
		{
			using func_t = decltype(&Actor::AddWeaponBlood);
			static REL::Relocation<func_t> func{ REL::VariantID(1465002, 2230118, 0xDF6B10) };  // VR: checked
			return func(this, a_damage, a_hit, a_target);
		}

		/**
		 * The texture set of the blood decal a hit on a limb leaves with those impacts; null when the race has none.
		 */
		[[nodiscard]] BGSTextureSet* GetBloodDecalTexture(BGSImpactDataSet* a_impacts, BGSBodyPartDefs::LIMB_ENUM a_limb)
		{
			using func_t = decltype(&Actor::GetBloodDecalTexture);
			static REL::Relocation<func_t> func{ REL::VariantID(225357, 2229597, 0xDC1ED0) };  // VR: checked
			return func(this, a_impacts, a_limb);
		}

		/**
		 * The model of the blood a hit on a limb sprays with those impacts; null when the race has none.
		 */
		[[nodiscard]] const char* GetBloodSprayModel(BGSImpactDataSet* a_impacts, BGSBodyPartDefs::LIMB_ENUM a_limb)
		{
			using func_t = decltype(&Actor::GetBloodSprayModel);
			static REL::Relocation<func_t> func{ REL::VariantID(1009286, 2229598, 0xDC1F60) };  // VR: checked
			return func(this, a_impacts, a_limb);
		}

		/**
		 * Whether the behavior graph's iSyncSprintState is above 0: it has been told to sprint, and bIsSprinting follows.
		 */
		[[nodiscard]] bool GetWantSprinting()
		{
			using func_t = decltype(&Actor::GetWantSprinting);
			static REL::Relocation<func_t> func{ REL::RelocationID(680559, 2230402) };  // VR: tested
			return func(this);
		}

		/**
		 * The behavior graph's own bIsSprinting, which lags behind the actor's state.
		 */
		[[nodiscard]] bool GetGraphSprinting()
		{
			using func_t = decltype(&Actor::GetGraphSprinting);
			static REL::Relocation<func_t> func{ REL::RelocationID(1516567, 2230409) };  // VR: tested
			return func(this);
		}

		/**
		 * Has a listener told of what this actor detects of a target. False when the actor has no process or can't know the target.
		 */
		bool AddDetectionListener(Actor* a_target, DetectionListener* a_listener, DETECTION_PRIORITY a_priority)
		{
			using func_t = decltype(&Actor::AddDetectionListener);
			static REL::Relocation<func_t> func{ REL::RelocationID(439077, 2230185) };  // VR: tested
			return func(this, a_target, a_listener, a_priority);
		}

		/**
		 * How far the group of an actor's followers reaches behind it: the movement radius of each, with a_spacing
		 * between them. Followers whose path failed don't count.
		 */
		[[nodiscard]] float ComputeOffsetForFollowers(BSScrapArray<Actor*>& a_followers, float a_spacing)
		{
			using func_t = decltype(&Actor::ComputeOffsetForFollowers);
			static REL::Relocation<func_t> func{ REL::RelocationID(250854, 2229843) };  // VR: checked
			return func(this, a_followers, a_spacing);
		}

		/**
		 * Ends the actor's permanent effects (abilities, diseases, addictions), by where they come from: the actor base's spells, the
		 * race's, the ability every actor has (a_all: DEFAULT_OBJECT::kEveryActorAbility), the enchantments of what it wears. The
		 * spells added to the actor and its aliases' go in any case. a_force is handed to DispelFromSource, for what it wears.
		 */
		void DispelPermanentMagic(bool a_actorBase, bool a_race, bool a_all, bool a_worn, bool a_force)
		{
			using func_t = decltype(&Actor::DispelPermanentMagic);
			static REL::Relocation<func_t> func{ REL::RelocationID(821197, 2231288) };  // VR: checked
			return func(this, a_actorBase, a_race, a_all, a_worn, a_force);
		}

		/**
		 * The callback of the fatigue actor value (radiation's cut of the action points), which a change of it calls:
		 * takes the action points above the new maximum away, and gives some back by the kFatigueToAP perk entry.
		 */
		static void FatigueModifiedCallback(Actor* a_actor, ActorValueInfo& a_info, float a_oldValue, float a_delta, Actor* a_source)
		{
			using func_t = decltype(&Actor::FatigueModifiedCallback);
			static REL::Relocation<func_t> func{ REL::RelocationID(199183, 2231007) };  // VR: checked
			return func(a_actor, a_info, a_oldValue, a_delta, a_source);
		}

		/**
		 * Collects the attacks the actor has with what it holds, from its animation data. False when there are none.
		 */
		[[nodiscard]] bool GetAttackArray(BSScrapArray<InteractionUtils::InteractionCombatData>& a_attacks)
		{
			using func_t = decltype(&Actor::GetAttackArray);
			static REL::Relocation<func_t> func{ REL::RelocationID(849116, 2231105) };  // VR: checked
			return func(this, a_attacks);
		}

		/**
		 * Starts the package of an actor whose way is blocked by a movement controller: it stands and waits.
		 */
		void InitiateMovementBlockedPackage()
		{
			using func_t = decltype(&Actor::InitiateMovementBlockedPackage);
			static REL::Relocation<func_t> func{ REL::RelocationID(588609, 2229815) };  // VR: tested
			return func(this);
		}

		/**
		 * Starts the package in which the actor warns the player off a thing the actor owns.
		 */
		void InitiateStealWarning(TESForm* a_form)
		{
			using func_t = decltype(&Actor::InitiateStealWarning);
			static REL::Relocation<func_t> func{ REL::RelocationID(1370461, 2229987) };  // VR: checked
			return func(this, a_form);
		}

		/**
		 * Makes a use weapon package and starts it: the actor goes to a_location and attacks a_target a number of
		 * times. a_targetLocation, the package's second place, may be null.
		 */
		void InitiateUseWeaponPackage(TESBoundObject* a_weapon, TESObjectREFR* a_location, TESObjectREFR* a_target, std::int32_t a_attackCount, TESObjectREFR* a_targetLocation, bool a_crouch, bool a_holdFire, bool a_alwaysHit, bool a_noDamage)
		{
			using func_t = decltype(&Actor::InitiateUseWeaponPackage);
			static REL::Relocation<func_t> func{ REL::RelocationID(169672, 2229808) };  // VR: checked
			return func(this, a_weapon, a_location, a_target, a_attackCount, a_targetLocation, a_crouch, a_holdFire, a_alwaysHit, a_noDamage);
		}

		/**
		 * Scales a movement type's speeds to the actor's state now: animation, perks, the drawn weapon's weight,
		 * scale, speed multiplier, crippled legs. The two versions of the code are far apart: 1.10.984 has the callees
		 * inlined.
		 */
		void ModifyMovementTypeBasedOnCurrentState(Movement::TypeData& a_type)
		{
			using func_t = decltype(&Actor::ModifyMovementTypeBasedOnCurrentState);
			static REL::Relocation<func_t> func{ REL::RelocationID(1149924, 2230530) };  // VR: tested
			return func(this, a_type);
		}

		/**
		 * Raises the actor to high process: 3D, animation graph, the process' own data. The engine calls it on its own
		 * from the distance to the player.
		 */
		[[nodiscard]] bool MovetoHigh()
		{
			using func_t = decltype(&Actor::MovetoHigh);
			static REL::Relocation<func_t> func{ REL::RelocationID(1222916, 2230041) };  // VR: tested
			return func(this);
		}

		/**
		 * Hurts the piece of power armor a hit on an outer limb has met, or the outer limb's own value when no body
		 * part lies below it.
		 */
		static void DamageExternalLimb(Actor& a_actor, const HitData& a_hit, BGSBodyPart& a_part)
		{
			using func_t = decltype(&Actor::DamageExternalLimb);
			static REL::Relocation<func_t> func{ REL::VariantID(1031548, 2219520, 0x9C35E0) };  // VR: checked
			return func(a_actor, a_hit, a_part);
		}

		/**
		 * Whether the actor's body has almost stopped, the head and the first body of its 3D both. True without 3D.
		 */
		[[nodiscard]] bool IsRagdollAtRest()
		{
			using func_t = decltype(&Actor::IsRagdollAtRest);
			static REL::Relocation<func_t> func{ REL::VariantID(1553593, 2230116, 0xDF5570) };  // VR: tested
			return func(this);
		}

		/**
		 * Whether the actor's animation graph blocks: its bool variable of that name.
		 */
		[[nodiscard]] bool IsBlocking()
		{
			using func_t = decltype(&Actor::IsBlocking);
			static REL::Relocation<func_t> func{ REL::VariantID(652826, 2230405, 0xE09400) };  // VR: tested
			return func(this);
		}

		/**
		 * Gives the animation graph the direction a hit came from, as the actor sees it; a_source may be null.
		 */
		void SetHitDirection(TESObjectREFR* a_source)
		{
			using func_t = decltype(&Actor::SetHitDirection);
			static REL::Relocation<func_t> func{ REL::VariantID(1374848, 2231138, 0xE52260) };  // VR: tested
			return func(this, a_source);
		}

		/**
		 * An actor that belongs to a faction, out of all unique NPCs. Null without one in the game.
		 */
		[[nodiscard]] static Actor* FindActorOwner(TESFaction* a_faction)
		{
			using func_t = decltype(&Actor::FindActorOwner);
			static REL::Relocation<func_t> func{ REL::RelocationID(1336304, 2229577) };  // VR: tested
			return func(a_faction);
		}

		/**
		 * The actor's radius in game units: the cached one, worked out when there is none.
		 */
		[[nodiscard]] float GetRadius() const
		{
			using func_t = decltype(&Actor::GetRadius);
			static REL::Relocation<func_t> func{ REL::RelocationID(1577932, 2229845) };  // VR: tested
			return func(this);
		}

		/**
		 * The actor's height in game units: the height of its bound times its scale, or that of its ragdoll while it is one.
		 * An actor in high process keeps the first answer (HighProcessData::cachedActorHeight): a later change of its scale or bound doesn't show.
		 */
		[[nodiscard]] float GetHeight() const
		{
			using func_t = decltype(&Actor::GetHeight);
			static REL::Relocation<func_t> func{ REL::RelocationID(61215, 2229853) };  // VR: tested
			return func(this);
		}

		/**
		 * The actor this one rides, and whether there is one.
		 */
		bool GetMount(NiPointer<Actor>& a_mount) const
		{
			using func_t = decltype(&Actor::GetMount);
			static REL::Relocation<func_t> func{ REL::RelocationID(206538, 2231232) };  // VR: checked
			return func(this, a_mount);
		}

		/**
		 * The actor that rides this one, and whether there is one.
		 */
		bool GetRider(NiPointer<Actor>& a_rider) const
		{
			using func_t = decltype(&Actor::GetRider);
			static REL::Relocation<func_t> func{ REL::RelocationID(1335877, 2231233) };  // VR: checked
			return func(this, a_rider);
		}

		/**
		 * Whether the actor flees, from a fight or by its package.
		 */
		[[nodiscard]] bool IsFleeing()
		{
			using func_t = decltype(&Actor::IsFleeing);
			static REL::Relocation<func_t> func{ REL::RelocationID(1361361, 2230011) };  // VR: tested
			return func(this);
		}

		/**
		 * Whether the actor follows a_target, by its running package or as its follow target. The name is ours: IsFollowing without an
		 * argument is another function.
		 */
		[[nodiscard]] bool IsFollowingActor(Actor* a_target)
		{
			using func_t = decltype(&Actor::IsFollowingActor);
			static REL::Relocation<func_t> func{ REL::RelocationID(114952, 2230141) };  // VR: tested
			return func(this, a_target);
		}

		/**
		 * Whether the item of an equip index is in an attack (its attack state isn't none). Index -1 asks for any item.
		 */
		[[nodiscard]] bool IsAttacking(BGSEquipIndex a_equipIndex) const
		{
			using func_t = decltype(&Actor::IsAttacking);
			static REL::Relocation<func_t> func{ REL::RelocationID(61843, 2231117) };  // VR: tested
			return func(this, a_equipIndex);
		}

		/**
		 * The same for the attack states of a bow or a gun only.
		 */
		[[nodiscard]] bool IsRangedAttacking(BGSEquipIndex a_equipIndex) const
		{
			using func_t = decltype(&Actor::IsRangedAttacking);
			static REL::Relocation<func_t> func{ REL::RelocationID(472963, 2231124) };  // VR: tested
			return func(this, a_equipIndex);
		}

		/**
		 * Whether the actor could start a melee attack now: controls enabled, not knocked down, the weapon sheathed or drawn and not between
		 * the two, and no attack about to start.
		 */
		[[nodiscard]] bool CanMeleeAttack() const
		{
			using func_t = decltype(&Actor::CanMeleeAttack);
			static REL::Relocation<func_t> func{ REL::RelocationID(179802, 2231130) };  // VR: tested
			return func(this);
		}

		/**
		 * Whether a limb is crippled: its condition is 0 or less and the actor doesn't ignore crippled limbs. The name is ours: IsCrippled
		 * without an argument asks for any limb.
		 */
		[[nodiscard]] bool IsLimbCrippled(const ActorValueInfo* a_condition) const
		{
			using func_t = decltype(&Actor::IsLimbCrippled);
			static REL::Relocation<func_t> func{ REL::RelocationID(1051996, 2230999) };  // VR: tested
			return func(this, a_condition);
		}

		/**
		 * Whom the actor's AI deals with: the target of its package, or currentCombatTarget while an interrupt runs or it flees.
		 */
		[[nodiscard]] ActorHandle GetCurrentTarget()
		{
			using func_t = decltype(&Actor::GetCurrentTarget);
			static REL::Relocation<func_t> func{ REL::RelocationID(1170742, 2229798) };  // VR: tested
			return func(this);
		}

		/**
		 * Adds up the weight of what the actor has equipped, and keeps it in equippedWeight.
		 */
		float CalcEquippedWeight()
		{
			using func_t = decltype(&Actor::CalcEquippedWeight);
			static REL::Relocation<func_t> func{ REL::RelocationID(1561549, 2230533) };  // VR: tested
			return func(this);
		}

		/**
		 * Equips the ammunition of the weapon in an equip index, the stack in the best condition. Returns whether it is equipped, also
		 * when it was already.
		 */
		bool EquipAmmo(BGSEquipIndex a_equipIndex)
		{
			using func_t = decltype(&Actor::EquipAmmo);
			static REL::Relocation<func_t> func{ REL::RelocationID(318597, 2231063) };  // VR: tested
			return func(this, a_equipIndex);
		}

		/**
		 * Whether the actor is in the faction of the combatants, from its cached values when they hold.
		 */
		[[nodiscard]] bool IsInCombatantFaction() const
		{
			using func_t = decltype(&Actor::IsInCombatantFaction);
			static REL::Relocation<func_t> func{ REL::RelocationID(1088986, 2231064) };  // VR: tested
			return func(this);
		}

		/**
		 * Whether the actor has the keyword of an NPC (not of a creature), from its cached values when they hold.
		 */
		[[nodiscard]] bool IsNPC()
		{
			using func_t = decltype(&Actor::IsNPC);
			static REL::Relocation<func_t> func{ REL::RelocationID(1120134, 2230361) };  // VR: tested
			return func(this);
		}

		/**
		 * Equips the best weapon the actor carries (GetBestWeapon), unless it has it equipped.
		 */
		void EquipBestWeapon()
		{
			using func_t = decltype(&Actor::EquipBestWeapon);
			static REL::Relocation<func_t> func{ REL::RelocationID(1446746, 2229943) };  // VR: tested
			return func(this);
		}

		/**
		 * Whether the actor's extra data has the refraction of a stealth effect.
		 */
		[[nodiscard]] bool IsRefractive()
		{
			using func_t = decltype(&Actor::IsRefractive);
			static REL::Relocation<func_t> func{ REL::RelocationID(660780, 2231259) };  // VR: tested
			return func(this);
		}

		/**
		 * The damage a second the actor does to a_target with what it has equipped, or unarmed. In a fight at least that of the best
		 * weapon of its combat inventory. No target counts no armor.
		 */
		[[nodiscard]] float CalculateDamagePerSecond(Actor* a_target)
		{
			using func_t = decltype(&Actor::CalculateDamagePerSecond);
			static REL::Relocation<func_t> func{ REL::RelocationID(1459119, 2231073) };  // VR: checked
			return func(this, a_target);
		}

		/**
		 * Where the actor aims against where its body points, in radians. False for an actor without a behavior graph that says so.
		 */
		bool GetCurrentAimAngles(float& a_heading, float& a_looking) const
		{
			using func_t = decltype(&Actor::GetCurrentAimAngles);
			static REL::Relocation<func_t> func{ REL::RelocationID(955231, 2230375) };  // VR: tested
			return func(this, a_heading, a_looking);
		}

		/**
		 * How far a melee attack with a_weapon reaches in game units, the actor's scale counted. Without an object it is the unarmed weapon's.
		 */
		[[nodiscard]] float GetAttackReach(const BGSObjectInstanceT<TESObjectWEAP>& a_weapon) const
		{
			using func_t = decltype(&Actor::GetAttackReach);
			static REL::Relocation<func_t> func{ REL::RelocationID(645871, 2231055) };  // VR: tested
			return func(this, a_weapon);
		}

		/**
		 * Gives the actor a spell's effects: an ability, an addiction or a disease is added to its spells, any other is cast on it at once.
		 * a_caster and a_source aren't read.
		 */
		void ApplySpell(SpellItem* a_spell, Actor* a_caster, TESBoundObject* a_source)
		{
			using func_t = decltype(&Actor::ApplySpell);
			static REL::Relocation<func_t> func{ REL::RelocationID(722232, 2231300) };  // VR: tested
			return func(this, a_spell, a_caster, a_source);
		}

		/**
		 * Fills the array with the actor's followers and theirs, without those that have no process. The followers of an actor told to wait
		 * are left out, not the actor itself. True when the array holds anyone.
		 */
		bool CollectFollowers(BSScrapArray<Actor*>& a_followers)
		{
			using func_t = decltype(&Actor::CollectFollowers);
			static REL::Relocation<func_t> func{ REL::RelocationID(25621, 2229841) };  // VR: tested
			return func(this, a_followers);
		}

		/**
		 * Makes an actor whose level goes by the player's work out again what depends on it. Nothing happens for the player.
		 */
		void HandleUpdatePlayerLevel()
		{
			using func_t = decltype(&Actor::HandleUpdatePlayerLevel);
			static REL::Relocation<func_t> func{ REL::RelocationID(986062, 2230995) };  // VR: tested
			return func(this);
		}

		// members
		NiTFlags<std::uint32_t, Actor>                   niFlags;                      // 2D0
		float                                            updateTargetTimer;            // 2D4
		NiPoint3                                         editorLocCoord;               // 2D8
		NiPoint3                                         editorLocRot;                 // 2E4
		TESForm*                                         editorLocForm;                // 2F0
		BGSLocation*                                     editorLocation;               // 2F8
		AIProcess*                                       currentProcess;               // 300
		ActorMover*                                      actorMover;                   // 308
		BGSKeyword*                                      speakingAnimArchType;         // 310
		BSTSmartPointer<MovementControllerNPC>           movementController;           // 318
		TESPackage*                                      initialPackage;               // 320
		CombatController*                                combatController;             // 328
		TESFaction*                                      vendorFaction;                // 330
		ActorValueStorage                                avStorage;                    // 338
		BGSDialogueBranch*                               exclusiveBranch;              // 370
		REX::EnumSet<ACTOR_CRITICAL_STAGE, std::int32_t> criticalStage;                // 378
		ObjectRefHandle                                  dialogueItemTarget;           // 37C
		ActorHandle                                      currentCombatTarget;          // 380
		ActorHandle                                      myKiller;                     // 384
		float                                            checkMyDeadBodyTimer;         // 388
		float                                            voiceTimer;                   // 38C
		float                                            voiceLengthTotal;             // 390
		float                                            underWaterTimer;              // 394
		std::int32_t                                     thiefCrimeStamp;              // 398
		std::int32_t                                     actionValue;                  // 39C
		float                                            timeronAction;                // 3A0
		AITimeStamp                                      calculateVendorFactionTimer;  // 3A4
		std::uint32_t                                    intimidateBribeDayStamp;      // 3A8
		float                                            equippedWeight;               // 3AC
		BSTSmallArray<SpellItem*>                        addedSpells;                  // 3B0
		ActorMagicCaster*                                magicCasters[4];              // 3C8
		MagicItem*                                       selectedSpell[4];             // 3E8
		CastPowerItem*                                   castPowerItems;               // 408
		TESForm*                                         selectedPower;                // 410
		TESRace*                                         race;                         // 418
		Perks*                                           perks;                        // 420
		BSTSmartPointer<BipedAnim>                       biped;                        // 428
		BSNonReentrantSpinLock                           addingToOrRemovingFromScene;  // 430
		BSReadWriteLock                                  perkArrayLock;                // 434
		REX::EnumSet<BOOL_FLAGS, std::uint32_t>          boolFlags;                    // 43C
		std::uint32_t                                    moreFlags;                    // 440
		Modifiers                                        healthModifiers;              // 444
		Modifiers                                        actionPointsModifiers;        // 450
		Modifiers                                        staminaModifiers;             // 45C
		Modifiers                                        radsModifiers;                // 468
		float                                            lastUpdate;                   // 474
		std::uint32_t                                    lastSeenTime;                 // 478
		float                                            armorRating;                  // 47C
		float                                            armorBaseFactorSum;           // 480
		std::uint32_t                                    visFlags: 4;                  // 484:00
		std::int8_t                                      raceSwitchPending: 1;         // 488:0
		std::int8_t                                      soundCallBackSet;             // 489
		bool                                             trespassing;                  // 48A
		bool                                             unk48B;                       // 48B - 1.10.984 and later: the constructors clear it, nothing reads it. Not set before, nor on VR
	};
	static_assert(sizeof(Actor) == 0x490);
	// f4sevr-port: lock down field offsets confirmed against f4sevr Forms.h.
	// Note: f4sevr names the field at 0x428 `equipData` (typed `ActorEquipData*`); FO4-CommonLib
	// names it `biped` (typed `BSTSmartPointer<BipedAnim>`). Both refer to the same 8-byte field —
	// f4sevr's `ActorEquipData` and FO4-CommonLib's `BipedAnim` describe the same biped/equip slot data.
	static_assert(offsetof(Actor, race) == 0x418);
	static_assert(offsetof(Actor, biped) == 0x428);

	// f4sevr-port: niFlags @ 0x2D0 (FO4-CommonLib-named) is what f4sevr/f4se SDK calls `actorFlags`.
	// The SDK declares only a single named bit on this field (kFlag_Teammate at bit 26) plus the
	// IsPlayerTeammate() accessor. Other bits are unnamed there. We expose the same enum + accessor
	// as a free function-style helper so VR mods previously using F4SEVR::Actor can migrate.
	// Note: distinct from BOOL_FLAGS @ 0x43C — that's a different uint32 (boolFlags) with its own
	// 32 named bits (incl. kDoNotShowOnStealthMeter at bit 26 — same bit number, different field).
	enum ActorFlagBits : std::uint32_t
	{
		kActorFlag_ProcessMe = 1u << 1,     // the AI runs: Actor::SetProcessMe
		kActorFlag_VoicePaused = 1u << 20,  // SetProcessMe paused the dialogue
		kActorFlag_Teammate = 1u << 26,
	};

	[[nodiscard]] inline bool IsPlayerTeammate(const Actor& a_actor) noexcept
	{
		return (a_actor.niFlags.flags & kActorFlag_Teammate) == kActorFlag_Teammate;
	}

	// f4sevr-port: f4sevr SDK GameReferences.cpp:39 — finds the equipped stack's ExtraDataList
	// for the item in the given biped slot. Returns true if found and writes through a_outExtraData.
	// Ported logic over FO4-CommonLib's BGSInventoryList::ForEachStack and the BIPOBJECT array.
	//
	// Slot indices are values of BIPED_OBJECT (0..kTotal=44). f4sevr uses ActorEquipData::kMaxSlots
	// which equals BIPED_OBJECT::kTotal in this codebase.
	inline bool GetEquippedExtraData(Actor& a_actor, std::uint32_t a_slotIndex, ExtraDataList** a_outExtraData)
	{
		if (!a_outExtraData) {
			return false;
		}
		*a_outExtraData = nullptr;
		if (a_slotIndex >= static_cast<std::uint32_t>(std::to_underlying(BIPED_OBJECT::kTotal))) {
			return false;
		}
		const auto biped = a_actor.biped.get();
		if (!biped) {
			return false;
		}
		// f4sevr's `slots[i].item` (TESForm*) ≡ FO4-CommonLib's `object[i].parent.object` (TESForm*).
		const auto* slotItem = biped->object[a_slotIndex].parent.object;
		if (!slotItem || !a_actor.inventoryList) {
			return false;
		}

		a_actor.inventoryList->ForEachStack(
			[slotItem](BGSInventoryItem& a_invItem) {
				// FO4-CommonLib types invItem.object as TESBoundObject*; compare by base TESForm*.
				return static_cast<const TESForm*>(a_invItem.object) == slotItem;
			},
			[a_outExtraData](BGSInventoryItem& /*a_invItem*/, BGSInventoryItem::Stack& a_stack) {
				if (a_stack.IsEquipped()) {
					if (auto* ed = a_stack.extra.get()) {
						*a_outExtraData = ed;
					}
					return false;  // stop iteration
				}
				return true;  // keep going
			});

		return *a_outExtraData != nullptr;
	}

	class ActorEquipManager :
		public BSTSingletonSDM<ActorEquipManager>,            // 00
		public BSTEventSource<ActorEquipManagerEvent::Event>  // 08
	{
	public:
		enum class CanEquipResult
		{
			kSuccess = 0,
			kInvalidItem = 1,
			kNoModEquip = 2,
			kPAWhileNotInPA = 3,
			kNonPAWhileInPA = 4,
			kEquipStateLocked = 5,
			kItemBroken = 6,
			kNoEquipKeyword = 7
		};

		[[nodiscard]] static ActorEquipManager* GetSingleton()
		{
			static REL::Relocation<ActorEquipManager**> singleton{ REL::RelocationID(1174340, 2690994, 1174340, 4798287) };
			return *singleton;
		}

		// Whether the actor may equip the stack of an inventory handle (BGSInventoryInterface), and what stops it. The game's
		// function doesn't read the manager it is called on.
		[[nodiscard]] CanEquipResult CanEquip(Actor* a_actor, const std::uint32_t& a_handleID, std::uint32_t a_stackID)
		{
			using func_t = decltype(&ActorEquipManager::CanEquip);
			static REL::Relocation<func_t> func{ REL::RelocationID(702912, 2231405) };  // VR: verified
			return func(this, a_actor, a_handleID, a_stackID);
		}

		// a_forceEquip also locks the item in its slot (the console's showinventory says LOCKED): nothing else can be equipped
		// there until an unequip takes it off. Leave it false for an equip the player or a later caller must be able to change.
		bool EquipObject(
			Actor*                   a_actor,
			const BGSObjectInstance& a_object,
			std::uint32_t            a_stackID,
			std::uint32_t            a_number,
			const BGSEquipSlot*      a_slot,
			bool                     a_queueEquip,
			bool                     a_forceEquip,
			bool                     a_playSounds,
			bool                     a_applyNow,
			bool                     a_locked)
		{
			using func_t = decltype(&ActorEquipManager::EquipObject);
			static REL::Relocation<func_t> func{ REL::RelocationID(988029, 2231392) };
			return func(this, a_actor, a_object, a_stackID, a_number, a_slot, a_queueEquip, a_forceEquip, a_playSounds, a_applyNow, a_locked);
		}

		// Equips the item an equip pushed out of the slot, if the actor still has a free one.
		void RestoreLastOneHandItem(Actor* a_actor, const BGSObjectInstance& a_item, const BGSEquipSlot* a_slot)
		{
			using func_t = decltype(&ActorEquipManager::RestoreLastOneHandItem);
			static REL::Relocation<func_t> func{ REL::RelocationID(21714, 2231409) };  // VR: tested
			return func(this, a_actor, a_item, a_slot);
		}

		// Equips, unequips or uses an item as choosing it in the Pip-Boy does, with the message of what stops it.
		bool ToggleEquipItem(Actor* a_actor, const std::uint32_t& a_handleID, std::uint32_t a_stackID, const BGSEquipSlot* a_slot, bool a_allowUnequip, bool a_ignoreLock)
		{
			using func_t = decltype(&ActorEquipManager::ToggleEquipItem);
			static REL::Relocation<func_t> func{ REL::RelocationID(332489, 2231402) };  // VR: tested
			return func(this, a_actor, a_handleID, a_stackID, a_slot, a_allowUnequip, a_ignoreLock);
		}

		// UnequipObject of what an actor has equipped, a spell too. Whether it came off isn't given: the engine sets no result
		// for a spell.
		void UnequipItem(Actor* a_actor, const EquippedItem& a_item, bool a_queueEquip)
		{
			using func_t = decltype(&ActorEquipManager::UnequipItem);
			static REL::Relocation<func_t> func{ REL::RelocationID(1316852, 2231399) };  // VR: verified
			return func(this, a_actor, a_item, a_queueEquip);
		}

		bool UnequipObject(
			Actor*                   a_actor,
			const BGSObjectInstance* a_object,
			std::uint32_t            a_number,
			const BGSEquipSlot*      a_slot,
			std::uint32_t            a_stackID,
			bool                     a_queueEquip,
			bool                     a_forceEquip,
			bool                     a_playSounds,
			bool                     a_applyNow,
			const BGSEquipSlot*      a_slotBeingReplaced)
		{
			using func_t = decltype(&ActorEquipManager::UnequipObject);
			static REL::Relocation<func_t> func{ REL::RelocationID(1292493, 2231395) };
			return func(this, a_actor, a_object, a_number, a_slot, a_stackID, a_queueEquip, a_forceEquip, a_playSounds, a_applyNow, a_slotBeingReplaced);
		}

		// Has the actor use an item with its animation, as a stimpak: one with the keyword PlayAnimOnActivateKeyword_DO. False for any
		// other item. EquipObject calls it first.
		bool UseObject(Actor* a_actor, const BGSObjectInstanceT<TESBoundObject>& a_object, ObjectEquipParams& a_params)
		{
			using func_t = decltype(&ActorEquipManager::UseObject);
			static REL::Relocation<func_t> func{ REL::RelocationID(301794, 2231408) };  // VR: tested
			return func(this, a_actor, a_object, a_params);
		}

		/**
		* The equip EquipObject does under the manager's lock, after UseObject: the engine's Equip<BGSObjectInstanceT,
		* ObjectEquipParams>. It takes a_object by value and frees it. True when the item was equipped.
		*/
		bool Equip(Actor* a_actor, BGSObjectInstanceT<TESBoundObject> a_object, ObjectEquipParams& a_params)
		{
			using func_t = decltype(&ActorEquipManager::Equip);
			static REL::Relocation<func_t> func{ REL::RelocationID(1474878, 2231415) };  // VR: tested
			return func(this, a_actor, std::move(a_object), a_params);
		}

		/**
		* The unequip UnequipObject does: the engine's Unequip<BGSObjectInstanceT, ObjectEquipParams>. It takes a_object
		* by value and frees it.
		*/
		void Unequip(Actor* a_actor, BGSObjectInstanceT<TESBoundObject> a_object, ObjectEquipParams& a_params)
		{
			using func_t = decltype(&ActorEquipManager::Unequip);
			static REL::Relocation<func_t> func{ REL::RelocationID(1265292, 2231422) };  // VR: tested
			return func(this, a_actor, std::move(a_object), a_params);
		}
	};
	static_assert(sizeof(ActorEquipManager) == 0x60);

	/**
	 * A ActorPackageData of the engine's.
	 */
	class __declspec(novtable) UseWeaponActorPackageData :
		public ActorPackageData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::UseWeaponActorPackageData };
		static constexpr auto VTABLE{ VTABLE::UseWeaponActorPackageData };

		// add
		virtual void Unk_09();  // 09

		// members
		ObjectRefHandle unk08;  // 08
	};
	static_assert(sizeof(UseWeaponActorPackageData) == 0x10);

	/**
	 * A ActorPackageData of the engine's.
	 */
	class __declspec(novtable) CustomActorPackageData :
		public ActorPackageData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::CustomActorPackageData };
		static constexpr auto VTABLE{ VTABLE::CustomActorPackageData };

		// members
		std::uint8_t             packageData[0x18];   // 08 - a BGSPackageDataList
		IProcedureTreeExecState* procedureExecState;  // 20 - see GetProcedureExecState
	};
	static_assert(sizeof(CustomActorPackageData) == 0x28);

	/**
	 * A ActorPackageData of the engine's.
	 */
	class __declspec(novtable) EscortActorPackageData :
		public ActorPackageData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::EscortActorPackageData };
		static constexpr auto VTABLE{ VTABLE::EscortActorPackageData };

		// members
		ActorHandle                 target;          // 08
		TESPackage*                 package;         // 10
		const TESEscortPackageData* packageData;     // 18
		BSSimpleList<ActorHandle>   escortedActors;  // 20
	};
	static_assert(sizeof(EscortActorPackageData) == 0x30);

	/**
	 * A ActorPackageData of the engine's.
	 */
	class __declspec(novtable) GuardActorPackageData :
		public ActorPackageData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::GuardActorPackageData };
		static constexpr auto VTABLE{ VTABLE::GuardActorPackageData };

		// members
		std::uint32_t           state;                       // 08
		ActorHandle             warnedActor;                 // 0C
		std::int32_t            warningCount;                // 10
		float                   guardTimer;                  // 14
		const IAIWorldLocation* areas[3];                    // 18
		PackageTarget*          suspiciousOf;                // 30
		const IAIWorldLocation* warnFromLoc;                 // 38
		bool                    interruptMode;               // 40
		bool                    waitingForWarnAnimToFinish;  // 41
	};
	static_assert(sizeof(GuardActorPackageData) == 0x48);

	/**
	 * A ActorPackageData of the engine's.
	 */
	class __declspec(novtable) PatrolActorPackageData :
		public ActorPackageData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::PatrolActorPackageData };
		static constexpr auto VTABLE{ VTABLE::PatrolActorPackageData };

		/**
		* Starts the patrol at the patrol point nearest a_position.
		*/
		void StartAtNearestPoint(const NiPoint3& a_position, bool a_repeatable, bool a_waitForOccupiedPoints)
		{
			using func_t = decltype(&PatrolActorPackageData::StartAtNearestPoint);
			static REL::Relocation<func_t> func{ REL::RelocationID(720250, 2235059) };  // VR: tested
			return func(this, a_position, a_repeatable, a_waitForOccupiedPoints);
		}

		/**
		* Makes the patrol point at a_index (clamped to the last) the current one and releases the one left. With the
		* patrol's flag at +0x34 set, a_waitForOccupiedPoints first reserves the new point for the actor (ExtraPatrolRefInUseData); a
		* point another actor holds leaves the current one as it is. Returns whether the point is now the current one.
		*/
		bool SetCurrentReference(std::uint32_t a_index, bool a_waitForOccupiedPoints)
		{
			using func_t = decltype(&PatrolActorPackageData::SetCurrentReference);
			static REL::Relocation<func_t> func{ REL::RelocationID(1172305, 2235058) };  // VR: tested
			return func(this, a_index, a_waitForOccupiedPoints);
		}

		// members
		std::int32_t              state;                   // 08
		float                     currentTimeAtReference;  // 0C
		ActorHandle               actor;                   // 10
		BSTArray<ObjectRefHandle> points;                  // 18
		std::uint32_t             loopStart;               // 30 - the index the last point leads back to, when loops is set
		bool                      loops;                   // 34
		bool                      forward;                 // 35 - else it goes back to the first point
		std::uint32_t             currentIndex;            // 38
	};
	static_assert(sizeof(PatrolActorPackageData) == 0x40);

	/**
	 * A class of the engine's.
	 */
	class __declspec(novtable) Actor::ForEachSpellVisitor
	{
	public:
		static constexpr auto RTTI{ RTTI::Actor__ForEachSpellVisitor };
		static constexpr auto VTABLE{ VTABLE::Actor__ForEachSpellVisitor };

		// add
		virtual ~ForEachSpellVisitor() = default;                               // 00
		virtual BSContainer::ForEachResult operator()(SpellItem* a_spell) = 0;  // 01
	};
	static_assert(sizeof(Actor::ForEachSpellVisitor) == 0x8);

	/**
	 * A class of the engine's.
	 */
	struct __declspec(novtable) MagicTarget::IPostCreationModification
	{
	public:
		static constexpr auto RTTI{ RTTI::MagicTarget__IPostCreationModification };
		static constexpr auto VTABLE{ VTABLE::MagicTarget__IPostCreationModification };

		// add
		virtual ~IPostCreationModification();  // 00
		virtual void Unk_01();                 // 01
	};
	static_assert(sizeof(MagicTarget::IPostCreationModification) == 0x8);

	/**
	 * Counts the effects of one spell on one target: AddTarget adds those with a cost. ReportResults tells the player that the
	 * target is immune when each effect that counts was resisted.
	 */
	struct MagicTarget::ResultsCollector
	{
	public:
		/**
		 * Shows the player the message about an immune target, when the player is the caster and it applies.
		 */
		void ReportResults()
		{
			using func_t = decltype(&MagicTarget::ResultsCollector::ReportResults);
			static REL::Relocation<func_t> func{ REL::RelocationID(505884, 2226405) };  // VR: tested
			return func(this);
		}

		// members
		MagicTarget*  target;         // 00
		Actor*        caster;         // 08
		MagicItem*    spell;          // 10
		std::uint16_t resistedCount;  // 18
		std::uint16_t effectCount;    // 1A
	};
	static_assert(sizeof(MagicTarget::ResultsCollector) == 0x20);

	/**
	 * One effect of a spell to put on a target: what MagicTarget::AddTarget takes. Zero it before use.
	 */
	struct MagicTarget::AddTargetData
	{
	public:
		// members
		TESObjectREFR*                                          caster;             // 00
		MagicItem*                                              spell;              // 08
		EffectItem*                                             effect;             // 10
		TESBoundObject*                                         source;             // 18 - the weapon or item the spell came from
		MagicTarget::IPostCreationModification*                 callback;           // 20 - may be null
		MagicTarget::ResultsCollector*                          results;            // 28 - may be null
		NiPoint3                                                explosionLocation;  // 30
		float                                                   magnitude;          // 3C
		REX::EnumSet<MagicSystem::CastingSource, std::uint32_t> castingSource;      // 40
		bool                                                    areaTarget;         // 44 - reached by the effect's area, not by the hit
		bool                                                    dualCast;           // 45
	};
	static_assert(sizeof(MagicTarget::AddTargetData) == 0x48);

	/**
	 * A spell to dispel at the target's next update. MagicTarget::postUpdateDispelList is the first of the list.
	 */
	struct MagicTarget::SpellDispelData
	{
	public:
		// members
		MagicItem*                    spell;         // 00
		ActorHandle                   caster;        // 08 - empty: any caster's
		BSTSmartPointer<ActiveEffect> activeEffect;  // 10 - null: each effect of the spell
		MagicTarget::SpellDispelData* next;          // 18
	};
	static_assert(sizeof(MagicTarget::SpellDispelData) == 0x20);

	/**
	 * A BSFaceGenPendingHeadData of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) AIProcess::PendingActorHeadData :
		public BSFaceGenPendingHeadData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::AIProcess__PendingActorHeadData };
		static constexpr auto VTABLE{ VTABLE::AIProcess__PendingActorHeadData };

		// members
		std::uint8_t unk88[0x8];  // 88
	};
	static_assert(sizeof(AIProcess::PendingActorHeadData) == 0x90);

	/**
	 * A part of an actor's AimModel with an update of its own. AimModelPlayerComponent, the player's, is one.
	 */
	class __declspec(novtable) AimModel::Component
	{
	public:
		static constexpr auto RTTI{ RTTI::AimModel__Component };
		static constexpr auto VTABLE{ VTABLE::AimModel__Component };

		// add
		virtual ~Component();   // 00
		virtual void Update();  // 01 - PDB: AimModelPlayerComponent::Update(float)
		virtual void Unk_02();  // 02

		// members
		AimModel* aimModel{ nullptr };  // 08 - the model it belongs to
	};
	static_assert(sizeof(AimModel::Component) == 0x10);

	/**
	 * A Actor::ForEachSpellVisitor of the engine's.
	 */
	class __declspec(novtable) HasSpellVisitor :
		public Actor::ForEachSpellVisitor  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::HasSpellVisitor };
		static constexpr auto VTABLE{ VTABLE::HasSpellVisitor };

		// members
		const void* spell;  // 08 - the one to find
		bool        found;  // 10
	};
	static_assert(sizeof(HasSpellVisitor) == 0x18);

	/**
	 * A Component of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) AimModelPlayerComponent :
		public AimModel::Component  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::AimModelPlayerComponent };
		static constexpr auto VTABLE{ VTABLE::AimModelPlayerComponent };

		// override (AimModel::Component)
		void Update() override;  // 01
		void Unk_02() override;  // 02

		// members
		std::uint8_t unk10[0xF0];  // 10
	};
	static_assert(sizeof(AimModelPlayerComponent) == 0x100);

	/**
	 * Helpers of the packages' steps.
	 */
	namespace AIProcessUtils
	{
		/**
		 * One step of the unlock pass over a location's references: unlocks a door the actor owns, and makes the cell
		 * behind a load door public. A location's reference visitor, so it returns false to go on.
		 */
		[[nodiscard]] inline bool UnLockDoorsatLocation(TESObjectREFR* a_ref, Actor* a_actor)
		{
			using func_t = decltype(&UnLockDoorsatLocation);
			static REL::Relocation<func_t> func{ REL::RelocationID(1334205, 2231530) };  // VR: tested
			return func(a_ref, a_actor);
		}
	}
}
