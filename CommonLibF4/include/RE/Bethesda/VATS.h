#pragma once

#include "RE/Bethesda/BGSBodyPartDefs.h"
#include "RE/Bethesda/BSGeometrySegmentData.h"
#include "RE/Bethesda/BSGraphics.h"
#include "RE/Bethesda/BSLock.h"
#include "RE/Bethesda/BSTArray.h"
#include "RE/Bethesda/BSTEvent.h"
#include "RE/Bethesda/BSTSmartPointer.h"
#include "RE/Bethesda/Events.h"
#include "RE/Bethesda/ImageSpaceModifier.h"
#include "RE/Bethesda/MemoryManager.h"
#include "RE/Bethesda/TESForms.h"
#include "RE/Bethesda/TESObjectREFRs.h"
#include "RE/NetImmerse/NiAVObject.h"
#include "RE/NetImmerse/NiSmartPointer.h"

namespace RE
{
	class BGSCameraShot;
	class ImageSpaceModifierInstanceForm;
	class ImageSpaceModifierInstanceRB;

	class SpellItem;

	class BGSCameraPath;
	class TESObjectWEAP;

	class BSPathingLocation;

	/**
	 * Accepts or rejects a goal candidate of a path search: a reference-counted interface.
	 */
	class __declspec(novtable) IValidateGoalFunctor :
		public BSIntrusiveRefCounted  // 08
	{
	public:
		static constexpr auto RTTI{ RTTI::IValidateGoalFunctor };
		static constexpr auto VTABLE{ VTABLE::IValidateGoalFunctor };

		virtual ~IValidateGoalFunctor();  // 00

		// add
		virtual bool ValidateGoalCandidate(BSPathingLocation& a_arg1, BSPathingLocation& a_arg2) = 0;  // 01
	};
	static_assert(sizeof(IValidateGoalFunctor) == 0x10);

	namespace VATSUtils
	{
		/**
		 * The IValidateGoalFunctor VATS checks a stranger's line of sight to a goal's origin with. Its fields are not
		 * mapped. Allocated 0x18 on all four runtimes.
		 */
		class __declspec(novtable) ValidateStrangerLineOfSightGoalToOriginFunctor :
			public IValidateGoalFunctor  // 00
		{
		public:
			static constexpr auto RTTI{ RTTI::VATSUtils__ValidateStrangerLineOfSightGoalToOriginFunctor };
			static constexpr auto VTABLE{ VTABLE::VATSUtils__ValidateStrangerLineOfSightGoalToOriginFunctor };

			~ValidateStrangerLineOfSightGoalToOriginFunctor() override;  // 00

			// override (IValidateGoalFunctor)
			bool ValidateGoalCandidate(BSPathingLocation& a_arg1, BSPathingLocation& a_arg2) override;  // 01

			// members
			std::uint64_t unk10;  // 10
		};
		static_assert(sizeof(ValidateStrangerLineOfSightGoalToOriginFunctor) == 0x18);

		/**
		 * Adds a_amount points to the player's critical meter, which fVATSCriticalChargeLimit (100) fill: a full one becomes a banked critical while there is room, and
		 * a perk may give another. a_fill leaves the meter full whatever the amount; when the amount alone fills it, one more is banked.
		 */
		inline void IncreaseCriticalCharge(float a_amount, bool a_fill)
		{
			using func_t = decltype(&IncreaseCriticalCharge);
			static REL::Relocation<func_t> func{ REL::VariantID(211103, 2237283, 0x106AFB0) };  // VR: tested
			return func(a_amount, a_fill);
		}

		/**
		 * Takes the critical the player uses: the full meter, else a banked one. A perk may fill it again.
		 */
		inline void SpendCriticalCharge()
		{
			using func_t = decltype(&SpendCriticalCharge);
			static REL::Relocation<func_t> func{ REL::VariantID(702171, 2237304, 0x106B2E0) };  // VR: tested
			return func();
		}
	}

	class Actor;
	class BGSBodyPart;
	class BGSCameraShot;
	class BSLight;
	class NiAVObject;
	class TESIdleForm;
	class TESObjectREFR;
	class Projectile;
	class VATSCameraContext;
	class VATSCommand;

	struct ProjectileBeginUpdateEvent;
	struct TESDeathEvent;
	class TESHitEvent;
	struct WeaponFiredEvent;

	class ActionPoints
	{
	public:
		// What an action costs action points for; kUnarmed to kHeal have a setting each, fActionPointsAttackUnarmed on.
		enum class Action
		{
			kUnarmed = 0x0,
			kOneHandMelee = 0x1,
			kTwoHandMelee = 0x2,
			kMagic = 0x3,
			kRanged = 0x4,
			kReload = 0x5,
			kSwitchWeapon = 0x6,
			kToggleWeaponDrawn = 0x7,
			kHeal = 0x8,
			kPlayerVATSDeath = 0x9,
			kPlayerDialogue = 0xA,
			kSightedEnter = 0xB,
			kTotal = 0xC
		};

		/**
		 * The action points a_action costs, a_cost before the player's perks adjust it (NGVR passes true, false).
		 */
		[[nodiscard]] static float AdjustActionPoints(Action a_action, float a_cost, bool a_vats, bool a_specialAttack)
		{
			using func_t = decltype(&ActionPoints::AdjustActionPoints);
			static REL::Relocation<func_t> func{ REL::RelocationID(604271, 2209662) };  // VR: tested
			return func(a_action, a_cost, a_vats, a_specialAttack);
		}
	};
	static_assert(std::is_empty_v<ActionPoints>);

	// One attack queued in V.A.T.S. The members without a name are the engine's; libxse's names are in the comments.
	class VATSCommand :
		public BSIntrusiveRefCounted  // 000
	{
	public:
		F4_HEAP_REDEFINE_NEW(VATSCommand);

		// members
		REX::EnumSet<ActionPoints::Action, std::int32_t>       action;              // 004 - kTotal when made
		ObjectRefHandle                                        target;              // 008
		REX::EnumSet<BGSBodyPartDefs::LIMB_ENUM, std::int32_t> limb;                // 00C - kNone when made
		NiPointer<NiAVObject>                                  aimAtObj;            // 010
		HitData                                                hitData;             // 020
		SpellItem*                                             meleeImpactEffect;   // 100
		float                                                  actionPointCost;     // 108
		float                                                  minActionTime;       // 10C
		float                                                  actionExecuteDelay;  // 110
		float                                                  fakeShotFrequency;   // 114
		float                                                  damageMult;          // 118 - 1 when made
		std::uint32_t                                          loadedAmmoCount;     // 11C
		std::uint8_t                                           fireShots;           // 120
		std::uint8_t                                           flags1;              // 121 - bit 0: the stranger, bit 7: attackChanceHit, set when made
		std::uint8_t                                           flags2;              // 122 - bit 0: the shot was fired, bit 3: attemptChain, set when made
	};
	static_assert(offsetof(VATSCommand, hitData) == 0x20);
	static_assert(sizeof(VATSCommand) == 0x130);

	class __declspec(novtable) VATS :
		public BSTEventSink<WeaponFiredEvent>,  // 00
#if !defined(ENABLE_FALLOUT_VR) || defined(FALLOUT_CROSS_VR)
		public BSTEventSink<ProjectileBeginUpdateEvent>,  // 08
#endif
		public BSTEventSink<TESHitEvent>,    // 10, VR 08
		public BSTEventSink<TESDeathEvent>,  // 18, VR 10
		public BSTSingletonSDM<VATS>         // 20, VR 18
	{
	public:
		static constexpr auto RTTI{ RTTI::VATS };
		static constexpr auto VTABLE{ VTABLE::VATS };

		enum class VATS_MODE_ENUM
		{
			kNone = 0,
			kPlayback = 1,   // the flat game's
			kPlaybackVR = 2  // FO4VR's: it sets nothing up for a 1
		};

		virtual ~VATS();  // 00

		// override
		virtual BSEventNotifyControl ProcessEvent(const WeaponFiredEvent& a_event, BSTEventSource<WeaponFiredEvent>* a_source) override;  // 01
#if !defined(ENABLE_FALLOUT_VR) || defined(FALLOUT_CROSS_VR)
		virtual BSEventNotifyControl ProcessEvent(const ProjectileBeginUpdateEvent& a_event, BSTEventSource<ProjectileBeginUpdateEvent>* a_source) override;  // 02
#endif
		virtual BSEventNotifyControl ProcessEvent(const TESHitEvent& a_event, BSTEventSource<TESHitEvent>* a_source) override;      // 03
		virtual BSEventNotifyControl ProcessEvent(const TESDeathEvent& a_event, BSTEventSource<TESDeathEvent>* a_source) override;  // 04

		[[nodiscard]] static VATS* GetSingleton()
		{
			static REL::Relocation<VATS**> singleton{ REL::RelocationID(570121, 2690444, 570121, 4797733) };
			return *singleton;
		}

		// Whether the next attack may be a critical: false while a stranger attacks, or after a shot of several queued.
		[[nodiscard]] bool CanActivateCriticals()
		{
			using func_t = decltype(&VATS::CanActivateCriticals);
			static REL::Relocation<func_t> func{ REL::VariantID(1057603, 2237208, 0x1067610) };  // VR: tested
			return func(this);
		}

		/**
		 * The multiplier on the player's update time: from the player's and the world's time slowdowns and, on flat
		 * during playback, the VATS camera's own.
		 */
		[[nodiscard]] float GetPlayerUpdateMult()
		{
			using func_t = decltype(&VATS::GetPlayerUpdateMult);
			static REL::Relocation<func_t> func{ REL::RelocationID(767429, 2237202) };  // VR: checked
			return func(this);
		}

		/**
		 * The first of the queued attacks, the one played now. False, with a_command empty, when none is queued.
		 */
		bool GetCurrentAction(BSTSmartPointer<VATSCommand>& a_command)
		{
			using func_t = decltype(&VATS::GetCurrentAction);
			static REL::Relocation<func_t> func{ REL::RelocationID(711090, 2237193) };  // VR: tested
			return func(this, a_command);
		}

		/**
		 * How many different targets the queued attacks have.
		 */
		[[nodiscard]] std::uint32_t GetQueuedTargetCountUnique()
		{
			using func_t = decltype(&VATS::GetQueuedTargetCountUnique);
			static REL::Relocation<func_t> func{ REL::RelocationID(80708, 2237185) };  // VR: tested
			return func(this);
		}

		/**
		 * Ends the playback of the queued attacks. Without a_force it does nothing while the first one's action is 9.
		 */
		void QuitVATSPlayback(bool a_force, bool a_finishCommandPlayback, bool a_forceQuitNow)
		{
			using func_t = decltype(&VATS::QuitVATSPlayback);
			static REL::Relocation<func_t> func{ REL::RelocationID(1522578, 2237192) };  // VR: checked
			return func(this, a_force, a_finishCommandPlayback, a_forceQuitNow);
		}

		/**
		 * Slows time, as Jet does: the slowdown of the world and the player's own. 0 or less ends it.
		 */
		void SetMagicTimeSlowdown(float a_world, float a_player)
		{
			using func_t = decltype(&VATS::SetMagicTimeSlowdown);
			static REL::Relocation<func_t> func{ REL::RelocationID(249054, 2237201) };  // VR: verified
			return func(this, a_world, a_player);
		}

		/**
		 * Enters the playback (kPlayback on flat, kPlaybackVR on FO4VR, where a kPlayback is only stored) or leaves it (kNone), and
		 * sends VATSEvents::ModeChange. Nothing when a_mode is the mode already.
		 */
		void SetMode(VATS_MODE_ENUM a_mode)
		{
			using func_t = decltype(&VATS::SetMode);
			static REL::Relocation<func_t> func{ REL::VariantID(602086, 2237182, 0x1064F60) };  // VR: tested
			return func(this, a_mode);
		}

		/**
		 * The camera shot the playback shows now, null outside of one. FO4VR has no such shots.
		 */
		[[nodiscard]] BGSCameraShot* GetCurrentCamera()
		{
			using func_t = decltype(&VATS::GetCurrentCamera);
			static REL::Relocation<func_t> func{ REL::VariantID(1323516, 2237207, 0) };  // VR: broken (VR has none)
			return func(this);
		}

		/**
		 * Clears the render target the highlighted targets of VATS are drawn into. The name is ours.
		 */
		static void ClearHighlightTarget()
		{
			using func_t = decltype(&VATS::ClearHighlightTarget);
			static REL::Relocation<func_t> func{ REL::VariantID(1134328, 0, 0x1F8BB0) };  // VR: checked
			return func();
		}

		/**
		 * The multiplier on a reference's update time while VATS slows the world down; a_ref may be null.
		 */
		[[nodiscard]] float GetUpdateMult(TESObjectREFR* a_ref)
		{
			using func_t = decltype(&VATS::GetUpdateMult);
			static REL::Relocation<func_t> func{ REL::VariantID(819285, 2237204, 0x1067470) };  // VR: tested
			return func(this, a_ref);
		}

		/**
		 * Gives the player the charge a hit in VATS earns, with the perk entry that may fill it at once.
		 */
		static void IncreaseCriticalCharge()
		{
			using func_t = decltype(&VATS::IncreaseCriticalCharge);
			static REL::Relocation<func_t> func{ REL::VariantID(197436, 2237284, 0) };  // VR: broken (one argument more there)
			return func();
		}

		/**
		 * FO4VR's IncreaseCriticalCharge for a hit with a_weapon. An empty one is filled with the weapon the player
		 * holds.
		 */
		static void IncreaseCriticalChargeVR(BGSObjectInstanceT<TESObjectWEAP>& a_weapon)
		{
			using func_t = decltype(&VATS::IncreaseCriticalChargeVR);
			static REL::Relocation<func_t> func{ REL::VariantID(0, 0, 0x106B0D0) };  // VR: checked
			return func(a_weapon);
		}

		/**
		 * Ends what V.A.T.S. does and starts the camera that watches the player die.
		 */
		void InitPlayerDeath()
		{
			using func_t = decltype(&VATS::InitPlayerDeath);
			static REL::Relocation<func_t> func{ REL::RelocationID(60807, 2237190) };  // VR: checked
			return func(this);
		}

		// members
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
		// FO4VR has no kill camera, and keeps the body part aimed at
		struct Unk0D8
		{
		public:
			// members
			std::uint64_t unk00[4];  // 00
		};
		static_assert(sizeof(Unk0D8) == 0x20);

		BSTArray<BSTSmartPointer<VATSCommand>>      commands;                 // VR 20
		REX::EnumSet<VATS_MODE_ENUM, std::uint32_t> mode;                     // VR 38
		BSTArray<TESObjectREFR*>                    unk040;                   // VR 40 - each once
		float                                       fakeShotCounter;          // VR 58
		float                                       unk05C;                   // VR 5C
		NiPointer<TESObjectREFR>                    previousTarget;           // VR 60
		NiPointer<NiAVObject>                       previousTargetPart;       // VR 68
		std::uint32_t                               sameTargetCount;          // VR 70 - the checks in a row with the same VATSTarget and targetPart
		NiPointer<BSLight>                          VATSLight;                // VR 78
		std::int32_t                                killCount;                // VR 80
		float                                       magicTimeSlowdown;        // VR 84
		float                                       playerMagicTimeSlowdown;  // VR 88
		NiPointer<TESObjectREFR>                    VATSTarget;               // VR 90
		BGSBodyPart*                                targetBodyPart;           // VR 98
		NiPointer<NiAVObject>                       targetPart;               // VR A0 - targetBodyPart's 3D
		NiPointer<TESObjectREFR>                    unk0A8;                   // VR A8 - becomes the VATSTarget as the stranger comes
		float                                       unk0B0;                   // VR B0 - a time
		NiPointer<Actor>                            VATSAttacker;             // VR B8
		NiPointer<Actor>                            stranger;                 // VR C0
		NiPointer<Projectile>                       predictionProjectile;     // VR C8
		float                                       VATSPlaybackTimer;        // VR D0
		float                                       VATSCommandTimer;         // VR D4
		BSTArray<Unk0D8>                            unk0D8;                   // VR D8
		bool                                        projectileNearTarget;     // VR F0
		bool                                        applyCritical;            // VR F1
		bool                                        firstAttackExecuted;      // VR F2
		bool                                        firstAttackFired;         // VR F3
		bool                                        readyForShutdown;         // VR F4
		bool                                        wantsStranger;            // VR F5
		BSSpinLock                                  spinLock;                 // VR F8
#else
		BSTArray<BSTSmartPointer<VATSCommand>>      commands;                 // 28
		REX::EnumSet<VATS_MODE_ENUM, std::uint32_t> mode;                     // 40
		VATSCameraContext*                          cameraContext;            // 48
		float                                       castingAfterKillDelay;    // 50
		NiPointer<Projectile>                       firstProjectile;          // 58
		NiPointer<Projectile>                       lastProjectile;           // 60
		float                                       fakeShotCounter;          // 68
		TESIdleForm*                                meleeAttack;              // 70
		NiPointer<BSLight>                          VATSLight;                // 78
		std::int32_t                                killCount;                // 80
		float                                       magicTimeSlowdown;        // 84
		float                                       playerMagicTimeSlowdown;  // 88
		NiPointer<TESObjectREFR>                    VATSTarget;               // 90
		NiPointer<Actor>                            VATSAttacker;             // 98
		NiPointer<Actor>                            stranger;                 // A0
		NiPointer<Projectile>                       predictionProjectile;     // A8
		BSTSmartPointer<VATSCommand>                reloadCommand;            // B0
		BSTSmartPointer<VATSCommand>                sightedCommand;           // B8
		float                                       VATSPlaybackTimer;        // C0
		float                                       VATSCommandTimer;         // C4
		bool                                        projectileNearTarget;     // C8
		bool                                        applyCritical;            // C9
		bool                                        firstAttackExecuted;      // CA
		bool                                        firstAttackFired;         // CB
		bool                                        readyForShutdown;         // CC
		bool                                        wantsStranger;            // CD
		BSSpinLock                                  spinLock;                 // D0
#endif
	};
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
	static_assert(offsetof(VATS, commands) == 0x20);
	static_assert(offsetof(VATS, VATSTarget) == 0x90);
	static_assert(offsetof(VATS, spinLock) == 0xF8);
	static_assert(sizeof(VATS) == 0x100);
#else
	static_assert(sizeof(VATS) == 0xD8);
#endif

	/**
	 * Objects drawn with VATS's highlight: Create one, hand it to VatsEffectControl::AddTarget and keep it to take the highlight off again.
	 */
	class VatsEffectTarget :
		public BSIntrusiveRefCounted  // 00
	{
	public:
		/**
		 * The segments a part of the target showed before the highlight picked its own.
		 */
		struct GeometrySegmentState
		{
		public:
			// members
			NiPointer<NiAVObject>     geometry;  // 00
			BSGeometrySegmentFlagData flags;     // 08
		};
		static_assert(sizeof(GeometrySegmentState) == 0x40);

		F4_HEAP_REDEFINE_NEW(VatsEffectTarget);

		/**
		 * A new target of one object; null when the heap has no room.
		 */
		[[nodiscard]] static BSTSmartPointer<VatsEffectTarget> Create(NiAVObject* a_object)
		{
			auto* target = malloc<VatsEffectTarget>();
			return BSTSmartPointer<VatsEffectTarget>(target ? target->ctor(a_object) : nullptr);
		}

		~VatsEffectTarget()
		{
			for (auto*& query : occlusionQueries) {
				if (query) {
					BSGraphics::Renderer::GetSingleton()->DestroyOcclusionQuery(query);
					query = nullptr;
				}
			}
		}

		/**
		 * Adds an object to the target.
		 */
		void AddTargetObject(const NiPointer<NiAVObject>& a_object)
		{
			using func_t = decltype(&VatsEffectTarget::AddTargetObject);
			static REL::Relocation<func_t> func{ REL::RelocationID(886596, 2194798) };  // VR: tested
			return func(this, a_object);
		}

		/**
		 * The destructor.
		 */
		void dtor()
		{
			using func_t = decltype(&VatsEffectTarget::dtor);
			static REL::Relocation<func_t> func{ REL::RelocationID(1073050, 2194797) };  // VR: checked
			return func(this);
		}

		// members
		BSTSmallArray<NiPointer<NiAVObject>, 4> objects;              // 08
		BSGeometrySegmentFlagData               segments;             // 38 - what HighlightPart picked
		BSTArray<GeometrySegmentState>          originalSegments;     // 70
		BSGraphics::OcclusionQuery*             occlusionQueries[2];  // 88
		std::int32_t                            occlusionResults[2];  // 98 - pixels seen, -1 until known
		bool                                    partOnly;             // A0 - HighlightPart was called

	private:
		VatsEffectTarget* ctor(NiAVObject* a_object)
		{
			using func_t = decltype(&VatsEffectTarget::ctor);
			static REL::Relocation<func_t> func{ REL::RelocationID(820921, 2194796) };  // VR: tested
			return func(this, a_object);
		}
	};
	static_assert(sizeof(VatsEffectTarget) == 0xA8);

	/**
	 * The one highlight of VATS, the workshop's selection and the examine menu's mods: a list of targets and a switch. A menu that uses it
	 * clears the list.
	 */
	namespace VatsEffectControl
	{
		/**
		 * Switches the highlight on. a_white draws it in white, as the workshop does, not in the HUD's color. The workshop passes true for
		 * a_unk2, the examine menu false.
		 */
		inline void Enable(bool a_white, bool a_unk2)
		{
			using func_t = decltype(&Enable);
			static REL::Relocation<func_t> func{ REL::VariantID(499745, 2194803, 0x1F5C70) };  // VR: tested
			return func(a_white, a_unk2);
		}

		/**
		 * Switches the highlight off.
		 */
		inline void Disable(bool a_clearTargets)
		{
			using func_t = decltype(&Disable);
			static REL::Relocation<func_t> func{ REL::RelocationID(845361, 2194804) };  // VR: tested
			return func(a_clearTargets);
		}

		/**
		 * Highlights a target from now on, with the burst a new one starts with. It shows only while the highlight is on (Enable).
		 */
		inline void AddTarget(const BSTSmartPointer<VatsEffectTarget>& a_target)
		{
			using func_t = decltype(&AddTarget);
			static REL::Relocation<func_t> func{ REL::RelocationID(126855, 2194806) };  // VR: tested
			return func(a_target);
		}

		/**
		 * Takes the highlight off a target.
		 */
		inline void RemoveTarget(const BSTSmartPointer<VatsEffectTarget>& a_target)
		{
			using func_t = decltype(&RemoveTarget);
			static REL::Relocation<func_t> func{ REL::RelocationID(1335846, 2194808) };  // VR: tested
			return func(a_target);
		}

		/**
		 * Takes the highlight off every target.
		 */
		inline void ClearTargets()
		{
			using func_t = decltype(&ClearTargets);
			static REL::Relocation<func_t> func{ REL::RelocationID(1415367, 2194809) };  // VR: tested
			return func();
		}

		/**
		 * The highlighted targets, behind a lock that AddTarget, RemoveTarget and ClearTargets take.
		 */
		[[nodiscard]] inline BSTArray<BSTSmartPointer<VatsEffectTarget>>& GetTargets()
		{
			static REL::Relocation<BSTArray<BSTSmartPointer<VatsEffectTarget>>*> data{ REL::VariantID(385501, 2689806, 0x59413B8, 4797095) };  // VR: checked
			return *data;
		}
	}

	namespace VATSEvents
	{
		struct ModeChange
		{
		public:
			[[nodiscard]] static BSTEventSource<ModeChange>* GetEventSource()
			{
				using func_t = decltype(&ModeChange::GetEventSource);
				static REL::Relocation<func_t> func{ REL::VariantID(1489320, 2237290, 0x106ABD0) };  // VR: tested
				return func();
			}

			// members
			VATS::VATS_MODE_ENUM oldMode;  // 00
			VATS::VATS_MODE_ENUM newMode;  // 04
		};
		static_assert(sizeof(ModeChange) == 0x8);
	}

	/**
	 * Which camera shot shows the VATS playback now.
	 */
	class VATSCameraContext
	{
	public:
		/**
		 * Moves the playback's camera on, and to the next shot when it is time. a_path starts another camera path;
		 * null keeps the one that plays.
		 */
		void UpdateCamera(const BSTSmartPointer<VATSCommand>& a_command, const NiPointer<Actor>& a_attacker, const NiPointer<TESObjectREFR>& a_target, float a_commandTime, float a_playbackTime, const NiPointer<Projectile>& a_firstProjectile, const NiPointer<Projectile>& a_lastProjectile, BGSCameraPath* a_path)
		{
			using func_t = decltype(&VATSCameraContext::UpdateCamera);
			static REL::Relocation<func_t> func{ REL::VariantID(1311933, 2237308, 0) };  // VR: broken (VR has none)
			return func(this, a_command, a_attacker, a_target, a_commandTime, a_playbackTime, a_firstProjectile, a_lastProjectile, a_path);
		}

		// members
#if !defined(ENABLE_FALLOUT_VR) || defined(FALLOUT_CROSS_VR)
		BGSCameraPath*                  forceCameraPath;               // 00 - the path that is taken whatever its conditions
		BGSCameraPath*                  cameraPath;                    // 08
		BSSimpleList<BGSCameraShot*>*   cameraList;                    // 10 - the path's shots
		BGSCameraShot*                  camera;                        // 18 - the shot that plays
		ImageSpaceModifierInstanceForm* imageSpaceModifier;            // 20
		ImageSpaceModifierInstanceRB*   transitionImageSpaceModifier;  // 28
		BGSCameraShot::CAM_ACTION       cameraAction;                  // 30
		BSTSmartPointer<VATSCommand>    cameraCommand;                 // 38
		BSTSmartPointer<VATSCommand>    previousCommand;               // 40
		float                           cameraTimer;                   // 48
		float                           cameraMinTimer;                // 4C
		float                           dynamicCamCutTime;             // 50
		float                           dynamicCamShotTimer;           // 54
		float                           dynamicCamActionTime;          // 58
		float                           dynamicCamIntroTime;           // 5C
		float                           dynamicCamOutroTime;           // 60
		float                           nextHitFrameSec;               // 64
		bool                            advanceCameraShot;             // 68
		bool                            hasFollowCamera;               // 69
		bool                            hasHitCamera;                  // 6A
		bool                            dynamicCameraTimes;            // 6B
		bool                            calculateHitFrame;             // 6C
		bool                            forceFirstPerson;              // 6D
		bool                            cameraPathFinished;            // 6E
		NiPoint3                        dollyStartingPos;              // 70
		float                           dollyStartTime;                // 7C
		float                           dollyPercentage;               // 80
		float                           dollyTime;                     // 84
		bool                            dollyToNewPos;                 // 88
		bool                            playCameraZoomSounds;          // 89
#endif
	};
}
