#pragma once

#include "RE/Bethesda/Actor.h"
#include "RE/Bethesda/BSFixedString.h"
#include "RE/Bethesda/BSLock.h"
#include "RE/Bethesda/BSModelDB.h"
#include "RE/Bethesda/BSTArray.h"
#include "RE/Bethesda/BSTHashMap.h"
#include "RE/Bethesda/BSTObjectArena.h"
#include "RE/Bethesda/BSTSmartPointer.h"
#include "RE/Bethesda/TESBoundObjects.h"
#include "RE/Bethesda/bhkPickData.h"
#include "RE/NetImmerse/NiAVObject.h"
#include "RE/NetImmerse/NiPoint.h"

namespace RE
{
	class IAnimationGraphManagerHolder;
	class AnimationSpeedContour;
	struct SubgraphIdentifier;
	class BGSAction;
	class Actor;
	class IKeywordFormBase;
	struct SubgraphHandle;
	class TESObjectREFR;
	class BGSAttackData;

	class BSPathingLocation;
	class TESActionData;

	namespace CombatUtilities
	{
		inline bool CalculateProjectileLOS(
			Actor*          a_actor,
			BGSProjectile*  a_projectile,
			float           a_projectileSpeed,
			const NiPoint3& a_launchPos,
			const NiPoint3& a_targetPos,
			NiPoint3*       a_hitPos,
			TESObjectREFR** a_collidee,
			float*          a_distanceFraction)
		{
			using func_t = bool (*)(Actor*, BGSProjectile*, float, const NiPoint3&, const NiPoint3&, NiPoint3*, TESObjectREFR**, float*);
			static REL::Relocation<func_t> func{ REL::RelocationID(798616, 2240617) };
			return func(a_actor, a_projectile, a_projectileSpeed, a_launchPos, a_targetPos, a_hitPos, a_collidee, a_distanceFraction);
		}

		/**
		 * Casts a_pickData's ray in the actor's cell the way the projectile would fly: with a sphere of its collision radius
		 * when that is 5 or more. a_pickData.collector must point to a collector for the sphere (hknpClosestHitCollector, or
		 * the engine's ProjectileLOSCollector): the engine uses it unchecked. Returns the 3D it hit, the cell's own when the
		 * body has none, and null for no hit.
		 */
		inline NiAVObject* CalculateProjectileLOS(Actor* a_actor, BGSProjectile* a_projectile, bhkPickData& a_pickData)
		{
			using func_t = NiAVObject* (*)(Actor*, BGSProjectile*, bhkPickData&);
			static REL::Relocation<func_t> func{ REL::RelocationID(55339, 2240616) };  // VR: checked
			return func(a_actor, a_projectile, a_pickData);
		}

		[[nodiscard]] inline bool IsActorUsingMagic(Actor* a_actor)
		{
			using func_t = decltype(&IsActorUsingMagic);
			static REL::Relocation<func_t> func{ REL::VariantID(1203754, 2240627, 0x1133C30) };  // VR: checked
			return func(a_actor);
		}

		[[nodiscard]] inline bool IsActorUsingMelee(Actor* a_actor)
		{
			using func_t = decltype(&IsActorUsingMelee);
			static REL::Relocation<func_t> func{ REL::RelocationID(858050, 2240626) };  // VR: checked
			return func(a_actor);
		}

		[[nodiscard]] inline bool IsActorUsingUnarmed(Actor* a_actor)
		{
			using func_t = decltype(&CombatUtilities::IsActorUsingUnarmed);
			static REL::Relocation<func_t> func{ REL::RelocationID(1483696, 2240625) };  // VR: tested
			return func(a_actor);
		}

		// The angles in radians that aim along a vector.
		inline void GetAimAnglesFromVector(const NiPoint3& a_vector, float& a_heading, float& a_pitch)
		{
			using func_t = decltype(&CombatUtilities::GetAimAnglesFromVector);
			static REL::Relocation<func_t> func{ REL::RelocationID(1306269, 2240698) };  // VR: tested
			return func(a_vector, a_heading, a_pitch);
		}

		inline bool CalculateProjectileTrajectory(
			const NiPoint3& a_projectilePos,
			const NiPoint3& a_projectileVelocity,
			float           a_projectileGravity,
			const NiPoint3& a_targetPos,
			float           a_heading,
			NiPoint3&       a_trajectoryPos)
		{
			using func_t = decltype(&CalculateProjectileTrajectory);
			static REL::Relocation<func_t> func{ REL::RelocationID(1575156, 2240611) };
			return func(a_projectilePos, a_projectileVelocity, a_projectileGravity, a_targetPos, a_heading, a_trajectoryPos);
		}

		static REL::Relocation<float> fWorldGravity{ REL::RelocationID(1378547, 2700340) };

		/**
		 * A place near a_location on its navmesh where an actor of a_radius (Actor::GetRadius) and a_traversal
		 * (Actor::GetTraversalFlags) has room; a_result may be a_location. False when there is none.
		 */
		[[nodiscard]] inline bool FindValidNavmeshLocation(const BSPathingLocation& a_location, float a_radius, std::uint8_t a_traversal, BSPathingLocation& a_result)
		{
			using func_t = decltype(&FindValidNavmeshLocation);
			static REL::Relocation<func_t> func{ REL::RelocationID(783474, 2240643) };  // VR: checked
			return func(a_location, a_radius, a_traversal, a_result);
		}

		/**
		 * The square of the distance a melee blow has to cover: between the bodies, not their origins, as if they stood at the two
		 * positions.
		 */
		[[nodiscard]] inline float CalculateMeleeDistanceSquared(Actor* a_attacker, const NiPoint3& a_attackerPos, Actor* a_target, const NiPoint3& a_targetPos)
		{
			using func_t = decltype(&CalculateMeleeDistanceSquared);
			static REL::Relocation<func_t> func{ REL::RelocationID(1145669, 2240663) };  // VR: tested
			return func(a_attacker, a_attackerPos, a_target, a_targetPos);
		}

		/**
		 * Whether nothing a character collides with stands between two points; a_target itself doesn't count. The three pointers get
		 * what was hit and may be null. a_actor isn't read.
		 */
		[[nodiscard]] inline bool CalculateMovementLOS(Actor& a_actor, TESObjectREFR& a_target, const NiPoint3& a_from, const NiPoint3& a_to, NiPoint3* a_hitPos, TESObjectREFR** a_collidee, float* a_fraction)
		{
			using func_t = decltype(&CalculateMovementLOS);
			static REL::Relocation<func_t> func{ REL::RelocationID(422232, 2240620) };  // VR: tested
			return func(a_actor, a_target, a_from, a_to, a_hitPos, a_collidee, a_fraction);
		}

		/**
		 * The pitch, in radians, at which a projectile of a_speed falls on a point a_toTarget away. a_gravity is the projectile's
		 * share of the world's, a_high picks the lob.
		 */
		[[nodiscard]] inline float FindAngleOfProjectile(NiPoint3 a_toTarget, float a_speed, float a_gravity, bool a_high)
		{
			using func_t = decltype(&FindAngleOfProjectile);
			static REL::Relocation<func_t> func{ REL::RelocationID(938925, 2240603) };  // VR: tested
			return func(a_toTarget, a_speed, a_gravity, a_high);
		}

		/**
		 * Whether a target is inside the angle an attack strikes. a_difference, which may be null, gets the angle to
		 * it, in radians.
		 */
		[[nodiscard]] inline bool IsTargetWithinStrikeAngle(Actor* a_actor, TESObjectREFR* a_target, BGSAttackData* a_attack, float a_angle, float* a_difference, bool a_flag)
		{
			using func_t = decltype(&IsTargetWithinStrikeAngle);
			static REL::Relocation<func_t> func{ REL::RelocationID(1347011, 2240613) };  // VR: tested
			return func(a_actor, a_target, a_attack, a_angle, a_difference, a_flag);
		}
	};

	namespace AnimationSystemUtils
	{
		/**
		 * A clip and its playback, as the helpers here collect them. Its fields are not mapped.
		 */
		struct UtilsClipData;

		inline bool WillEventChangeState(const TESObjectREFR& a_ref, const BSFixedString& a_evn)
		{
			using func_t = decltype(&WillEventChangeState);
			static REL::Relocation<func_t> func{ REL::RelocationID(35074, 2214271) };
			return func(a_ref, a_evn);
		}

		// True when each graph of the manager has loaded its sub-graph in a_handles (or a_handles is empty); queues the
		// loads not started yet at a_priority. False for a null manager.
		[[nodiscard]] inline bool IsAnimationSubGraphLoaded(BSTSmartPointer<BSAnimationGraphManager>& a_manager, BSTSmallArray<SubgraphHandle, 2>& a_handles, IO_TASK_PRIORITY& a_priority)
		{
			using func_t = decltype(&IsAnimationSubGraphLoaded);
			static REL::Relocation<func_t> func{ REL::RelocationID(367210, 2214335) };  // VR: tested
			return func(a_manager, a_handles, a_priority);
		}

		// Releases the manager's graphs' sub-graphs in a_handles. Does nothing for empty a_handles.
		inline void ReleaseSubGraph(BSTSmartPointer<BSAnimationGraphManager>& a_manager, BSTSmallArray<SubgraphHandle, 2>& a_handles)
		{
			using func_t = decltype(&ReleaseSubGraph);
			static REL::Relocation<func_t> func{ REL::RelocationID(7503, 2214336) };  // VR: tested
			return func(a_manager, a_handles);
		}

		/**
		 * The length in seconds of the longest animation the reference's graph plays now, 0 without one.
		 */
		[[nodiscard]] inline float GetAnimationMaxDuration(TESObjectREFR& a_ref)
		{
			using func_t = decltype(&GetAnimationMaxDuration);
			static REL::Relocation<func_t> func{ REL::RelocationID(177755, 2214279) };  // VR: checked
			return func(a_ref);
		}

		/**
		 * The speed contour of the subgraph a holder's graph plays now. False when it has none.
		 */
		[[nodiscard]] inline bool GetActiveContourFromHolder(IAnimationGraphManagerHolder& a_holder, BSTSmartPointer<AnimationSpeedContour>& a_contour)
		{
			using func_t = decltype(&GetActiveContourFromHolder);
			static REL::Relocation<func_t> func{ REL::RelocationID(1388221, 2214292) };  // VR: checked
			return func(a_holder, a_contour);
		}

		/**
		 * The subgraph and the clip a holder's graph plays now, which GetActiveContourFromHolder looks its contour up
		 * with. 1.10.163 and FO4VR have it inlined there.
		 */
		[[nodiscard]] inline bool GetContourInformation(IAnimationGraphManagerHolder& a_holder, SubgraphIdentifier& a_subgraph, BSFixedString& a_clip)
		{
			using func_t = decltype(&GetContourInformation);
			static REL::Relocation<func_t> func{ REL::VariantID(0, 2214291, 0) };  // VR: broken (VR has none)
			return func(a_holder, a_subgraph, a_clip);
		}

		/**
		 * The default object ActionInitializeToBaseState, null when it isn't an action.
		 */
		[[nodiscard]] inline BGSAction* GetDefaultObjectForActionInitializeToBaseState()
		{
			using func_t = decltype(&GetDefaultObjectForActionInitializeToBaseState);
			static REL::Relocation<func_t> func{ REL::RelocationID(639576, 0) };  // VR: tested
			return func();
		}

		/**
		 * When an event comes in the clips that play, and where the clip is now, in seconds. False when none has the
		 * event. a_relativeToCurrent counts from the clip's place now.
		 */
		[[nodiscard]] inline bool GetTimesForClipDataFromEvent(BSScrapArray<UtilsClipData>& a_clips, const BSFixedString& a_event, float& a_time, float& a_currentTime, bool a_relativeToCurrent)
		{
			using func_t = decltype(&GetTimesForClipDataFromEvent);
			static REL::Relocation<func_t> func{ REL::RelocationID(45902, 2214276) };  // VR: checked
			return func(a_clips, a_event, a_time, a_currentTime, a_relativeToCurrent);
		}
	}

	/**
	 * The behavior graphs, animations and speed contours of each race's animation subgraphs, by subgraph identifier.
	 *
	 */
	class BGSAnimationSubGraphDataSingleton
	{
	public:
		/**
		 * The subgraphs of a race.
		 */
		struct RaceSubGraphData
		{
		public:
			/**
			 * A subgraph: its behavior file, its animation folders and the keywords that ask for it. 0x70 bytes.
			 */
			struct SubGraphData;

			/**
			 * The subgraphs of one kind, and where those for an actor with so many keywords start.
			 */
			struct SubGraphDataArray
			{
			public:
				// members
				BSTArray<SubGraphData>  subGraphs;                      // 00
				BSTArray<std::uint32_t> actorKeywordCountStartIndices;  // 18 - by a count of keywords, the first subgraph that asks for no more; -1 for none
			};
			static_assert(sizeof(SubGraphDataArray) == 0x30);

			// members
			SubGraphDataArray               subGraphs[10];  // 000 - by role * 2 + 1 for the first person
			BSTSmallArray<std::uint32_t, 2> ownedRaces;     // 1E0 - the form IDs of the races whose data was added
			std::uint8_t                    useCount;       // 1F8
		};
		static_assert(sizeof(RaceSubGraphData) == 0x200);

		/**
		 * What a subgraph animates: the third person's body, the first person's, a piece of furniture. Its values are not mapped.
		 */
		enum class Role : std::uint32_t;

		/**
		 * The behavior file and the animation folders of a subgraph. False when it isn't known. a_race is the first
		 * key of the table, a race's ID.
		 */
		[[nodiscard]] bool RetrieveSubGraphData(std::uint32_t a_race, const SubgraphIdentifier& a_subgraph, BSFixedString& a_behavior, BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32>& a_paths)
		{
			using func_t = decltype(&BGSAnimationSubGraphDataSingleton::RetrieveSubGraphData);
			static REL::Relocation<func_t> func{ REL::RelocationID(1291992, 2188860) };  // VR: checked
			return func(this, a_race, a_subgraph, a_behavior, a_paths);
		}

		/**
		 * The one object; null before the game's data has loaded.
		 */
		[[nodiscard]] static BGSAnimationSubGraphDataSingleton* GetSingleton()
		{
			static REL::Relocation<BGSAnimationSubGraphDataSingleton**> singleton{ REL::RelocationID(1363506, 2688845, 1363506, 4796109) };  // VR: tested
			return *singleton;
		}

		// members
		std::uint64_t                            unk00;                    // 00
		BSTHashMap<std::uint32_t, std::uint32_t> raceToSubGraphDataIndex;  // 08 - by the race's form ID
		BSTArray<RaceSubGraphData>               raceSubGraphData;         // 38
		BSReadWriteLock                          dataLock;                 // 50
	};

	namespace BGSAnimationSystemUtils
	{
		struct ActiveSyncInfo
		{
		public:
			// members
			BSTObjectArena<BSTTuple<BSFixedString, float>> otherSyncInfo;    // 00
			float                                          currentAnimTime;  // 40
			float                                          animSpeedMult;    // 44
			float                                          totalAnimTime;    // 48
		};
		static_assert(sizeof(ActiveSyncInfo) == 0x50);

		inline bool GetActiveSyncInfo(const IAnimationGraphManagerHolder* a_graphHolder, ActiveSyncInfo& a_infoOut)
		{
			using func_t = decltype(&GetActiveSyncInfo);
			static REL::Relocation<func_t> func{ REL::RelocationID(1349978, 2214289) };
			return func(a_graphHolder, a_infoOut);
		}

		/**
		 * RequestAnimationSubGraph for a_race's sub-graph data instead of the actor's visuals race (that overload calls
		 * this one with GetVisualsRace and a null a_arena). a_arena is where the engine keeps what it asked for by name;
		 * pass null.
		 */
		inline bool RequestAnimationSubGraph(Actor& a_actor, TESRace& a_race, BSAnimationGraphManager& a_manager, std::int32_t& a_role, BSScrapArray<IKeywordFormBase*>& a_targetKeywords, IO_TASK_PRIORITY& a_priority, BSTSmallArray<SubgraphHandle, 2>& a_handles, BSTSmallArray<SubgraphIdentifier, 2>& a_identifiers, void* a_arena)
		{
			using func_t = bool (*)(Actor&, TESRace&, BSAnimationGraphManager&, std::int32_t&, BSScrapArray<IKeywordFormBase*>&, IO_TASK_PRIORITY&, BSTSmallArray<SubgraphHandle, 2>&, BSTSmallArray<SubgraphIdentifier, 2>&, void*);
			static REL::Relocation<func_t> func{ REL::RelocationID(969017, 2236383) };  // VR: verified
			return func(a_actor, a_race, a_manager, a_role, a_targetKeywords, a_priority, a_handles, a_identifiers, a_arena);
		}

		// Asks for the sub-graphs that the target keywords pick for the actor's visuals race in a_role (an index of the
		// race's sub-graph data), one handle and identifier per graph of a_manager. Load them with
		// AnimationSystemUtils::IsAnimationSubGraphLoaded, free them with ReleaseSubGraph. False when the actor has no race.
		inline bool RequestAnimationSubGraph(Actor& a_actor, BSAnimationGraphManager& a_manager, std::int32_t& a_role, BSScrapArray<IKeywordFormBase*>& a_targetKeywords, IO_TASK_PRIORITY& a_priority, BSTSmallArray<SubgraphHandle, 2>& a_handles, BSTSmallArray<SubgraphIdentifier, 2>& a_identifiers)
		{
			using func_t = bool (*)(Actor&, BSAnimationGraphManager&, std::int32_t&, BSScrapArray<IKeywordFormBase*>&, IO_TASK_PRIORITY&, BSTSmallArray<SubgraphHandle, 2>&, BSTSmallArray<SubgraphIdentifier, 2>&);
			static REL::Relocation<func_t> func{ REL::RelocationID(185117, 2236382) };  // VR: tested
			return func(a_actor, a_manager, a_role, a_targetKeywords, a_priority, a_handles, a_identifiers);
		}

		inline bool InitializeActorInstant(Actor& a_actor, bool a_update3D)
		{
			using func_t = decltype(&InitializeActorInstant);
			static REL::Relocation<func_t> func{ REL::RelocationID(672857, 2236393) };
			return func(a_actor, a_update3D);
		}

		inline bool IsActiveGraphInTransition(const TESObjectREFR* a_refr)
		{
			using func_t = decltype(&IsActiveGraphInTransition);
			static REL::Relocation<func_t> func{ REL::RelocationID(839650, 2214305) };
			return func(a_refr);
		}

		/**
		 * Runs a_action on a_actor's graph and gives a_file, the animation file its dynamic idle resolves to; false when the action
		 * was refused or the actor has no graph.
		 */
		[[nodiscard]] inline bool RunActionOnActorGetFile(Actor& a_actor, TESActionData& a_action, BSFixedString& a_file, bool a_allowActiveButReleasedRoots)
		{
			using func_t = decltype(&RunActionOnActorGetFile);
			static REL::Relocation<func_t> func{ REL::RelocationID(1073018, 2236389) };  // VR: tested
			return func(a_actor, a_action, a_file, a_allowActiveButReleasedRoots);
		}

		/**
		 * The path of the behavior project of the actor's race and animation sex.
		 */
		[[nodiscard]] inline const char* GetProjectForActor(Actor& a_actor)
		{
			using func_t = decltype(&GetProjectForActor);
			static REL::Relocation<func_t> func{ REL::RelocationID(804224, 2236395) };  // VR: tested
			return func(a_actor);
		}

		/**
		 * AnimationSystemUtils::IsAnimationSubGraphLoaded for the actor's own graph manager; true for no handles.
		 */
		[[nodiscard]] inline bool IsAnimationSubGraphLoaded(Actor& a_actor, BSTSmallArray<SubgraphHandle, 2>& a_handles, IO_TASK_PRIORITY& a_priority)
		{
			using func_t = decltype(&IsAnimationSubGraphLoaded);
			static REL::Relocation<func_t> func{ REL::RelocationID(941561, 2236385) };  // VR: tested
			return func(a_actor, a_handles, a_priority);
		}

		/**
		 * Whether the animation file of a dynamic idle still loads for the reference.
		 */
		[[nodiscard]] inline bool IsIdleLoading(TESObjectREFR& a_ref, const BSFixedString& a_file)
		{
			using func_t = decltype(&IsIdleLoading);
			static REL::Relocation<func_t> func{ REL::RelocationID(686648, 2236391) };  // VR: checked
			return func(a_ref, a_file);
		}

		/**
		 * Runs a_action on the actor's graph: RunActionOnActorGetFile without the file. False when it was refused.
		 */
		inline bool RunActionOnActor(Actor& a_actor, TESActionData& a_action, bool a_unk3)
		{
			using func_t = bool (*)(Actor&, TESActionData&, bool);
			static REL::Relocation<func_t> func{ REL::RelocationID(22408, 2236388) };  // VR: verified
			return func(a_actor, a_action, a_unk3);
		}

		/**
		 * Runs a_action with a_file as the animation its dynamic idle plays. False when it was refused.
		 */
		inline bool RunActionOnActor(Actor& a_actor, TESActionData& a_action, const BSFixedString& a_file)
		{
			using func_t = bool (*)(Actor&, TESActionData&, const BSFixedString&);
			static REL::Relocation<func_t> func{ REL::RelocationID(340765, 2236390) };  // VR: tested
			return func(a_actor, a_action, a_file);
		}

		/**
		 * Adds the subgraphs that match an actor's race and the given keyword forms (a weapon, a piece of furniture)
		 * to a_subgraphs.
		 */
		inline void GatherAnimationSubGraph(Actor& a_actor, const BGSAnimationSubGraphDataSingleton::Role& a_role, BSScrapArray<IKeywordFormBase*>& a_keywords, BSTSmallArray<SubgraphIdentifier, 2>& a_subgraphs)
		{
			using func_t = decltype(&GatherAnimationSubGraph);
			static REL::Relocation<func_t> func{ REL::RelocationID(516584, 2236384) };  // VR: checked
			return func(a_actor, a_role, a_keywords, a_subgraphs);
		}

		/**
		 * Lets an actor's graphs give up some subgraphs, and takes the handles of those they had off the array. a_relinkNow is
		 * BSBehaviorGraphSwapSingleton::ReleaseSubGraph's.
		 */
		inline void ReleaseSubGraph(Actor& a_actor, BSTSmallArray<SubgraphHandle, 2>& a_handles, bool a_relinkNow)
		{
			using func_t = decltype(&ReleaseSubGraph);
			static REL::Relocation<func_t> func{ REL::RelocationID(143557, 2236386) };  // VR: checked
			return func(a_actor, a_handles, a_relinkNow);
		}

		/**
		 * Whether the actor's speeds come from its animations' speed contours: the setting is on and the actor's graph
		 * moves it.
		 */
		[[nodiscard]] inline bool UseSpeedContoursForMovementCalculations(Actor& a_actor)
		{
			using func_t = decltype(&UseSpeedContoursForMovementCalculations);
			static REL::Relocation<func_t> func{ REL::RelocationID(272153, 2236396) };  // VR: checked
			return func(a_actor);
		}
	};

	namespace MiddleHighUtil
	{
		// Adds the keyword holders of the actor's equipped weapons to a_keywords.
		inline void AddActorWeaponsToTargetKeywords(Actor& a_actor, BSScrapArray<IKeywordFormBase*>& a_keywords)
		{
			using func_t = decltype(&AddActorWeaponsToTargetKeywords);
			static REL::Relocation<func_t> func{ REL::RelocationID(9003, 2232588) };  // VR: tested
			return func(a_actor, a_keywords);
		}

		// Adds the item's keyword holder (its form's BGSKeywordForm::GetInstanceKeywordData for its instance data) to
		// a_keywords, when it has one.
		inline void AddItemToTargetKeywords(BGSObjectInstance& a_item, BSScrapArray<IKeywordFormBase*>& a_keywords)
		{
			using func_t = decltype(&AddItemToTargetKeywords);
			static REL::Relocation<func_t> func{ REL::RelocationID(403882, 2232596) };  // VR: tested
			return func(a_item, a_keywords);
		}
	}

	// Whether the weapon sub-graphs that the actor's weapons pick differ from a_current, such as the actor's
	// MiddleHighProcessData::currentWeaponSubGraphID. The engine's own is in an anonymous namespace.
	[[nodiscard]] inline bool IsWeaponAnimationChangeNecessary(Actor& a_actor, const BSTSmallArray<SubgraphIdentifier, 2>& a_current)
	{
		using func_t = decltype(&IsWeaponAnimationChangeNecessary);
		static REL::Relocation<func_t> func{ REL::RelocationID(331808, 2232157) };  // VR: tested
		return func(a_actor, a_current);
	}

	namespace PerkUtilities
	{
		inline void RemoveGrenadeTrajectory()
		{
			using func_t = decltype(&RemoveGrenadeTrajectory);
			static REL::Relocation<func_t> func{ REL::RelocationID(672186, 2233303) };
			return func();
		}

		/**
		 * Makes the arc that shows where the grenade the player is about to throw will go, as a bendable spline below a reference that
		 * is kept for it.
		 */
		inline void UpdateGrenadeTrajectory()
		{
			using func_t = decltype(&UpdateGrenadeTrajectory);
			static REL::Relocation<func_t> func{ REL::VariantID(381377, 2233302, 0xF34260) };  // VR: checked
			return func();
		}
	}

	namespace MovementUtils
	{
		/**
		* The unit direction Euler angles (radians) face.
		*/
		inline void ComputeDirectionFromEulerAngles(const NiPoint3& a_angles, NiPoint3& a_direction)
		{
			using func_t = decltype(&ComputeDirectionFromEulerAngles);
			static REL::Relocation<func_t> func{ REL::RelocationID(1336929, 2301599) };  // VR: tested
			return func(a_angles, a_direction);
		}
	}

	namespace AIFormulas
	{
		/**
		 * Whether a_ref counts as outdoors for detection: not in an interior, nor in a world with a lighting template of its own.
		 */
		[[nodiscard]] inline bool GetInDetectionExterior(TESObjectREFR* a_ref)
		{
			using func_t = decltype(&GetInDetectionExterior);
			static REL::Relocation<func_t> func{ REL::VariantID(856104, 2208961, 0x64A640) };  // VR: tested
			return func(a_ref);
		}
	}
}
