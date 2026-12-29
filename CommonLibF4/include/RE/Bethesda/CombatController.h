#pragma once

#include "RE/Bethesda/Actor.h"
#include "RE/Bethesda/BSLock.h"
#include "RE/Bethesda/BSPointerHandle.h"
#include "RE/Bethesda/BSTArray.h"
#include "RE/Bethesda/CombatGroup.h"
#include "RE/Bethesda/CombatObject.h"
#include "RE/Bethesda/TESObjectREFRs.h"
#include "RE/Bethesda/TESRace.h"
#include "RE/NetImmerse/NiSmartPointer.h"

namespace RE
{
	class BGSAttackData;

	class CombatPath;
	class CombatProjectileAimController;

	class CombatBehaviorTree;

	class Actor;
	class CombatGroup;
	class CombatAimController;
	class TESPackage;
	class TESObjectREFR;
	class BGSObjectInstance;
	class TESForm;
	class TESAmmo;

	class CombatBehaviorController;
	class CombatController;
	class CombatInventory;
	class CombatUnreachableTarget;
	class TESCombatStyle;

	/**
	 * How an actor's fight goes: what it sees of its target, its threats and the damage it takes.
	 */
	class CombatState
	{
	public:
		/**
		 * Where the actor takes its target to be: its position when seen, else the later of its last known place and that of its
		 * last attack. It points into the target or the group: copy it.
		 */
		[[nodiscard]] const NiPoint3& GetTargetLocation()
		{
			using func_t = decltype(&CombatState::GetTargetLocation);
			static REL::Relocation<func_t> func{ REL::RelocationID(1215605, 2240093) };  // VR: tested
			return func(this);
		}

		/**
		 * Where the actor last saw its target. False, a_location unchanged, when it hasn't.
		 */
		[[nodiscard]] bool GetTargetLastVisibleLocation(NiPoint3& a_location)
		{
			using func_t = decltype(&CombatState::GetTargetLastVisibleLocation);
			static REL::Relocation<func_t> func{ REL::RelocationID(313332, 2240089) };  // VR: tested
			return func(this, a_location);
		}

		/**
		 * Where the actor or its group last knew the target to be.
		 */
		[[nodiscard]] bool GetTargetLastKnownLocation(NiPoint3& a_location)
		{
			using func_t = decltype(&CombatState::GetTargetLastKnownLocation);
			static REL::Relocation<func_t> func{ REL::RelocationID(897384, 2240091) };  // VR: tested
			return func(this, a_location);
		}

		/**
		 * Where the actor or its group believes the target to be.
		 */
		[[nodiscard]] bool GetTargetLastSuspectedLocation(NiPoint3& a_location)
		{
			using func_t = decltype(&CombatState::GetTargetLastSuspectedLocation);
			static REL::Relocation<func_t> func{ REL::RelocationID(1056276, 2240092) };  // VR: tested
			return func(this, a_location);
		}

		[[nodiscard]] bool CheckTargetEngaged()
		{
			using func_t = decltype(&CombatState::CheckTargetEngaged);
			static REL::Relocation<func_t> func{ REL::RelocationID(57992, 2240094) };  // VR: tested
			return func(this);
		}

		[[nodiscard]] bool CheckTargetRecentlySeen()
		{
			using func_t = decltype(&CombatState::CheckTargetRecentlySeen);
			static REL::Relocation<func_t> func{ REL::RelocationID(44161, 2240095) };  // VR: tested
			return func(this);
		}

		/**
		 * Whether the threat is above what the actor's confidence bears, or it has nothing to fight with.
		 */
		[[nodiscard]] bool CheckShouldFlee()
		{
			using func_t = decltype(&CombatState::CheckShouldFlee);
			static REL::Relocation<func_t> func{ REL::RelocationID(13341, 2240105) };  // VR: tested
			return func(this);
		}

		[[nodiscard]] bool IsHiding()
		{
			using func_t = decltype(&CombatState::IsHiding);
			static REL::Relocation<func_t> func{ REL::RelocationID(1143466, 2240106) };  // VR: tested
			return func(this);
		}

		/**
		 * The damage of the attack on the actor that still goes on, 0 after a pause.
		 */
		[[nodiscard]] float GetContinuousDamageTaken()
		{
			using func_t = decltype(&CombatState::GetContinuousDamageTaken);
			static REL::Relocation<func_t> func{ REL::RelocationID(279752, 2240104) };  // VR: verified
			return func(this);
		}

		/**
		 * What the actor keeps on an actor it couldn't reach, null without an entry. A null a_target is its present target.
		 */
		[[nodiscard]] CombatUnreachableTarget* GetUnreachableTarget(Actor* a_target)
		{
			using func_t = decltype(&CombatState::GetUnreachableTarget);
			static REL::Relocation<func_t> func{ REL::RelocationID(1447778, 2240109) };  // VR: tested
			return func(this, a_target);
		}

		/**
		 * How near the actor could get to an actor it couldn't reach, 0 without an entry. A null a_target is its present target.
		 */
		[[nodiscard]] float GetUnreachableTargetDistance(Actor* a_target)
		{
			using func_t = decltype(&CombatState::GetUnreachableTargetDistance);
			static REL::Relocation<func_t> func{ REL::RelocationID(649951, 2240110) };  // VR: tested
			return func(this, a_target);
		}

		/**
		 * Notes the time of a shot, and may have the actor say a line for it.
		 */
		void StartedRangedAttack()
		{
			using func_t = decltype(&CombatState::StartedRangedAttack);
			static REL::Relocation<func_t> func{ REL::RelocationID(727995, 2240081) };  // VR: checked
			return func(this);
		}

		/**
		 * Compares the strength of the actor's side with its enemies'. The next update writes it again.
		 */
		void UpdateThreatRatio()
		{
			using func_t = decltype(&CombatState::UpdateThreatRatio);
			static REL::Relocation<func_t> func{ REL::RelocationID(998057, 2240103) };  // VR: checked
			return func(this);
		}

		// members
		BSTArray<CombatUnreachableTarget> unreachableTargets;          // 00 - see GetUnreachableTarget
		CombatController*                 controller;                  // 18
		bool                              targetDetected;              // 20 - the target's detection level is above 0
		bool                              targetLost;                  // 21
		bool                              targetKnown;                 // 22 - the group knows where the target is
		bool                              targetSuspected;             // 23
		bool                              targetInvestigated;          // 24
		bool                              targetConfirmed;             // 25
		bool                              targetLOS;                   // 26 - false while the target isn't known
		bool                              target360LOS;                // 27 - as targetLOS, whichever way the actor looks
		bool                              targetObstructed;            // 28 - something is between the actor and the target
		std::int32_t                      targetLOSLocation;           // 2C - the part of the target that is seen, 0 for none
		NiPoint3                          targetLastSeenLocation;      // 30
		NiPoint3                          targetLastVisibleLocation;   // 3C - see GetTargetLastVisibleLocation
		AITimeStamp                       targetLastSeenTime;          // 48
		AITimeStamp                       targetLastDetectedTime;      // 4C
		AITimeStamp                       targetLastObstructedTime;    // 50
		float                             targetVisibility;            // 54
		AITimeStamp                       lastAttackTime;              // 58 - of the actor's own
		AITimeStamp                       lastAttackedTime;            // 5C
		AITimeStamp                       lastDamagedTime;             // 60
		AITimeStamp                       lastIncapacitatedTime;       // 64
		AITimeStamp                       pathStartedTime;             // 68
		bool                              initializing;                // 6C - until the first update is done
		bool                              fleeing;                     // 6D
		std::uint8_t                      startingConfidence;          // 6E - the actor value when the fight began
		std::uint8_t                      currentConfidence;           // 6F
		float                             threatRatio;                 // 70 - the actor flees when it is above its confidence
		float                             confidenceModifier;          // 74 - by chance, between two game settings
		float                             damageTaken;                 // 78 - see GetContinuousDamageTaken
		float                             threatScore;                 // 7C - of anticipatedThreats
		BSTArray<NiPointer<CombatThreat>> anticipatedThreats;          // 80
		std::uint8_t                      unreachableLocations[0x18];  // 98 - a BSTArray: the places the actor couldn't reach, 0x20 each
		AITimer                           threatRatioUpdateTimer;      // B0
		AITimer                           threatUpdateTimer;           // B8
	};
	static_assert(sizeof(CombatState) == 0xC0);
	static_assert(offsetof(CombatState, fleeing) == 0x6D);
	static_assert(offsetof(CombatState, damageTaken) == 0x78);

	/**
	 * An attack animation of a melee attacker: how far it reaches and how long it takes.
	 */
	struct CombatAttackData
	{
	public:
		// members
		NiPointer<BGSAttackData> attackData;         // 00
		NiPoint3                 attackVector;       // 08
		NiPoint3                 attackTranslation;  // 14
		float                    attackDistance;     // 20
		float                    attackTime;         // 24
		AITimer                  recoveryTimer;      // 28 - until it may be used again
	};
	static_assert(sizeof(CombatAttackData) == 0x30);

	/**
	 * What the combat behavior of an actor with a gun works with.
	 */
	class CombatBehaviorContextGun
	{
	public:
		/**
		 * Makes the actor begin to shoot: the animation by the way the gun fires, then its aim controller and combat
		 * state are told. False when the animation can't play.
		 */
		[[nodiscard]] bool StartFiring()
		{
			using func_t = decltype(&CombatBehaviorContextGun::StartFiring);
			static REL::Relocation<func_t> func{ REL::RelocationID(853454, 2216142) };  // VR: tested
			return func(this);
		}

		// members
		AITimer                                  targetUpdateTimer;         // 00
		AITimer                                  gunStateUpdateTimer;       // 08
		NiPointer<CombatProjectileAimController> aimController;             // 10
		NiPointer<CombatProjectileAimController> suppressionAimController;  // 18 - for shooting at a target it doesn't see
		CombatProjectileAimController*           currentAimController;      // 20 - one of the two
		BGSObjectInstance                        weapon;                    // 28
		BGSEquipIndex                            equipIndex;                // 38
	};

	/**
	 * What the combat behavior of an actor in melee works with.
	 */
	class CombatBehaviorContextMelee
	{
	public:
		/**
		 * Computes how far each attack of what the actor holds reaches, and how long it takes, when that has changed.
		 */
		void CalculateAnimationData()
		{
			using func_t = decltype(&CombatBehaviorContextMelee::CalculateAnimationData);
			static REL::Relocation<func_t> func{ REL::RelocationID(891003, 2243572) };  // VR: checked
			return func(this);
		}

		// members
		BSTArray<CombatAttackData> attacks;              // 00
		BSTArray<CombatAttackData> chargeAttacks;        // 18
		std::uint32_t              attackType;           // 30
		float                      reach;                // 34
		float                      minAttackDistance;    // 38
		float                      maxAttackDistance;    // 3C
		float                      speedMult;            // 40
		std::uint64_t              currentEquipmentSet;  // 48 - what the attacks were computed for
		BGSObjectInstance          item;                 // 50
		BGSEquipIndex              equipIndex;           // 60
		std::uint64_t              unk68;                // 68
	};

	/**
	 * The combat behavior of looking for a better weapon, armor or shield nearby.
	 */
	class CombatBehaviorFindObject
	{
	public:
		/**
		 * An object nearby with what it would replace, and its score. 0x68 bytes.
		 */
		struct ObjectData;

		/**
		 * What a search works with: the actor, where it and its target are, the scores of what it has. Its fields are not mapped.
		 */
		class SearchData;

		/**
		 * Weighs a piece of armor nearby against what the actor wears.
		 */
		void EvaluateArmor(TESObjectREFR* a_armor, float a_distanceSquared, const SearchData& a_search)
		{
			using func_t = decltype(&CombatBehaviorFindObject::EvaluateArmor);
			static REL::Relocation<func_t> func{ REL::RelocationID(1333384, 2241004) };  // VR: checked
			return func(this, a_armor, a_distanceSquared, a_search);
		}

		// members
		BSTArray<ObjectData>  objects;  // 00 - what was found, with its score
		NiPointer<CombatPath> path;     // 18 - to the one it goes for
	};

	/**
	 * The combat behavior of firing a gun.
	 */
	class CombatBehaviorGunFire
	{
	public:
		/**
		 * Begins to fire, when the gun is loaded, aimed and in range. Else the behavior fails.
		 */
		void Enter()
		{
			using func_t = decltype(&CombatBehaviorGunFire::Enter);
			static REL::Relocation<func_t> func{ REL::RelocationID(1428184, 2216166) };  // VR: checked
			return func(this);
		}

		// members
		AITimer waitTimer;  // 00
	};

	/**
	 * An actor's combat, Actor::combatController while it lasts. The actor's combat update runs it on any of the job
	 * threads: change it on the main thread between frames, or from a hook in that update.
	 */
	class CombatController
	{
	public:
		F4_HEAP_REDEFINE_NEW(CombatController);

		/**
		 * CombatGroup::IsTarget of the controller's group.
		 */
		[[nodiscard]] bool IsActorACombatTarget(Actor* a_actor)
		{
			using func_t = decltype(&CombatController::IsActorACombatTarget);
			static REL::Relocation<func_t> func{ REL::RelocationID(518009, 2216394) };  // VR: tested
			return func(this, a_actor);
		}

		/**
		 * CombatGroup::RemoveTarget of the controller's group: the target is gone for every member.
		 */
		void RemoveTarget(Actor* a_target)
		{
			using func_t = decltype(&CombatController::RemoveTarget);
			static REL::Relocation<func_t> func{ REL::RelocationID(1222982, 2216393) };  // VR: tested
			return func(this, a_target);
		}

		/**
		 * For an actor IsActorACombatTarget; for another reference whether it is more than 256 units away.
		 */
		[[nodiscard]] bool CheckValidTarget(TESObjectREFR& a_ref)
		{
			using func_t = decltype(&CombatController::CheckValidTarget);
			static REL::Relocation<func_t> func{ REL::RelocationID(1395253, 2216395) };  // VR: tested
			return func(this, a_ref);
		}

		/**
		 * Whether the actor neither flees nor hides.
		 */
		[[nodiscard]] bool IsFighting()
		{
			using func_t = decltype(&CombatController::IsFighting);
			static REL::Relocation<func_t> func{ REL::RelocationID(131174, 2216397) };  // VR: tested
			return func(this);
		}

		[[nodiscard]] bool IsFleeing()
		{
			using func_t = decltype(&CombatController::IsFleeing);
			static REL::Relocation<func_t> func{ REL::RelocationID(1447512, 2216398) };  // VR: tested
			return func(this);
		}

		/**
		 * Has the actor fight another target at once, null for none. The target must be one of the group's. UpdateTarget picks
		 * again on the next update: AddTargetSelector makes a choice last.
		 */
		void SetTarget(Actor* a_target)
		{
			using func_t = decltype(&CombatController::SetTarget);
			static REL::Relocation<func_t> func{ REL::RelocationID(369646, 2216401) };  // VR: tested
			return func(this, a_target);
		}

		/**
		 * False in the middle of a melee attack on a valid target.
		 */
		[[nodiscard]] bool CanChangeTarget()
		{
			using func_t = decltype(&CombatController::CanChangeTarget);
			static REL::Relocation<func_t> func{ REL::RelocationID(342075, 2216402) };  // VR: checked
			return func(this);
		}

		/**
		 * Asks the target selectors, the highest priority first, and sets the target of the first that has one. Part of each
		 * combat update of the actor.
		 */
		void UpdateTarget()
		{
			using func_t = decltype(&CombatController::UpdateTarget);
			static REL::Relocation<func_t> func{ REL::RelocationID(62393, 2216403) };  // VR: tested
			return func(this);
		}

		/**
		 * Whether the actor's combat is over: no target, or PauseCombat's stop. Asked at each combat update.
		 */
		[[nodiscard]] bool ShouldStopCombat()
		{
			using func_t = decltype(&CombatController::ShouldStopCombat);
			static REL::Relocation<func_t> func{ REL::RelocationID(1181513, 2216400) };  // VR: tested
			return func(this);
		}

		[[nodiscard]] bool CheckShouldUpdate()
		{
			using func_t = decltype(&CombatController::CheckShouldUpdate);
			static REL::Relocation<func_t> func{ REL::RelocationID(151166, 2216380) };  // VR: checked
			return func(this);
		}

		/**
		 * Takes the actor's combat style again and starts or ends the movement behaviors it asks for.
		 */
		void UpdateCurrentCombatStyle()
		{
			using func_t = decltype(&CombatController::UpdateCurrentCombatStyle);
			static REL::Relocation<func_t> func{ REL::RelocationID(646649, 2216407) };  // VR: tested
			return func(this);
		}

		/**
		 * Has the actor take a stance, with the animations that need it: 0 is taken as 1, 2 is crouched, 3 and 5 are in cover.
		 */
		void ChangeStance(std::uint32_t a_stance)
		{
			using func_t = decltype(&CombatController::ChangeStance);
			static REL::Relocation<func_t> func{ REL::RelocationID(259641, 2216409) };  // VR: tested
			return func(this, a_stance);
		}

		/**
		 * Sets the stance the actor counts as having, without an animation. Values as ChangeStance.
		 */
		void ForceStance(std::uint32_t a_stance)
		{
			using func_t = decltype(&CombatController::ForceStance);
			static REL::Relocation<func_t> func{ REL::RelocationID(698895, 2216410) };  // VR: tested
			return func(this, a_stance);
		}

		/**
		 * Leaves the stance to the game again.
		 */
		void ClearStance()
		{
			using func_t = decltype(&CombatController::ClearStance);
			static REL::Relocation<func_t> func{ REL::RelocationID(1137081, 2216411) };  // VR: tested
			return func(this);
		}

		/**
		 * Ends the actor's combat behavior and has it stand idle in combat; UnPauseCombat takes it up again.
		 */
		void PauseCombat()
		{
			using func_t = decltype(&CombatController::PauseCombat);
			static REL::Relocation<func_t> func{ REL::RelocationID(212491, 2216419) };  // VR: tested
			return func(this);
		}

		void UnPauseCombat()
		{
			using func_t = decltype(&CombatController::UnPauseCombat);
			static REL::Relocation<func_t> func{ REL::RelocationID(1528758, 2216420) };  // VR: tested
			return func(this);
		}

		/**
		 * Ends the running combat behavior and starts it afresh.
		 */
		void ShutdownCombat()
		{
			using func_t = decltype(&CombatController::ShutdownCombat);
			static REL::Relocation<func_t> func{ REL::RelocationID(823889, 2216421) };  // VR: tested
			return func(this);
		}

		/**
		 * Takes the actor out of the active part of its combat, or back in; tells the actor on a change.
		 */
		void SetInactive(bool a_inactive)
		{
			using func_t = decltype(&CombatController::SetInactive);
			static REL::Relocation<func_t> func{ REL::RelocationID(558005, 2216422) };  // VR: tested
			return func(this, a_inactive);
		}

		/**
		 * What a CombatAimController's constructor does. Takes aimLock.
		 */
		void AddAimController(CombatAimController* a_controller)
		{
			using func_t = decltype(&CombatController::AddAimController);
			static REL::Relocation<func_t> func{ REL::RelocationID(1076066, 2216423) };  // VR: tested
			return func(this, a_controller);
		}

		/**
		 * What a CombatTargetSelector's constructor does. The selector must outlive its place in targetSelectors.
		 */
		void AddTargetSelector(CombatTargetSelector* a_selector)
		{
			using func_t = decltype(&CombatController::AddTargetSelector);
			static REL::Relocation<func_t> func{ REL::RelocationID(1537826, 2216404) };  // VR: tested
			return func(this, a_selector);
		}

		void AddViewController(CombatViewController* a_controller)
		{
			using func_t = decltype(&CombatController::AddViewController);
			static REL::Relocation<func_t> func{ REL::RelocationID(1138755, 2216433) };  // VR: tested
			return func(this, a_controller);
		}

		void AddCombatObject(CombatObject* a_object)
		{
			using func_t = decltype(&CombatController::AddCombatObject);
			static REL::Relocation<func_t> func{ REL::RelocationID(1415304, 2216442) };  // VR: tested
			return func(this, a_object);
		}

		/**
		 * The point the actor aims the weapon of that equip slot at. False, a_location unchanged, when nothing aims it.
		 */
		[[nodiscard]] bool GetAimLocation(std::uint32_t a_equipIndex, NiPoint3& a_location)
		{
			using func_t = decltype(&CombatController::GetAimLocation);
			static REL::Relocation<func_t> func{ REL::RelocationID(530460, 2216425) };  // VR: tested
			return func(this, a_equipIndex, a_location);
		}

		/**
		 * Whether a shot from the actor's present stance would reach the point.
		 */
		[[nodiscard]] bool CheckAim(const NiPoint3& a_target)
		{
			using func_t = bool (*)(CombatController*, const NiPoint3&);
			static REL::Relocation<func_t> func{ REL::RelocationID(1034723, 2216427) };  // VR: checked
			return func(this, a_target);
		}

		/**
		 * Whether a shot at the target would reach it from a_source in that stance.
		 */
		[[nodiscard]] bool CheckAim(const ActorStance& a_stance, const NiPoint3& a_source)
		{
			using func_t = bool (*)(CombatController*, const ActorStance&, const NiPoint3&);
			static REL::Relocation<func_t> func{ REL::RelocationID(1553243, 2216428) };  // VR: checked
			return func(this, a_stance, a_source);
		}

		/**
		 * Whether a shot from a_source in that stance would reach a_target.
		 */
		[[nodiscard]] bool CheckAim(const ActorStance& a_stance, const NiPoint3& a_source, const NiPoint3& a_target)
		{
			using func_t = bool (*)(CombatController*, const ActorStance&, const NiPoint3&, const NiPoint3&);
			static REL::Relocation<func_t> func{ REL::RelocationID(475229, 2216430) };  // VR: checked
			return func(this, a_stance, a_source, a_target);
		}

		/**
		 * Whether the target can be seen from a_source in that stance.
		 */
		[[nodiscard]] bool CheckLOS(const ActorStance& a_stance, const NiPoint3& a_source)
		{
			using func_t = bool (*)(CombatController*, const ActorStance&, const NiPoint3&);
			static REL::Relocation<func_t> func{ REL::RelocationID(209471, 2216431) };  // VR: checked
			return func(this, a_stance, a_source);
		}

		/**
		 * Whether a_target can be seen from a_source in that stance.
		 */
		[[nodiscard]] bool CheckLOS(const ActorStance& a_stance, const NiPoint3& a_source, const NiPoint3& a_target)
		{
			using func_t = bool (*)(CombatController*, const ActorStance&, const NiPoint3&, const NiPoint3&);
			static REL::Relocation<func_t> func{ REL::RelocationID(1166354, 2216432) };  // VR: checked
			return func(this, a_stance, a_source, a_target);
		}

		/**
		 * Whether the point, or a_radius around it, is in the area the actor fights in; true without an area.
		 */
		[[nodiscard]] bool CheckMovement(const NiPoint3& a_location, float a_radius)
		{
			using func_t = bool (*)(CombatController*, const NiPoint3&, float);
			static REL::Relocation<func_t> func{ REL::RelocationID(790494, 2216444) };  // VR: tested
			return func(this, a_location, a_radius);
		}

		/**
		 * As the other.
		 */
		[[nodiscard]] bool CheckMovement(const BGSWorldLocation& a_location, float a_radius)
		{
			using func_t = bool (*)(CombatController*, const BGSWorldLocation&, float);
			static REL::Relocation<func_t> func{ REL::RelocationID(524301, 2216445) };  // VR: tested
			return func(this, a_location, a_radius);
		}

		/**
		 * Whether the target, or a_distance around it, is in the area the actor fights in. When it isn't, the actor remembers
		 * the target as one it can't reach.
		 */
		[[nodiscard]] bool CheckTargetReachable(float a_distance)
		{
			using func_t = decltype(&CombatController::CheckTargetReachable);
			static REL::Relocation<func_t> func{ REL::RelocationID(162117, 2216449) };  // VR: checked
			return func(this, a_distance);
		}

		/**
		 * Whether the target is in the area the actor fights in and no failed path said that it can't get within a_distance.
		 */
		[[nodiscard]] bool IsTargetReachable(float a_distance)
		{
			using func_t = decltype(&CombatController::IsTargetReachable);
			static REL::Relocation<func_t> func{ REL::RelocationID(852943, 2216450) };  // VR: checked
			return func(this, a_distance);
		}

		/**
		 * Which of two directions suits the actor, true for a_direction2: the one that goes more with its cluster, or by chance,
		 * a_chance (0 to 1) for a_direction2, when it is at its cluster.
		 */
		[[nodiscard]] bool ChooseBestMovementDirection(const NiPoint3& a_direction1, const NiPoint3& a_direction2, float a_chance)
		{
			using func_t = decltype(&CombatController::ChooseBestMovementDirection);
			static REL::Relocation<func_t> func{ REL::RelocationID(504458, 2216453) };  // VR: checked
			return func(this, a_direction1, a_direction2, a_chance);
		}

		/**
		 * Holds the actor and the target for the length of an update, so that their handles aren't looked up again. Counted: each
		 * call needs an UnCacheActorHandles.
		 */
		void CacheActorHandles()
		{
			using func_t = decltype(&CombatController::CacheActorHandles);
			static REL::Relocation<func_t> func{ REL::RelocationID(131388, 2216454) };  // VR: tested
			return func(this);
		}

		void UnCacheActorHandles()
		{
			using func_t = decltype(&CombatController::UnCacheActorHandles);
			static REL::Relocation<func_t> func{ REL::RelocationID(743200, 2216455) };  // VR: tested
			return func(this);
		}

		/**
		 * Recomputes the area the actor fights in.
		 */
		void ForceUpdateCombatArea()
		{
			using func_t = decltype(&CombatController::ForceUpdateCombatArea);
			static REL::Relocation<func_t> func{ REL::RelocationID(1031640, 2216437) };  // VR: checked
			return func(this);
		}

		/**
		 * The constructor. Actor::StartCombat makes the controller and puts it on the actor.
		 */
		[[nodiscard]] CombatController* ctor(Actor* a_actor, CombatGroup* a_group)
		{
			using func_t = decltype(&CombatController::ctor);
			static REL::Relocation<func_t> func{ REL::RelocationID(1352385, 2216378) };  // VR: tested
			return func(this, a_actor, a_group);
		}

		/**
		 * Tells the controller's state of a hit, which may change its target.
		 */
		void DamagedByAttacker(Actor* a_attacker, float a_damage)
		{
			using func_t = decltype(&CombatController::DamagedByAttacker);
			static REL::Relocation<func_t> func{ REL::RelocationID(891038, 2216389) };  // VR: checked
			return func(this, a_attacker, a_damage);
		}

		/**
		 * Takes an aim controller out of the list. The next one in priority aims.
		 */
		void RemoveAimController(CombatAimController* a_aim)
		{
			using func_t = decltype(&CombatController::RemoveAimController);
			static REL::Relocation<func_t> func{ REL::RelocationID(1155554, 2216424) };  // VR: tested
			return func(this, a_aim);
		}

		/**
		 * Asks the aim controller where to aim now, and passes it to the actor.
		 */
		void UpdateAimLocation()
		{
			using func_t = decltype(&CombatController::UpdateAimLocation);
			static REL::Relocation<func_t> func{ REL::RelocationID(846840, 2216462) };  // VR: checked
			return func(this);
		}

		/**
		 * Takes the actor's combat style anew (Actor::GetCombatStyle) and wakes a controller that is inactive, unless the actor's
		 * package forbids it. a_package isn't read.
		 */
		void UpdatePackageData(TESPackage* a_package)
		{
			using func_t = decltype(&CombatController::UpdatePackageData);
			static REL::Relocation<func_t> func{ REL::RelocationID(445888, 2216408) };  // VR: tested
			return func(this, a_package);
		}

		// members
		std::uint8_t                                         unk000[0x30];        // 000 - its event source
		BSSpinLock                                           aimLock;             // 030
		std::uint64_t                                        unk038;              // 038
		CombatGroup*                                         combatGroup;         // 040
		CombatState*                                         state;               // 048
		CombatInventory*                                     inventory;           // 050
		CombatBlackboard*                                    blackboard;          // 058
		CombatBehaviorController*                            behaviorController;  // 060
		ActorHandle                                          actor;               // 068 - whose combat it is
		ActorHandle                                          target;              // 06C
		ActorHandle                                          previousTarget;      // 070 - target at the end of the last update
		std::uint32_t                                        stance;              // 074 - see ChangeStance
		std::uint32_t                                        desiredStance;       // 078 - 0: the game chooses
		std::uint32_t                                        pad07C;              // 07C
		TESCombatStyle*                                      combatStyle;         // 080
		AITimer                                              updateTimer;         // 88
		float                                                lowMovementDelta;    // 90 - the seconds since the last movement update while the actor is in low process
		std::uint32_t                                        pad094;              // 94
		BSTArray<CombatAimController*>                       aimControllers;      // 098 - under aimLock
		CombatAimController*                                 aimController;       // 0B0 - the one CheckAim asks
		CombatAimController*                                 aimPointController;  // 0B8 - the one whose point the actor aims at
		BSTArray<CombatViewController*>                      viewControllers;     // 0C0
		CombatViewController*                                viewController;      // 0D8 - the active one
		BSTArray<CombatArea*>                                combatAreas;         // 0E0
		CombatArea*                                          combatArea;          // 0F8 - the active one
		BSTArray<CombatTargetSelector*>                      targetSelectors;     // 100
		NiPointer<CombatTargetSelector>                      defaultSelector;     // 118
		CombatTargetSelector*                                targetSelector;      // 120 - the one that chose the target
		BSTArray<NiPointer<CombatObject>>                    combatObjects;       // 128 - what AddCombatObject was given
		BSTHashMap<BSFixedString, const CombatBehaviorTree*> behaviorTrees;       // 140 - the trees that stand in for the game's, by name
		std::uint32_t                                        cacheCount;          // 170 - CacheActorHandles calls not undone yet
		std::uint32_t                                        pad174;              // 174
		NiPointer<Actor>                                     cachedActor;         // 178 - null while cacheCount is 0
		NiPointer<Actor>                                     cachedTarget;        // 180 - null while cacheCount is 0
		bool                                                 startedCombat;       // 188 - its first update is done
		bool                                                 stoppedCombat;       // 189 - ShouldStopCombat is true
		bool                                                 stoppingCombat;      // 18A - the target is gone, but the fight isn't over yet
		bool                                                 ignoringCombat;      // 18B - PauseCombat
		bool                                                 inactive;            // 18C
	};
	static_assert(sizeof(CombatController) == 0x190);
	static_assert(offsetof(CombatController, actor) == 0x68);
	static_assert(offsetof(CombatController, combatStyle) == 0x80);
	static_assert(offsetof(CombatController, targetSelectors) == 0x100);
	static_assert(offsetof(CombatController, cachedActor) == 0x178);
	static_assert(offsetof(CombatController, inactive) == 0x18C);

	/**
	 * The animations the combat behavior asks for.
	 */
	namespace CombatAnimation
	{
		/**
		 * An animation of combat, by the index in the game's table of actions. Its values are not mapped.
		 */
		enum class ANIM : std::uint32_t;

		/**
		 * Makes an actor play one combat animation, by its action's default object. a_input is the ActionInput's data.
		 * False when it can't now.
		 */
		[[nodiscard]] inline bool Execute(Actor* a_actor, ANIM a_animation, std::uint32_t a_input)
		{
			using func_t = decltype(&Execute);
			static REL::Relocation<func_t> func{ REL::RelocationID(608040, 2237488) };  // VR: checked
			return func(a_actor, a_animation, a_input);
		}
	}

	/**
	 * What actors say in combat, and how often.
	 */
	class CombatDialogueManager
	{
	public:
		/**
		 * Makes a fighting actor say a line of a dialogue type and subtype to its target. HookSites has the calls of
		 * it a mod rewrites.
		 */
		[[nodiscard]] bool StartDialogue(CombatController* a_controller, std::int32_t a_type, std::int32_t a_subtype, bool a_force, float a_delay)
		{
			using func_t = bool (*)(CombatDialogueManager*, CombatController*, std::int32_t, std::int32_t, bool, float);
			static REL::Relocation<func_t> func{ REL::RelocationID(1512408, 2238049) };  // VR: checked
			return func(this, a_controller, a_type, a_subtype, a_force, a_delay);
		}

		/**
		 * The same for an actor that has no controller, towards a target.
		 */
		[[nodiscard]] bool StartDialogue(Actor* a_actor, TESObjectREFR* a_target, std::int32_t a_type, std::int32_t a_subtype, bool a_force, float a_delay)
		{
			using func_t = bool (*)(CombatDialogueManager*, Actor*, TESObjectREFR*, std::int32_t, std::int32_t, bool, float);
			static REL::Relocation<func_t> func{ REL::RelocationID(966312, 2238050) };  // VR: checked
			return func(this, a_actor, a_target, a_type, a_subtype, a_force, a_delay);
		}

		/**
		 * The one object, or null.
		 */
		[[nodiscard]] static CombatDialogueManager* GetSingleton()
		{
			static REL::Relocation<CombatDialogueManager**> singleton{ REL::RelocationID(691257, 2693915, 691257, 4801207) };  // VR: checked
			return *singleton;
		}

		// members
		std::uint32_t   unk00;  // 00
		BSReadWriteLock lock;   // 04
	};

	/**
	 * Items that can be used together, and how good they are as a whole. The ranges are in game units.
	 */
	struct CombatEquipment
	{
	public:
		// members
		BSTArray<NiPointer<CombatInventoryItem>> items;         // 00
		float                                    score;         // 18
		float                                    maxRange;      // 1C
		float                                    optimalRange;  // 20
		float                                    minimumRange;  // 24
		std::uint16_t                            slots;         // 28 - the actor's equip slots they take, a bit for each
	};
	static_assert(sizeof(CombatEquipment) == 0x30);

	/**
	 * An item a fighting actor has equipped, and since when.
	 */
	struct CombatEquippedItem
	{
	public:
		// members
		NiPointer<CombatInventoryItem> item;       // 00
		AITimeStamp                    equipTime;  // 08
	};
	static_assert(sizeof(CombatEquippedItem) == 0x10);

	/**
	 * What a fighting actor can attack, defend and heal with, scored for the choice of its equipment.
	 */
	class CombatInventory
	{
	public:
		/**
		 * Adds a bow or a gun together with the ammunition it takes. False for any other pair.
		 */
		[[nodiscard]] bool AddCompositeItem(BGSObjectInstance& a_item, TESForm* a_ammo)
		{
			using func_t = decltype(&CombatInventory::AddCompositeItem);
			static REL::Relocation<func_t> func{ REL::RelocationID(1191310, 2238356) };  // VR: checked
			return func(this, a_item, a_ammo);
		}

		/**
		 * Adds a gun or a bow with its ammunition. a_weapon is a weapon's. False when it can't be used.
		 */
		[[nodiscard]] bool AddRangedWeapon(BGSObjectInstance& a_weapon, TESAmmo* a_ammo)
		{
			using func_t = decltype(&CombatInventory::AddRangedWeapon);
			static REL::Relocation<func_t> func{ REL::RelocationID(179476, 2238360) };  // VR: tested
			return func(this, a_weapon, a_ammo);
		}

		/**
		 * Makes the lists again from what the actor carries.
		 */
		void UpdateInventory()
		{
			using func_t = decltype(&CombatInventory::UpdateInventory);
			static REL::Relocation<func_t> func{ REL::RelocationID(1093376, 2238349) };  // VR: checked
			return func(this);
		}

		/**
		 * Compares the chosen items with what the actor has in its hands, and equips what is missing.
		 */
		void VerifyEquippedItems()
		{
			using func_t = decltype(&CombatInventory::VerifyEquippedItems);
			static REL::Relocation<func_t> func{ REL::RelocationID(986368, 2238372) };  // VR: checked
			return func(this);
		}

		/**
		 * Whether the inventory knows an item, one that waits for its ammunition or ammunition itself too.
		 */
		[[nodiscard]] bool HasItem(const BGSObjectInstance& a_item) const
		{
			using func_t = decltype(&CombatInventory::HasItem);
			static REL::Relocation<func_t> func{ REL::RelocationID(1198948, 2238326) };  // VR: tested
			return func(this, a_item);
		}

		/**
		 * Whether an item can be equipped now: the actor may equip at all, and what is in its slots was there long enough and isn't busy. Null
		 * asks for emptying slot a_slot.
		 */
		[[nodiscard]] bool CanEquip(std::uint32_t a_slot, CombatInventoryItem* a_item)
		{
			using func_t = decltype(&CombatInventory::CanEquip);
			static REL::Relocation<func_t> func{ REL::RelocationID(134742, 2238327) };  // VR: tested
			return func(this, a_slot, a_item);
		}

		/**
		 * Equips an item in place of what is in its slots, without asking CanEquip. Null empties slot a_slot. Nothing happens when it is equipped.
		 */
		void Equip(std::uint32_t a_slot, CombatInventoryItem* a_item)
		{
			using func_t = decltype(&CombatInventory::Equip);
			static REL::Relocation<func_t> func{ REL::RelocationID(200669, 2238328) };  // VR: tested
			return func(this, a_slot, a_item);
		}

		/**
		 * Whether the actor could use an item: it has a score, its slots are free of crippled limbs, and default equipment isn't in the way.
		 */
		[[nodiscard]] bool IsItemValid(const CombatInventoryItem* a_item) const
		{
			using func_t = decltype(&CombatInventory::IsItemValid);
			static REL::Relocation<func_t> func{ REL::RelocationID(705457, 2238331) };  // VR: verified
			return func(this, a_item);
		}

		/**
		 * The damage a second of the actor's best weapon against a_target, 0 without one.
		 */
		[[nodiscard]] float CalculateMaximumDPS(Actor* a_target) const
		{
			using func_t = decltype(&CombatInventory::CalculateMaximumDPS);
			static REL::Relocation<func_t> func{ REL::RelocationID(131663, 2238335) };  // VR: checked
			return func(this, a_target);
		}

		/**
		 * The item of a category (its index in items) that reaches furthest, of those IsItemValid takes. 0 is what does damage, 3 shields and
		 * torches, 5 grenades.
		 */
		[[nodiscard]] CombatInventoryItem* FindCurrentMaximumRangeItem(std::uint32_t a_category) const
		{
			using func_t = decltype(&CombatInventory::FindCurrentMaximumRangeItem);
			static REL::Relocation<func_t> func{ REL::RelocationID(104233, 2238338) };  // VR: tested
			return func(this, a_category);
		}

		/**
		 * The same by score: the first that IsItemValid takes, for a category is kept sorted.
		 */
		[[nodiscard]] CombatInventoryItem* FindCurrentMaximumScoreItem(std::uint32_t a_category) const
		{
			using func_t = decltype(&CombatInventory::FindCurrentMaximumScoreItem);
			static REL::Relocation<func_t> func{ REL::RelocationID(674763, 2238339) };  // VR: tested
			return func(this, a_category);
		}

		/**
		 * How good an item is for the actor in this fight, by its type. a_ammo is a gun's or a bow's ammunition.
		 */
		[[nodiscard]] float CalculateItemScore(const BGSObjectInstance& a_item, TESForm* a_ammo) const
		{
			using func_t = decltype(&CombatInventory::CalculateItemScore);
			static REL::Relocation<func_t> func{ REL::RelocationID(1006020, 2238341) };  // VR: tested
			return func(this, a_item, a_ammo);
		}

		/**
		 * Whether the actor's race has an equip slot, or the slots it is made of.
		 */
		[[nodiscard]] bool CheckSlot(const BGSEquipSlot* a_slot) const
		{
			using func_t = decltype(&CombatInventory::CheckSlot);
			static REL::Relocation<func_t> func{ REL::RelocationID(367093, 2238343) };  // VR: tested
			return func(this, a_slot);
		}

		/**
		 * Whether what is equipped has been so for its least time, and is what was chosen last.
		 */
		[[nodiscard]] bool CanChangeEquipment() const
		{
			using func_t = decltype(&CombatInventory::CanChangeEquipment);
			static REL::Relocation<func_t> func{ REL::RelocationID(167130, 2238346) };  // VR: tested
			return func(this);
		}

		// members
		CombatController*                        controller;                    // 00
		BSTArray<NiPointer<CombatInventoryItem>> items[7];                      // 08 - by the item's GetCategory
		BSTArray<BGSObjectInstance>              primaryItems;                  // B0 - guns and bows that wait for their ammunition
		BSTArray<TESForm*>                       secondaryItems;                // C8 - ammunition
		const BSTArray<EquipSlotData>*           equipSlots;                    // E0 - the race's
		std::uint8_t                             itemCounts[0x30];              // E8 - a hash map: how many of each item the actor has
		BSTArray<BGSObjectInstance>              defaultEquipment;              // 118
		CombatEquipment                          desiredEquipment;              // 130 - the choice
		CombatEquipment                          currentEquipment;              // 160
		BSTArray<CombatEquippedItem>             equippedItems;                 // 190
		AITimer                                  updateTimer;                   // 1A8
		float                                    maxRange;                      // 1B0 - this and the next: of the current equipment
		float                                    optimalMinRange;               // 1B4
		float                                    optimalMaxRange;               // 1B8
		float                                    actorExtents;                  // 1BC - the attacker's and the target's together
		float                                    actorCollisionExtents;         // 1C0
		float                                    effectiveDistanceMin;          // 1C4
		float                                    effectiveDistanceMax;          // 1C8
		float                                    maximumOffensiveRange;         // 1CC
		float                                    maximumOptimalOffensiveRange;  // 1D0
		float                                    minimumRange;                  // 1D4
		float                                    optimalRangeMult;              // 1D8
		float                                    detectionRange;                // 1DC
		std::uint32_t                            itemRestrictions;              // 1E0 - the categories the actor can't use now, a bit for each
		std::uint16_t                            availableEquipSlots;           // 1E4 - those whose limb isn't crippled or gone, a bit for each
		std::uint16_t                            defaultEquipmentSlots;         // 1E6
		std::uint16_t                            flags;                         // 1E8
		BSReadWriteLock                          lock;                          // 1EC
	};
	static_assert(sizeof(CombatInventory) == 0x1F8);
}
