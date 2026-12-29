#pragma once

#include "RE/Bethesda/AITimeStamp.h"
#include "RE/Bethesda/BGSWorldLocation.h"
#include "RE/Bethesda/BSLock.h"
#include "RE/Bethesda/BSPointerHandle.h"
#include "RE/Bethesda/BSTArray.h"
#include "RE/Bethesda/BSTObjectArena.h"
#include "RE/Bethesda/BSTTuple.h"
#include "RE/Bethesda/CombatObject.h"
#include "RE/NetImmerse/NiSmartPointer.h"
#include "RE/NetImmerse/NiTArray.h"

namespace RE
{
	class BSPathingLOSGridMap;
	class CombatSearchDoor;
	class CombatSearchLocation;
	class LocalActorTargetingMap;

	class BGSLoadGameBuffer;

	class Actor;
	class CombatBlackboard;

	/**
	 * What a combat group keeps of an actor on either side.
	 */
	class CombatActor
	{
	public:
		// members
		ActorHandle   actor;           // 00
		float         weightedDPS;     // 04
		float         combatStrength;  // 08
		std::uint32_t flags;           // 0C - CombatTarget::Flags in a target
	};
	static_assert(sizeof(CombatActor) == 0x10);

	/**
	 * One actor of a combat group's own side.
	 */
	class CombatMember :
		public CombatActor  // 00
	{
	public:
		// members
		NiPointer<CombatCluster> cluster;  // 10
	};
	static_assert(sizeof(CombatMember) == 0x18);

	/**
	 * What a combat group knows of one of its targets. Times are on AITimer::fTimer's clock, the lowest float for never.
	 */
	class CombatTarget :
		public CombatActor  // 00
	{
	public:
		enum Flags : std::uint32_t
		{
			kKnown = 1u << 16,      // the group knows where the target is now
			kLost = 1u << 17,       // the group lost it
			kSuspected = 1u << 20,  // CombatTarget::SetSuspected
		};

		// members
		std::int16_t     detectionLevel;             // 10 - above 0 is detected, -1000 for none yet
		std::int16_t     unk12;                      // 12
		float            stealthPoints;              // 14
		BGSWorldLocation lastKnownLocation;          // 18 - at lastKnownTime
		BGSWorldLocation identifiedLocation;         // 30 - at identifiedTime
		BGSWorldLocation lastSeenLocation;           // 48 - at lastVisibleTime
		BGSWorldLocation lastVisibleLocation;        // 60 - at lastVisibleTime
		BGSWorldLocation lastAttackLocation;         // 78 - at lastAttackTime
		BGSWorldLocation lastDetectedEventLocation;  // 90 - at lastDetectedEventTime
		AITimeStamp      lastVisibleTime;            // A8
		AITimeStamp      identifiedTime;             // AC
		AITimeStamp      lastKnownTime;              // B0
		AITimeStamp      lastAttackTime;             // B4
		AITimeStamp      lastDetectedEventTime;      // B8
		AITimeStamp      suspectedTime;              // BC
		AITimeStamp      lostTime;                   // C0
		ActorHandle      detectingMember;            // C4 - whose detection the target's data is from
		std::uint16_t    attackerCount;              // C8 - the members whose target it is, the player left out
	};
	static_assert(sizeof(CombatTarget) == 0xD0);
	static_assert(offsetof(CombatTarget, lastVisibleTime) == 0xA8);

	/**
	 * One side of a fight: its members and the targets they share, with what they know of each. CombatManager owns the
	 * groups and deletes one without members; the group of an actor is Actor::GetCombatGroup.
	 */
	class CombatGroup
	{
	public:
		/**
		 * Makes the actor one of the group's targets; true when it is one already. False for null, a member, or an actor whose
		 * arrival splits the group. Takes `lock` for writing.
		 */
		bool AddTarget(Actor* a_target)
		{
			using func_t = decltype(&CombatGroup::AddTarget);
			static REL::Relocation<func_t> func{ REL::RelocationID(481883, 2238104) };  // VR: tested
			return func(this, a_target);
		}

		/**
		 * Drops the actor from the targets; nothing when it isn't one. Takes no lock.
		 */
		void RemoveTarget(Actor* a_target)
		{
			using func_t = decltype(&CombatGroup::RemoveTarget);
			static REL::Relocation<func_t> func{ REL::RelocationID(109011, 2238106) };  // VR: tested
			return func(this, a_target);
		}

		/**
		 * Whether the group fights or looks for the actor. Takes `lock` for reading.
		 */
		[[nodiscard]] bool IsTarget(Actor* a_actor)
		{
			using func_t = decltype(&CombatGroup::IsTarget);
			static REL::Relocation<func_t> func{ REL::RelocationID(454145, 2238107) };  // VR: tested
			return func(this, a_actor);
		}

		/**
		 * Whether every member may attack the actor (Actor::CanAttackActor). Takes no lock.
		 */
		[[nodiscard]] bool CanAddTarget(Actor* a_actor)
		{
			using func_t = decltype(&CombatGroup::CanAddTarget);
			static REL::Relocation<func_t> func{ REL::RelocationID(879334, 2238109) };  // VR: tested
			return func(this, a_actor);
		}

		/**
		 * Whether the actor is a target, alive, enabled and not deleted. Takes `lock` for reading.
		 */
		[[nodiscard]] bool CheckTargetValid(Actor* a_actor)
		{
			using func_t = decltype(&CombatGroup::CheckTargetValid);
			static REL::Relocation<func_t> func{ REL::RelocationID(486744, 2238178) };  // VR: tested
			return func(this, a_actor);
		}

		/**
		 * Makes the actor a member; true when it is one already. False for null, a target, or an actor that may not attack one of
		 * the targets. Takes `lock` for writing. The actor's own combat group is set apart (Actor::SetCombatGroup).
		 */
		bool AddMember(Actor* a_member)
		{
			using func_t = decltype(&CombatGroup::AddMember);
			static REL::Relocation<func_t> func{ REL::RelocationID(1263236, 2238113) };  // VR: tested
			return func(this, a_member);
		}

		/**
		 * Drops the actor from the members; nothing when it isn't one. Takes no lock.
		 */
		void RemoveMember(Actor* a_member)
		{
			using func_t = decltype(&CombatGroup::RemoveMember);
			static REL::Relocation<func_t> func{ REL::RelocationID(357973, 2238115) };  // VR: tested
			return func(this, a_member);
		}

		/**
		 * Whether the actor fights on this side. Takes `lock` for reading.
		 */
		[[nodiscard]] bool IsMember(Actor* a_actor)
		{
			using func_t = decltype(&CombatGroup::IsMember);
			static REL::Relocation<func_t> func{ REL::RelocationID(264949, 2238116) };  // VR: tested
			return func(this, a_actor);
		}

		/**
		 * Whether the actor may attack every target (Actor::CanAttackActor). Takes `lock` for reading.
		 */
		[[nodiscard]] bool CanAddMember(Actor* a_actor)
		{
			using func_t = decltype(&CombatGroup::CanAddMember);
			static REL::Relocation<func_t> func{ REL::RelocationID(955938, 2238118) };  // VR: tested
			return func(this, a_actor);
		}

		/**
		 * Has every member stop its combat (Actor::StopCombat).
		 */
		void StopCombat()
		{
			using func_t = decltype(&CombatGroup::StopCombat);
			static REL::Relocation<func_t> func{ REL::RelocationID(409959, 2238120) };  // VR: tested
			return func(this);
		}

		/**
		 * How well the group detects the target: above 0 is detected, -1000 for an actor that is no target. 0 instead of a
		 * positive level while the target is lost and its stealth points are used up. Takes no lock.
		 */
		[[nodiscard]] std::int32_t GetTargetDetectionLevel(Actor* a_target)
		{
			using func_t = decltype(&CombatGroup::GetTargetDetectionLevel);
			static REL::Relocation<func_t> func{ REL::RelocationID(560174, 2238130) };  // VR: tested
			return func(this, a_target);
		}

		/**
		 * The best detection level over the targets.
		 */
		[[nodiscard]] std::int32_t GetMaxTargetDetectionLevel()
		{
			using func_t = decltype(&CombatGroup::GetMaxTargetDetectionLevel);
			static REL::Relocation<func_t> func{ REL::RelocationID(740772, 2238153) };  // VR: tested
			return func(this);
		}

		/**
		 * Whether the group lost the target; true for an actor that is no target. Takes no lock.
		 */
		[[nodiscard]] bool GetTargetLost(Actor* a_target)
		{
			using func_t = decltype(&CombatGroup::GetTargetLost);
			static REL::Relocation<func_t> func{ REL::RelocationID(452775, 2238132) };  // VR: tested
			return func(this, a_target);
		}

		/**
		 * Whether the group knows where the target is now; false for an actor that is no target. Takes no lock.
		 */
		[[nodiscard]] bool GetTargetKnown(Actor* a_target)
		{
			using func_t = decltype(&CombatGroup::GetTargetKnown);
			static REL::Relocation<func_t> func{ REL::RelocationID(1064448, 2238133) };  // VR: tested
			return func(this, a_target);
		}

		/**
		 * Whether the group has ever made the target out. Takes no lock.
		 */
		[[nodiscard]] bool GetTargetIdentified(Actor* a_target)
		{
			using func_t = decltype(&CombatGroup::GetTargetIdentified);
			static REL::Relocation<func_t> func{ REL::RelocationID(1555454, 2238140) };  // VR: tested
			return func(this, a_target);
		}

		/**
		 * Whether the target has attacked a member. Takes no lock.
		 */
		[[nodiscard]] bool GetTargetHostile(Actor* a_target)
		{
			using func_t = decltype(&CombatGroup::GetTargetHostile);
			static REL::Relocation<func_t> func{ REL::RelocationID(1023118, 2238141) };  // VR: tested
			return func(this, a_target);
		}

		/**
		 * GetTargetIdentified or GetTargetHostile. Takes `lock` for reading.
		 */
		[[nodiscard]] bool GetTargetObserved(Actor* a_target)
		{
			using func_t = decltype(&CombatGroup::GetTargetObserved);
			static REL::Relocation<func_t> func{ REL::RelocationID(491131, 2238142) };  // VR: tested
			return func(this, a_target);
		}

		/**
		 * Seconds since the group last knew where the target is, 0 while it does; the largest float for an actor that is no
		 * target. Takes no lock.
		 */
		[[nodiscard]] float GetTargetLastKnownTime(Actor* a_target)
		{
			using func_t = decltype(&CombatGroup::GetTargetLastKnownTime);
			static REL::Relocation<func_t> func{ REL::RelocationID(1050760, 2238136) };  // VR: tested
			return func(this, a_target);
		}

		/**
		 * Seconds since the target last attacked a member; the largest float for an actor that is no target. Takes no lock.
		 */
		[[nodiscard]] float GetTargetLastAttackTime(Actor* a_target)
		{
			using func_t = decltype(&CombatGroup::GetTargetLastAttackTime);
			static REL::Relocation<func_t> func{ REL::RelocationID(957510, 2238137) };  // VR: tested
			return func(this, a_target);
		}

		/**
		 * The smaller of GetTargetLastKnownTime and GetTargetLastAttackTime. Takes no lock.
		 */
		[[nodiscard]] float GetTargetLastSuspectedTime(Actor* a_target)
		{
			using func_t = decltype(&CombatGroup::GetTargetLastSuspectedTime);
			static REL::Relocation<func_t> func{ REL::RelocationID(425340, 2238138) };  // VR: tested
			return func(this, a_target);
		}

		/**
		 * The target's stealth points, which run down while the group detects it; 100 for an actor that is no target. Takes no
		 * lock.
		 */
		[[nodiscard]] float GetTargetStealthPoints(Actor* a_target)
		{
			using func_t = decltype(&CombatGroup::GetTargetStealthPoints);
			static REL::Relocation<func_t> func{ REL::RelocationID(943738, 2238139) };  // VR: tested
			return func(this, a_target);
		}

		/**
		 * Where the group last knew the target to be. False, a_location unchanged, when that is a_maxAge seconds or more ago or
		 * the actor is no target. Takes no lock.
		 */
		[[nodiscard]] bool GetTargetLastKnownLocation(Actor* a_target, BGSWorldLocation& a_location, float a_maxAge)
		{
			using func_t = decltype(&CombatGroup::GetTargetLastKnownLocation);
			static REL::Relocation<func_t> func{ REL::RelocationID(823056, 2238145) };  // VR: tested
			return func(this, a_target, a_location, a_maxAge);
		}

		/**
		 * Where a member last saw the target, as GetTargetLastKnownLocation. Takes no lock.
		 */
		[[nodiscard]] bool GetTargetLastVisibleLocation(Actor* a_target, BGSWorldLocation& a_location, float a_maxAge)
		{
			using func_t = decltype(&CombatGroup::GetTargetLastVisibleLocation);
			static REL::Relocation<func_t> func{ REL::RelocationID(1154706, 2238147) };  // VR: tested
			return func(this, a_target, a_location, a_maxAge);
		}

		/**
		 * Where the group believes the target to be, the later of its last known place and that of its last attack, as
		 * GetTargetLastKnownLocation. Takes no lock.
		 */
		[[nodiscard]] bool GetTargetLastSuspectedLocation(Actor* a_target, BGSWorldLocation& a_location, float a_maxAge)
		{
			using func_t = decltype(&CombatGroup::GetTargetLastSuspectedLocation);
			static REL::Relocation<func_t> func{ REL::RelocationID(874875, 2238149) };  // VR: checked
			return func(this, a_target, a_location, a_maxAge);
		}

		/**
		 * The group's entry for a target, null when it isn't one. It points into `targets`: hold `lock` while using it.
		 */
		[[nodiscard]] CombatTarget* GetCombatTargetForActor(const ActorHandle& a_target)
		{
			using func_t = decltype(&CombatGroup::GetCombatTargetForActor);
			static REL::Relocation<func_t> func{ REL::RelocationID(698243, 2238186) };  // VR: tested
			return func(this, a_target);
		}

		/**
		 * The group's entry for a member, null when it isn't one. It points into `members`: hold `lock` while using it.
		 */
		[[nodiscard]] CombatMember* GetCombatMemberForActor(Actor* a_member)
		{
			using func_t = decltype(&CombatGroup::GetCombatMemberForActor);
			static REL::Relocation<func_t> func{ REL::RelocationID(1078691, 2238215) };  // VR: tested
			return func(this, a_member);
		}

		/**
		 * What an attack on a member tells the group: a_attacker, one of its targets, gets a new last attack place and time.
		 */
		void NotifyMemberAttacked(Actor* a_member, Actor* a_attacker)
		{
			using func_t = decltype(&CombatGroup::NotifyMemberAttacked);
			static REL::Relocation<func_t> func{ REL::RelocationID(1072153, 2238154) };  // VR: tested
			return func(this, a_member, a_attacker);
		}

		/**
		 * What the death of a member tells the group. a_killer may be null.
		 */
		void NotifyMemberKilled(Actor* a_member, Actor* a_killer)
		{
			using func_t = decltype(&CombatGroup::NotifyMemberKilled);
			static REL::Relocation<func_t> func{ REL::RelocationID(792685, 2238155) };  // VR: checked
			return func(this, a_member, a_killer);
		}

		/**
		 * A target within a_radius of the place, null without one; a_knownOnly leaves out those whose place the group doesn't
		 * know now.
		 */
		[[nodiscard]] Actor* FindTargetNearLocation(const BGSWorldLocation& a_location, float a_radius, bool a_knownOnly)
		{
			using func_t = decltype(&CombatGroup::FindTargetNearLocation);
			static REL::Relocation<func_t> func{ REL::RelocationID(589410, 2238158) };  // VR: checked
			return func(this, a_location, a_radius, a_knownOnly);
		}

		/**
		 * A member other than a_except within a_radius of the place, null without one.
		 */
		[[nodiscard]] Actor* FindMemberNearLocation(const BGSWorldLocation& a_location, float a_radius, Actor* a_except)
		{
			using func_t = decltype(&CombatGroup::FindMemberNearLocation);
			static REL::Relocation<func_t> func{ REL::RelocationID(575503, 2238159) };  // VR: tested
			return func(this, a_location, a_radius, a_except);
		}

		/**
		 * The nearest member that isn't in active combat, leaving out a_except and the player; null when none is within
		 * a_maxDistance.
		 */
		[[nodiscard]] Actor* FindClosestMemberToLocation(const BGSWorldLocation& a_location, Actor* a_except, float a_maxDistance)
		{
			using func_t = decltype(&CombatGroup::FindClosestMemberToLocation);
			static REL::Relocation<func_t> func{ REL::RelocationID(800334, 2238163) };  // VR: checked
			return func(this, a_location, a_except, a_maxDistance);
		}

		/**
		 * Whether members flee and none fights.
		 */
		[[nodiscard]] bool IsFleeing()
		{
			using func_t = decltype(&CombatGroup::IsFleeing);
			static REL::Relocation<func_t> func{ REL::RelocationID(1150186, 2238182) };  // VR: verified
			return func(this);
		}

		/**
		 * Begins the search for lost targets.
		 */
		void StartSearch()
		{
			using func_t = decltype(&CombatGroup::StartSearch);
			static REL::Relocation<func_t> func{ REL::RelocationID(760732, 2238189) };  // VR: checked
			return func(this);
		}

		/**
		 * Ends the search and forgets its places and doors.
		 */
		void ClearSearch()
		{
			using func_t = decltype(&CombatGroup::ClearSearch);
			static REL::Relocation<func_t> func{ REL::RelocationID(1259041, 2238193) };  // VR: tested
			return func(this);
		}

		/**
		 * The group's update, once a frame from CombatManager's job, on any of the job threads. Takes `lock` for writing: a hook
		 * may read targets and members, but not call what takes the lock for reading.
		 */
		void Update()
		{
			using func_t = decltype(&CombatGroup::Update);
			static REL::Relocation<func_t> func{ REL::RelocationID(761887, 2238103) };  // VR: checked
			return func(this);
		}

		/**
		 * Moves the members and targets of the smaller group into the larger. False, nothing moved, when CanMergeGroups says no.
		 */
		static bool MergeGroups(CombatGroup* a_first, CombatGroup* a_second)
		{
			using func_t = decltype(&CombatGroup::MergeGroups);
			static REL::Relocation<func_t> func{ REL::RelocationID(368801, 2238126) };  // VR: tested
			return func(a_first, a_second);
		}

		/**
		 * Whether each group could take the other's targets (CanAddTarget).
		 */
		[[nodiscard]] static bool CanMergeGroups(CombatGroup* a_first, CombatGroup* a_second)
		{
			using func_t = decltype(&CombatGroup::CanMergeGroups);
			static REL::Relocation<func_t> func{ REL::RelocationID(673402, 2238127) };  // VR: tested
			return func(a_first, a_second);
		}

		/**
		 * Splits the members who can't attack a_target (Actor::CanAttackActor) off into a group of their own. True when everybody
		 * who is left can attack it; false when some can't and stay. It takes the group's lock itself.
		 */
		[[nodiscard]] bool CheckSplitGroupForTarget(Actor& a_target)
		{
			using func_t = decltype(&CombatGroup::CheckSplitGroupForTarget);
			static REL::Relocation<func_t> func{ REL::RelocationID(693266, 2238110) };  // VR: checked
			return func(this, a_target);
		}

		/**
		 * Turns the IDs the group was loaded with into pointers.
		 */
		void FinishLoadGame(BGSLoadGameBuffer* a_buffer)
		{
			using func_t = decltype(&CombatGroup::FinishLoadGame);
			static REL::Relocation<func_t> func{ REL::RelocationID(909070, 2238211) };  // VR: checked
			return func(this, a_buffer);
		}

		/**
		 * Removes a member by its index: the engine's name is RemoveMember too. The caller holds the group's lock.
		 */
		void RemoveMemberByIndex(std::uint32_t a_index)
		{
			using func_t = decltype(&CombatGroup::RemoveMemberByIndex);
			static REL::Relocation<func_t> func{ REL::RelocationID(382, 2238219) };  // VR: checked
			return func(this, a_index);
		}

		/**
		 * Removes a target by its index: the engine's name is RemoveTarget too. The caller holds the group's lock.
		 */
		void RemoveTargetByIndex(std::uint32_t a_index)
		{
			using func_t = decltype(&CombatGroup::RemoveTargetByIndex);
			static REL::Relocation<func_t> func{ REL::RelocationID(160109, 2238220) };  // VR: checked
			return func(this, a_index);
		}

		/**
		 * Moves some members to a new group with the same targets, which is the result. The caller holds the group's
		 * lock.
		 */
		[[nodiscard]] CombatGroup* SplitGroup(BSTObjectArena<BSTTuple<Actor*, CombatMember*>, BSTObjectArenaScrapAlloc, 32>& a_members)
		{
			using func_t = decltype(&CombatGroup::SplitGroup);
			static REL::Relocation<func_t> func{ REL::RelocationID(393233, 2238128) };  // VR: checked
			return func(this, a_members);
		}

		/**
		 * Counts how many members attack each target. A step of Update, with the lock held.
		 */
		void UpdateAttackerCounts()
		{
			using func_t = decltype(&CombatGroup::UpdateAttackerCounts);
			static REL::Relocation<func_t> func{ REL::RelocationID(198394, 2238224) };  // VR: checked
			return func(this);
		}

		/**
		 * Counts the members by what they do. A step of Update, with the lock held.
		 */
		void UpdateCounts()
		{
			using func_t = decltype(&CombatGroup::UpdateCounts);
			static REL::Relocation<func_t> func{ REL::RelocationID(650910, 2238223) };  // VR: checked
			return func(this);
		}

		/**
		 * Removes the members that are gone. A step of Update, with the lock held.
		 */
		void UpdateMembers()
		{
			using func_t = decltype(&CombatGroup::UpdateMembers);
			static REL::Relocation<func_t> func{ REL::RelocationID(1393452, 2238226) };  // VR: checked
			return func(this);
		}

		/**
		 * Moves the group's search for a lost target on. A step of Update, with the lock held.
		 */
		void UpdateSearch()
		{
			using func_t = decltype(&CombatGroup::UpdateSearch);
			static REL::Relocation<func_t> func{ REL::RelocationID(604634, 2238187) };  // VR: checked
			return func(this);
		}

		/**
		 * Lowers or raises what the group knows of a hidden player. A step of Update, with the lock held.
		 */
		void UpdateStealthPoints()
		{
			using func_t = decltype(&CombatGroup::UpdateStealthPoints);
			static REL::Relocation<func_t> func{ REL::RelocationID(1193510, 2238227) };  // VR: checked
			return func(this);
		}

		/**
		 * Refreshes the threat and the last place of each target, and drops the ones that are lost. A step of Update,
		 * with the lock held.
		 */
		void UpdateTargets()
		{
			using func_t = decltype(&CombatGroup::UpdateTargets);
			static REL::Relocation<func_t> func{ REL::RelocationID(1327785, 2238225) };  // VR: checked
			return func(this);
		}

		/**
		 * The first of the group's enemies that is a guard, null without one.
		 */
		[[nodiscard]] Actor* IsInCombatWithGuard() const
		{
			using func_t = decltype(&CombatGroup::IsInCombatWithGuard);
			static REL::Relocation<func_t> func{ REL::VariantID(1443777, 2238180, 0x10AD110) };  // VR: tested
			return func(this);
		}

		// members
		std::uint32_t                      id;                       // 000
		std::uint32_t                      index;                    // 004 - its place in CombatManager::groups
		BSTArray<CombatTarget>             targets;                  // 008
		BSTArray<CombatMember>             members;                  // 020
		void*                              detectionListener;        // 038 - CombatGroupDetectionListener
		BSTArray<NiPointer<CombatCluster>> clusters;                 // 40 - the members that stand together
		AITimer                            combatStrengthTimer;      // 58
		AITimer                            updateTimer;              // 60
		AITimer                            combatMusicUpdateTimer;   // 68
		AITimer                            stealthPointUpdateTimer;  // 70
		CombatBlackboard*                  blackboard;               // 078
		float                              memberTotalHealth;        // 80
		float                              memberWeightedDPS;        // 84
		float                              memberCombatStrength;     // 88
		float                              targetTotalHealth;        // 8C
		float                              targetWeightedDPS;        // 90
		float                              targetCombatStrength;     // 94
		std::uint32_t                      searchCount;              // 098 - not 0 while the group searches for lost targets
		std::uint32_t                      unk09C;                   // 9C
		BSPathingLOSGridMap*               pathingLOSGridMap;        // A0 - counted
		AITimer                            searchUpdateTimer;        // A8
		AITimer                            searchAreaUpdateTimer;    // B0
		AITimeStamp                        searchStartedTime;        // B8
		ActorHandle                        searchingMember;          // 0BC
		BGSWorldLocation                   searchCenter;             // C0
		float                              searchRadius;             // D8
		BSTArray<CombatSearchLocation>     searchLocations;          // E0
		BSTArray<CombatSearchDoor>         searchTeleportDoors;      // F8
		std::uint32_t                      initializedMemberCount;   // 110
		std::uint32_t                      fleeingMemberCount;       // 114 - counted by Update
		std::uint32_t                      fightingMemberCount;      // 118 - counted by Update
		std::int8_t                        combatMusicState;         // 11C
		std::uint8_t                       pad11D[3];                // 11D
		BSReadWriteLock                    lock;                     // 120
	};
	static_assert(sizeof(CombatGroup) == 0x128);
	static_assert(offsetof(CombatGroup, blackboard) == 0x78);
	static_assert(offsetof(CombatGroup, searchingMember) == 0xBC);
	static_assert(offsetof(CombatGroup, lock) == 0x120);

	/**
	 * Holds the combat groups of the loaded area.
	 */
	class CombatManager
	{
	public:
		[[nodiscard]] static CombatManager* GetSingleton()
		{
			static REL::Relocation<CombatManager**> singleton{ REL::RelocationID(333664, 2691946, 333664, 4799239) };  // VR: tested
			return *singleton;
		}

		/**
		 * The group with that id, null without one. Takes `lock` for reading.
		 */
		[[nodiscard]] CombatGroup* GetCombatGroup(std::uint32_t a_id)
		{
			using func_t = decltype(&CombatManager::GetCombatGroup);
			static REL::Relocation<func_t> func{ REL::RelocationID(1005357, 2240028) };  // VR: tested
			return func(this, a_id);
		}

		/**
		 * Makes an empty group. The next UpdateMainThread deletes it unless it has a member by then. Takes `lock` for writing.
		 */
		CombatGroup* CreateCombatGroup()
		{
			using func_t = decltype(&CombatManager::CreateCombatGroup);
			static REL::Relocation<func_t> func{ REL::RelocationID(1350805, 2240029) };  // VR: tested
			return func(this);
		}

		/**
		 * CombatGroup::AddMember for a group that may be gone: false when a_group isn't one of the manager's, true also for an
		 * actor it has already. Takes `lock` for writing.
		 */
		bool AddMemberToGroup(Actor& a_actor, CombatGroup* a_group)
		{
			using func_t = decltype(&CombatManager::AddMemberToGroup);
			static REL::Relocation<func_t> func{ REL::RelocationID(1138371, 2240003) };  // VR: tested
			return func(this, a_actor, a_group);
		}

		/**
		 * Drops the actor from the targets of every group. Takes no lock: call it on the main thread.
		 */
		void StopCombatWithActor(Actor* a_actor)
		{
			using func_t = decltype(&CombatManager::StopCombatWithActor);
			static REL::Relocation<func_t> func{ REL::RelocationID(88230, 2240002) };  // VR: tested
			return func(this, a_actor);
		}

		/**
		 * How long ago the best informed group knew where the actor is, 10 seconds as 1, at most 1. Groups that lost it don't
		 * count.
		 */
		[[nodiscard]] float GetTargetLostPercentage(Actor* a_actor)
		{
			using func_t = decltype(&CombatManager::GetTargetLostPercentage);
			static REL::Relocation<func_t> func{ REL::RelocationID(154107, 2240005) };  // VR: tested
			return func(this, a_actor);
		}

		/**
		 * The lowest stealth points the actor has with any group.
		 */
		[[nodiscard]] float GetStealthPoints(Actor* a_actor)
		{
			using func_t = decltype(&CombatManager::GetStealthPoints);
			static REL::Relocation<func_t> func{ REL::RelocationID(233530, 2240006) };  // VR: tested
			return func(this, a_actor);
		}

		/**
		 * Whether the fights around the player call for combat music.
		 */
		[[nodiscard]] bool ShouldPlayCombatMusic()
		{
			using func_t = decltype(&CombatManager::ShouldPlayCombatMusic);
			static REL::Relocation<func_t> func{ REL::RelocationID(1280640, 2240017) };  // VR: checked
			return func(this);
		}

		/**
		 * Has a_actor leave the player's group for one of its own and makes it a target of the player's side; its new group.
		 */
		CombatGroup* SplitPlayerCombatGroup(Actor* a_actor)
		{
			using func_t = decltype(&CombatManager::SplitPlayerCombatGroup);
			static REL::Relocation<func_t> func{ REL::RelocationID(1164599, 2240030) };  // VR: checked
			return func(this, a_actor);
		}

		/**
		 * Whether a_actor would join the fight of one of the targets of a_other's group, against a_other.
		 */
		[[nodiscard]] bool GetWantToHelpTarget(Actor* a_actor, Actor* a_other)
		{
			using func_t = decltype(&CombatManager::GetWantToHelpTarget);
			static REL::Relocation<func_t> func{ REL::RelocationID(1428724, 2240009) };  // VR: checked
			return func(this, a_actor, a_other);
		}

		// members
		std::uint64_t                   unk00;                   // 00
		NiTPrimitiveArray<CombatGroup*> groups;                  // 08 - has empty places
		LocalActorTargetingMap*         localActorTargetingMap;  // 20 - under localActorLock
		CombatBlackboard*               blackboard;              // 28
		BSReadWriteLock                 lock;                    // 30 - groups'
		BSReadWriteLock                 localActorLock;          // 38
		AITimeStamp                     combatMusicStartedTime;  // 40
		AITimer                         combatMusicStopTimer;    // 44
		AITimer                         combatMusicUpdateTimer;  // 4C
		std::uint32_t                   memberCount;             // 54 - over all groups
		std::uint32_t                   nextGroupID;             // 58
	};
	static_assert(offsetof(CombatManager, lock) == 0x30);
	static_assert(offsetof(CombatManager, nextGroupID) == 0x58);
}
