#pragma once

#include "RE/Bethesda/Actor.h"
#include "RE/Bethesda/BSLock.h"
#include "RE/Bethesda/BSPointerHandle.h"
#include "RE/Bethesda/BSTArray.h"
#include "RE/Bethesda/CombatGroup.h"
#include "RE/Bethesda/CombatObject.h"
#include "RE/NetImmerse/NiSmartPointer.h"

namespace RE
{
	class CombatBehaviorController;
	class CombatController;
	class CombatInventory;
	class CombatUnreachableTarget;
	class TESCombatStyle;

	/**
	 * How an actor's fight goes: what it sees of its target, its threats and the damage it takes. Most fields are not
	 * mapped.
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
			static REL::Relocation<func_t> func{ REL::RelocationID(1215605, 2240093) };  // VR: checked
			return func(this);
		}

		/**
		 * Where the actor last saw its target. False, a_location unchanged, when it hasn't.
		 */
		[[nodiscard]] bool GetTargetLastVisibleLocation(NiPoint3& a_location)
		{
			using func_t = decltype(&CombatState::GetTargetLastVisibleLocation);
			static REL::Relocation<func_t> func{ REL::RelocationID(313332, 2240089) };  // VR: checked
			return func(this, a_location);
		}

		/**
		 * Where the actor or its group last knew the target to be.
		 */
		[[nodiscard]] bool GetTargetLastKnownLocation(NiPoint3& a_location)
		{
			using func_t = decltype(&CombatState::GetTargetLastKnownLocation);
			static REL::Relocation<func_t> func{ REL::RelocationID(897384, 2240091) };  // VR: checked
			return func(this, a_location);
		}

		/**
		 * Where the actor or its group believes the target to be.
		 */
		[[nodiscard]] bool GetTargetLastSuspectedLocation(NiPoint3& a_location)
		{
			using func_t = decltype(&CombatState::GetTargetLastSuspectedLocation);
			static REL::Relocation<func_t> func{ REL::RelocationID(1056276, 2240092) };  // VR: checked
			return func(this, a_location);
		}

		[[nodiscard]] bool CheckTargetEngaged()
		{
			using func_t = decltype(&CombatState::CheckTargetEngaged);
			static REL::Relocation<func_t> func{ REL::RelocationID(57992, 2240094) };  // VR: checked
			return func(this);
		}

		[[nodiscard]] bool CheckTargetRecentlySeen()
		{
			using func_t = decltype(&CombatState::CheckTargetRecentlySeen);
			static REL::Relocation<func_t> func{ REL::RelocationID(44161, 2240095) };  // VR: checked
			return func(this);
		}

		/**
		 * Whether the threat is above what the actor's confidence bears, or it has nothing to fight with.
		 */
		[[nodiscard]] bool CheckShouldFlee()
		{
			using func_t = decltype(&CombatState::CheckShouldFlee);
			static REL::Relocation<func_t> func{ REL::RelocationID(13341, 2240105) };  // VR: checked
			return func(this);
		}

		[[nodiscard]] bool IsHiding()
		{
			using func_t = decltype(&CombatState::IsHiding);
			static REL::Relocation<func_t> func{ REL::RelocationID(1143466, 2240106) };  // VR: checked
			return func(this);
		}

		/**
		 * The damage of the attack on the actor that still goes on, 0 after a pause.
		 */
		[[nodiscard]] float GetContinuousDamageTaken()
		{
			using func_t = decltype(&CombatState::GetContinuousDamageTaken);
			static REL::Relocation<func_t> func{ REL::RelocationID(279752, 2240104) };  // VR: checked
			return func(this);
		}

		/**
		 * What the actor keeps on an actor it couldn't reach, null without an entry. A null a_target is its present target.
		 */
		[[nodiscard]] CombatUnreachableTarget* GetUnreachableTarget(Actor* a_target)
		{
			using func_t = decltype(&CombatState::GetUnreachableTarget);
			static REL::Relocation<func_t> func{ REL::RelocationID(1447778, 2240109) };  // VR: checked
			return func(this, a_target);
		}

		/**
		 * How near the actor could get to an actor it couldn't reach, 0 without an entry. A null a_target is its present target.
		 */
		[[nodiscard]] float GetUnreachableTargetDistance(Actor* a_target)
		{
			using func_t = decltype(&CombatState::GetUnreachableTargetDistance);
			static REL::Relocation<func_t> func{ REL::RelocationID(649951, 2240110) };  // VR: checked
			return func(this, a_target);
		}

		// members
		std::uint8_t      unk00[0x18];  // 00 - a BSTArray
		CombatController* controller;   // 18
		std::uint8_t      unk20[0x4D];  // 20
		bool              fleeing;      // 6D
		std::uint8_t      unk6E[0x2];   // 6E
		float             threatRatio;  // 70 - the actor flees when it is above its confidence
		float             unk74;        // 74
		float             damageTaken;  // 78 - see GetContinuousDamageTaken
		std::uint8_t      unk7C[0x44];  // 7C
	};
	static_assert(sizeof(CombatState) == 0xC0);
	static_assert(offsetof(CombatState, fleeing) == 0x6D);
	static_assert(offsetof(CombatState, damageTaken) == 0x78);

	/**
	 * An actor's combat, Actor::combatController while it lasts. The actor's combat update runs it on any of the job
	 * threads: change it on the main thread between frames, or from a hook in that update.
	 */
	class CombatController
	{
	public:
		/**
		 * CombatGroup::IsTarget of the controller's group.
		 */
		[[nodiscard]] bool IsActorACombatTarget(Actor* a_actor)
		{
			using func_t = decltype(&CombatController::IsActorACombatTarget);
			static REL::Relocation<func_t> func{ REL::RelocationID(518009, 2216394) };  // VR: checked
			return func(this, a_actor);
		}

		/**
		 * CombatGroup::RemoveTarget of the controller's group: the target is gone for every member.
		 */
		void RemoveTarget(Actor* a_target)
		{
			using func_t = decltype(&CombatController::RemoveTarget);
			static REL::Relocation<func_t> func{ REL::RelocationID(1222982, 2216393) };  // VR: checked
			return func(this, a_target);
		}

		/**
		 * For an actor IsActorACombatTarget; for another reference whether it is more than 256 units away.
		 */
		[[nodiscard]] bool CheckValidTarget(TESObjectREFR& a_ref)
		{
			using func_t = decltype(&CombatController::CheckValidTarget);
			static REL::Relocation<func_t> func{ REL::RelocationID(1395253, 2216395) };  // VR: checked
			return func(this, a_ref);
		}

		/**
		 * Whether the actor neither flees nor hides.
		 */
		[[nodiscard]] bool IsFighting()
		{
			using func_t = decltype(&CombatController::IsFighting);
			static REL::Relocation<func_t> func{ REL::RelocationID(131174, 2216397) };  // VR: checked
			return func(this);
		}

		[[nodiscard]] bool IsFleeing()
		{
			using func_t = decltype(&CombatController::IsFleeing);
			static REL::Relocation<func_t> func{ REL::RelocationID(1447512, 2216398) };  // VR: checked
			return func(this);
		}

		/**
		 * Has the actor fight another target at once, null for none. The target must be one of the group's. UpdateTarget picks
		 * again on the next update: AddTargetSelector makes a choice last.
		 */
		void SetTarget(Actor* a_target)
		{
			using func_t = decltype(&CombatController::SetTarget);
			static REL::Relocation<func_t> func{ REL::RelocationID(369646, 2216401) };  // VR: checked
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
			static REL::Relocation<func_t> func{ REL::RelocationID(62393, 2216403) };  // VR: checked
			return func(this);
		}

		/**
		 * Whether the actor's combat is over: no target, or PauseCombat's stop. Asked at each combat update.
		 */
		[[nodiscard]] bool ShouldStopCombat()
		{
			using func_t = decltype(&CombatController::ShouldStopCombat);
			static REL::Relocation<func_t> func{ REL::RelocationID(1181513, 2216400) };  // VR: checked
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
			static REL::Relocation<func_t> func{ REL::RelocationID(646649, 2216407) };  // VR: checked
			return func(this);
		}

		/**
		 * Has the actor take a stance, with the animations that need it: 0 lets the game choose, 2 is crouched, 3 and 5 are in
		 * cover.
		 */
		void ChangeStance(std::uint32_t a_stance)
		{
			using func_t = decltype(&CombatController::ChangeStance);
			static REL::Relocation<func_t> func{ REL::RelocationID(259641, 2216409) };  // VR: checked
			return func(this, a_stance);
		}

		/**
		 * Sets the stance the actor counts as having, without an animation. Values as ChangeStance.
		 */
		void ForceStance(std::uint32_t a_stance)
		{
			using func_t = decltype(&CombatController::ForceStance);
			static REL::Relocation<func_t> func{ REL::RelocationID(698895, 2216410) };  // VR: checked
			return func(this, a_stance);
		}

		/**
		 * Leaves the stance to the game again.
		 */
		void ClearStance()
		{
			using func_t = decltype(&CombatController::ClearStance);
			static REL::Relocation<func_t> func{ REL::RelocationID(1137081, 2216411) };  // VR: checked
			return func(this);
		}

		/**
		 * Ends the actor's combat behavior and has it stand idle in combat; UnPauseCombat takes it up again.
		 */
		void PauseCombat()
		{
			using func_t = decltype(&CombatController::PauseCombat);
			static REL::Relocation<func_t> func{ REL::RelocationID(212491, 2216419) };  // VR: checked
			return func(this);
		}

		void UnPauseCombat()
		{
			using func_t = decltype(&CombatController::UnPauseCombat);
			static REL::Relocation<func_t> func{ REL::RelocationID(1528758, 2216420) };  // VR: checked
			return func(this);
		}

		/**
		 * Ends the running combat behavior and starts it afresh.
		 */
		void ShutdownCombat()
		{
			using func_t = decltype(&CombatController::ShutdownCombat);
			static REL::Relocation<func_t> func{ REL::RelocationID(823889, 2216421) };  // VR: checked
			return func(this);
		}

		/**
		 * Takes the actor out of the active part of its combat, or back in; tells the actor on a change.
		 */
		void SetInactive(bool a_inactive)
		{
			using func_t = decltype(&CombatController::SetInactive);
			static REL::Relocation<func_t> func{ REL::RelocationID(558005, 2216422) };  // VR: checked
			return func(this, a_inactive);
		}

		/**
		 * What a CombatAimController's constructor does. Takes aimLock.
		 */
		void AddAimController(CombatAimController* a_controller)
		{
			using func_t = decltype(&CombatController::AddAimController);
			static REL::Relocation<func_t> func{ REL::RelocationID(1076066, 2216423) };  // VR: checked
			return func(this, a_controller);
		}

		/**
		 * What a CombatTargetSelector's constructor does. The selector must outlive its place in targetSelectors.
		 */
		void AddTargetSelector(CombatTargetSelector* a_selector)
		{
			using func_t = decltype(&CombatController::AddTargetSelector);
			static REL::Relocation<func_t> func{ REL::RelocationID(1537826, 2216404) };  // VR: checked
			return func(this, a_selector);
		}

		void AddViewController(CombatViewController* a_controller)
		{
			using func_t = decltype(&CombatController::AddViewController);
			static REL::Relocation<func_t> func{ REL::RelocationID(1138755, 2216433) };  // VR: checked
			return func(this, a_controller);
		}

		void AddCombatObject(CombatObject* a_object)
		{
			using func_t = decltype(&CombatController::AddCombatObject);
			static REL::Relocation<func_t> func{ REL::RelocationID(1415304, 2216442) };  // VR: checked
			return func(this, a_object);
		}

		/**
		 * The point the actor aims the weapon of that equip slot at. False, a_location unchanged, when nothing aims it.
		 */
		[[nodiscard]] bool GetAimLocation(std::uint32_t a_equipIndex, NiPoint3& a_location)
		{
			using func_t = decltype(&CombatController::GetAimLocation);
			static REL::Relocation<func_t> func{ REL::RelocationID(530460, 2216425) };  // VR: checked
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
			static REL::Relocation<func_t> func{ REL::RelocationID(790494, 2216444) };  // VR: checked
			return func(this, a_location, a_radius);
		}

		/**
		 * As the other.
		 */
		[[nodiscard]] bool CheckMovement(const BGSWorldLocation& a_location, float a_radius)
		{
			using func_t = bool (*)(CombatController*, const BGSWorldLocation&, float);
			static REL::Relocation<func_t> func{ REL::RelocationID(524301, 2216445) };  // VR: checked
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
			static REL::Relocation<func_t> func{ REL::RelocationID(131388, 2216454) };  // VR: checked
			return func(this);
		}

		void UnCacheActorHandles()
		{
			using func_t = decltype(&CombatController::UnCacheActorHandles);
			static REL::Relocation<func_t> func{ REL::RelocationID(743200, 2216455) };  // VR: checked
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

		// members
		std::uint8_t                    unk000[0x30];        // 000 - its event source
		BSSpinLock                      aimLock;             // 030
		std::uint64_t                   unk038;              // 038
		CombatGroup*                    combatGroup;         // 040
		CombatState*                    state;               // 048
		CombatInventory*                inventory;           // 050
		CombatBlackboard*               blackboard;          // 058
		CombatBehaviorController*       behaviorController;  // 060
		ActorHandle                     actor;               // 068 - whose combat it is
		ActorHandle                     target;              // 06C
		ActorHandle                     previousTarget;      // 070 - target at the end of the last update
		std::uint32_t                   stance;              // 074 - see ChangeStance
		std::uint32_t                   desiredStance;       // 078 - 0: the game chooses
		std::uint32_t                   pad07C;              // 07C
		TESCombatStyle*                 combatStyle;         // 080
		AITimer                         unk088;              // 088
		std::uint64_t                   unk090;              // 090
		BSTArray<CombatAimController*>  aimControllers;      // 098 - under aimLock
		CombatAimController*            aimController;       // 0B0 - the one CheckAim asks
		CombatAimController*            aimPointController;  // 0B8 - the one whose point the actor aims at
		BSTArray<CombatViewController*> viewControllers;     // 0C0
		CombatViewController*           viewController;      // 0D8 - the active one
		BSTArray<CombatArea*>           combatAreas;         // 0E0
		CombatArea*                     combatArea;          // 0F8 - the active one
		BSTArray<CombatTargetSelector*> targetSelectors;     // 100
		NiPointer<CombatTargetSelector> defaultSelector;     // 118
		CombatTargetSelector*           targetSelector;      // 120 - the one that chose the target
		std::uint8_t                    unk128[0x48];        // 128 - a BSTArray of its CombatObjects first
		std::uint32_t                   cacheCount;          // 170 - CacheActorHandles calls not undone yet
		std::uint32_t                   pad174;              // 174
		NiPointer<Actor>                cachedActor;         // 178 - null while cacheCount is 0
		NiPointer<Actor>                cachedTarget;        // 180 - null while cacheCount is 0
		bool                            startedCombat;       // 188 - its first update is done
		bool                            stoppedCombat;       // 189 - ShouldStopCombat is true
		bool                            unk18A;              // 18A
		bool                            ignoringCombat;      // 18B - PauseCombat
		bool                            inactive;            // 18C
	};
	static_assert(sizeof(CombatController) == 0x190);
	static_assert(offsetof(CombatController, actor) == 0x68);
	static_assert(offsetof(CombatController, combatStyle) == 0x80);
	static_assert(offsetof(CombatController, targetSelectors) == 0x100);
	static_assert(offsetof(CombatController, cachedActor) == 0x178);
	static_assert(offsetof(CombatController, inactive) == 0x18C);
}
