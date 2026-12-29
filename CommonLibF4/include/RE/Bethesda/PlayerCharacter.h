#pragma once

#include "RE/Bethesda/AITimeStamp.h"
#include "RE/Bethesda/Actor.h"
#include "RE/Bethesda/BGSCharacterTint.h"
#include "RE/Bethesda/BSFlattenedBoneTree.h"
#include "RE/Bethesda/BSLock.h"
#include "RE/Bethesda/BSPointerHandle.h"
#include "RE/Bethesda/BSSoundHandle.h"
#include "RE/Bethesda/BSTArray.h"
#include "RE/Bethesda/BSTEvent.h"
#include "RE/Bethesda/BSTHashMap.h"
#include "RE/Bethesda/BSTList.h"
#include "RE/Bethesda/BSTOptional.h"
#include "RE/Bethesda/BSTSmartPointer.h"
#include "RE/Bethesda/BSTTuple.h"
#include "RE/Bethesda/Events.h"
#include "RE/Bethesda/IMovementInterface.h"
#include "RE/Havok/hkRefPtr.h"
#include "RE/NetImmerse/NiPoint.h"
#include "RE/NetImmerse/NiSmartPointer.h"
#include "RE/NetImmerse/NiTMap.h"

namespace RE
{
	class TESObjectREFR;
	class BGSScene;
	class ActorValueInfo;

	class TESTopicInfo;

	enum class DEFAULT_OBJECT;
	enum class DIFFICULTY_LEVEL;
	enum class QUEST_OBJECTIVE_STATE;
	enum class SCENE_ACTION_PLAYER_RESPONSE_TYPE;

	// What the player did, for the NPCs' comments on it.
	enum class PLAYER_ACTION
	{
		kNone = 0,
		kSwingMeleeWeapon = 1,
		kCastProjectileSpell = 2,
		kShootBow = 3,
		kZKeyObject = 4,
		kJumping = 5,
		kKnockingOverObjects = 6,
		kStandOnTableChair = 7,
		kIronSights = 8,
		kDestroyObject = 9,
		kLockedObject = 10,
		kPickpocket = 11,
		kCastSelfSpell = 12,
		kShout = 13,
		kActorCollision = 14,
		kInvalidMarker = 16  // an unused place of the player's list
	};

	class BGSQuestObjective;
	class bhkWorld;
	class BipedAnim;
	class BSLight;
	class BSPathingSolution;
	class Crime;
	class DialoguePackage;
	class DoorTeleportData;
	class EffectSetting;
	class hknpBSMouseSpringAction;
	class ImageSpaceModifierInstanceDOF;
	class ImageSpaceModifierInstanceForm;
	class MenuModeChangeEvent;
	class MenuOpenCloseEvent;
	class NiAVObject;
	class NiLight;
	class BSTriShape;
	class NiCamera;
	class NiNode;
	class OtherEventEnabledEvent;
	class QuestTargetArray;
	struct TeleportPath;
	class TESHitEvent;
	class TESQuestStageItem;
	class UserEventEnabledEvent;

	struct BGSActorCellEvent;
	struct BGSActorDeathEvent;
	struct ItemChange;
	struct PickRefUpdateEvent;
	struct PositionPlayerEvent;

	namespace PerkValueEvents
	{
		struct PerkEntryUpdatedEvent;
	}

	enum class COMMAND_TYPE
	{
		kNone = 0x0,
		kCall = 0x1,
		kFollow = 0x2,
		kMove = 0x3,
		kAttack = 0x4,
		kInspect = 0x5,
		kRetrieve = 0x6,
		kStay = 0x7,
		kRelease = 0x8,
		kHeal = 0x9,
		kAssign = 0xA,
		kRide = 0xB,
		kEnter = 0xC,
	};

	struct CrimeGoldStruct
	{
	public:
		// members
		std::uint32_t violent;                     // 00
		std::uint32_t nonViolent;                  // 04
		std::uint32_t totalNonViolentAccumulated;  // 08
		std::uint32_t totalViolentAccumulated;     // 0C
	};
	static_assert(sizeof(CrimeGoldStruct) == 0x10);

	struct StolenItemValueStruct
	{
	public:
		// members
		std::uint32_t stolenItemValueNoCrime;  // 0
		std::uint32_t istolenItemValueCrime;   // 4
	};
	static_assert(sizeof(StolenItemValueStruct) == 0x8);

	struct PlayerCoverData
	{
	public:
		enum class PEEK_STATE;

		// members
		NiPoint3                               coverLocation;  // 00
		NiPoint3                               peekLocation;   // 0C
		float                                  peekTimer;      // 18
		float                                  updateTimer;    // 2C
		float                                  blockedTimer;   // 20
		REX::EnumSet<PEEK_STATE, std::int32_t> peekState;      // 24
		bool                                   gunBlocked;     // 28
	};
	static_assert(sizeof(PlayerCoverData) == 0x2C);

	struct FriendshipFactionsStruct
	{
	public:
		// members
		std::uint16_t friendCounts[4];  // 0
	};
	static_assert(sizeof(FriendshipFactionsStruct) == 0x8);

	class BGSInstancedQuestObjective
	{
	public:
		// members
		BGSQuestObjective*                                objective;      // 00
		std::uint32_t                                     instanceID;     // 08
		REX::EnumSet<QUEST_OBJECTIVE_STATE, std::int32_t> enstanceState;  // 0C
	};
	static_assert(sizeof(BGSInstancedQuestObjective) == 0x10);

	struct SayOnceTimeStampStruct
	{
	public:
		// members
		std::uint32_t date;  // 0
		float         hour;  // 4
	};
	static_assert(sizeof(SayOnceTimeStampStruct) == 0x8);

	struct PLAYER_TARGET_LOC
	{
	public:
		using ArrivalFunc_t = void(void*);

		// members
		TESWorldSpace*    world;             // 00
		TESObjectCELL*    interior;          // 08
		DoorTeleportData* transitionTel;     // 10
		NiPoint3          location;          // 18
		NiPoint3          angle;             // 24
		TESObjectREFR*    walkThroughDoor;   // 30
		ArrivalFunc_t*    arrivalFunc;       // 38
		void*             arrivalFuncData;   // 40
		ObjectRefHandle   furnitureRef;      // 48
		ObjectRefHandle   fastTravelMarker;  // 4C
		float             fastTravelDist;    // 50
		bool              resetWeather;      // 54
		bool              allowAutoSave;     // 55
		bool              preventLoadMenu;   // 56
		bool              skyTransition;     // 57
		bool              isValid;           // 58
	};
	static_assert(sizeof(PLAYER_TARGET_LOC) == 0x60);

	class PlayerCommandTypeEvent :
		public BSTValueEvent<COMMAND_TYPE>  // 0
	{
	public:
	};
	static_assert(sizeof(PlayerCommandTypeEvent) == 0x8);

	class PlayerAutoAimActorEvent :
		public BSTValueEvent<ActorHandle>  // 0
	{
	public:
	};
	static_assert(sizeof(PlayerAutoAimActorEvent) == 0x8);

#ifdef ENABLE_FALLOUT_VR
	// f4sevr-port: the VR-only wand / HMD node table PlayerCharacter carries inline at 6E0, which the
	// flat game has no counterpart for. FRIK found it first; FO4-CommonFramework re-exports it.
	//
	// The names are the engine own ones. Most were read out of Fallout4VR.exe 1.2.72, where the VR node
	// setup at 0xEF21DD creates a node, stores it in its slot and calls SetName with a string literal;
	// the rest are nodes it looks up out of loaded NIFs, which name themselves nowhere in code, so those
	// were read off the live table in game. The quoted name is what the node calls itself at runtime,
	// and the unk slots held null in every state sampled - in and out of power armor, Pip-Boy open,
	// light on and off.
	//
	// Two slots hold the melee offset node currently in effect rather than one of their own: 0xF0A1B0
	// points 758 at primaryMeleeWeaponOffsetNode (730) or at a node derived from the equipped weapon,
	// and 760 the same way from 790, which is why they read as a second node with the same name. In
	// game they hold those nodes while nothing is drawn and go null as soon as a weapon is, melee or
	// not, which is also when equippedWeaponNode fills in.
	//
	// The table proper is 40 ref-counted slots, 6E0 through 818: the ctor nulls exactly that range and
	// the cleanup at 0xEEFE71 releases exactly it. The members after it are lockpicking state, not part
	// of the table, and are never released with it.
	struct VRPlayerNodes
	{
	public:
		// members
		NiNode*     playerWorldNode;                             // 00 (6E0) "PlayerWorldNode"
		NiNode*     roomNode;                                    // 08 (6E8) "RoomNode"
		NiNode*     primaryWandNode;                             // 10 (6F0) "PrimaryWandNode"
		NiNode*     primaryWandTouchpad;                         // 18 (6F8) "PrimaryWandTouchpad"
		NiNode*     primaryUIAttachNode;                         // 20 (700) "PrimaryUIAttachNode"
		NiNode*     primaryWeaponToWandNode;                     // 28 (708) "PrimaryWeaponToWandNode"
		NiNode*     primaryWeaponKickbackRecoilNode;             // 30 (710) "PrimaryWeaponKickbackRecoilNode"
		NiNode*     primaryWeaponOffsetNode;                     // 38 (718) "PrimaryWeaponOffsetNode"
		NiCamera*   primaryWeaponScopeCamera;                    // 40 (720) "PrimaryWeaponScopeCamera"
		NiNode*     primaryVertibirdMinigunOffsetNode;           // 48 (728) "PrimaryVertibirdMinigunOffsetNode"
		NiNode*     primaryMeleeWeaponOffsetNode;                // 50 (730) "PrimaryMeleeWeaponOffsetNode"
		NiNode*     primaryUnarmedPowerArmorWeaponOffsetNode;    // 58 (738) "PrimaryUnarmedPowerArmorWeaponOffsetNode"
		BSTriShape* primaryWandLaserPointer;                     // 60 (740) "PrimaryWandLaserPointer"
		NiNode*     primaryWandLaserPointerAdjuster;             // 68 (748) "PrimaryWandLaserPointerAdjuster"
		NiNode*     equippedWeaponNode;                          // 70 (750) the drawn weapon 3D, null while nothing is drawn
		NiNode*     primaryMeleeWeaponOffsetNodeInUse;           // 78 (758) the one in effect - see the note above
		NiNode*     secondaryMeleeWeaponOffsetNodeInUse;         // 80 (760) the one in effect - see the note above
		NiNode*     secondaryWandNode;                           // 88 (768) "SecondaryWandNode"
		NiNode*     point002Node;                                // 90 (770) "Point002", a BSFadeNode under the Pip-Boy
		NiNode*     workshopPalletNode;                          // 98 (778) "WorkshopPallet"
		NiNode*     workshopPalletSlider;                        // A0 (780) "WorkshopPalletSlider"
		NiNode*     secondaryUIOffsetNode;                       // A8 (788) "SecondaryUIOffsetNode"
		NiNode*     secondaryMeleeWeaponOffsetNode;              // B0 (790) "SecondaryMeleeWeaponOffsetNode"
		NiNode*     secondaryUnarmedPowerArmorWeaponOffsetNode;  // B8 (798) "SecondaryUnarmedPowerArmorWeaponOffsetNode"
		NiNode*     secondaryAimNode;                            // C0 (7A0) "SecondaryAimNode"
		NiNode*     pipboyParentNode;                            // C8 (7A8) "PipboyParent"
		NiNode*     pipboyRootNIFOnlyNode;                       // D0 (7B0) "PipboyRoot_NIF_ONLY"
		NiNode*     screenNode;                                  // D8 (7B8) "Screen", under PipboyBody
		NiNode*     pipboyLightParentNode;                       // E0 (7C0) "PipboyLightParent" - ShowPipboyLight (0xF277B0) reads this one
		NiNode*     unk7C8;                                      // E8 (7C8) always null so far
		NiNode*     scopeParentNode;                             // F0 (7D0) "ScopeParent"
		NiNode*     compassDialsNode;                            // F8 (7D8) "CompassDials" - only set in power armor
		NiNode*     hmdNode;                                     // 100 (7E0) "HMDNode" - UpdateVRUI rebuilds it from uiAnchorYaw each frame
		NiNode*     offscreenHmdNode;                            // 108 (7E8) "OffscreenHmdNode"
		NiNode*     uprightHmdNode;                              // 110 (7F0) "UprightHmdNode" - the same; the world-space menus hang off these two
		NiNode*     uprightHmdLagNode;                           // 118 (7F8) "UprightHmdLagNode"
		NiNode*     blackSphereNode;                             // 120 (800) "BlackSphere"
		NiNode*     headLightParentNode;                         // 128 (808) "HeadLightParent" - the head lamp hangs here
		NiNode*     unk810;                                      // 130 (810) always null so far
		NiNode*     weaponLeftNode;                              // 138 (818) "WeaponLeft", in the player skeleton under LArm_Hand - last ref-counted slot

		// Lockpicking, set up right after the table by the same function: 0x141D0DD80 loads each model,
		// then a fresh NiNode (0x180 bytes, the VR size) becomes their parent. The two models read as
		// something that is not a game object, so they are left untyped.
		std::uint32_t unk820;              // 140 (820) a handle the ctor seeds from a global
		std::uint32_t pad824;              // 144 (824)
		NiNode*       lockPickParentNode;  // 148 (828) unnamed at runtime, under "projectedMenu"
		void*         lockPickLockModel;   // 150 (830) Interface/Lockpicking/LockPickLock01.nif
		void*         lockPickModel;       // 158 (838) Interface/Lockpicking/LockPick01.nif
	};
	static_assert(sizeof(VRPlayerNodes) == 0x160);
	static_assert(offsetof(VRPlayerNodes, primaryUIAttachNode) == 0x700 - 0x6E0);
	static_assert(offsetof(VRPlayerNodes, pipboyLightParentNode) == 0x7C0 - 0x6E0);
	static_assert(offsetof(VRPlayerNodes, hmdNode) == 0x7E0 - 0x6E0);
	static_assert(offsetof(VRPlayerNodes, headLightParentNode) == 0x808 - 0x6E0);
	static_assert(offsetof(VRPlayerNodes, lockPickParentNode) == 0x828 - 0x6E0);
#endif
#ifdef ENABLE_FALLOUT_VR
	// f4sevr-port: the VR-only run between the node table and PlayerCharacter's first flat member.
	// Mapped from the constructor at 0xEED4F0 (which fixes the field boundaries and widths), from
	// counting which engine code touches each offset, and from logging every field that changed per
	// frame in game while doing one thing at a time - which is what named most of what is named here. Named where there is evidence; everything else keeps its offset as its
	// name, with the width the constructor implies, so the layout stays checkable.
	struct VRPlayerState
	{
	public:
		// members
		std::uint8_t  unk840;             // 00 (840)
		std::byte     pad841[0x3];        // 01 (841)
		float         unk844;             // 04 (844)
		float         unk848;             // 08 (848)
		float         unk84C;             // 0C (84C)
		float         unk850;             // 10 (850)  ctor seeds 25.0
		std::uint8_t  unk854;             // 14 (854)  1 while the Pip-Boy was open, cleared on its close and not set again since
		std::byte     pad855[0x3];        // 15 (855)
		std::byte     unk858[0x34];       // 18 (858)  a list: the ctor points +8 back at itself, and +30 held 0x30 in game
		std::byte     pad88C[0x4];        // 4C (88C)
		float         uiAnchorYaw;        // 50 (890)  the yaw the world-space UI is anchored to, see UpdateVRUI
		float         uiHeadYaw;          // 54 (894)  the head yaw it trails
		float         uiLagTimer;         // 58 (898)  seconds counted against fHmdRotationLagDuration:VRUI
		float         uiRecoverySpeed;    // 5C (89C)  the speed the anchor is catching up at
		void*         unk8A0;             // 60 (8A0)
		float         unk8A8;             // 68 (8A8)  game-time seconds, stamped on the frame actionCooldown below is armed: two stamps 40.9 s apart matched the wall clock exactly
		std::uint32_t unk8AC;             // 6C (8AC)
		std::uint32_t unk8B0;             // 70 (8B0)
		NiPoint3      unk8B4;             // 74 (8B4)
		std::uint8_t  unk8C0[8];          // 80 (8C0)  packed: the ctor writes a word, a byte, then an unaligned word. [0] goes 1 with unk8F8 on entering power armor
		float         snapTurnTargetYaw;  // 88 (8C8)  the snap-turn target, see UpdateVRUI
		std::uint32_t primaryWandHand;    // 8C (8CC)  0 left, 1 right: 1 when bLeftHandedMode:VR is off. RENAMED: was rightHandedMode
		std::uint32_t secondaryWandHand;  // 90 (8D0)  0 left, 1 right: 1 when it is on. RENAMED: was leftHandedMode
		std::uint32_t unk8D4;             // 94 (8D4)
		void*         unk8D8;             // 98 (8D8)
		void*         unk8E0;             // A0 (8E0)
		void*         unk8E8;             // A8 (8E8)
		void*         unk8F0;             // B0 (8F0)
		float         unk8F8;             // B8 (8F8)  1.0 in power armor, and it flips on the very frame the transition happens
		float         unk8FC;             // BC (8FC)
		float         unk900;             // C0 (900)
		float         unk904;             // C4 (904)
		// The cooldown the VR hands run after a melee swing or a throw. It is named because the two
		// functions that arm it load the value straight out of a game setting: 0xF16A70 (the player
		// update, right where it decides whether the Pip-Boy is projected) writes fMeleeCooldown:VRInput
		// into 908, and 0xEFA3F8 writes fThrowCooldown:VRInput into both 908 and 90C and sets 914.
		// Both default to 1.0, which is exactly the one-second 1 -> 0 ramp seen in game.
		float         actionCooldown;             // C8 (908)  seconds left before the hands may melee or throw again, counted down to 0
		float         actionCooldownDuration;     // CC (90C)  what it was armed with, so a 0..1 fraction can be taken off it
		float         unk910;                     // D0 (910)  ctor seeds FLT_MAX
		std::uint8_t  unk914;                     // D4 (914)  set to 1 by the throw arming, alongside the two cooldown fields, and cleared by the ctor
		std::byte     pad915[0x3];                // D5 (915)
		void*         unk918;                     // D8 (918)
		std::uint32_t unk920;                     // E0 (920)
		std::uint32_t unk924;                     // E4 (924)
		std::uint32_t unk928;                     // E8 (928)
		std::uint32_t unk92C;                     // EC (92C)
		void*         unk930;                     // F0 (930)  held a pointer into the module in game
		void*         unk938;                     // F8 (938)
		void*         unk940;                     // 100 (940)
		std::uint8_t  unk948;                     // 108 (948)
		std::byte     pad949[0x3];                // 109 (949)
		std::int32_t  unk94C;                     // 10C (94C)  ctor seeds -1
		std::uint16_t unk950;                     // 110 (950)
		std::byte     pad952[0x2];                // 112 (952)
		std::int32_t  unk954;                     // 114 (954)  ctor seeds -1
		std::uint16_t unk958;                     // 118 (958)
		std::byte     pad95A[0x6];                // 11A (95A)
		NiNode*       fistHelperMaleLeft;         // 120 (960)  "fist_M_Left_HELPER"
		NiNode*       fistHelperMaleRight;        // 128 (968)  "fist_M_Right_HELPER"
		NiNode*       fistHelperFemaleLeft;       // 130 (970)  "fist_F_Left_HELPER"
		NiNode*       fistHelperFemaleRight;      // 138 (978)  "fist_F_Right_HELPER"
		NiNode*       fistHelperPowerArmorLeft;   // 140 (980)  "PA_fist_L_HELPER"
		NiNode*       fistHelperPowerArmorRight;  // 148 (988)  "PA_fist_R_HELPER"
		std::uint8_t  unk990;                     // 150 (990)
		std::byte     pad991[0x7];                // 151 (991)
		void*         unk998;                     // 158 (998)
		NiPoint3A     unk9A0;                     // 160 (9A0)
		std::uint32_t unk9B0;                     // 170 (9B0)
		std::uint32_t unk9B4;                     // 174 (9B4)
		void*         unk9B8;                     // 178 (9B8)
		NiPoint3A     unk9C0;                     // 180 (9C0)
	};
	// The size is what pins this struct: it puts every later member of PlayerCharacter where the
	// asserts below the class expect them. The per-field asserts are kept only for the named ones,
	// since asserting an offset that the declarations above already determine proves nothing.
	static_assert(sizeof(VRPlayerState) == 0x190);
	static_assert(offsetof(VRPlayerState, uiAnchorYaw) == 0x50);
	static_assert(offsetof(VRPlayerState, uiHeadYaw) == 0x54);
	static_assert(offsetof(VRPlayerState, uiRecoverySpeed) == 0x5C);
	static_assert(offsetof(VRPlayerState, snapTurnTargetYaw) == 0x88);
	static_assert(offsetof(VRPlayerState, primaryWandHand) == 0x8C);
	static_assert(offsetof(VRPlayerState, secondaryWandHand) == 0x90);
	static_assert(offsetof(VRPlayerState, fistHelperMaleLeft) == 0x120);
	static_assert(offsetof(VRPlayerState, fistHelperMaleRight) == 0x128);
	static_assert(offsetof(VRPlayerState, fistHelperFemaleLeft) == 0x130);
	static_assert(offsetof(VRPlayerState, fistHelperFemaleRight) == 0x138);
	static_assert(offsetof(VRPlayerState, fistHelperPowerArmorLeft) == 0x140);
	static_assert(offsetof(VRPlayerState, fistHelperPowerArmorRight) == 0x148);
#endif
	// f4sevr-port: the base offsets below are the flat game's. VR has one more 8-byte polymorphic base
	// (8 of them, 490-4C8) and six BSTEventSource bases instead of four (4D0-6E0, 0x58 each), so its own
	// members start at 6E0, not 628 - the first 0xB8 of the +0x470 those members carry.
	class __declspec(novtable) PlayerCharacter :
		public Actor,                                                 // 000
		public BSTEventSource<BGSActorCellEvent>,                     // 4C8
		public BSTEventSource<BGSActorDeathEvent>,                    // 520
		public BSTEventSource<PositionPlayerEvent>,                   // 578
		public BSTEventSource<PickRefUpdateEvent>,                    // 5D0
		public BSTEventSink<MenuOpenCloseEvent>,                      // 490
		public BSTEventSink<MenuModeChangeEvent>,                     // 498
		public BSTEventSink<UserEventEnabledEvent>,                   // 4A0
		public BSTEventSink<OtherEventEnabledEvent>,                  // 4A8
		public BSTEventSink<TESHitEvent>,                             // 4B0
		public BSTEventSink<PerkValueEvents::PerkEntryUpdatedEvent>,  // 4B8
		public IMovementPlayerControlsFilter                          // 4C0
	{
	public:
		static constexpr auto RTTI{ RTTI::PlayerCharacter };
		static constexpr auto VTABLE{ VTABLE::PlayerCharacter };
		static constexpr auto FORM_ID{ ENUM_FORM_ID::kACHR };

		// The bits of byCharGenFlag.
		enum class CHAR_GEN_DISABLE_FLAGS
		{
			kDisableSave = 1 << 0,
			kDisableWait = 1 << 1,
			kShowControlsDisabledMessage = 1 << 2,
		};

		enum class GrabbingType
		{
			kNone = 0,
			kNormal = 1,
			kTelekinesis = 2,
		};

		enum class PROGRESS_EVENT
		{
			kLevelUp = 0,
			kDeath = 1,
			kChargen = 2,
		};

		struct PlayerActionObject
		{
		public:
			// members
			float                                     timer;   // 0
			ObjectRefHandle                           refObj;  // 4
			REX::EnumSet<PLAYER_ACTION, std::int32_t> next;    // 8
		};
		static_assert(sizeof(PlayerActionObject) == 0xC);

		struct ScopedInventoryChangeMessageContext
		{
		public:
			ScopedInventoryChangeMessageContext(bool a_suppressMessages, bool a_suppressAudio) :
				suppressMessages(a_suppressMessages), suppressAudio(a_suppressAudio)
			{
				ctor(suppressMessages, suppressAudio);
			}

			~ScopedInventoryChangeMessageContext()
			{
				dtor();
			}

			// members
			const bool suppressMessages{ false };  // 00
			const bool suppressAudio{ false };     // 01

		private:
			void ctor(bool a_suppressMessages, bool a_suppressAudio)
			{
				using func_t = decltype(&ScopedInventoryChangeMessageContext::ctor);
				static REL::Relocation<func_t> func{ REL::RelocationID(1512872, 2233292) };
				return func(this, a_suppressMessages, a_suppressAudio);
			}

			void dtor()
			{
				using func_t = decltype(&ScopedInventoryChangeMessageContext::dtor);
				static REL::Relocation<func_t> func{ REL::RelocationID(542100, 2233293) };
				return func(this);
			}
		};
		static_assert(sizeof(ScopedInventoryChangeMessageContext) == 0x2);

		// add
		virtual void          InitiateSpectator(Actor*) { return; }                      // 133
		virtual std::uint32_t GetViolentCrimeGoldValue(const TESFaction* a_faction);     // 134
		virtual std::uint32_t GetNonViolentCrimeGoldValue(const TESFaction* a_faction);  // 135
		virtual void          ClearAllCrimeGold(TESFaction* a_faction);                  // 136

		// The global Main_CreatePlayerCharacter sets (1,800 readers in each exe). The constructor also keeps the player in
		// a second one (1.10.163 ID 412034, 1.10.984 2690919, 1.11.x 4798212), which other libraries read on 1.10.984+.
		[[nodiscard]] static PlayerCharacter* GetSingleton()
		{
			static REL::Relocation<NiPointer<PlayerCharacter>*> singleton{ REL::RelocationID(303410, 2698073) };  // VR: tested
			return singleton->get();
		}

		/**
		* Sets forceActivateRef to a_ref's handle, or to the null handle for null or a ref whose reference count (the
		* low ten bits at +28) is 0. 1.10.984 and 1.11.x inline it and have no function: there the relocation has no
		* address (call it on 1.10.163 and VR only). The name is ours.
		*/
		void SetForceActivateRef(TESObjectREFR* a_ref)
		{
			using func_t = decltype(&PlayerCharacter::SetForceActivateRef);
			static REL::Relocation<func_t> func{ REL::VariantID(1210217, 0, 0x32A200) };  // VR: tested
			return func(this, a_ref);
		}

		/**
		 * Where the player's travel command points: returns the handle the player keeps at VR +0xB3C once the search
		 * is done. Both callers look the handle up at once.
		 */
		[[nodiscard]] ObjectRefHandle FindTravelCommandLocation()
		{
			using func_t = decltype(&PlayerCharacter::FindTravelCommandLocation);
			static REL::Relocation<func_t> func{ REL::RelocationID(963074, 2233155) };  // VR: tested
			return func(this);
		}

		[[nodiscard]] bool IsActorFollowingPlayer(Actor* a_actor)
		{
			using func_t = decltype(&PlayerCharacter::IsActorFollowingPlayer);
			static REL::Relocation<func_t> func{ REL::RelocationID(1428088, 2232973) };  // VR: tested
			return func(this, a_actor);
		}

		void PlayHoloTapeSound(bool a_play)
		{
			using func_t = decltype(&PlayerCharacter::PlayHoloTapeSound);
			static REL::Relocation<func_t> func{ REL::RelocationID(1539797, 2233210) };  // VR: tested
			return func(this, a_play);
		}

		// The scene of currHolotape when it is a scene holotape (BGSNote::kScene), else null.
		[[nodiscard]] BGSScene* QHoloTapeScene() const
		{
			using func_t = decltype(&PlayerCharacter::QHoloTapeScene);
			static REL::Relocation<func_t> func{ REL::RelocationID(1235574, 2233205) };  // VR: tested
			return func(this);
		}

		// Fallout 4 VR's is a stub that returns false.
		bool TryDialogueCamera(bool a_forceResume, bool a_playerIsSpeaker)
		{
			using func_t = decltype(&PlayerCharacter::TryDialogueCamera);
			static REL::Relocation<func_t> func{ REL::RelocationID(1169982, 2232980) };  // VR: tested
			return func(this, a_forceResume, a_playerIsSpeaker);
		}

		[[nodiscard]] static ActorHandle GetPlayerHandle()
		{
			static REL::Relocation<ActorHandle*> singleton{ REL::RelocationID(522947, 2698072) };
			return *singleton;
		}

		// Moves the player into a cell, as the console's coc does: the cell, or the cell of an editor ID where it is
		// null, at its COC marker or its center. It fills queuedTargetLoc, so the move happens on a later frame.
		// False where no cell is found.
		bool CenterOnCell(const char* a_editorID, TESObjectCELL* a_cell)
		{
			using func_t = decltype(&PlayerCharacter::CenterOnCell);
			static REL::Relocation<func_t> func{ REL::RelocationID(972168, 2232904) };  // VR: tested
			return func(this, a_editorID, a_cell);
		}

		void ClearPrison()
		{
			using func_t = decltype(&PlayerCharacter::ClearPrison);
			static REL::Relocation<func_t> func{ REL::RelocationID(920390, 2233196) };
			return func(this);
		}

		DIFFICULTY_LEVEL GetDifficultyLevel()
		{
			using func_t = decltype(&PlayerCharacter::GetDifficultyLevel);
			static REL::Relocation<func_t> func{ REL::RelocationID(922962, 2233056) };  // VR: tested
			return func(this);
		}

		// The targets the compass shows for a quest (questTargets), read under questTargetLock, as the console's movetoqt
		// reads them; false, and a_targets untouched, where the player has none for it. The array is the player's, and
		// the game rebuilds it as the quest's objectives change: it is read on the game thread and not kept.
		bool GetQuestTargetArray(TESQuest*& a_quest, QuestTargetArray*& a_targets)
		{
			using func_t = decltype(&PlayerCharacter::GetQuestTargetArray);
			static REL::Relocation<func_t> func{ REL::RelocationID(733240, 2232999) };  // VR: tested
			return func(this, a_quest, a_targets);
		}

		// Whether god mode is in effect: forced by bForceGodMode:VR, or on (SetGodMode) outside Survival, where the engine ignores it.
		// Whether the player's camera has an unblocked view of the target. a_pickPerformed is false when the target isn't in
		// the view, so nothing was traced.
		[[nodiscard]] bool HasLOSToTarget(TESObjectREFR* a_target, bool& a_pickPerformed)
		{
			using func_t = decltype(&PlayerCharacter::HasLOSToTarget);
			static REL::Relocation<func_t> func{ REL::RelocationID(449775, 2233004) };  // VR: tested
			return func(this, a_target, a_pickPerformed);
		}

		bool IsGodMode()
		{
			using func_t = decltype(&PlayerCharacter::IsGodMode);
			static REL::Relocation<func_t> func{ REL::RelocationID(1032309, 2232986) };  // VR: tested
			return func(this);
		}

		bool IsHolotapePlaying(BGSNote* a_holotape)
		{
			using func_t = decltype(&PlayerCharacter::IsHolotapePlaying);
			static REL::Relocation<func_t> func{ REL::RelocationID(530826, 2233206) };
			return func(this, a_holotape);
		}

		// Whether immortality is in effect, as IsGodMode with bForceImmortal:VR and SetImmortal.
		bool IsImmortal()
		{
			using func_t = decltype(&PlayerCharacter::IsImmortal);
			static REL::Relocation<func_t> func{ REL::VariantID(500346, 2232988, 0xF0DB80) };  // VR: tested (the VR address library lacks it; the console's tim calls it)
			return func(this);
		}

		bool IsLockedOutOfTerminal(ObjectRefHandle a_handle);

		bool IsPipboyLightOn()
		{
			using func_t = decltype(&PlayerCharacter::IsPipboyLightOn);
			static REL::Relocation<func_t> func{ REL::RelocationID(426550, 2233202) };  // VR: tested
			return func(this);
		}

		void LockOutOfTerminal(ObjectRefHandle a_handle);

		void PauseHolotape(BGSNote* a_holotape)
		{
			using func_t = decltype(&PlayerCharacter::PauseHolotape);
			static REL::Relocation<func_t> func{ REL::RelocationID(1567456, 2233208) };
			return func(this, a_holotape);
		}

		void PlayHolotape(BGSNote* a_holotape)
		{
			using func_t = decltype(&PlayerCharacter::PlayHolotape);
			static REL::Relocation<func_t> func{ REL::RelocationID(1581042, 2233207) };
			return func(this, a_holotape);
		}

		void QueueFastTravel(const ObjectRefHandle& a_marker, bool a_allowAutoSave)
		{
			using func_t = decltype(&PlayerCharacter::QueueFastTravel);
			static REL::Relocation<func_t> func{ REL::RelocationID(556824, 2232918) };  // VR: checked
			return func(this, a_marker, a_allowAutoSave);
		}

		// Forgets the one-handed items it equips again after a two-handed one.
		void ClearLastOneHandItems()
		{
			using func_t = decltype(&PlayerCharacter::ClearLastOneHandItems);
			static REL::Relocation<func_t> func{ REL::RelocationID(726002, 2233950) };  // VR: tested
			return func(this);
		}

		// Grabs a reference as the activate key held does.
		bool CreateMouseSpring(TESObjectREFR* a_ref, GrabbingType a_type, float a_distance, NiAVObject* a_object, const NiPoint3& a_point)
		{
			using func_t = decltype(&PlayerCharacter::CreateMouseSpring);
			static REL::Relocation<func_t> func{ REL::RelocationID(1094185, 2233048) };  // VR: tested
			return func(this, a_ref, a_type, a_distance, a_object, a_point);
		}

		// Lets go of what CreateMouseSpring grabbed.
		void DestroyMouseSprings()
		{
			using func_t = decltype(&PlayerCharacter::DestroyMouseSprings);
			static REL::Relocation<func_t> func{ REL::RelocationID(1098922, 2233050) };  // VR: tested
			return func(this);
		}

		/**
		 * VR: lets go of what one hand's mouse springs hold (a_hand 0 left, 1 right, as primaryWandHand). a_unk set
		 * also starts a timer of the player's (VR +0x908, +0x914). Not on flat: the call stops with the missing-ID box.
		 */
		void DestroyHandMouseSprings(std::uint32_t a_hand, bool a_unk = false)
		{
			using func_t = decltype(&PlayerCharacter::DestroyHandMouseSprings);
			static REL::Relocation<func_t> func{ REL::VariantID(0, 0, 0xF1AB90) };  // VR: tested
			return func(this, a_hand, a_unk);
		}

		// False turns the radio off if it plays, and true on again if that did it (disabledRadio).
		void EnableRadio(bool a_enable)
		{
			using func_t = decltype(&PlayerCharacter::EnableRadio);
			static REL::Relocation<func_t> func{ REL::RelocationID(741937, 2233211) };  // VR: tested
			return func(this, a_enable);
		}

		// The companion the player commands, or null.
		[[nodiscard]] Actor* GetActorDoingPlayerCommand()
		{
			using func_t = decltype(&PlayerCharacter::GetActorDoingPlayerCommand);
			static REL::Relocation<func_t> func{ REL::RelocationID(1539559, 2233148) };  // VR: verified
			return func(this);
		}

		// Carries out a queued move of the player to another cell, from the player's own update. False with none.
		bool HandlePositionPlayerRequest()
		{
			using func_t = decltype(&PlayerCharacter::HandlePositionPlayerRequest);
			static REL::Relocation<func_t> func{ REL::VariantID(146861, 2232905, 0xF03BD0) };  // VR: tested
			return func(this);
		}

		[[nodiscard]] bool Is1stPersonBiped(const BSTSmartPointer<BipedAnim>& a_biped) const
		{
			using func_t = decltype(&PlayerCharacter::Is1stPersonBiped);
			static REL::Relocation<func_t> func{ REL::RelocationID(200811, 2232948) };  // VR: tested
			return func(this, a_biped);
		}

		// Sets the player's level, as the console's setlevel does for the player.
		void RaiseLevelTo(std::uint32_t a_level)
		{
			using func_t = decltype(&PlayerCharacter::RaiseLevelTo);
			static REL::Relocation<func_t> func{ REL::RelocationID(699563, 2232969) };  // VR: tested
			return func(this, a_level);
		}

		void RemoveLastUsedPowerArmor()
		{
			using func_t = decltype(&PlayerCharacter::RemoveLastUsedPowerArmor);
			static REL::Relocation<func_t> func{ REL::RelocationID(1488486, 2233024) };
			return func(this);
		}

		void SelectPerk(TESFormID a_formID, std::int8_t a_rank = 0)
		{
			using func_t = decltype(&PlayerCharacter::SelectPerk);
			static REL::Relocation<func_t> func{ REL::RelocationID(1397326, 2232926) };
			return func(this, a_formID, a_rank);
		}

		// Has packages move the player instead of the controls, as Papyrus Game.SetPlayerAIDriven does.
		void SetAIControlledPackage(bool a_enable)
		{
			using func_t = decltype(&PlayerCharacter::SetAIControlledPackage);
			static REL::Relocation<func_t> func{ REL::RelocationID(1431972, 2233087) };  // VR: tested
			return func(this, a_enable);
		}

		// Sets the game's difficulty, as the pause menu does when it closes (a_force false, a_updateHardcoreSettings true).
		// A level of Survival or above is Survival, True Survival while the game's flag is set; an unchanged level does
		// nothing unless a_force. Sets the Game Difficulty stat and sends PlayerDifficultySettingChanged.
		void SetDifficultyLevel(DIFFICULTY_LEVEL a_level, bool a_force, bool a_updateHardcoreSettings)
		{
			using func_t = decltype(&PlayerCharacter::SetDifficultyLevel);
			static REL::Relocation<func_t> func{ REL::RelocationID(657344, 2233057) };  // VR: tested
			return func(this, a_level, a_force, a_updateHardcoreSettings);
		}

		/**
		 * Zeroes the timer of the first-person rotation offset's blend-out and sets its flag to a_blendingOut, but a flag that
		 * is clear is set by false too: only a second call with false clears it. On a mount the flag stays as it is.
		 */
		void SetBlendingOutFirstPersonRotationOffset(bool a_blendingOut)
		{
			using func_t = decltype(&PlayerCharacter::SetBlendingOutFirstPersonRotationOffset);
			static REL::Relocation<func_t> func{ REL::RelocationID(766372, 2233220) };  // VR: tested
			return func(this, a_blendingOut);
		}

		void SetEscaping(bool a_flag, bool a_escaped)
		{
			using func_t = decltype(&PlayerCharacter::SetEscaping);
			static REL::Relocation<func_t> func{ REL::RelocationID(25528, 2233142) };
			return func(this, a_flag, a_escaped);
		}

		// Turns god mode on or off, as the console's tgm does; the game keeps it across a load until it quits.
		static void SetGodMode(bool a_on)
		{
			using func_t = decltype(&PlayerCharacter::SetGodMode);
			static REL::Relocation<func_t> func{ REL::RelocationID(593915, 2232985) };  // VR: tested
			return func(a_on);
		}

		// Turns immortality on or off, as the console's tim does; the game keeps it across a load until it quits.
		static void SetImmortal(bool a_on)
		{
			using func_t = decltype(&PlayerCharacter::SetImmortal);
			static REL::Relocation<func_t> func{ REL::VariantID(61648, 2232987, 0xF0DB70) };  // VR: tested (the VR address library lacks it; the console's tim calls it)
			return func(a_on);
		}

		// Sets the perk points to spend (perkCount) and tells the Pip-Boy, as Game.AddPerkPoints does.
		void SetPerkCount(std::uint8_t a_count)
		{
			using func_t = decltype(&PlayerCharacter::SetPerkCount);
			static REL::Relocation<func_t> func{ REL::VariantID(616372, 2233187, 0xF26F70) };  // VR: tested (Game.AddPerkPoints's native calls it)
			return func(this, a_count);
		}

		void SetLastDialogueInput(uint32_t dialogueOption)
		{
			using func_t = decltype(&PlayerCharacter::SetLastDialogueInput);
			static REL::Relocation<func_t> func{ REL::RelocationID(696117, 2233190) };
			return func(this, dialogueOption);
		}

		void SetVATSCriticalCount(uint32_t a_critCount)
		{
			using func_t = decltype(&PlayerCharacter::SetVATSCriticalCount);
			static REL::Relocation<func_t> func{ REL::RelocationID(327338, 2233219) };
			return func(this, a_critCount);
		}

		void ShowPipboyLight(bool a_show, bool a_skipEffects)
		{
			using func_t = decltype(&PlayerCharacter::ShowPipboyLight);
			static REL::Relocation<func_t> func{ REL::RelocationID(1304102, 2233203) };
			return func(this, a_show, a_skipEffects);
		}

		// Stops a holotape; null stops currHolotape, which the Pip-Boy sets and PlayHolotape doesn't. Keeps currHolotape.
		void StopHolotape(BGSNote* a_holotape)
		{
			using func_t = decltype(&PlayerCharacter::StopHolotape);
			static REL::Relocation<func_t> func{ REL::RelocationID(1021305, 2233209) };  // VR: tested
			return func(this, a_holotape);
		}

		// Rolls for a lock without the minigame, against the player's skill; a failure costs a bobby pin. Says on the HUD how it
		// went or what is missing. True when the lock opened.
		bool TryUnlockObject(TESObjectREFR* a_ref, bool a_tryToPick)
		{
			using func_t = decltype(&PlayerCharacter::TryUnlockObject);
			static REL::Relocation<func_t> func{ REL::VariantID(1341574, 2233040, 0xF18920) };  // VR: tested
			return func(this, a_ref, a_tryToPick);
		}

		void TogglePipBoyLight(bool a_unk)
		{
			using func_t = decltype(&PlayerCharacter::TogglePipBoyLight);
			static REL::Relocation<func_t> func{ REL::RelocationID(520007, 2233201) };  // VR: tested
			return func(this, a_unk);
		}

		/**
		 * Has the player's process rebuild the player's 3D model (AIProcess::Update3dModel with the player, forced).
		 */
		void UpdatePlayer3D()
		{
			using func_t = decltype(&PlayerCharacter::UpdatePlayer3D);
			static REL::Relocation<func_t> func{ REL::RelocationID(894747, 2232941) };  // VR: tested
			return func(this);
		}

		// The skeleton's bone tree: the first child of the third-person 3D root.
		[[nodiscard]] BSFlattenedBoneTree* GetBoneTree() const
		{
			const auto root = loadedData ? loadedData->data3D.get() : nullptr;
			const auto node = root ? root->IsNode() : nullptr;
			return node ? FirstChildBoneTree(*node) : nullptr;
		}

		// The first-person skeleton's bone tree: the first child of firstPerson3D.
		[[nodiscard]] BSFlattenedBoneTree* GetFirstPersonBoneTree() const
		{
			const auto node = GetFirstPerson3D().get();
			return node ? FirstChildBoneTree(*node) : nullptr;
		}

		// firstPerson3D on every runtime (flat B78, VR FE8): a build for flat and VR at once lays the class out as
		// VR, so its firstPerson3D member is right on VR only.
		[[nodiscard]] NiPointer<NiNode>& GetFirstPerson3D() noexcept { return REL::RelocateMember<NiPointer<NiNode>>(this, 0xB78, 0xFE8); }

		[[nodiscard]] const NiPointer<NiNode>& GetFirstPerson3D() const noexcept { return REL::RelocateMember<const NiPointer<NiNode>>(this, 0xB78, 0xFE8); }

#ifdef ENABLE_FALLOUT_VR
		// The VR node table (vrNodes, VR 6E0), null on flat, where a build for flat and VR at once still has the
		// member but the game has no such table.
		[[nodiscard]] VRPlayerNodes* GetVRNodes() noexcept { return REL::Module::IsVR() ? &REL::RelocateMember<VRPlayerNodes>(this, 0x6E0) : nullptr; }

		[[nodiscard]] const VRPlayerNodes* GetVRNodes() const noexcept { return REL::Module::IsVR() ? &REL::RelocateMember<const VRPlayerNodes>(this, 0x6E0) : nullptr; }
#endif

	private:
		// A skeleton root's first child as its bone tree, through NiNode's runtime-switched children.
		[[nodiscard]] static BSFlattenedBoneTree* FirstChildBoneTree(const NiNode& a_root)
		{
			const auto& children = a_root.GetRuntimeData().children;
			return !children.empty() && children[0] ? static_cast<BSFlattenedBoneTree*>(children[0]->IsNode()) : nullptr;
		}

	public:
#ifdef ENABLE_FALLOUT_VR

		// The wand node of the left hand, whichever hand is primary (vrState.primaryWandHand, 0 for the left, which the
		// game keeps from bLeftHandedMode:VR).
		[[nodiscard]] NiNode* GetLeftHandWandNode() const
		{
			return vrState.primaryWandHand == 0 ? vrNodes.primaryWandNode : vrNodes.secondaryWandNode;
		}

		[[nodiscard]] NiNode* GetRightHandWandNode() const
		{
			return vrState.primaryWandHand == 0 ? vrNodes.secondaryWandNode : vrNodes.primaryWandNode;
		}

		// Fallout 4 VR only, no ID. Poses the first-person arm from the upper arm down so the hand holds *a_weapon
		// at *a_offsetNode. The player update calls it twice a frame (HookSites::Update1stPersonArm1 / 2).
		void Update1stPersonArm(NiNode** a_weapon, NiNode** a_offsetNode)
		{
			using func_t = decltype(&PlayerCharacter::Update1stPersonArm);
			static REL::Relocation<func_t> func{ REL::VariantID(0, 0, 0xEF6280) };  // VR: tested
			return func(this, a_weapon, a_offsetNode);
		}

		// Fallout 4 VR only, no ID. The world-space VR UI, run from the player update every frame on the main
		// thread. It drags vrState.uiAnchorYaw after where the head looks (uiHeadYaw) under the
		// fHmdRotationLag*:VRUI settings - trailing it, holding off for fHmdRotationLagDuration, then accelerating
		// at fHmdRotationLagRecoveryAcceleration up to fHmdRotationLagRecoveryMaxSpeed, and snapping it when the
		// head is further away than fHmdRotationLagMaxDistance (45 degrees) - and rebuilds vrNodes.hmdNode and
		// uprightHmdNode from it, which the HUD, the dialogue menu and the other world-space menus hang off.
		// Writing uiAnchorYaw after it runs points the whole UI there, built by the engine on the next frame; the
		// max distance still clamps it. The yaws are radians clockwise from +Y, as the player's angleZ.
		//
		// It is also the applier of the engine's snap turn. The snap entry points (VR 0x140EFA920 smoothed,
		// 0x140EFA980 instant with the comfort fade) only park a target in vrState.snapTurnTargetYaw behind the
		// flags at 12A4: bit 0x20 hands it to this function, and bit 0x40 is cleared only by the vanilla
		// thumbstick handler when the stick re-centres. Called while that handler is out of the loop (a menu
		// that blocks turning) the first call latches 0x40 and every later one is dropped; turn through
		// VRWorldData instead.
		//
		// The WS*Model menus' placement methods (slot 2 of WSHUDMenu, WSLootMenu, WSDialogueInputModel and ten
		// more) do not place a menu: they write its node's local transform from per-menu [VRUI] settings that
		// are all 0 (scale 1) for the dialogue menu, about three times a second on a worker thread.
		//
		// a_unk false only rebuilds and updates the UI roots from the current yaws; true also runs the yaw lag above.
		void UpdateVRUI(float a_deltaSeconds, bool a_unk)
		{
			using func_t = decltype(&PlayerCharacter::UpdateVRUI);
			static REL::Relocation<func_t> func{ REL::VariantID(0, 0, 0xEF7180) };  // VR: checked
			return func(this, a_deltaSeconds, a_unk);
		}

		// Fallout 4 VR only, no ID. Shows or hides the player's weapon, as the Pip-Boy and the pause menu do: a hide culls the weapon
		// bone at once; a show of a hidden weapon sets 12A3 bit 0x80 and arms unk8A8 (now + 0.5 s) and actionCooldown, and the player
		// update brings the weapon back when that runs out. Keeps the state in 12A4 bit 0x01.
		void SetWeaponShown(bool a_shown)
		{
			using func_t = decltype(&PlayerCharacter::SetWeaponShown);
			static REL::Relocation<func_t> func{ REL::VariantID(0, 0, 0xEF9E80) };  // VR: tested
			return func(this, a_shown);
		}

		/**
		 * Fallout 4 VR only, no ID. Makes the collision bodies under a_node the player's melee weapons: each gets the VR
		 * melee impact callback, and the subtree is enabled, collidable and keyframed in the cell's bhkWorld. The game does
		 * this for its melee nodes; a node with no collision or a player without a cell is left alone.
		 */
		void AttachMeleeCollision(NiAVObject* a_node)
		{
			using func_t = decltype(&PlayerCharacter::AttachMeleeCollision);
			static REL::Relocation<func_t> func{ REL::VariantID(0, 0, 0xF0AC60) };  // VR: tested
			return func(this, a_node);
		}

		/**
		 * Fallout 4 VR only, no ID. Undoes AttachMeleeCollision for the bodies under a_node, in a_world, or the cell's
		 * bhkWorld when it is null.
		 */
		void DetachMeleeCollision(NiAVObject* a_node, bhkWorld* a_world = nullptr)
		{
			using func_t = decltype(&PlayerCharacter::DetachMeleeCollision);
			static REL::Relocation<func_t> func{ REL::VariantID(0, 0, 0xF0AD90) };  // VR: tested
			return func(this, a_node, a_world);
		}
#endif

		/**
		* Sets the player's level.
		*/
		void SetLevel(std::uint16_t a_level)
		{
			using func_t = decltype(&PlayerCharacter::SetLevel);
			static REL::Relocation<func_t> func{ REL::RelocationID(1165377, 2232966) };  // VR: tested
			return func(this, a_level);
		}

		/**
		 * Whether the player may fast travel now; when not, a_reason gets the game's message. a_travelLocationID is the Pip-Boy map's
		 * ID of the destination, -1 for none in particular.
		 */
		[[nodiscard]] bool CanFastTravel(std::uint32_t a_travelLocationID, BSStringT<char>& a_reason)
		{
			using func_t = decltype(&PlayerCharacter::CanFastTravel);
			static REL::Relocation<func_t> func{ REL::RelocationID(82743, 2232916) };  // VR: tested
			return func(this, a_travelLocationID, a_reason);
		}

		/**
		 * Whether the AI, not the controls, drives the player.
		 */
		[[nodiscard]] bool GetUnderAIControl()
		{
			using func_t = decltype(&PlayerCharacter::GetUnderAIControl);
			static REL::Relocation<func_t> func{ REL::RelocationID(63719, 2233042) };  // VR: tested
			return func(this);
		}

		/**
		 * Whether the player may sleep or wait now; a_furniture is the bed or chair, or null. a_showMessage tells the player why not.
		 */
		[[nodiscard]] bool CanPassTime(TESObjectREFR* a_furniture, bool a_showMessage, bool a_allowWaitWhileJumping)
		{
			using func_t = decltype(&PlayerCharacter::CanPassTime);
			static REL::Relocation<func_t> func{ REL::RelocationID(763175, 2232915) };  // VR: tested
			return func(this, a_furniture, a_showMessage, a_allowWaitWhileJumping);
		}

		/**
		 * Has the engine move the player to a_target, which it copies, on a later frame, as a door or a fast travel does.
		 */
		void RequestPositionPlayer(const PLAYER_TARGET_LOC& a_target)
		{
			using func_t = decltype(&PlayerCharacter::RequestPositionPlayer);
			static REL::Relocation<func_t> func{ REL::RelocationID(949456, 2232913) };  // VR: tested
			return func(this, a_target);
		}

		[[nodiscard]] bool CanEnterIronSights()
		{
			using func_t = decltype(&PlayerCharacter::CanEnterIronSights);
			static REL::Relocation<func_t> func{ REL::RelocationID(1278889, 2233936) };  // VR: checked
			return func(this);
		}

		[[nodiscard]] bool CloseEnoughForPlayerToActivate(TESObjectREFR* a_ref)
		{
			using func_t = decltype(&PlayerCharacter::CloseEnoughForPlayerToActivate);
			static REL::Relocation<func_t> func{ REL::RelocationID(666830, 2233157) };  // VR: tested
			return func(this, a_ref);
		}

		/**
		 * Activates a reference as the activate button does with the one under the crosshair.
		 */
		bool ActivateReference(NiPointer<TESObjectREFR>& a_ref)
		{
			using func_t = decltype(&PlayerCharacter::ActivateReference);
			static REL::Relocation<func_t> func{ REL::RelocationID(785533, 2233039) };  // VR: tested
			return func(this, a_ref);
		}

		/**
		 * Puts the player's own marker on the map at a_position of a_place, a worldspace or an interior cell.
		 */
		void SetPlayerMapMarker(const NiPoint3& a_position, TESForm* a_place)
		{
			using func_t = decltype(&PlayerCharacter::SetPlayerMapMarker);
			static REL::Relocation<func_t> func{ REL::RelocationID(718111, 2233021) };  // VR: tested
			return func(this, a_position, a_place);
		}

		/**
		 * Takes the player's own marker off the map.
		 */
		void RemovePlayerMapMarker()
		{
			using func_t = decltype(&PlayerCharacter::RemovePlayerMapMarker);
			static REL::Relocation<func_t> func{ REL::RelocationID(451422, 2233022) };  // VR: tested
			return func(this);
		}

		/**
		 * Copies the handles of the player's map markers to a_markers.
		 */
		void GetMapMarkerArray(BSScrapArray<ObjectRefHandle>& a_markers)
		{
			using func_t = decltype(&PlayerCharacter::GetMapMarkerArray);
			static REL::Relocation<func_t> func{ REL::RelocationID(584286, 2233164) };  // VR: tested
			return func(this, a_markers);
		}

		/**
		 * Moves the player's behavior graph between the first and the third person's. DoShow1stPerson calls it.
		 */
		void SwitchBehaviorGraph()
		{
			using func_t = decltype(&PlayerCharacter::SwitchBehaviorGraph);
			static REL::Relocation<func_t> func{ REL::RelocationID(1209774, 2233239) };  // VR: checked
			return func(this);
		}

		/**
		 * Fast travels to a_marker, with the time it takes: a_target is where the player lands, its fastTravelDist FLT_MAX to have
		 * none counted. An over-encumbered player stays unless a perk allows it. The game asks CanFastTravel first.
		 */
		void FastTravel(TESObjectREFR* a_marker, PLAYER_TARGET_LOC& a_target)
		{
			using func_t = decltype(&PlayerCharacter::FastTravel);
			static REL::Relocation<func_t> func{ REL::VariantID(746423, 2232917, 0xF05A20) };  // VR: checked
			return func(this, a_marker, a_target);
		}

		/**
		 * Whether the player rides a mount that can fly to a_marker: in the player's own worldspace.
		 */
		[[nodiscard]] bool GetCanTravelToDestByFlyingMount(const ObjectRefHandle& a_marker)
		{
			using func_t = decltype(&PlayerCharacter::GetCanTravelToDestByFlyingMount);
			static REL::Relocation<func_t> func{ REL::RelocationID(151746, 2233227) };  // VR: tested
			return func(this, a_marker);
		}

		/**
		 * The player gives up its fight: the enemies who accept leave it, their crimes and alarms settled; the others fight on. Does
		 * nothing unless a crime was charged in the last ten seconds, nor while yieldTimer runs (ten minutes after a yield that
		 * worked). a_forDialogue, as a dialogue starts, has it done without the lines for it.
		 */
		void AttemptYield(bool a_forDialogue)
		{
			using func_t = decltype(&PlayerCharacter::AttemptYield);
			static REL::Relocation<func_t> func{ REL::RelocationID(1311362, 2233093) };  // VR: tested
			return func(this, a_forDialogue);
		}

		/**
		 * What putting the weapon away or drawing it means for a fight: nothing out of combat. With a_yield AttemptYield(false); else,
		 * after a yield tried in this combat, the faction of resistArrestCrime notes the time the player resisted arrest. It touches
		 * no weapon. The name is ours.
		 */
		void YieldOrResistArrest(bool a_yield)
		{
			using func_t = decltype(&PlayerCharacter::YieldOrResistArrest);
			static REL::Relocation<func_t> func{ REL::VariantID(441398, 2233094, 0xF203B0) };  // VR: tested
			return func(this, a_yield);
		}

		/**
		 * Ends the player's sleep or wait: places the actors, restores health after a sleep, sends the sleep or wait stop event and
		 * queues the autosave the setting asks for.
		 */
		void WakeUp()
		{
			using func_t = decltype(&PlayerCharacter::WakeUp);
			static REL::Relocation<func_t> func{ REL::RelocationID(1551767, 2232890) };  // VR: tested
			return func(this);
		}

		/**
		 * Shows the shield (or carried light) in the player's shield slot again, on the first and third person bodies.
		 */
		void ShowShield()
		{
			using func_t = decltype(&PlayerCharacter::ShowShield);
			static REL::Relocation<func_t> func{ REL::VariantID(1416942, 2232893, 0xF02B00) };  // VR: tested
			return func(this);
		}

		/**
		 * Hides the shield (or carried light) in the player's shield slot on both bodies, only while a weapon is out.
		 */
		void HideShield()
		{
			using func_t = decltype(&PlayerCharacter::HideShield);
			static REL::Relocation<func_t> func{ REL::VariantID(380570, 2232892, 0xF02980) };  // VR: tested
			return func(this);
		}

		/**
		 * Sets one of the player's face tints, as TESNPC::SetTintingData does an NPC's. Nothing before the player has tints.
		 */
		void SetTintingData(std::uint16_t a_tintID, float a_value, std::uint32_t a_color)
		{
			using func_t = decltype(&PlayerCharacter::SetTintingData);
			static REL::Relocation<func_t> func{ REL::RelocationID(802946, 2233185) };  // VR: tested
			return func(this, a_tintID, a_value, a_color);
		}

		/**
		 * Puts a quest stage's log entry on top of the player's journal; an entry it has already is left.
		 */
		void AddQuestStageItem(TESQuestStageItem* a_item)
		{
			using func_t = decltype(&PlayerCharacter::AddQuestStageItem);
			static REL::Relocation<func_t> func{ REL::RelocationID(272757, 2232994) };  // VR: tested
			return func(this, a_item);
		}

		/**
		 * Gives the player the quest's completion XP, with the quest complete message when the quest is one the HUD shows.
		 */
		void OnQuestCompleted(TESQuest& a_quest)
		{
			using func_t = decltype(&PlayerCharacter::OnQuestCompleted);
			static REL::Relocation<func_t> func{ REL::RelocationID(431359, 2232995) };  // VR: tested
			return func(this, a_quest);
		}

		/**
		 * Notes when the player last took a_topicInfo's speech challenge, for one that may be tried again after a while.
		 */
		void AddRepeatableSpeechChallengeTopicInfo(TESTopicInfo* a_topicInfo)
		{
			using func_t = decltype(&PlayerCharacter::AddRepeatableSpeechChallengeTopicInfo);
			static REL::Relocation<func_t> func{ REL::RelocationID(685352, 2233178) };  // VR: tested
			return func(this, a_topicInfo);
		}

		/**
		 * Whether the player, or what he rides, is inside the world's borders; true where nothing limits him, as in an interior.
		 * a_notReturning, which may be null, gets false only while he is outside and faces back in; it is left alone where nothing
		 * limits him.
		 */
		[[nodiscard]] bool CheckInBorderRegion(bool* a_notReturning)
		{
			using func_t = decltype(&PlayerCharacter::CheckInBorderRegion);
			static REL::Relocation<func_t> func{ REL::RelocationID(73143, 2233055) };  // VR: tested
			return func(this, a_notReturning);
		}

		/**
		 * Empties the list of the map markers around the player. UpdateMapMarkerArray fills it again.
		 */
		void ClearMapMarkerArray()
		{
			using func_t = decltype(&PlayerCharacter::ClearMapMarkerArray);
			static REL::Relocation<func_t> func{ REL::RelocationID(238606, 2233163) };  // VR: tested
			return func(this);
		}

		/**
		 * Gathers the map markers of the player's worldspace again when he changed it or the list is empty.
		 */
		void UpdateMapMarkerArray()
		{
			using func_t = decltype(&PlayerCharacter::UpdateMapMarkerArray);
			static REL::Relocation<func_t> func{ REL::VariantID(518370, 2233162, 0xF25A90) };  // VR: tested
			return func(this);
		}

		/**
		 * One frame of a held activation: activates what the player holds on to again.
		 */
		void DoLoopingActivate()
		{
			using func_t = decltype(&PlayerCharacter::DoLoopingActivate);
			static REL::Relocation<func_t> func{ REL::RelocationID(971669, 2233038) };  // VR: tested
			return func(this);
		}

		/**
		 * Has the player heal a downed follower: the command, and the animation when the player has the item for it. Only for one
		 * GetHealObjectForTarget knows an item for: the game crashes on another.
		 */
		void StartCommandHealTarget(Actor& a_target)
		{
			using func_t = decltype(&PlayerCharacter::StartCommandHealTarget);
			static REL::Relocation<func_t> func{ REL::RelocationID(807606, 2233215) };  // VR: tested
			return func(this, a_target);
		}

		/**
		 * The end of StartCommandHealTarget's animation: uses up the item and brings the follower back.
		 */
		void FinishCommandHealTarget()
		{
			using func_t = decltype(&PlayerCharacter::FinishCommandHealTarget);
			static REL::Relocation<func_t> func{ REL::RelocationID(261636, 2233216) };  // VR: tested
			return func(this);
		}

		/**
		 * What a new level brings: NPCs and leveled items that go by the player's level, and full health and action points.
		 */
		void FinishLevelUp()
		{
			using func_t = decltype(&PlayerCharacter::FinishLevelUp);
			static REL::Relocation<func_t> func{ REL::RelocationID(194884, 2232967) };  // VR: tested
			return func(this);
		}

		/**
		 * Whether an actor may start to talk to the player now: no furniture, V.A.T.S. or menu in the way.
		 */
		[[nodiscard]] bool GetCanForceGreet()
		{
			using func_t = decltype(&PlayerCharacter::GetCanForceGreet);
			static REL::Relocation<func_t> func{ REL::RelocationID(641467, 2233013) };  // VR: tested
			return func(this);
		}

		/**
		 * Lets the next actor greet the player at once: clears the greet timer and the flag.
		 */
		void ResetPlayerGreetFlag()
		{
			using func_t = decltype(&PlayerCharacter::ResetPlayerGreetFlag);
			static REL::Relocation<func_t> func{ REL::RelocationID(1439129, 2233012) };  // VR: tested
			return func(this);
		}

		/**
		 * Whether the player went through a load door a moment ago, when another activation of one is held back.
		 */
		[[nodiscard]] bool QIsBusyActivatingTeleportDoor()
		{
			using func_t = decltype(&PlayerCharacter::QIsBusyActivatingTeleportDoor);
			static REL::Relocation<func_t> func{ REL::RelocationID(1259575, 2233085) };  // VR: tested
			return func(this);
		}

		/**
		 * Turns the sprint that the button asks for on or off. SprintHandler calls it when the button goes down, after StopSneaking and
		 * only while the player may sprint; UpdateSprintInput does the rest each frame.
		 */
		void ToggleControllerSprint()
		{
			using func_t = decltype(&PlayerCharacter::ToggleControllerSprint);
			static REL::Relocation<func_t> func{ REL::RelocationID(1266044, 2233198) };  // VR: tested
			return func(this);
		}

		/**
		 * Activates what one wand points at (a_hand 0 left, 1 right, as primaryWandHand; 3 is ActivatePickRef), as the activate button of
		 * that hand does. False when there is nothing, on a mount, and for the secondary hand in power armor. FO4VR only; the name is ours.
		 */
		bool ActivatePickRefOfHand(std::uint32_t a_hand)
		{
			using func_t = decltype(&PlayerCharacter::ActivatePickRefOfHand);
			static REL::Relocation<func_t> func{ REL::VariantID(0, 0, 0xEF8B00) };  // VR: tested
			return func(this, a_hand);
		}

		/**
		 * Whether the player may activate a_ref beyond his reach, as he can a follower he gives orders to.
		 */
		[[nodiscard]] bool CanActivateAtADistance(TESObjectREFR* a_ref)
		{
			using func_t = decltype(&PlayerCharacter::CanActivateAtADistance);
			static REL::Relocation<func_t> func{ REL::VariantID(631841, 2233225, 0xF28F60) };  // VR: tested
			return func(this, a_ref);
		}

		/**
		 * Activates what the player looks at, or the place of his command to a follower, as the activate button does. With nothing
		 * there it plays the refusal's sound.
		 */
		bool ActivatePickRef()
		{
			using func_t = decltype(&PlayerCharacter::ActivatePickRef);
			static REL::Relocation<func_t> func{ REL::VariantID(547089, 2233037, 0xF181B0) };  // VR: checked
			return func(this);
		}

		/**
		 * Does the sprint's start or stop action by the button, how far the stick is pushed, the action points and the load. Once a
		 * frame; Actor::UpdateSprinting then keeps the sprint up.
		 */
		void UpdateSprintInput()
		{
			using func_t = decltype(&PlayerCharacter::UpdateSprintInput);
			static REL::Relocation<func_t> func{ REL::VariantID(153632, 2233272, 0xF2F630) };  // VR: checked
			return func(this);
		}

		/**
		 * Shows the player the experience he got and raises his level when it is enough. The actor value's callback calls it, so a
		 * mod only hooks it.
		 */
		void OnExperienceModified(float a_before, float a_added)
		{
			using func_t = decltype(&PlayerCharacter::OnExperienceModified);
			static REL::Relocation<func_t> func{ REL::RelocationID(569508, 2233291) };  // VR: tested
			return func(this, a_before, a_added);
		}

		/**
		 * The source of what the crosshair points at. FO4VR sends it only while the wands don't point (GetPrimaryPickRefEventSource); the
		 * base class's place in this header is the flat game's, so use this one there.
		 */
		[[nodiscard]] BSTEventSource<PickRefUpdateEvent>* GetPickRefEventSource() noexcept
		{
			return std::addressof(REL::RelocateMember<BSTEventSource<PickRefUpdateEvent>>(this, 0x5D0, 0x688));
		}

		/**
		 * The source of what the primary wand points at; null on flat.
		 */
		[[nodiscard]] BSTEventSource<PrimaryPickRefUpdateEvent>* GetPrimaryPickRefEventSource() noexcept
		{
			return REL::Module::IsVR() ? std::addressof(REL::RelocateMember<BSTEventSource<PrimaryPickRefUpdateEvent>>(this, 0x5D8)) : nullptr;
		}

		/**
		 * The source of what the secondary wand points at; null on flat.
		 */
		[[nodiscard]] BSTEventSource<SecondaryPickRefUpdateEvent>* GetSecondaryPickRefEventSource() noexcept
		{
			return REL::Module::IsVR() ? std::addressof(REL::RelocateMember<BSTEventSource<SecondaryPickRefUpdateEvent>>(this, 0x630)) : nullptr;
		}

		/**
		 * Has the player walk to a piece of furniture and use it, as its activation does: gives him a sit or sleep package, takes his
		 * controls and unequips what he holds. False, with a message, when it is taken. The name is FO4-CommonLib's.
		 */
		bool UseFurniture(TESObjectREFR* a_furniture)
		{
			using func_t = decltype(&PlayerCharacter::UseFurniture);
			static REL::Relocation<func_t> func{ REL::VariantID(1340894, 2232956, 0xF0BB30) };  // VR: checked
			return func(this, a_furniture);
		}

		/**
		 * Places the node of the held weapon by the animation and shows the model of the hand that fits it. FO4VR
		 * only; the name is ours.
		 */
		void UpdateHeldWeapon()
		{
			using func_t = decltype(&PlayerCharacter::UpdateHeldWeapon);
			static REL::Relocation<func_t> func{ REL::VariantID(0, 0, 0xEF5BE0) };  // VR: checked
			return func(this);
		}

		/**
		 * Takes hold of the object the player looks at, when it can be grabbed.
		 */
		void StartGrabObject()
		{
			using func_t = decltype(&PlayerCharacter::StartGrabObject);
			static REL::Relocation<func_t> func{ REL::VariantID(582188, 2233044, 0) };  // VR: broken (one argument more there)
			return func(this);
		}

		/**
		 * FO4VR's StartGrabObject: takes hold of what a hand points at.
		 */
		void StartGrabObjectVR(std::uint32_t a_hand)
		{
			using func_t = decltype(&PlayerCharacter::StartGrabObjectVR);
			static REL::Relocation<func_t> func{ REL::VariantID(0, 0, 0xF18EE0) };  // VR: checked
			return func(this, a_hand);
		}

		/**
		 * CreateMouseSpring for one hand. FO4VR only. a_distance counts only without a_object: with one it is worked out, from the hand to
		 * a_point for GrabbingType::kNormal and to the center of mass for the others.
		 */
		[[nodiscard]] bool CreateHandMouseSpring(std::uint32_t a_hand, TESObjectREFR* a_ref, GrabbingType a_type, float a_distance, NiAVObject* a_object, const NiPoint3& a_point)
		{
			using func_t = decltype(&PlayerCharacter::CreateHandMouseSpring);
			static REL::Relocation<func_t> func{ REL::VariantID(0, 0, 0xF19250) };  // VR: tested
			return func(this, a_hand, a_ref, a_type, a_distance, a_object, a_point);
		}

		/**
		 * Turns the Pip-Boy on the wrist on and off by whether the player looks at it. FO4VR only; the name is ours.
		 */
		void UpdatePipboyLook()
		{
			using func_t = decltype(&PlayerCharacter::UpdatePipboyLook);
			static REL::Relocation<func_t> func{ REL::VariantID(0, 0, 0xEF67B0) };  // VR: checked
			return func(this);
		}

		/**
		 * Writes currentFade and currentDecalFade of the fade node that the shader property of each shape under an object names:
		 * all that is under the same fade node fades with it. The result is always false. FO4VR only; the name is ours.
		 */
		static bool SetGeometryFade(NiAVObject* a_object, const float& a_fade)
		{
			using func_t = decltype(&PlayerCharacter::SetGeometryFade);
			static REL::Relocation<func_t> func{ REL::VariantID(0, 0, 0xF4B270) };  // VR: checked
			return func(a_object, a_fade);
		}

		/**
		 * Finds the nodes of the player's room and hands for vrNodes and fills the lists of menu names at 1250. Once:
		 * it does nothing when vrNodes is filled. FO4VR only; the name is ours.
		 */
		void SetupVRNodes()
		{
			using func_t = decltype(&PlayerCharacter::SetupVRNodes);
			static REL::Relocation<func_t> func{ REL::VariantID(0, 0, 0xEF21A0) };  // VR: checked
			return func(this);
		}

		/**
		 * Keeps homingTarget: with a weapon whose shots home and VATS closed, the actor under the crosshair becomes the target
		 * while the player aims, and is forgotten when it is dead or was lost for longer than a setting. Without such a weapon,
		 * or in VATS, there is no target.
		 */
		void UpdateHomingTargetActor()
		{
			using func_t = decltype(&PlayerCharacter::UpdateHomingTargetActor);
			static REL::Relocation<func_t> func{ REL::VariantID(689133, 2233941, 0xF7A600) };  // VR: tested
			return func(this);
		}

		/**
		 * Picks the actor the auto aim helps with. A a_maxDistance of 0 takes the setting. Only with bAutoAimEnabled.
		 */
		void UpdateAutoAimActor(float a_maxDistance, bool a_screenPercentage)
		{
			using func_t = decltype(&PlayerCharacter::UpdateAutoAimActor);
			static REL::Relocation<func_t> func{ REL::VariantID(395197, 2233942, 0xF7A870) };  // VR: checked
			return func(this, a_maxDistance, a_screenPercentage);
		}

		/**
		 * The player's part of the camera's step: turns the body to the view and moves the camera on.
		 */
		void UpdateCamera()
		{
			using func_t = decltype(&PlayerCharacter::UpdateCamera);
			static REL::Relocation<func_t> func{ REL::VariantID(775548, 2232922, 0xF07720) };  // VR: tested
			return func(this);
		}

		/**
		 * Finds what the player can activate now, through the ViewCaster.
		 */
		void UpdatePickRef()
		{
			using func_t = decltype(&PlayerCharacter::UpdatePickRef);
			static REL::Relocation<func_t> func{ REL::VariantID(37890, 2233116, 0xF210E0) };  // VR: checked
			return func(this);
		}

		/**
		 * The scene the player takes part in now, else the one kept for the dialogue camera; null without either.
		 */
		[[nodiscard]] BGSScene* QSceneAllowsDialogueCamera()
		{
			using func_t = decltype(&PlayerCharacter::QSceneAllowsDialogueCamera);
			static REL::Relocation<func_t> func{ REL::RelocationID(1059149, 2206932) };  // VR: checked
			return func(this);
		}

		/**
		 * Collects the actors of high process whose health or name the HUD may show: those that the recon scope has marked, and those that
		 * fight the player within the distance of hostile enemies.
		 */
		void FindActorsToDisplayOnTheHUD()
		{
			using func_t = decltype(&PlayerCharacter::FindActorsToDisplayOnTheHUD);
			static REL::Relocation<func_t> func{ REL::RelocationID(1095403, 2233931) };  // VR: checked
			return func(this);
		}

		/**
		 * Does nothing: skills are gone from this game, and the function is empty on every version.
		 */
		void IncrementSkill(ActorValueInfo* a_skill, std::uint32_t a_count)
		{
			using func_t = decltype(&PlayerCharacter::IncrementSkill);
			static REL::Relocation<func_t> func{ REL::RelocationID(581507, 2718485) };  // VR: checked
			return func(this, a_skill, a_count);
		}

		/**
		 * The main thread's part of the player's update. The flat games pass on to another function, which reads the
		 * argument.
		 */
		void UpdateMainThread()
		{
			using func_t = decltype(&PlayerCharacter::UpdateMainThread);
			static REL::Relocation<func_t> func{ REL::VariantID(1134912, 2233008, 0xF112B0) };  // VR: checked
			return func(this);
		}

		/**
		 * Whether an actor is one of the player's followers.
		 */
		[[nodiscard]] bool IsPlayerFollower(Actor* a_actor)
		{
			using func_t = decltype(&PlayerCharacter::IsPlayerFollower);
			static REL::Relocation<func_t> func{ REL::RelocationID(1580603, 2233075) };  // VR: tested
			return func(this, a_actor);
		}

		/**
		 * Lets a number of hours go by at once, as waiting does, without its menu. Without a_allowAutosave the autosaves of waiting and
		 * sleeping are held back.
		 */
		void PassTime(std::int32_t a_hours, bool a_allowAutosave)
		{
			using func_t = decltype(&PlayerCharacter::PassTime);
			static REL::Relocation<func_t> func{ REL::RelocationID(1005712, 2232891) };  // VR: tested
			return func(this, a_hours, a_allowAutosave);
		}

		/**
		 * Sets the charge of the VATS critical bar, kept between 0 and a full bar.
		 */
		void SetVATSCriticalCharge(float a_charge)
		{
			using func_t = decltype(&PlayerCharacter::SetVATSCriticalCharge);
			static REL::Relocation<func_t> func{ REL::RelocationID(593606, 2233218) };  // VR: tested
			return func(this, a_charge);
		}

		/**
		 * Whether an objective of a quest that is tracked is shown.
		 */
		[[nodiscard]] bool HasActiveQuests() const
		{
			using func_t = decltype(&PlayerCharacter::HasActiveQuests);
			static REL::Relocation<func_t> func{ REL::RelocationID(587858, 2232997) };  // VR: tested
			return func(this);
		}

		/**
		 * Whether what holds the player's feet up is a workshop object or furniture, 20 units or more below the player. 1.10.984 and
		 * later have it inlined in the player's update: a hook on it sees nothing there.
		 */
		[[nodiscard]] bool IsStandingOnFurniture()
		{
			using func_t = decltype(&PlayerCharacter::IsStandingOnFurniture);
			static REL::Relocation<func_t> func{ REL::VariantID(195746, 2233088, 0xF1F3E0) };  // VR: checked
			return func(this);
		}

		/**
		 * All the bounty the player ever got with a faction, violent and nonviolent crimes together. Paying it off takes nothing away;
		 * what he owes now is GetCrimeGoldValue.
		 */
		[[nodiscard]] std::uint32_t GetTotalAccumulatedCrimeGold(const TESFaction* a_faction) const
		{
			using func_t = decltype(&PlayerCharacter::GetTotalAccumulatedCrimeGold);
			static REL::Relocation<func_t> func{ REL::VariantID(1217063, 2233127, 0xF227E0) };  // VR: tested
			return func(this, a_faction);
		}

		/**
		 * The reference the player bumps into now, not the one it stands on. Null without one.
		 */
		[[nodiscard]] TESObjectREFR* GetBumpedRef()
		{
			using func_t = decltype(&PlayerCharacter::GetBumpedRef);
			static REL::Relocation<func_t> func{ REL::VariantID(714167, 2233089, 0xF1F4A0) };  // VR: checked
			return func(this);
		}

		/**
		 * Where an item the player drops would appear: in front of the eyes, short of what is in the way. a_advanceRotation turns the next
		 * drop a little further, so that several don't land on each other. a_allowBackup allows a place that isn't clear.
		 */
		bool GetDropPoint(TESBoundObject* a_object, NiPoint3& a_point, bool a_allowBackup, bool a_advanceRotation)
		{
			using func_t = decltype(&PlayerCharacter::GetDropPoint);
			static REL::Relocation<func_t> func{ REL::RelocationID(1390497, 2233047) };  // VR: tested
			return func(this, a_object, a_point, a_allowBackup, a_advanceRotation);
		}

		/**
		 * Works out whether the player is in high speed loading, which he is while he rides an actor that flies outside. Cells load without
		 * their small references and grass then; when it ends this queues them.
		 */
		void UpdateHighSpeedLoadingFlag()
		{
			using func_t = decltype(&PlayerCharacter::UpdateHighSpeedLoadingFlag);
			static REL::Relocation<func_t> func{ REL::VariantID(999772, 2233199, 0xF273D0) };  // VR: checked
			return func(this);
		}

		// members
#ifdef ENABLE_FALLOUT_VR
		// f4sevr-port: VR layout, read out of Fallout4VR.exe 1.2.72's PlayerCharacter ctor (0xEED4F0),
		// which walks the members in declaration order. Two blocks of VR-only state bracket the two
		// locks below; with the 0xB8 of extra base subobjects they make up the shift the rest carries.
		// The 0xB8 comes first, because this header declares the flat game's bases: the compiler ends them
		// at 628, while VR's own bases run to 6E0. Only then does the node table start.
		//
		// What each block holds is documented on VRPlayerState.
		std::byte     vrExtraBases[0xB8];  // 628 (VR only), the bases this header cannot express
		VRPlayerNodes vrNodes;             // VR 6E0
		VRPlayerState vrState;             // VR 840, through VR 9D0
#endif
		BSSpinLock actorToDisplayOnHUDLock;  // flat: 628  vr: 9D0
		BSSpinLock questTargetLock;          // flat: 630  vr: 9D8
#ifdef ENABLE_FALLOUT_VR
		// f4sevr-port: the second VR-only block takes the shift to 0x478. It drops back to 0x470 at
		// lastKnownGoodPosition: the 8 bytes flat pads for its alignment (6F8 -> 700) are already there
		// in VR, where factionOwnerFriendsMap ends on B70.
		std::byte vrPlayerStateMid[0xD0];  // 9E0 (VR only), through VR AB0
#endif
		BSTHashMap<const TESFaction*, CrimeGoldStruct>                crimeGoldMap;                      // flat: 638  vr: AB0
		BSTHashMap<const TESFaction*, StolenItemValueStruct>          stolenItemValueMap;                // 668
		PlayerCoverData                                               coverData;                         // 698
		ObjectRefHandle                                               commandWaitMarker;                 // 6C4
		BSTHashMap<const TESFaction*, FriendshipFactionsStruct>       factionOwnerFriendsMap;            // 6C8
		NiPoint3A                                                     lastKnownGoodPosition;             // flat: 700  vr: B70
		NiPoint3A                                                     lastKnownGoodNavmeshPosition;      // 710
		NiPoint3                                                      bulletAutoAim;                     // 720
		NiPoint3                                                      cachedVelocity;                    // 72C
		BSTArray<ObjectRefHandle>                                     currentMapMarkers;                 // 738
		BSTArray<BSTTuple<NiPoint3, AITimeStamp>>                     velocityArray;                     // 750
		BSTArray<ProjectileHandle>                                    runesCast;                         // 768
		BSTArray<TESImageSpaceModifier*>                              animationImageSpaceModifiers;      // 78-
		BSTArray<ImageSpaceModifierInstanceForm*>                     animationImageSpaceInstances;      // 798
		BSTArray<BSTTuple<NiPointer<NiLight>, bool>>                  playerLights;                      // 7B0
		BSSimpleList<TESQuestStageItem*>                              questLog;                          // 7C8
		BSTArray<BGSInstancedQuestObjective>                          objectives;                        // 7D8
		BSTHashMap<TESQuest*, QuestTargetArray*>                      questTargets;                      // 7F0
		BSTHashMap<std::uint32_t, SayOnceTimeStampStruct>             currentSayOnceInfosMap;            // 820
		BSTHashMap<std::uint32_t, SayOnceTimeStampStruct>             currentSpeechRepeatMap;            // 850
		BSSimpleList<ObjectRefHandle>                                 droppedRefList;                    // 880
		NiTMap<std::uint32_t, std::uint8_t>                           randomDoorSpaceMap;                // 890
		TESWorldSpace*                                                cachedWorldspace;                  // 8B0
		NiPoint3                                                      exteriorPosition;                  // 8B8
		BSTSmallArray<SubgraphHandle, 2>                              pipboyAnimSubGraph;                // 8C8
		PLAYER_TARGET_LOC                                             queuedTargetLoc;                   // 8E8
		PLAYER_TARGET_LOC                                             queuedFlightLoc;                   // 948
		NiPoint3A                                                     flightGridCenter;                  // 9B0
		BSPathingSolution*                                            flightMountPathingSolution;        // 9C0
		const TESObjectCELL*                                          flightMountPreloadCell;            // 9C8
		BSSoundHandle                                                 magicFailureSound;                 // 9D0
		BSTArray<std::uint32_t>                                       rumorTopicInfoList;                // 9D8
		std::uint32_t                                                 testChallangeInfoID;               // 9F0
		DialoguePackage*                                              closestConversation;               // 9F8
		DialoguePackage*                                              aiConversationRunning;             // A00
		std::int32_t                                                  numberofStealWarnings;             // A08
		float                                                         stealWarningTimer;                 // A0C
		std::int32_t                                                  numberofPickpocketWarnings;        // A10
		float                                                         pickPocketWarningTimer;            // A14
		AITimeStamp                                                   warnToLeaveTimeStamp;              // A18
		AITimeStamp                                                   usingTeleportDoorTimeStamp;        // A1C
		NiPointer<ImageSpaceModifierInstanceDOF>                      ironsightsDOFInstance;             // A20
		TESFaction*                                                   currentPrisonFaction;              // A28
		std::uint32_t                                                 jailSentence;                      // A30
		NiPointer<NiAVObject>                                         autoAimDebugSphere;                // A38
		BGSNote*                                                      currHolotape;                      // A40
		BSSoundHandle                                                 soundHand;                         // A48
		std::int32_t                                                  vampireFeedDetection;              // A50
		std::uint32_t                                                 mapMarkerIterator;                 // A54
		ObjectRefHandle                                               forceActivateRef;                  // A58
		ObjectRefHandle                                               loopingActivateRef;                // A5C
		std::uint32_t                                                 dialogueCameraLastSceneID;         // A60
		PlayerActionObject                                            playerActionObjects[15];           // A64
		REX::EnumSet<PLAYER_ACTION, std::int32_t>                     mostRecentAction;                  // B18
		ActorHandle                                                   actorDoingPlayerCommand;           // B1C
		BSTValueEventSource<PlayerCommandTypeEvent>                   playerCurrentCommandType;          // B20
		BSTArray<hkRefPtr<hknpBSMouseSpringAction>>                   grabSprings;                       // B38
		NiPoint3                                                      grabUserRotation;                  // B50
		ObjectRefHandle                                               grabbedObject;                     // B5C
		float                                                         grabObjectWeight;                  // B60
		float                                                         grabDistance;                      // B64
		std::uint32_t                                                 secondsToSleepPerUpdate;           // B68
		std::uint32_t                                                 sleepSeconds;                      // B6C
		BSTSmartPointer<BipedAnim>                                    firstPersonBipedAnim;              // flat: B70  vr: FE0
		NiPointer<NiNode>                                             firstPerson3D;                     // B78
		NiAVObject*                                                   firstPersonTorso;                  // B80
		NiAVObject*                                                   firstPersonEye;                    // B88
		float                                                         eyeHeight;                         // B90
		float                                                         greetTimer;                        // B94
		float                                                         encumberedTimer;                   // B98
		float                                                         powerAttackTimer;                  // B9C
		float                                                         autoReloadTimer;                   // BA0
		float                                                         pivotToFaceCamera;                 // BA4
		std::int32_t                                                  hourstosleep;                      // BA8
		std::int32_t                                                  amountStolenSold;                  // BAC
		std::uint32_t                                                 valueStolen;                       // BB0
		ActorHandle                                                   lastRiddenMount;                   // BB4
		ActorHandle                                                   lightTarget;                       // BB8
		float                                                         sortActorDistanceTimer;            // BBC
		float                                                         sitHeadingDelta;                   // BC0
		ObjectRefHandle                                               playerMapMarker;                   // BC4
		TeleportPath*                                                 playerMarkerPath;                  // BC8
		std::uint32_t                                                 skillTrainingsThisLevel;           // BD0
		TESClass*                                                     defaultClass;                      // BD8
		std::uint32_t                                                 crimeCounts[7];                    // BE0
		AlchemyItem*                                                  pendingPoison;                     // C00
		std::time_t                                                   lastPlayingTimeUpdate;             // C08
		std::time_t                                                   totalPlayingTime;                  // C10
		std::uint32_t                                                 characterSeed;                     // C18
		TESForm*                                                      lastKnownGoodLocation;             // C20
		NiPointer<BSLight>                                            firstPersonLight;                  // C28
		NiPointer<BSLight>                                            thirdPersonLight;                  // C30
		NiPointer<BSLight>                                            pipboyLight;                       // C38
		NiPointer<NiLight>                                            niPipboyLight;                     // C40
		float                                                         dropAngleMod;                      // C48
		float                                                         lastDropAngleMod;                  // C4C
		BSTValueEventSource<PlayerAutoAimActorEvent>                  autoAimActor;                      // C50
		ObjectRefHandle                                               homingTarget;                      // C68
		float                                                         homingTargetTimer;                 // C6C
		NiPointer<NiAVObject>                                         targeted3D;                        // C70
		CombatGroup*                                                  combatGroup;                       // C78
		BSTArray<ActorHandle>                                         actorsToDisplayOnTheHUD;           // C80
		BSTArray<EquippedItem>                                        lastOneHandItems;                  // C98
		std::uint32_t                                                 teammateCount;                     // CB0
		float                                                         combatTimer;                       // CB4
		float                                                         yieldTimer;                        // CB8
		float                                                         chaseTimer;                        // CBC
		float                                                         drawSheatheSafetyTimer;            // CC0
		std::uint32_t                                                 activeCombatantCount;              // CC4
		BGSLocation*                                                  currentLocation;                   // CC8
		AITimeStamp                                                   cachedVelocityTimeStamp;           // CD0
		float                                                         telekinesisDistance;               // CD4
		float                                                         commandTimer;                      // CD8
		float                                                         dialogueCameraChangeRate;          // CDC
		float                                                         fireWeaponEventTimer;              // CE0
		REX::EnumSet<DEFAULT_OBJECT, std::int32_t>                    animationObjectAction;             // CE4
		REX::EnumSet<GrabbingType, std::int32_t>                      grabType;                          // CE8
		ActorHandle                                                   assumedIdentity;                   // CEC
		std::int8_t                                                   murder;                            // CF0
		std::int8_t                                                   perkCount;                         // CF1
		std::int8_t                                                   byCharGenFlag;                     // CF2
		Crime*                                                        resistArrestCrime;                 // CF8
		BGSCharacterTint::Entries*                                    tintingData;                       // D00
		BGSTextureSet*                                                complexion;                        // D08
		TESRace*                                                      charGenRace;                       // D10
		EffectSetting*                                                currentAlchemyEffect;              // D18
		ItemChange*                                                   currentTemperingInventoryItem;     // D20
		TESObjectREFR*                                                commandTarget;                     // D28
		TESObjectREFR*                                                walkThroughDoor;                   // D30
		REX::EnumSet<COMMAND_TYPE, std::int32_t>                      currentCommand;                    // D38
		REX::EnumSet<SCENE_ACTION_PLAYER_RESPONSE_TYPE, std::int32_t> playerDialogueInput;               // D3C
		ActorValueInfo*                                               stimpakTarget;                     // D40
		float                                                         vatsCriticalCharge;                // D48
		std::uint32_t                                                 vatsCriticalCount;                 // D4C
		std::uint32_t                                                 maxVATSCriticalCount;              // D50
		float                                                         timeBlendingOutFirstPersonOffset;  // D54
		ActorHandle                                                   lastMagnetismActor;                // D58
		NiPoint3                                                      magnetismActorPos;                 // D5C
		ObjectRefHandle                                               workstationBeingLeft;              // D68
		ActorHandle                                                   actorLeavingWorkstation;           // D6C
		BGSScene*                                                     allowDialogueCameraScene;          // D70
		ActorHandle                                                   helloActor;                        // D78
		TESObjectREFR*                                                weaponAmmoRef;                     // D80
		std::int32_t                                                  equippingAmmoCount;                // D88
		float                                                         dialogueCameraResumeTimer;         // D8C
		ObjectRefHandle                                               lastUsedPowerArmor;                // D90
		TeleportPath*                                                 lastUsedPowerArmorMarkerPath;      // D98
		TESObjectWEAP*                                                lastUsedThrownWeapon;              // DA0
		BSSoundHandle                                                 powerArmorInteriorSoundHandle;     // DA8
		BSTArray<BSTTuple<ObjectRefHandle, float>>                    lockedTerminals;                   // DB0
		BSTArray<BSTTuple<std::int32_t, std::int32_t>>                boneMapping1stTo3rd;               // DC8
#ifdef ENABLE_FALLOUT_VR
		BSTArray<BSFixedString> unk1250;  // VR 1250 - names of menus; 0xF00260 asks if one is open
		BSTArray<BSFixedString> unk1268;  // VR 1268 - the Pip-Boy's and the terminals' menus; as unk1250, outside power armor
#endif
		BSTOptional<XPChangeData> syncedXPChange;                       // DE0, VR 1280
		std::int32_t              queuedSwitch: 1;                      // DF4:00
		std::uint32_t             charGenHUDMode;                       // DF8
		bool                      insideMemoryHUDMode: 1;               // DFC:0
		bool                      xpSyncedWithHUDNotification: 1;       // DFC:1
		bool                      travelUseDoor: 1;                     // DFC:2
		bool                      transporting: 1;                      // DFC:3
		bool                      overAutoAimTarget: 1;                 // DFC:4
		bool                      showQuestItemsInInventory: 1;         // DFC:5
		bool                      hostileDetection: 1;                  // DFC:6
		bool                      escaping: 1;                          // DFC:7
		bool                      forceQuestTargetRepath: 1;            // DFD:0
		bool                      speaking: 1;                          // DFD:1
		bool                      isSleeping: 1;                        // DFD:2
		bool                      actorinSneakRange: 1;                 // DFD:3
		bool                      greetingPlayer: 1;                    // DFD:4
		bool                      beenAttacked: 1;                      // DFD:5
		bool                      allowEGMCacheClear: 1;                // DFD:6
		bool                      aiControlledToPos: 1;                 // DFD:7
		bool                      aiControlledFromPos: 1;               // DFE:0
		bool                      aiControlledPackage: 1;               // DFE:1
		bool                      returnToLastKnownGoodPosition: 1;     // DFE:2
		bool                      beingChased: 1;                       // DFE:3
		bool                      is3rdPersonModelShown: 1;             // DFE:4
		bool                      hideFirstPersonGeometry: 1;           // DFE:5
		bool                      insufficientChargeMessageShownL: 1;   // DFE:6
		bool                      insufficientChargeMessageShownR: 1;   // DFE:7
		bool                      target3DDistant: 1;                   // DFF:0
		bool                      playerInCombat: 1;                    // DFF:1
		bool                      attemptedYieldInCurrentCombat: 1;     // DFF:2
		bool                      currentAlchemyIsPoison: 1;            // DFF:3
		bool                      positioning: 1;                       // DFF:4
		bool                      crimeReporting: 1;                    // DFF:5
		bool                      healthTutorialShown: 1;               // DFF:6
		bool                      magickaTutorialShown: 1;              // DFF:7
		bool                      staminaTutorialShown: 1;              // E00:0
		bool                      goToJailQueued: 1;                    // E00:1
		bool                      doorAutosaveQueued: 1;                // E00:2
		bool                      sprintToggled: 1;                     // E00:3
		bool                      useHighSpeedLoading: 1;               // E00:4
		bool                      sceneActionActive: 1;                 // E00:5
		bool                      sayingHello: 1;                       // E00:6
		bool                      disabledRadio: 1;                     // E00:7
		bool                      updateAutoAimActor: 1;                // E01:0
		bool                      autoReload: 1;                        // E01:1
		bool                      usingScopeWithOverlay: 1;             // E01:2
		bool                      steadyingWeapon: 1;                   // E01:3
		bool                      speechChallengeReward: 1;             // E01:4
		bool                      blendOutFirstPersonOffset: 1;         // E01:5
		bool                      dialogueCameraConsiderResume: 1;      // E01:6
		bool                      shouldFollowerSupressIdleChatter: 1;  // E01:7
		bool                      idleChatter: 1;                       // E02:0
		bool                      switchingPerspectives: 1;             // E02:1
		bool                      onElevator: 1;                        // E02:2
		bool                      sayCommandResponse: 1;                // E02:3
		bool                      inLooksMenu: 1;                       // E02:4
		bool                      playingTimeFrozen: 1;                 // E02:5
		bool                      everModded: 1;                        // E02:6
#ifdef ENABLE_FALLOUT_VR
		// FO4VR's own flags. Logged frame by frame in game, and read from the code where an address is given:
		//   12A3 & 0x02  flips every frame
		//   12A3 & 0x40  clear while a weapon is drawn
		//   12A3 & 0x80  set for half a second after a full-screen menu closes
		//   12A4 & 0x01  the weapon is shown (SetWeaponShown): 0 while a menu owns the view (lockpicking, crafting, the Pip-Boy)
		//   12A4 & 0x20  the snap turn is handed to UpdateVRUI
		//   12A4 & 0x40  a snap turn is asked for (0xEFA980), until the stick is centred again
		//   12A5 & 0x02  set by the player's update (0xF16A70), with the Pip-Boy and melee work that arms
		//                VRPlayerState::actionCooldown
		std::uint8_t unk12A3;  // VR 12A3
		std::uint8_t unk12A4;  // VR 12A4
		std::uint8_t unk12A5;  // VR 12A5
#endif
	};
#ifdef ENABLE_FALLOUT_VR
	// f4sevr-port: VR layout, read from Fallout4VR.exe 1.2.72. The singleton is allocated 0x12B0 bytes
	// (at 0x140D8A308), not the 0x1280 a flat 0xE10 plus the 0x470 shift would give.
	static_assert(sizeof(PlayerCharacter) == 0x12B0);
	// The locks bracket the second VR block: 0x140F792E0 takes 9D0 around actorsToDisplayOnTheHUD at
	// 10F0, 0x1405101B0 takes 9D8 around questTargets at C60.
	// vrNodes is the one member whose own offset the size asserts cannot vouch for: it sits inside the
	// VR-only run, so misplacing it leaves every other offset and sizeof intact.
	static_assert(offsetof(PlayerCharacter, vrNodes) == 0x6E0);

	// Every member VR offset, generated from the flat offsets above plus the shift this file
	// documents, then checked against what the constructor at 0xEED4F0 actually writes. They are
	// spelled out rather than summarised because a single wrong type size would slide everything
	// after it while sizeof still matched, which is how this layout hid a bad offset before.
	static_assert(offsetof(PlayerCharacter, actorToDisplayOnHUDLock) == 0x9D0);
	static_assert(offsetof(PlayerCharacter, questTargetLock) == 0x9D8);
	static_assert(offsetof(PlayerCharacter, crimeGoldMap) == 0xAB0);
	static_assert(offsetof(PlayerCharacter, stolenItemValueMap) == 0xAE0);
	static_assert(offsetof(PlayerCharacter, coverData) == 0xB10);
	static_assert(offsetof(PlayerCharacter, commandWaitMarker) == 0xB3C);
	static_assert(offsetof(PlayerCharacter, factionOwnerFriendsMap) == 0xB40);
	static_assert(offsetof(PlayerCharacter, lastKnownGoodPosition) == 0xB70);
	static_assert(offsetof(PlayerCharacter, lastKnownGoodNavmeshPosition) == 0xB80);
	static_assert(offsetof(PlayerCharacter, bulletAutoAim) == 0xB90);
	static_assert(offsetof(PlayerCharacter, cachedVelocity) == 0xB9C);
	static_assert(offsetof(PlayerCharacter, currentMapMarkers) == 0xBA8);
	static_assert(offsetof(PlayerCharacter, velocityArray) == 0xBC0);
	static_assert(offsetof(PlayerCharacter, runesCast) == 0xBD8);
	static_assert(offsetof(PlayerCharacter, animationImageSpaceInstances) == 0xC08);
	static_assert(offsetof(PlayerCharacter, playerLights) == 0xC20);
	static_assert(offsetof(PlayerCharacter, questLog) == 0xC38);
	static_assert(offsetof(PlayerCharacter, objectives) == 0xC48);
	static_assert(offsetof(PlayerCharacter, questTargets) == 0xC60);
	static_assert(offsetof(PlayerCharacter, currentSayOnceInfosMap) == 0xC90);
	static_assert(offsetof(PlayerCharacter, currentSpeechRepeatMap) == 0xCC0);
	static_assert(offsetof(PlayerCharacter, droppedRefList) == 0xCF0);
	static_assert(offsetof(PlayerCharacter, randomDoorSpaceMap) == 0xD00);
	static_assert(offsetof(PlayerCharacter, cachedWorldspace) == 0xD20);
	static_assert(offsetof(PlayerCharacter, exteriorPosition) == 0xD28);
	static_assert(offsetof(PlayerCharacter, pipboyAnimSubGraph) == 0xD38);
	static_assert(offsetof(PlayerCharacter, queuedTargetLoc) == 0xD58);
	static_assert(offsetof(PlayerCharacter, queuedFlightLoc) == 0xDB8);
	static_assert(offsetof(PlayerCharacter, flightGridCenter) == 0xE20);
	static_assert(offsetof(PlayerCharacter, flightMountPathingSolution) == 0xE30);
	static_assert(offsetof(PlayerCharacter, flightMountPreloadCell) == 0xE38);
	static_assert(offsetof(PlayerCharacter, magicFailureSound) == 0xE40);
	static_assert(offsetof(PlayerCharacter, rumorTopicInfoList) == 0xE48);
	static_assert(offsetof(PlayerCharacter, testChallangeInfoID) == 0xE60);
	static_assert(offsetof(PlayerCharacter, closestConversation) == 0xE68);
	static_assert(offsetof(PlayerCharacter, aiConversationRunning) == 0xE70);
	static_assert(offsetof(PlayerCharacter, numberofStealWarnings) == 0xE78);
	static_assert(offsetof(PlayerCharacter, stealWarningTimer) == 0xE7C);
	static_assert(offsetof(PlayerCharacter, numberofPickpocketWarnings) == 0xE80);
	static_assert(offsetof(PlayerCharacter, pickPocketWarningTimer) == 0xE84);
	static_assert(offsetof(PlayerCharacter, warnToLeaveTimeStamp) == 0xE88);
	static_assert(offsetof(PlayerCharacter, usingTeleportDoorTimeStamp) == 0xE8C);
	static_assert(offsetof(PlayerCharacter, ironsightsDOFInstance) == 0xE90);
	static_assert(offsetof(PlayerCharacter, currentPrisonFaction) == 0xE98);
	static_assert(offsetof(PlayerCharacter, jailSentence) == 0xEA0);
	static_assert(offsetof(PlayerCharacter, autoAimDebugSphere) == 0xEA8);
	static_assert(offsetof(PlayerCharacter, currHolotape) == 0xEB0);
	static_assert(offsetof(PlayerCharacter, soundHand) == 0xEB8);
	static_assert(offsetof(PlayerCharacter, vampireFeedDetection) == 0xEC0);
	static_assert(offsetof(PlayerCharacter, mapMarkerIterator) == 0xEC4);
	static_assert(offsetof(PlayerCharacter, forceActivateRef) == 0xEC8);
	static_assert(offsetof(PlayerCharacter, loopingActivateRef) == 0xECC);
	static_assert(offsetof(PlayerCharacter, dialogueCameraLastSceneID) == 0xED0);
	static_assert(offsetof(PlayerCharacter, playerActionObjects) == 0xED4);
	static_assert(offsetof(PlayerCharacter, mostRecentAction) == 0xF88);
	static_assert(offsetof(PlayerCharacter, actorDoingPlayerCommand) == 0xF8C);
	static_assert(offsetof(PlayerCharacter, playerCurrentCommandType) == 0xF90);
	static_assert(offsetof(PlayerCharacter, grabSprings) == 0xFA8);
	static_assert(offsetof(PlayerCharacter, grabUserRotation) == 0xFC0);
	static_assert(offsetof(PlayerCharacter, grabbedObject) == 0xFCC);
	static_assert(offsetof(PlayerCharacter, grabObjectWeight) == 0xFD0);
	static_assert(offsetof(PlayerCharacter, grabDistance) == 0xFD4);
	static_assert(offsetof(PlayerCharacter, secondsToSleepPerUpdate) == 0xFD8);
	static_assert(offsetof(PlayerCharacter, sleepSeconds) == 0xFDC);
	static_assert(offsetof(PlayerCharacter, firstPersonBipedAnim) == 0xFE0);
	static_assert(offsetof(PlayerCharacter, firstPerson3D) == 0xFE8);
	static_assert(offsetof(PlayerCharacter, firstPersonTorso) == 0xFF0);
	static_assert(offsetof(PlayerCharacter, firstPersonEye) == 0xFF8);
	static_assert(offsetof(PlayerCharacter, eyeHeight) == 0x1000);
	static_assert(offsetof(PlayerCharacter, greetTimer) == 0x1004);
	static_assert(offsetof(PlayerCharacter, encumberedTimer) == 0x1008);
	static_assert(offsetof(PlayerCharacter, powerAttackTimer) == 0x100C);
	static_assert(offsetof(PlayerCharacter, autoReloadTimer) == 0x1010);
	static_assert(offsetof(PlayerCharacter, pivotToFaceCamera) == 0x1014);
	static_assert(offsetof(PlayerCharacter, hourstosleep) == 0x1018);
	static_assert(offsetof(PlayerCharacter, amountStolenSold) == 0x101C);
	static_assert(offsetof(PlayerCharacter, valueStolen) == 0x1020);
	static_assert(offsetof(PlayerCharacter, lastRiddenMount) == 0x1024);
	static_assert(offsetof(PlayerCharacter, lightTarget) == 0x1028);
	static_assert(offsetof(PlayerCharacter, sortActorDistanceTimer) == 0x102C);
	static_assert(offsetof(PlayerCharacter, sitHeadingDelta) == 0x1030);
	static_assert(offsetof(PlayerCharacter, playerMapMarker) == 0x1034);
	static_assert(offsetof(PlayerCharacter, playerMarkerPath) == 0x1038);
	static_assert(offsetof(PlayerCharacter, skillTrainingsThisLevel) == 0x1040);
	static_assert(offsetof(PlayerCharacter, defaultClass) == 0x1048);
	static_assert(offsetof(PlayerCharacter, crimeCounts) == 0x1050);
	static_assert(offsetof(PlayerCharacter, pendingPoison) == 0x1070);
	static_assert(offsetof(PlayerCharacter, lastPlayingTimeUpdate) == 0x1078);
	static_assert(offsetof(PlayerCharacter, totalPlayingTime) == 0x1080);
	static_assert(offsetof(PlayerCharacter, characterSeed) == 0x1088);
	static_assert(offsetof(PlayerCharacter, lastKnownGoodLocation) == 0x1090);
	static_assert(offsetof(PlayerCharacter, firstPersonLight) == 0x1098);
	static_assert(offsetof(PlayerCharacter, thirdPersonLight) == 0x10A0);
	static_assert(offsetof(PlayerCharacter, pipboyLight) == 0x10A8);
	static_assert(offsetof(PlayerCharacter, niPipboyLight) == 0x10B0);
	static_assert(offsetof(PlayerCharacter, dropAngleMod) == 0x10B8);
	static_assert(offsetof(PlayerCharacter, lastDropAngleMod) == 0x10BC);
	static_assert(offsetof(PlayerCharacter, autoAimActor) == 0x10C0);
	static_assert(offsetof(PlayerCharacter, homingTarget) == 0x10D8);
	static_assert(offsetof(PlayerCharacter, homingTargetTimer) == 0x10DC);
	static_assert(offsetof(PlayerCharacter, targeted3D) == 0x10E0);
	static_assert(offsetof(PlayerCharacter, combatGroup) == 0x10E8);
	static_assert(offsetof(PlayerCharacter, actorsToDisplayOnTheHUD) == 0x10F0);
	static_assert(offsetof(PlayerCharacter, lastOneHandItems) == 0x1108);
	static_assert(offsetof(PlayerCharacter, teammateCount) == 0x1120);
	static_assert(offsetof(PlayerCharacter, combatTimer) == 0x1124);
	static_assert(offsetof(PlayerCharacter, yieldTimer) == 0x1128);
	static_assert(offsetof(PlayerCharacter, chaseTimer) == 0x112C);
	static_assert(offsetof(PlayerCharacter, drawSheatheSafetyTimer) == 0x1130);
	static_assert(offsetof(PlayerCharacter, activeCombatantCount) == 0x1134);
	static_assert(offsetof(PlayerCharacter, currentLocation) == 0x1138);
	static_assert(offsetof(PlayerCharacter, cachedVelocityTimeStamp) == 0x1140);
	static_assert(offsetof(PlayerCharacter, telekinesisDistance) == 0x1144);
	static_assert(offsetof(PlayerCharacter, commandTimer) == 0x1148);
	static_assert(offsetof(PlayerCharacter, dialogueCameraChangeRate) == 0x114C);
	static_assert(offsetof(PlayerCharacter, fireWeaponEventTimer) == 0x1150);
	static_assert(offsetof(PlayerCharacter, animationObjectAction) == 0x1154);
	static_assert(offsetof(PlayerCharacter, grabType) == 0x1158);
	static_assert(offsetof(PlayerCharacter, assumedIdentity) == 0x115C);
	static_assert(offsetof(PlayerCharacter, murder) == 0x1160);
	static_assert(offsetof(PlayerCharacter, perkCount) == 0x1161);
	static_assert(offsetof(PlayerCharacter, byCharGenFlag) == 0x1162);
	static_assert(offsetof(PlayerCharacter, resistArrestCrime) == 0x1168);
	static_assert(offsetof(PlayerCharacter, tintingData) == 0x1170);
	static_assert(offsetof(PlayerCharacter, complexion) == 0x1178);
	static_assert(offsetof(PlayerCharacter, charGenRace) == 0x1180);
	static_assert(offsetof(PlayerCharacter, currentAlchemyEffect) == 0x1188);
	static_assert(offsetof(PlayerCharacter, currentTemperingInventoryItem) == 0x1190);
	static_assert(offsetof(PlayerCharacter, commandTarget) == 0x1198);
	static_assert(offsetof(PlayerCharacter, walkThroughDoor) == 0x11A0);
	static_assert(offsetof(PlayerCharacter, currentCommand) == 0x11A8);
	static_assert(offsetof(PlayerCharacter, playerDialogueInput) == 0x11AC);
	static_assert(offsetof(PlayerCharacter, stimpakTarget) == 0x11B0);
	static_assert(offsetof(PlayerCharacter, vatsCriticalCharge) == 0x11B8);
	static_assert(offsetof(PlayerCharacter, vatsCriticalCount) == 0x11BC);
	static_assert(offsetof(PlayerCharacter, maxVATSCriticalCount) == 0x11C0);
	static_assert(offsetof(PlayerCharacter, timeBlendingOutFirstPersonOffset) == 0x11C4);
	static_assert(offsetof(PlayerCharacter, lastMagnetismActor) == 0x11C8);
	static_assert(offsetof(PlayerCharacter, magnetismActorPos) == 0x11CC);
	static_assert(offsetof(PlayerCharacter, workstationBeingLeft) == 0x11D8);
	static_assert(offsetof(PlayerCharacter, actorLeavingWorkstation) == 0x11DC);
	static_assert(offsetof(PlayerCharacter, allowDialogueCameraScene) == 0x11E0);
	static_assert(offsetof(PlayerCharacter, helloActor) == 0x11E8);
	static_assert(offsetof(PlayerCharacter, weaponAmmoRef) == 0x11F0);
	static_assert(offsetof(PlayerCharacter, equippingAmmoCount) == 0x11F8);
	static_assert(offsetof(PlayerCharacter, dialogueCameraResumeTimer) == 0x11FC);
	static_assert(offsetof(PlayerCharacter, lastUsedPowerArmor) == 0x1200);
	static_assert(offsetof(PlayerCharacter, lastUsedPowerArmorMarkerPath) == 0x1208);
	static_assert(offsetof(PlayerCharacter, lastUsedThrownWeapon) == 0x1210);
	static_assert(offsetof(PlayerCharacter, powerArmorInteriorSoundHandle) == 0x1218);
	static_assert(offsetof(PlayerCharacter, lockedTerminals) == 0x1220);
	static_assert(offsetof(PlayerCharacter, boneMapping1stTo3rd) == 0x1238);
	static_assert(offsetof(PlayerCharacter, unk1250) == 0x1250);
	static_assert(offsetof(PlayerCharacter, syncedXPChange) == 0x1280);
	static_assert(offsetof(PlayerCharacter, charGenHUDMode) == 0x1298);
	static_assert(offsetof(PlayerCharacter, unk12A3) == 0x12A3);
	static_assert(offsetof(PlayerCharacter, unk12A5) == 0x12A5);
	static_assert(offsetof(PlayerCharacter, actorToDisplayOnHUDLock) == 0x9D0);
	static_assert(offsetof(PlayerCharacter, questTargetLock) == 0x9D8);
	static_assert(offsetof(PlayerCharacter, crimeGoldMap) == 0xAB0);
	static_assert(offsetof(PlayerCharacter, lastKnownGoodPosition) == 0xB70);
	static_assert(offsetof(PlayerCharacter, questTargets) == 0xC60);
	static_assert(offsetof(PlayerCharacter, firstPersonBipedAnim) == 0xFE0);
	static_assert(offsetof(PlayerCharacter, firstPerson3D) == 0xFE8);
	// Read from Fallout4VR.exe: IsPipboyLightOn 0xF27790 tests pipboyLight, ShowPipboyLight 0xF277B0 writes both.
	static_assert(offsetof(PlayerCharacter, pipboyLight) == 0x10A8);
	static_assert(offsetof(PlayerCharacter, niPipboyLight) == 0x10B0);
	static_assert(offsetof(PlayerCharacter, actorsToDisplayOnTheHUD) == 0x10F0);
	static_assert(offsetof(PlayerCharacter, tintingData) == 0x1170);
#else
	static_assert(sizeof(PlayerCharacter) == 0xE10);
#endif

	/**
	 * One attempt of the player to pick a pocket.
	 */
	class BGSPickPocket
	{
	public:
		/**
		 * The constructor.
		 */
		[[nodiscard]] BGSPickPocket* ctor(TESObjectREFR* a_victim, std::uint32_t a_value)
		{
			using func_t = decltype(&BGSPickPocket::ctor);
			static REL::Relocation<func_t> func{ REL::RelocationID(601363, 2214046) };  // VR: tested
			return func(this, a_victim, a_value);
		}

		// members
		ObjectRefHandle victim;  // 0
		std::uint32_t   value;   // 4 - of what is taken
	};
}
