#pragma once

// hknpWorld — Havok 2014 New Physics world (core simulation container)
//
// This is the central physics simulation object in Fallout 4 / FO4VR.
// It owns all bodies, motions, constraints, and event dispatchers.
// Bethesda wraps it in bhkWorld (BSHavok.h), but many operations require
// direct access to the underlying hknpWorld.
//
// Thread safety (Ghidra confirmed 2026-03-19):
//   The world has Havok's own check for two threads at offset +0x690 (hknpThreadSafetyCheck). It counts the users and
//   makes nobody wait: the game's lock is hknpBSWorld's at +0x6D8, which hknpBSWorld::ReadLock and WriteLock take.
//   Structure at +0x690:
//     +0x00: uint32  state (reader count in bits 0-4, writer thread ID in bits 8-31)
//     +0x08: CRITICAL_SECTION (Windows critical section, ~40 bytes)
//     +0x30: byte    enabled flag
//
//   IMPORTANT: All collision query functions (CastRay, CastShape, QueryAabb,
//   GetClosestPoints) acquire their own read lock internally. Callers do NOT
//   need to manage locking for these functions.
//
//   Lock acquire: FUN_1415388f0(world+0x690) — EnterCriticalSection, increment reader count
//   Lock release: FUN_141538a30(world+0x690) — EnterCriticalSection, decrement reader count
//
//   bhkWorld::PickObject also handles its own locking (at bhkWorld+0x6D8,
//   separate from hknpWorld+0x690).
//
// Getting an hknpWorld pointer:
//   // Via bhkWorld (Bethesda wrapper):
//   RE::bhkWorld* bhk = cell->GetbhkWorld();
//   RE::hknpWorld* world = HavokUtils::GetHknpWorld(bhk);  // bhkWorld+0x60
//
// Coordinate space:
//   All hknpWorld operations use Havok space (1 unit ≈ 70 game units).
//   Convert with HavokUtils::kHavokScale (1.0f / 70.0f).
//
// Memory layout (key offsets from 'this'):
//   +0x20  = hknpBody*  body array (stride 0x90, indexed by hknpBodyId::value)
//   +0xE0  = void*      motion array (stride 0x80, indexed by hknpBody::motionIndex)
//   +0x128 = void*      constraint array (stride 0x38)
//   +0x178 = void*      collision query dispatcher
//   +0x5C8 = hknpMaterialLibrary*          material library (hkRefPtr)
//   +0x5D0 = hknpMotionPropertiesLibrary*  motion properties library (hkRefPtr)
//   +0x5D8 = hknpBodyQualityLibrary*       body quality library (hkRefPtr)
//   +0x648 = void*      event dispatcher (hknpEventDispatcher*)
//   +0x690 = void*      read/write lock (critical section)
//
// All REL::IDs verified against fo4_database.csv for Fallout 4 VR.
// Ghidra RE on Fallout4VR.exe.unpacked.exe.

#include "RE/Bethesda/bhkCharacterController.h"
#include "RE/Havok/hkAabb.h"
#include "RE/Havok/hkArray.h"
#include "RE/Havok/hkBitField.h"
#include "RE/Havok/hkBlockStream.h"
#include "RE/Havok/hkMap.h"
#include "RE/Havok/hkReferencedObject.h"
#include "RE/Havok/hkSimdFloat.h"
#include "RE/Havok/hkVector4.h"
#include "RE/Havok/hknpAabbQuery.h"
#include "RE/Havok/hknpBody.h"
#include "RE/Havok/hknpBodyCinfo.h"
#include "RE/Havok/hknpBodyId.h"
#include "RE/Havok/hknpBodyManager.h"
#include "RE/Havok/hknpCollisionCacheManager.h"
#include "RE/Havok/hknpCollisionResult.h"
#include "RE/Havok/hknpConstraintCinfo.h"
#include "RE/Havok/hknpConstraintManager.h"
#include "RE/Havok/hknpEvents.h"
#include "RE/Havok/hknpMaterial.h"
#include "RE/Havok/hknpMaterialId.h"
#include "RE/Havok/hknpModifierManager.h"
#include "RE/Havok/hknpMotion.h"
#include "RE/Havok/hknpMotionManager.h"
#include "RE/Havok/hknpRayCastQuery.h"
#include "RE/Havok/hknpShapeManager.h"
#include "RE/Havok/hknpSolverInfo.h"
#include "RE/Havok/hknpThreadSafetyCheck.h"
#include "RE/Havok/hknpWorldCinfo.h"
#include "RE/Havok/hknpWorldSignals.h"

namespace RE
{
	class hkTaskGraph;
	struct hknpBodyIdPair;
	struct hknpMotionCinfo;

	class hkPrimaryCommandDispatcher;
	class hkSecondaryCommandDispatcher;
	class hkTaskQueue;
	class hknpActionManager;
	class hknpBodyQualityLibrary;
	class hknpCollisionFilter;
	class hknpBroadPhase;
	class hknpCollisionCacheManager;
	class hknpCollisionDispatcher;
	class hknpCollisionQueryCollector;
	class hknpCollisionQueryDispatcherBase;
	class hknpConstraintAtomSolver;
	class hknpContactConstraintSolver;
	class hknpDeactivationManager;
	class hknpEventDispatcher;
	class hknpInternalCommandProcessor;
	class hknpMaterialLibrary;
	class hknpModifierManager;
	class hknpMotionPropertiesLibrary;
	class hknpNullShapeTagCodec;
	class hknpPostCollideTask;
	class hknpPostSolveTask;
	class hknpShape;
	class hknpShapeTagCodec;
	class hknpSimulation;
	class hknpSimulationContext;
	class hknpSolverData;
	class hknpSolverSumVelocity;
	class hknpSolverVelocity;
	class hknpSpaceSplitter;

	/**
	 * What hknpWorld::StepCollide takes. The rest of a step's settings are the world's own: gravity, collisionTolerance and
	 * solverInfo.
	 */
	struct hknpStepInput
	{
	public:
		// members
		float                   deltaTime;                 // 00 - seconds
		std::uint32_t           pad04;                     // 04
		hkBlockStreamAllocator* stepLocalStreamAllocator;  // 08
		std::int32_t            numThreads;                // 10 - of the simulation context
		std::int32_t            numExtraThreads;           // 14 - 0 in the game
		std::uint64_t           pad18;                     // 18
	};
	static_assert(sizeof(hknpStepInput) == 0x20);

	/// hknpEventType — event type enum for the world's event dispatcher.
	///
	/// Subscribe to events via hknpWorld::GetEventSignal(eventType). hknpEvents.h has what each event holds.
	/// Contact impulses (kContactImpulse = 3) are the most commonly used — they fire
	/// when bodies collide and are used by FOCollisionListener for gameplay.
	struct hknpEventType
	{
	public:
		enum Enum
		{
			kManifoldStatus = 1,                      ///< hknpManifoldStatusEvent
			kManifoldProcessed = 2,                   ///< hknpManifoldProcessedEvent
			kContactImpulse = 3,                      ///< hknpContactImpulseEvent (FOCollisionListener uses this)
			kContact = kContactImpulse,               ///< The same by its older name
			kContactImpulseClipped = 4,               ///< hknpContactImpulseClippedEvent
			kIslandActivation = 0xB,                  ///< Simulation island activated/deactivated
			kBroadPhaseExit = 0xC,                    ///< Body left the broadphase region
			kConstraintForce = 0x15,                  ///< hknpConstraintForceEvent
			kBreakableConstraintForceExceeded = 0x16  ///< hknpConstraintForceExceededEvent
		};
	};
	static_assert(std::is_empty_v<hknpEventType>);

	/// hknpWorld — the main Havok physics simulation world.
	///
	/// Typical cell statistics (confirmed in FO4VR):
	///   ~2047 bodies total (~1566 static, ~479 dynamic, 0-2 keyframed)
	///   Body IDs are indices into the body array (0 to ~2047)
	///   Motion index 0 is the shared static motion
	///
	/// Body lifecycle:
	///   1. AllocateMotion()     — get a motion slot (skip for static bodies)
	///   2. hknpBodyCinfo setup  — set shape, motionId, qualityId, etc.
	///   3. CreateBody(cinfo)    — creates body and adds to world
	///   4. ... use body ...
	///   5. RemoveBodies()       — remove from simulation
	///   6. DestroyBodies()      — free body and motion slots
	class hknpWorld :
		public hkReferencedObject  // 000
	{
	public:
		static constexpr auto RTTI{ RTTI::hknpWorld };
		static constexpr auto VTABLE{ VTABLE::hknpWorld };

		/// What CreateBody and AddBodies do about adding a body to the simulation.
		enum class AdditionMode : std::int32_t
		{
			kDoNotAddBody = 0,
			kAddBodyNow = 1,
			kAddBodyInNextStep = 2  ///< Or with CommitAddBodies, whichever comes first
		};

		/// The point a turned body turns around.
		enum class PivotLocation : std::int32_t
		{
			kBodyOrigin = 0,
			kCenterOfMass = 1
		};

		/// What a change of a body does with its cached collisions.
		enum class RebuildCachesMode : std::int32_t
		{
			kRebuild = 0,
			kKeep = 1
		};

		/// Where in a step the world is.
		enum class SimulationStage : std::uint32_t
		{
			kDone = 1u << 0,
			kPreCollide = 1u << 1,
			kCollide = 1u << 2,
			kPostCollide = 1u << 3,
			kPreSolve = 1u << 4,
			kSolve = 1u << 5,
			kPostSolve = 1u << 6
		};

		// =====================================================================
		// Construction / Configuration
		// =====================================================================

		/// Construct a new physics world with the given configuration.
		hknpWorld(hknpWorldCinfo& a_cinfo)
		{
			typedef hknpWorld*             func_t(hknpWorld*, hknpWorldCinfo&);
			static REL::Relocation<func_t> func{ REL::RelocationID(864328, 2255669) };  // VR: tested
			func(this, a_cinfo);
		}

		/// Destroy the world and all contained bodies/constraints.
		~hknpWorld()
		{
			typedef void                   func_t(hknpWorld*);
			static REL::Relocation<func_t> func{ REL::RelocationID(748654, 2255670) };  // VR: tested
			func(this);
		}

		/// Get the current world configuration (inverse of constructor).
		void GetCinfo(hknpWorldCinfo& a_cinfo)
		{
			using func_t = decltype(&hknpWorld::GetCinfo);
			static REL::Relocation<func_t> func{ REL::RelocationID(624763, 2255673) };  // VR: tested
			return func(this, a_cinfo);
		}

		// =====================================================================
		// Collision Queries
		//
		// These query the broadphase + narrowphase for collisions.
		// Results are collected into hknpCollisionQueryCollector instances.
		// Use hknpClosestHitCollector for single closest hit, or
		// hknpAllHitsCollector for all intersecting bodies.
		// =====================================================================

		/// Cast a ray through the world, collecting hits into the collector.
		///
		/// Self-locking: acquires read lock at world+0x690 internally.
		/// Callers do NOT need to manage locking.
		///
		/// @param a_query     Raycast query struct (start point, direction, max distance)
		/// @param a_collector Receives hit results (use hknpClosestHitCollector or hknpAllHitsCollector)
		///
		/// Note: For most gameplay raycasts, prefer bhkWorld::PickObject() which
		/// also handles NiAVObject resolution automatically.
		void CastRay(void* a_query, hknpCollisionQueryCollector* a_collector)
		{
			using func_t = void (*)(hknpWorld*, void*, hknpCollisionQueryCollector*);
			static REL::Relocation<func_t> func{ REL::RelocationID(1440166, 2256242) };  // VR: tested
			return func(this, a_query, a_collector);
		}

		/// CastRay with the query's own type. Its filter is modifierManager's, as hknpAabbQuery.h says.
		void CastRay(const hknpRayCastQuery& a_query, hknpCollisionQueryCollector* a_collector)
		{
			using func_t = void (*)(hknpWorld*, const hknpRayCastQuery&, hknpCollisionQueryCollector*);
			static REL::Relocation<func_t> func{ REL::RelocationID(1440166, 2256242) };  // VR: tested
			func(this, a_query, a_collector);
		}

		/// Sweep a shape through the world (linear cast / shape cast).
		/// This is the Havok 2014 equivalent of "linearCast" from older Havok versions.
		///
		/// Self-locking: acquires read lock at world+0x690 internally.
		/// Callers do NOT need to manage locking.
		///
		/// NOTE: The hknpShapeCastQuery struct is ~0x78 bytes with complex precomputed
		/// inverse direction fields (rcpps + movmskps). Consider using QueryAabb +
		/// post-filter as a simpler alternative for spatial proximity detection.
		///
		/// @param a_query              Shape cast query (~0x78 bytes, partially RE'd)
		/// @param a_queryOrientation   The query shape's rotation (a hkRotationf, three hkVector4f columns)
		/// @param a_collector          Receives hit results
		/// @param a_startPointCollector Optional: collects hits at the start position (can be nullptr)
		void CastShape(void* a_query, void* a_queryOrientation, hknpCollisionQueryCollector* a_collector, hknpCollisionQueryCollector* a_startPointCollector)
		{
			using func_t = decltype(&hknpWorld::CastShape);
			static REL::Relocation<func_t> func{ REL::RelocationID(110287, 2256243) };  // VR: tested
			return func(this, a_query, a_queryOrientation, a_collector, a_startPointCollector);
		}

		/// Find the closest points between a shape and the world geometry.
		///
		/// Self-locking: acquires read lock at world+0x690 internally.
		/// Callers do NOT need to manage locking.
		///
		/// @param a_query     A hknpClosestPointsQuery: the hknpCollisionQuery (00-1F), the query shape at 20, the greatest
		///                    distance (float) at 28, a qword 0 at 30 (as DecalCaster::GetPenetrations fills it)
		/// @param a_transform Transform for the query shape
		/// @param a_collector Receives closest point results
		void GetClosestPoints(void* a_query, hkTransformf& a_transform, hknpCollisionQueryCollector* a_collector)
		{
			using func_t = decltype(&hknpWorld::GetClosestPoints);
			static REL::Relocation<func_t> func{ REL::RelocationID(1053489, 2256245) };  // VR: tested
			return func(this, a_query, a_transform, a_collector);
		}

		/// Query all bodies whose shapes overlap the given AABB.
		///
		/// Performs BOTH broadphase tree traversal AND narrowphase shape geometry
		/// tests. This is NOT a coarse AABB-only check — it tests the actual shape
		/// of each candidate body against the query AABB. Results are filtered by
		/// collisionFilterInfo.
		///
		/// Self-locking: acquires read lock at world+0x690 internally.
		/// Callers do NOT need to manage locking.
		///
		/// Internal behavior (Ghidra confirmed):
		///   1. Acquires read lock at world+0x690
		///   2. Converts AABB to broadphase quantized shorts
		///   3. Broadphase tree query → candidate body ID array
		///   4. For each candidate: collision filter check + narrowphase overlap test
		///   5. Releases read lock, frees candidates
		///
		/// @param a_query     hknpAabbQuery struct (0x40 bytes, see hknpAabbQuery.h)
		/// @param a_collector Receives hits (use hknpAllHitsCollector for multiple results)
		///
		/// WARNING: Use collector.hits._size / collector.hits._data to access results.
		/// The virtual GetNumHits()/GetHits() methods cause linker errors when called
		/// directly — they are declared but have no compiled implementations in the game binary.
		void QueryAabb(hknpAabbQuery* a_query, hknpCollisionQueryCollector* a_collector)
		{
			typedef void                   func_t(hknpWorld*, hknpAabbQuery*, hknpCollisionQueryCollector*);
			static REL::Relocation<func_t> func{ REL::RelocationID(990501, 2256241) };  // VR: tested
			func(this, a_query, a_collector);
		}

		/// Query all bodies whose shapes overlap the given AABB (array output overload).
		///
		/// Same as above but returns results in an hkArray instead of a collector.
		///
		/// @param a_query     hknpAabbQuery struct (0x40 bytes)
		/// @param a_hitsOut   Array that receives body IDs of overlapping bodies
		void QueryAabb(hknpAabbQuery* a_query, hkArray<hknpBodyId>* a_hitsOut)
		{
			typedef void                   func_t(hknpWorld*, hknpAabbQuery*, hkArray<hknpBodyId>*);
			static REL::Relocation<func_t> func{ REL::RelocationID(1536729, 2256240) };  // VR: tested
			func(this, a_query, a_hitsOut);
		}

		// =====================================================================
		// Motion Allocation
		//
		// Motions are separate from bodies and must be allocated before creating
		// non-static bodies. Static bodies use the shared motion at index 0.
		// =====================================================================

		/// Allocate a motion slot from the world's motion free list.
		///
		/// MUST be called before CreateBody() for any non-static body.
		/// Static bodies should NOT call this — they use the shared motion at index 0.
		///
		/// The returned motionId goes into hknpBodyCinfo::motionId.
		///
		/// VR addresses: FUN_141546350 (motion allocator), FUN_1417a2fc0 (motion cinfo ctor)
		///
		/// @return Allocated motion index to set in hknpBodyCinfo::motionId.
		///
		/// Example:
		///   RE::hknpBodyCinfo cinfo;
		///   cinfo.shape = myShape;
		///   cinfo.motionId = { world->AllocateMotion() };  // allocate motion first!
		///   auto bodyId = world->CreateBody(cinfo);
		std::uint32_t AllocateMotion()
		{
			// Construct default motion creation info (0x70 bytes)
			alignas(16) std::uint8_t                  motionCinfo[0x70];
			typedef void*                             motionCinfoCtor_t(void*);
			static REL::Relocation<motionCinfoCtor_t> motionCinfoCtor{ REL::RelocationID(1248706, 2258369) };  // VR: tested
			motionCinfoCtor(motionCinfo);

			// Allocate and initialize motion from the world's motion manager
			std::int32_t                          motionId = 0;
			typedef std::int32_t*                 allocMotion_t(hknpWorld*, std::int32_t*, void*);
			static REL::Relocation<allocMotion_t> allocMotion{ REL::RelocationID(1574333, 2255688) };  // VR: tested
			allocMotion(this, &motionId, motionCinfo);

			return static_cast<std::uint32_t>(motionId);
		}

		/**
		 * Gives back motions that no body uses. Their slots are free from the next step on. DestroyBodies does this itself.
		 */
		void DestroyMotions(const hknpMotionId* a_motionIds, std::int32_t a_count)
		{
			using func_t = decltype(&hknpWorld::DestroyMotions);
			static REL::Relocation<func_t> func{ REL::RelocationID(589856, 2255689) };  // VR: tested
			return func(this, a_motionIds, a_count);
		}

		/// Make a motion from its creation info. AllocateMotion is this with the default one.
		/// @return The motion's index, which a body's creation info takes as motionId
		hknpMotionId CreateMotion(const hknpMotionCinfo& a_cinfo)
		{
			using func_t = hknpMotionId* (*)(hknpWorld*, hknpMotionId*, const hknpMotionCinfo&);
			static REL::Relocation<func_t> func{ REL::RelocationID(1574333, 2255688) };  // VR: tested
			hknpMotionId                   result{};
			func(this, &result, a_cinfo);
			return result;
		}

		// =====================================================================
		// Body Management
		//
		// Bodies are created from hknpBodyCinfo and identified by hknpBodyId.
		// Remember: allocate a motion FIRST for non-static bodies.
		// =====================================================================

		/// Create a new body in the world.
		///
		/// @param a_cinfo         Body creation info (shape, motion, position, etc.)
		/// @param a_additionMode  An AdditionMode: 0 = only made, 1 = added now (default), 2 = added by CommitAddBodies or the next step
		/// @param a_flags         Bit 0: added deactivated
		/// @return The new body's ID (use to reference the body in all other methods)
		///
		/// IMPORTANT: For non-static bodies, you MUST call AllocateMotion() first
		/// and set cinfo.motionId to the returned value. Without this, the body will
		/// have no motion slot and behavior is undefined.
		///
		/// Example:
		///   RE::hknpBodyCinfo cinfo;
		///   cinfo.shape = capsule;
		///   cinfo.motionId = { world->AllocateMotion() };
		///   cinfo.position = { x, y, z, 0 };   // Havok space
		///   cinfo.userData = 0;                  // MUST be 0 or valid pointer
		///   auto bodyId = world->CreateBody(cinfo);
		hknpBodyId CreateBody(hknpBodyCinfo& a_cinfo, std::int32_t a_additionMode = 1, std::uint8_t a_flags = 0)
		{
			typedef hknpBodyId*            func_t(hknpWorld*, hknpBodyId*, hknpBodyCinfo&, std::int32_t, std::uint8_t);
			static REL::Relocation<func_t> func{ REL::RelocationID(72830, 2255680) };
			hknpBodyId                     bodyId;
			func(this, &bodyId, a_cinfo, a_additionMode, a_flags);
			return bodyId;
		}

		/// Add bodies that are made already to the simulation.
		///
		/// @param a_additionFlags  Bit 0: added deactivated
		void AddBodies(const hknpBodyId* a_bodyIds, std::int32_t a_count, AdditionMode a_additionMode = AdditionMode::kAddBodyNow, std::uint8_t a_additionFlags = 0)
		{
			using func_t = decltype(&hknpWorld::AddBodies);
			static REL::Relocation<func_t> func{ REL::RelocationID(1454855, 2255681) };  // VR: tested
			return func(this, a_bodyIds, a_count, a_additionMode, a_additionFlags);
		}

		/// Remove bodies from the simulation (but don't free their slots).
		/// Use DestroyBodies() to fully release body and motion slots.
		///
		/// @param a_bodyIds        Array of body IDs to remove
		/// @param a_count          Number of IDs in the array
		/// @param a_activationMode 0 = default activation behavior
		void RemoveBodies(hknpBodyId* a_bodyIds, std::int32_t a_count, std::int32_t a_activationMode = 0)
		{
			typedef void                   func_t(hknpWorld*, hknpBodyId*, std::int32_t, std::int32_t);
			static REL::Relocation<func_t> func{ REL::RelocationID(201384, 2255683) };  // VR: tested
			func(this, a_bodyIds, a_count, a_activationMode);
		}

		/// Destroy bodies: remove from simulation AND free body+motion slots.
		/// After this call, the body IDs are invalid and may be reused.
		///
		/// @param a_bodyIds        Array of body IDs to destroy
		/// @param a_count          Number of IDs in the array
		/// @param a_activationMode 0 = default activation behavior
		void DestroyBodies(hknpBodyId* a_bodyIds, std::int32_t a_count, std::int32_t a_activationMode = 0)
		{
			typedef void                   func_t(hknpWorld*, hknpBodyId*, std::int32_t, std::int32_t);
			static REL::Relocation<func_t> func{ REL::RelocationID(1037327, 2255684) };  // VR: tested
			func(this, a_bodyIds, a_count, a_activationMode);
		}

		/// Flush deferred body additions (when CreateBody was called with additionMode=0).
		/// Only needed if you batch-create bodies with deferred mode.
		void CommitAddBodies()
		{
			using func_t = decltype(&hknpWorld::CommitAddBodies);
			static REL::Relocation<func_t> func{ REL::RelocationID(121748, 2255682) };  // VR: tested
			return func(this);
		}

		/// Attach bodies to another one, so that they share its motion and move as one.
		///
		/// @param a_parentId  The body whose motion they get
		/// @param a_bodyIds   Array of body IDs to attach
		/// @param a_count     Number of bodies
		/// @param a_updateMassPropertiesMode  2 = work the mass out again unless the parent is static or keyframed
		///
		/// CHANGED: was (a_bodyIds, a_count), which passed the array as the parent. Creating a body already puts it in the broad
		/// phase (CreateBody, then CommitAddBodies), so a call made for that is to be removed.
		void AttachBodies(hknpBodyId a_parentId, const hknpBodyId* a_bodyIds, std::int32_t a_count, std::int32_t a_updateMassPropertiesMode)
		{
			using func_t = decltype(&hknpWorld::AttachBodies);
			static REL::Relocation<func_t> func{ REL::RelocationID(609545, 2255686) };  // VR: tested
			return func(this, a_parentId, a_bodyIds, a_count, a_updateMassPropertiesMode);
		}

		/**
		 * Takes bodies off the one they were attached to: each gets a motion of its own. a_updateMassPropertiesMode as in
		 * AttachBodies.
		 */
		void DetachBodies(const hknpBodyId* a_bodyIds, std::int32_t a_count, std::int32_t a_updateMassPropertiesMode)
		{
			using func_t = decltype(&hknpWorld::DetachBodies);
			static REL::Relocation<func_t> func{ REL::RelocationID(1525365, 2255687) };  // VR: tested
			return func(this, a_bodyIds, a_count, a_updateMassPropertiesMode);
		}

		// =====================================================================
		// Body Properties
		//
		// Modify body state after creation. All positions/transforms are in
		// Havok space (1 unit ≈ 70 game units).
		// =====================================================================

		/// Set a body's world transform (position + rotation).
		///
		/// WARNING 1: For keyframed/grabbed objects, using SetBodyTransform every frame
		/// fights the Havok solver and causes visible stutter. Use velocity-driven
		/// movement instead (ComputeHardKeyFrame + SetBodyVelocity).
		///
		/// WARNING 2: the motion's position is the center of mass, not the body's origin. The call keeps the body's W
		/// components, the center of mass in the body's space, and moves the motion to rotation * W + translation. A body
		/// whose shape is off its origin therefore has a motion position that turns around it: compare the body's
		/// translation, not hknpMotion::position, with the one that was set.
		///
		/// @param a_bodyId              Target body
		/// @param a_transform           New world transform (Havok space)
		/// @param a_activationBehavior  0 = auto-activate if sleeping
		void SetBodyTransform(hknpBodyId a_bodyId, hkTransformf& a_transform, std::int32_t a_activationBehavior = 0)
		{
			typedef void                   func_t(hknpWorld*, hknpBodyId, hkTransformf&, std::int32_t);
			static REL::Relocation<func_t> func{ REL::RelocationID(367136, 2255612) };  // VR: tested
			func(this, a_bodyId, a_transform, a_activationBehavior);
		}

		/// Move a body without turning it.
		/// @param a_activationBehavior  0 = auto-activate if sleeping
		void SetBodyPosition(hknpBodyId a_bodyId, const hkVector4f& a_position, std::int32_t a_activationBehavior = 0)
		{
			using func_t = decltype(&hknpWorld::SetBodyPosition);
			static REL::Relocation<func_t> func{ REL::RelocationID(1472754, 2255610) };  // VR: tested
			return func(this, a_bodyId, a_position, a_activationBehavior);
		}

		/**
		 * Turns a body where it stands.
		 */
		void SetBodyOrientation(hknpBodyId a_bodyId, const hkQuaternionf& a_orientation, PivotLocation a_pivot = PivotLocation::kCenterOfMass, std::int32_t a_activationBehavior = 0)
		{
			using func_t = decltype(&hknpWorld::SetBodyOrientation);
			static REL::Relocation<func_t> func{ REL::RelocationID(1099579, 2255611) };  // VR: tested
			return func(this, a_bodyId, a_orientation, a_pivot, a_activationBehavior);
		}

		/// Replace a body's collision shape.
		void SetBodyShape(hknpBodyId a_bodyId, const hknpShape* a_shape)
		{
			typedef void                   func_t(hknpWorld*, hknpBodyId, const hknpShape*);
			static REL::Relocation<func_t> func{ REL::RelocationID(531033, 2255625) };  // VR: tested
			func(this, a_bodyId, a_shape);
		}

		/// True when FO4VR's SetBodyShape (0x14153AC70) starts with the expected code.
		[[nodiscard]] static bool SetBodyShapeVRCodeMatches()
		{
			static constexpr std::uint8_t code[]{ 0x48, 0x89, 0x5C, 0x24, 0x18, 0x48, 0x89, 0x6C };
			return REL::code_matches(REL::RelocationID(531033, 2255625).address(), code);
		}

		/// True when the engine reference-counts body shapes. SetBodyShape adds a reference to
		/// the new shape and removes one from the old shape only while this engine-wide flag is
		/// set (FO4VR flag 0x14386601E, read by setBodyShape 0x14153AC70 and by body creation).
		[[nodiscard]] static bool AreBodyShapesReferenceCounted()
		{
			static REL::Relocation<std::uint8_t*> flag{ REL::RelocationID(1490162, 2665423) };  // VR: tested
			return *flag != 0;
		}

		/// Change a body's physics material (affects friction, restitution, etc.).
		///
		/// @param a_rebuildCachesMode 0 = rebuild the body's collision caches, 1 = keep them
		void SetBodyMaterial(hknpBodyId a_bodyId, hknpMaterialId a_materialId, std::int32_t a_rebuildCachesMode = 0)
		{
			typedef void                   func_t(hknpWorld*, hknpBodyId, hknpMaterialId, std::int32_t);
			static REL::Relocation<func_t> func{ REL::RelocationID(50770, 2255627) };  // VR: tested
			func(this, a_bodyId, a_materialId, a_rebuildCachesMode);
		}

		/// Switch a body's motion type at runtime.
		/// This is how you toggle between DYNAMIC, KEYFRAMED, and STATIC.
		///
		/// Common use: grab an object by switching it to KEYFRAMED,
		/// then switch back to DYNAMIC on release for throw physics.
		///
		/// @param a_motionPropertiesId  Preset: {0}=STATIC, {1}=DYNAMIC, {2}=KEYFRAMED
		///
		/// Example:
		///   // Grab: switch to keyframed
		///   world->SetBodyMotionProperties(bodyId, { 2 });  // KEYFRAMED
		///   // Release: switch back to dynamic for throw
		///   world->SetBodyMotionProperties(bodyId, { 1 });  // DYNAMIC
		void SetBodyMotionProperties(hknpBodyId a_bodyId, hknpMotionPropertiesId_Handle a_motionPropertiesId)
		{
			typedef void                   func_t(hknpWorld*, hknpBodyId, hknpMotionPropertiesId_Handle);
			static REL::Relocation<func_t> func{ REL::RelocationID(275629, 2255630) };  // VR: tested
			func(this, a_bodyId, a_motionPropertiesId);
		}

		/// Assign a body to a different motion slot.
		/// Used when transferring bodies between motion groups (e.g., compound objects).
		///
		/// @param a_bodyId         Body to reassign
		/// @param a_motionId       New motion index; 0 makes the body static
		/// @param a_cacheBehavior  Whether the body's collision caches are rebuilt
		void SetBodyMotion(hknpBodyId a_bodyId, std::uint32_t a_motionId, RebuildCachesMode a_cacheBehavior = RebuildCachesMode::kRebuild)
		{
			typedef void                   func_t(hknpWorld*, hknpBodyId, std::uint32_t, RebuildCachesMode);
			static REL::Relocation<func_t> func{ REL::RelocationID(618186, 2255634) };  // VR: tested
			func(this, a_bodyId, a_motionId, a_cacheBehavior);
		}

		/// Set the quality a body collides and is solved with.
		/// @param a_qualityId  An index into the world's quality library
		void SetBodyQuality(hknpBodyId a_bodyId, std::uint8_t a_qualityId, RebuildCachesMode a_cacheBehavior = RebuildCachesMode::kRebuild)
		{
			using func_t = decltype(&hknpWorld::SetBodyQuality);
			static REL::Relocation<func_t> func{ REL::RelocationID(130358, 2255628) };  // VR: tested
			return func(this, a_bodyId, a_qualityId, a_cacheBehavior);
		}

		/// Set how far ahead of a fast body collisions are looked for.
		/// @param a_distance  In Havok's units; 0 looks no further than the velocity asks
		void SetBodyCollisionLookAheadDistance(hknpBodyId a_bodyId, float a_distance, const hkVector4f& a_velocity)
		{
			using func_t = decltype(&hknpWorld::SetBodyCollisionLookAheadDistance);
			static REL::Relocation<func_t> func{ REL::RelocationID(210021, 2255629) };  // VR: tested
			return func(this, a_bodyId, a_distance, a_velocity);
		}

		/// Set a body's mass. 0 is an infinite one: it makes the body keyframed, and another value makes it dynamic again.
		void SetBodyMass(hknpBodyId a_bodyId, float a_mass)
		{
			using func_t = decltype(&hknpWorld::SetBodyMass);
			static REL::Relocation<func_t> func{ REL::RelocationID(1377602, 2255633) };  // VR: tested
			return func(this, a_bodyId, a_mass);
		}

		/// Compute a motion's mass and inertia again from the shapes of its bodies.
		/// @param a_mode  0 = now, 1 = with the next step
		void RebuildMotionMassProperties(hknpMotionId a_motionId, std::int32_t a_mode = 1)
		{
			using func_t = decltype(&hknpWorld::RebuildMotionMassProperties);
			static REL::Relocation<func_t> func{ REL::RelocationID(669332, 2255690) };  // VR: tested
			return func(this, a_motionId, a_mode);
		}

		/// Get a body's axis-aligned bounding box.
		/// Output is 32 bytes: 16 bytes min (hkVector4f), 16 bytes max (hkVector4f).
		void GetBodyAabb(hknpBodyId a_bodyId, void* a_aabbOut)
		{
			typedef void                   func_t(hknpWorld*, hknpBodyId, void*);
			static REL::Relocation<func_t> func{ REL::RelocationID(249572, 2255609) };  // VR: tested
			func(this, a_bodyId, a_aabbOut);
		}

		/// Predict a body's future transform at a given time delta.
		/// Forward in time by the velocities the body has now, which is how the engine shows a moving object for the time
		/// that a frame has left over; back in time (0 and below) by those of the last step, so that minus the step's
		/// length is where the body was before it: a time in between interpolates.
		///
		/// @param a_bodyId       Body to predict
		/// @param a_deltaTime    Time delta for prediction (seconds)
		/// @param a_transformOut [out] Predicted transform (16 floats: 3x4 rotation + translation)
		void PredictBodyTransform(hknpBodyId a_bodyId, float a_deltaTime, float* a_transformOut)
		{
			typedef void                   func_t(hknpWorld*, hknpBodyId, float, float*);
			static REL::Relocation<func_t> func{ REL::RelocationID(823517, 2255685) };  // VR: tested
			func(this, a_bodyId, a_deltaTime, a_transformOut);
		}

		// =====================================================================
		// Velocity & Impulse
		//
		// For VR controller tracking, use ComputeHardKeyFrame + SetBodyVelocity
		// every frame instead of SetBodyTransform (avoids solver fighting).
		//
		// For throw mechanics, use ApplyBodyImpulseAt on release with the
		// hand's velocity (multiply by ~5.0 for satisfying throw feel).
		// =====================================================================

		/// Set a body's linear velocity directly.
		/// @param a_velocity  Linear velocity in Havok space (units/second)
		void SetBodyLinearVelocity(hknpBodyId a_bodyId, hkVector4f& a_velocity)
		{
			typedef void                   func_t(hknpWorld*, hknpBodyId, hkVector4f&);
			static REL::Relocation<func_t> func{ REL::RelocationID(1082668, 2255616) };  // VR: tested
			func(this, a_bodyId, a_velocity);
		}

		/// Set a body's angular velocity directly.
		/// Set to {0,0,0,0} to prevent gyroscope spinning while grabbed.
		/// @param a_velocity  Angular velocity in radians/second
		void SetBodyAngularVelocity(hknpBodyId a_bodyId, hkVector4f& a_velocity)
		{
			typedef void                   func_t(hknpWorld*, hknpBodyId, hkVector4f&);
			static REL::Relocation<func_t> func{ REL::RelocationID(1068862, 2255617) };  // VR: tested
			func(this, a_bodyId, a_velocity);
		}

		/// Set both linear and angular velocity in one call.
		/// Preferred over calling SetBodyLinearVelocity + SetBodyAngularVelocity separately.
		void SetBodyVelocity(hknpBodyId a_bodyId, hkVector4f& a_linearVelocity, hkVector4f& a_angularVelocity)
		{
			typedef void                   func_t(hknpWorld*, hknpBodyId, hkVector4f&, hkVector4f&);
			static REL::Relocation<func_t> func{ REL::RelocationID(868461, 2255618) };  // VR: tested
			func(this, a_bodyId, a_linearVelocity, a_angularVelocity);
		}

		/**
		 * The body's linear velocity: its motion's, read under Havok's thread check. A static body gives the static motion's.
		 */
		[[nodiscard]] const hkVector4f& GetBodyLinearVelocity(hknpBodyId a_bodyId) const
		{
			using func_t = decltype(&hknpWorld::GetBodyLinearVelocity);
			static REL::Relocation<func_t> func{ REL::RelocationID(1203631, 2255613) };  // VR: tested
			return func(this, a_bodyId);
		}

		/// Get a body's current angular velocity.
		/// @param a_velocityOut  [out] Angular velocity in radians/second
		void GetBodyAngularVelocity(hknpBodyId a_bodyId, hkVector4f& a_velocityOut)
		{
			typedef void                   func_t(hknpWorld*, hknpBodyId, hkVector4f&);
			static REL::Relocation<func_t> func{ REL::RelocationID(405369, 2255614) };  // VR: tested
			func(this, a_bodyId, a_velocityOut);
		}

		/**
		 * A body's linear velocity and its angular velocity in world space (its motion keeps it in its own space), read
		 * under Havok's thread check.
		 */
		void GetBodyVelocity(hknpBodyId a_bodyId, hkVector4f& a_linearOut, hkVector4f& a_angularOut) const
		{
			using func_t = decltype(&hknpWorld::GetBodyVelocity);
			static REL::Relocation<func_t> func{ REL::RelocationID(1535361, 2255615) };  // VR: tested
			func(this, a_bodyId, a_linearOut, a_angularOut);
		}

		/// Apply a linear impulse to a body's center of mass.
		/// Immediately changes the body's velocity: dv = impulse * inverseMass.
		/// @param a_impulse  Impulse vector in Havok space
		void ApplyBodyLinearImpulse(hknpBodyId a_bodyId, hkVector4f& a_impulse)
		{
			typedef void                   func_t(hknpWorld*, hknpBodyId, hkVector4f&);
			static REL::Relocation<func_t> func{ REL::RelocationID(654985, 2255620) };  // VR: tested
			func(this, a_bodyId, a_impulse);
		}

		/// Apply an angular impulse (torque impulse) to a body.
		/// @param a_impulse  Angular impulse in Havok space (radians * mass)
		void ApplyBodyAngularImpulse(hknpBodyId a_bodyId, hkVector4f& a_impulse)
		{
			typedef void                   func_t(hknpWorld*, hknpBodyId, hkVector4f&);
			static REL::Relocation<func_t> func{ REL::RelocationID(1345477, 2255621) };  // VR: tested
			func(this, a_bodyId, a_impulse);
		}

		/// Apply an impulse at a specific world point (creates both linear + angular response).
		/// This is the key method for throw mechanics — apply hand velocity as impulse at
		/// the grab point for physically correct throwing.
		///
		/// @param a_impulse  Impulse vector in Havok space
		/// @param a_point    World-space application point in Havok space
		///
		/// Example (throw on grip release):
		///   hkVector4f throwImpulse = handVelocity * 5.0f;  // 5x multiplier feels good
		///   // Clamp: if (throwImpulse.Length() > 20.0f) throwImpulse = throwImpulse.GetNormalized() * 20.0f;
		///   world->ApplyBodyImpulseAt(bodyId, throwImpulse, grabPoint);
		void ApplyBodyImpulseAt(hknpBodyId a_bodyId, hkVector4f& a_impulse, hkVector4f& a_point)
		{
			typedef void                   func_t(hknpWorld*, hknpBodyId, hkVector4f&, hkVector4f&);
			static REL::Relocation<func_t> func{ REL::RelocationID(800106, 2255622) };  // VR: tested
			func(this, a_bodyId, a_impulse, a_point);
		}

		/// Compute velocity needed to move a keyframed body to a target pose.
		/// This is THE method for smooth VR controller tracking — call it every frame
		/// with the VR controller's target position/rotation, then feed the outputs
		/// into SetBodyVelocity.
		///
		/// @param a_bodyId       Keyframed body to track
		/// @param a_targetPos    Target position (float[4], Havok space)
		/// @param a_targetRot    Target rotation (float[4], quaternion xyzw)
		/// @param a_deltaTime    deltaTime — function internally computes 1/dt via RCPPS+Newton-Raphson
		/// @param a_linVelOut    [out] Computed linear velocity (float[4])
		/// @param a_angVelOut    [out] Computed angular velocity (float[4])
		///
		/// Example (VR hand tracking):
		///   float targetPos[4] = { handX * kHavokScale, handY * kHavokScale, handZ * kHavokScale, 0 };
		///   float targetRot[4] = { qx, qy, qz, qw };
		///   float linVel[4], angVel[4];
		///   world->ComputeHardKeyFrame(handBodyId, targetPos, targetRot, dt, linVel, angVel);
		///   hkVector4f lv(linVel[0], linVel[1], linVel[2]);
		///   hkVector4f av(angVel[0], angVel[1], angVel[2]);
		///   world->SetBodyVelocity(handBodyId, lv, av);
		void ComputeHardKeyFrame(hknpBodyId a_bodyId, float* a_targetPos, float* a_targetRot, float a_deltaTime, float* a_linVelOut, float* a_angVelOut)
		{
			typedef void                   func_t(hknpWorld*, hknpBodyId, float*, float*, float, float*, float*);
			static REL::Relocation<func_t> func{ REL::RelocationID(865502, 2255623) };  // VR: tested
			func(this, a_bodyId, a_targetPos, a_targetRot, a_deltaTime, a_linVelOut, a_angVelOut);
		}

		/// Full hard keyframe wrapper: lock -> ComputeHardKeyFrame -> SetBodyVelocity -> unlock.
		/// Convenience method that does the complete keyframe tracking in one call.
		/// Prefer this over manually calling ComputeHardKeyFrame + SetBodyVelocity when
		/// you don't need the intermediate velocity values.
		///
		/// @param a_bodyId    Keyframed body to track
		/// @param a_targetPos Target position (float[4], Havok space)
		/// @param a_targetRot Target rotation (float[4], quaternion xyzw)
		/// @param a_deltaTime Frame delta time
		void ApplyHardKeyFrame(hknpBodyId a_bodyId, float* a_targetPos, float* a_targetRot, float a_deltaTime)
		{
			typedef void                   func_t(hknpWorld*, hknpBodyId, float*, float*, float);
			static REL::Relocation<func_t> func{ REL::RelocationID(890176, 2255624) };  // VR: tested
			func(this, a_bodyId, a_targetPos, a_targetRot, a_deltaTime);
		}

		// =====================================================================
		// Activation
		// =====================================================================

		/// Wake up a sleeping body so it participates in simulation.
		/// Bodies automatically go to sleep when they stop moving.
		/// Call this before applying impulses to a potentially sleeping body.
		void ActivateBody(hknpBodyId a_bodyId)
		{
			typedef void                   func_t(hknpWorld*, hknpBodyId);
			static REL::Relocation<func_t> func{ REL::RelocationID(904571, 2255696) };  // VR: tested
			func(this, a_bodyId);
		}

		/**
		 * Wakes up several bodies at once. a_broadPhaseLayer is the layer their boxes go to.
		 */
		void ActivateBodies(const hkArrayBase<hknpBodyId>& a_bodyIds, std::uint8_t a_broadPhaseLayer)
		{
			using func_t = decltype(&hknpWorld::ActivateBodies);
			static REL::Relocation<func_t> func{ REL::RelocationID(238090, 2255700) };  // VR: tested
			return func(this, a_bodyIds, a_broadPhaseLayer);
		}

		/**
		 * Whether a dynamic body may go to sleep. With false it wakes up and stays awake until true is given: no need to wake
		 * it each step. Nothing for a body that isn't dynamic, and in a world without deactivation.
		 */
		void SetBodyDeactivationEnabled(hknpBodyId a_bodyId, bool a_enabled)
		{
			using func_t = decltype(&hknpWorld::SetBodyDeactivationEnabled);
			static REL::Relocation<func_t> func{ REL::RelocationID(1558449, 2255640) };  // VR: tested
			return func(this, a_bodyId, a_enabled);
		}

		/**
		 * Has the next step collide these pairs even if their boxes did not start to touch: for a pair whose filter changed
		 * while they overlap. Skips a pair with a body that isn't in the simulation.
		 */
		void ForceBodyPairCollisions(const hknpBodyIdPair* a_pairs, std::int32_t a_count)
		{
			using func_t = decltype(&hknpWorld::ForceBodyPairCollisions);
			static REL::Relocation<func_t> func{ REL::RelocationID(1237399, 2255643) };  // VR: tested
			return func(this, a_pairs, a_count);
		}

		/// Wake up the bodies whose boxes touch this one, in Havok's units.
		void ActivateBodiesInAabb(const hkAabb& a_aabb)
		{
			using func_t = decltype(&hknpWorld::ActivateBodiesInAabb);
			static REL::Relocation<func_t> func{ REL::RelocationID(106615, 2255697) };  // VR: tested
			return func(this, a_aabb);
		}

		/// The world's actions, which are made at the first call.
		hknpActionManager* GetActionManager()
		{
			using func_t = decltype(&hknpWorld::GetActionManager);
			static REL::Relocation<func_t> func{ REL::RelocationID(1548356, 2255709) };  // VR: tested
			return func(this);
		}

		// =====================================================================
		// Constraints
		//
		// Constraints connect two bodies (e.g., hinges, ball-sockets, 6-DOF).
		// Heisenberg uses 6-DOF constraints for grab mechanics as an alternative
		// to velocity-driven tracking.
		// =====================================================================

		/// Create a constraint between two bodies.
		/// @param a_outId  Output: receives the constraint ID (0xFFFFFFFF on failure)
		/// @param a_cinfo  Constraint creation info (type, bodies, limits, etc.)
		///
		/// NOTE: Ghidra confirms the actual ABI uses an output pointer for the ID,
		/// NOT a return value. Signature: uint* createConstraint(this, uint* outId, cinfo*)
		void CreateConstraint(std::uint32_t* a_outId, hknpConstraintCinfo& a_cinfo)
		{
			static REL::Relocation<std::uintptr_t> addr{ REL::RelocationID(441087, 2255691) };  // VR: tested
			auto                                   fn = reinterpret_cast<std::uint32_t* (*)(hknpWorld*, std::uint32_t*, hknpConstraintCinfo*)>(addr.address());
			fn(this, a_outId, &a_cinfo);
		}

		/// Destroy one or more constraints, freeing their slots.
		void DestroyConstraints(std::uint32_t* a_constraintIds, std::int32_t a_count)
		{
			typedef void                   func_t(hknpWorld*, std::uint32_t*, std::int32_t);
			static REL::Relocation<func_t> func{ REL::RelocationID(334340, 2255692) };  // VR: tested
			func(this, a_constraintIds, a_count);
		}

		/// Temporarily disable a constraint (bodies behave as if unconnected).
		void DisableConstraint(std::uint32_t a_constraintId)
		{
			typedef void                   func_t(hknpWorld*, std::uint32_t);
			static REL::Relocation<func_t> func{ REL::RelocationID(320495, 2255693) };  // VR: tested
			func(this, a_constraintId);
		}

		/// Re-enable a previously disabled constraint.
		void EnableConstraint(std::uint32_t a_constraintId, std::int32_t a_activationMode = 0)
		{
			typedef void                   func_t(hknpWorld*, std::uint32_t, std::int32_t);
			static REL::Relocation<func_t> func{ REL::RelocationID(399921, 2255694) };  // VR: tested
			func(this, a_constraintId, a_activationMode);
		}

		// =====================================================================
		// Events
		//
		// Subscribe to physics events via signals, with the world's write lock:
		//   world->GetEventSignal(hknpEventType::kContactImpulse)->Subscribe(&OnContact);
		//   void OnContact(const hknpEventHandlerInput& a_input, const hknpEvent& a_event);
		// The function runs on the physics' threads: don't lock the world or change bodies in it.
		//
		// An event is raised only when one of the bodies has its flag (EnableBodyFlags): see hknpEvents.h.
		//
		// Don't keep the signal: it moves when another one is asked for. Ask again to unsubscribe.
		// =====================================================================

		/// Get the event signal for a given event type (world-wide).
		/// @param a_eventType  One of hknpEventType::Enum values
		/// @return Signal pointer to subscribe to
		hknpEventSignal* GetEventSignal(hknpEventType::Enum a_eventType)
		{
			typedef hknpEventSignal*       func_t(hknpWorld*, std::int16_t);
			static REL::Relocation<func_t> func{ REL::RelocationID(1029853, 2255707) };  // VR: tested
			return func(this, static_cast<std::int16_t>(a_eventType));
		}

		/// Get the event signal for a specific body (per-body filtering).
		/// Only fires for events involving the specified body. The world drops its slots when the body is destroyed.
		hknpEventSignal* GetEventSignalForBody(hknpEventType::Enum a_eventType, hknpBodyId a_bodyId)
		{
			typedef hknpEventSignal*       func_t(hknpWorld*, std::int32_t, std::uint32_t);
			static REL::Relocation<func_t> func{ REL::RelocationID(497909, 2255708) };  // VR: tested
			return func(this, static_cast<std::int32_t>(a_eventType), a_bodyId.value);
		}

		// =====================================================================
		// Simulation
		// =====================================================================

		/// Run collision detection for one step.
		/// @param a_input      Step parameters (time, gravity, etc.)
		/// @param a_taskQueue  Thread pool task queue (nullptr for single-threaded)
		/// @param a_solverData [in/out] Solver data from previous step
		void StepCollide(hknpStepInput& a_input, void* a_taskQueue, void*& a_solverData)
		{
			typedef void                   func_t(hknpWorld*, hknpStepInput&, void*, void*&);
			static REL::Relocation<func_t> func{ REL::RelocationID(687604, 2255676) };  // VR: tested
			func(this, a_input, a_taskQueue, a_solverData);
		}

		/**
		 * The second half of a step, with what StepCollide gave: solves the contacts and constraints and moves the bodies.
		 * Without a task queue it runs on the calling thread.
		 */
		void StepSolve(hknpSolverData*& a_solverData, hkTaskQueue* a_taskQueue)
		{
			using func_t = decltype(&hknpWorld::StepSolve);
			static REL::Relocation<func_t> func{ REL::RelocationID(1098623, 2255677) };  // VR: tested
			return func(this, a_solverData, a_taskQueue);
		}

		/**
		 * The start of a step: sets solverInfo from the world's gravity, collisionTolerance and numSteps, fires
		 * signals.preCollide and wakes the islands marked for it. StepCollide and bhkWorld::Update call it: hook it, don't call
		 * it.
		 */
		void PreCollide(const hknpStepInput& a_input)
		{
			using func_t = decltype(&hknpWorld::PreCollide);
			static REL::Relocation<func_t> func{ REL::RelocationID(1492137, 2255741) };  // VR: tested
			return func(this, a_input);
		}

		/// Shift the broadphase origin (used during cell transitions to prevent
		/// floating point precision issues far from origin).
		void ShiftBroadPhase(hkVector4f& a_offset, hkVector4f& a_offset2, void* a_bodyIdArray)
		{
			typedef void                   func_t(hknpWorld*, hkVector4f&, hkVector4f&, void*);
			static REL::Relocation<func_t> func{ REL::RelocationID(218299, 2255711) };  // VR: tested
			func(this, a_offset, a_offset2, a_bodyIdArray);
		}

		// =====================================================================
		// Body Flags & Collision Filter
		//
		// Enable/disable body flags (e.g., keep-awake flag 0x8000000 for grab).
		// Change collision filter info to switch layers at runtime (e.g., switch
		// grabbed objects to BIPED_NO_CC layer to avoid character controller bumping).
		// =====================================================================

		/// Enable flag bits on a body.
		/// The most common flag is 0x8000000 (keep-awake), used during grab to prevent
		/// the body from going to sleep while held.
		///
		/// @param a_bodyId            Target body
		/// @param a_flags             Flag bits to enable (OR'd into body flags at body+0x40)
		/// @param a_rebuildCachesMode A RebuildCachesMode: 0 = rebuild the collision caches, 1 = keep them (the default here)
		void EnableBodyFlags(hknpBodyId a_bodyId, std::uint32_t a_flags, std::int32_t a_rebuildCachesMode = 1)
		{
			typedef void                   func_t(hknpWorld*, hknpBodyId, std::uint32_t, std::int32_t);
			static REL::Relocation<func_t> func{ REL::RelocationID(987833, 2255635) };
			func(this, a_bodyId, a_flags, a_rebuildCachesMode);
		}

		/// Disable (clear) flag bits on a body.
		///
		/// @param a_bodyId            Target body
		/// @param a_flags             Flag bits to clear
		/// @param a_rebuildCachesMode A RebuildCachesMode: 0 = rebuild the collision caches, 1 = keep them (the default here)
		void DisableBodyFlags(hknpBodyId a_bodyId, std::uint32_t a_flags, std::int32_t a_rebuildCachesMode = 1)
		{
			typedef void                   func_t(hknpWorld*, hknpBodyId, std::uint32_t, std::int32_t);
			static REL::Relocation<func_t> func{ REL::RelocationID(1506647, 2255636) };
			func(this, a_bodyId, a_flags, a_rebuildCachesMode);
		}

		/// Change a body's collision filter info at runtime.
		/// This changes which layers the body collides with.
		///
		/// Common use: switch grabbed objects from CLUTTER (4) to BIPED_NO_CC (33)
		/// to prevent the character controller from bumping them during grab.
		///
		/// @param a_bodyId            Target body
		/// @param a_filterInfo        New filter info (bits 0-6 = layer, bits 7+ = group)
		/// @param a_rebuildCachesMode A RebuildCachesMode: 0 = rebuild the collision caches, 1 = keep them (the default here)
		///
		/// Example (grab with layer change):
		///   uint32_t origFilter = collObj->GetCollisionFilterInfo();
		///   uint32_t newFilter = (origFilter & ~0x7F) | static_cast<uint32_t>(COL_LAYER::kBipedNoCC);
		///   world->SetBodyCollisionFilterInfo(bodyId, newFilter);
		///   // On release: world->SetBodyCollisionFilterInfo(bodyId, origFilter);
		void SetBodyCollisionFilterInfo(hknpBodyId a_bodyId, std::uint32_t a_filterInfo, std::int32_t a_rebuildCachesMode = 1)
		{
			typedef void                   func_t(hknpWorld*, hknpBodyId, std::uint32_t, std::int32_t);
			static REL::Relocation<func_t> func{ REL::RelocationID(1114792, 2255626) };  // VR: tested
			func(this, a_bodyId, a_filterInfo, a_rebuildCachesMode);
		}

		/**
		 * The filter the world asks whether two bodies collide: the engine's is bhkCollisionFilter's singleton, by its
		 * layers. It is the modifier manager's, at 0x5E8 on every runtime.
		 */
		[[nodiscard]] hknpCollisionFilter* GetCollisionFilter() const noexcept
		{
			return modifierManager ? modifierManager->collisionFilter.get() : nullptr;
		}

		/// Rebuild collision caches for a body after changing its properties.
		/// Call after SetBodyCollisionFilterInfo if rebuildCachesMode was 1.
		void RebuildBodyCollisionCaches(hknpBodyId a_bodyId)
		{
			typedef void                   func_t(hknpWorld*, hknpBodyId);
			static REL::Relocation<func_t> func{ REL::RelocationID(135033, 2255641) };  // VR: tested
			func(this, a_bodyId);
		}

		// =====================================================================
		// Direct Memory Access Helpers
		//
		// These provide type-safe access to the world's internal arrays.
		// Prefer these over raw pointer arithmetic.
		// =====================================================================

		// =====================================================================
		// Material Library Access
		//
		// The material library lives at world+0x5C8. It's a hkFreeListArray
		// with stride 0x50 per material. Materials are indexed by materialId
		// (uint16, stored at body+0x70).
		//
		// hknpMaterial.h has its fields, and hknpMaterialLibrary::AddEntry: the library is materialLibrary.
		// =====================================================================

		/// Get the material library pointer.
		/// The material array base is at *(matLib + 0x28).
		// RETYPED: was void*. hknpMaterial.h has the library and the material, so offsets read by hand have names now.
		hknpMaterialLibrary* GetMaterialLibrary() const { return materialLibrary; }

		/// Get a raw pointer to a material by ID.
		/// Returns pointer to an 0x50-byte hknpMaterial struct.
		/// No bounds checking — caller must ensure materialId is valid.
		hknpMaterial* GetMaterial(std::uint16_t a_materialId) const
		{
			auto* matLib = GetMaterialLibrary();
			if (!matLib)
				return nullptr;
			auto arrayBase = *reinterpret_cast<std::uintptr_t*>(
				reinterpret_cast<std::uintptr_t>(matLib) + 0x28);
			return reinterpret_cast<hknpMaterial*>(arrayBase + a_materialId * 0x50);
		}

		/// Get the material count (number of allocated material slots).
		std::int32_t GetMaterialCount() const
		{
			auto* matLib = GetMaterialLibrary();
			if (!matLib)
				return 0;
			return *reinterpret_cast<std::int32_t*>(
				reinterpret_cast<std::uintptr_t>(matLib) + 0x30);
		}

		/// Get the body array pointer (indexed by hknpBodyId::value).
		/// Each body is 0x90 bytes. See hknpBody for the struct layout.
		hknpBody* GetBodyArray() const
		{
			return *reinterpret_cast<hknpBody* const*>(
				reinterpret_cast<std::uintptr_t>(this) + 0x20);
		}

		/// GetBodyArray read with REL::guarded_read: nullptr instead of a crash when the world
		/// pointer is stale.
		[[nodiscard]] hknpBody* GetBodyArrayGuarded() const noexcept
		{
			return REL::guarded_read<hknpBody*>(reinterpret_cast<std::uintptr_t>(this) + 0x20).value_or(nullptr);
		}

		/// Get a specific body by ID.
		/// No bounds checking — caller must ensure bodyId is valid.
		hknpBody& GetBody(hknpBodyId a_bodyId) const
		{
			return GetBodyArray()[a_bodyId.value];
		}

		/// Get the raw motion array pointer.
		/// Index with body.motionIndex * sizeof(hknpMotion).
		/// Motion index 0 is the shared static motion.
		hknpMotion* GetMotionArray() const
		{
			return *reinterpret_cast<hknpMotion* const*>(
				reinterpret_cast<std::uintptr_t>(this) + 0xE0);
		}

		/// Get the motion for a specific body.
		/// Returns nullptr if the body has an invalid motionIndex.
		hknpMotion* GetBodyMotion(hknpBodyId a_bodyId) const
		{
			auto& body = GetBody(a_bodyId);
			if (body.motionIndex > 4096) {  // bounds check — garbage motionIndex seen in practice
				return nullptr;
			}
			return &GetMotionArray()[body.motionIndex];
		}

		/// Get the world-space position of a body (from its motion).
		/// Returns the position in Havok space. Multiply by 70.0 for game units.
		/// Returns zero vector if the body has an invalid motion.
		hkVector4f GetBodyPosition(hknpBodyId a_bodyId) const
		{
			auto* motion = GetBodyMotion(a_bodyId);
			if (!motion) {
				return hkVector4f(0, 0, 0, 0);
			}
			return motion->position;
		}

		/**
		 * Wakes the bodies whose boxes touch a_box, now: hknpBody's box, in the world's integer space. Needs the write lock.
		 */
		void ActivateBodiesInAabb16(const hkAabb16& a_box)
		{
			using func_t = decltype(&hknpWorld::ActivateBodiesInAabb16);
			static REL::Relocation<func_t> func{ REL::RelocationID(1063493, 2255698) };  // VR: checked
			return func(this, a_box);
		}

		/**
		 * Takes back the part of the last step after a_fraction (0 to 1): the body is put where it was at that time, with that part
		 * of the step's velocities. The engine does it at the time of impact of a contact whose impulse was clipped.
		 */
		void ReintegrateBody(hknpBodyId a_bodyId, float a_fraction)
		{
			using func_t = decltype(&hknpWorld::ReintegrateBody);
			static REL::Relocation<func_t> func{ REL::RelocationID(1305957, 2255639) };  // VR: checked
			return func(this, a_bodyId, a_fraction);
		}

		/**
		 * Moves all bodies on the motion of a_bodyId to where the motion is, and widens how far each may have moved for its
		 * collision caches by the two amounts.
		 */
		void SynchronizeBodiesFromMotion(hknpBodyId a_bodyId, const hkSimdFloat32& a_linearExpansion, const hkSimdFloat32& a_angularExpansion)
		{
			using func_t = decltype(&hknpWorld::SynchronizeBodiesFromMotion);
			static REL::Relocation<func_t> func{ REL::RelocationID(332266, 2255644) };  // VR: checked
			return func(this, a_bodyId, a_linearExpansion, a_angularExpansion);
		}

		/**
		 * Has the body's pairs collided anew in the next step however little it moved: the engine calls it for a shape that changed
		 * in place. A sleeping body wakes, a static one wakes what its box touches.
		 */
		void UpdateBodyCollisionCaches(hknpBodyId a_bodyId)
		{
			using func_t = decltype(&hknpWorld::UpdateBodyCollisionCaches);
			static REL::Relocation<func_t> func{ REL::RelocationID(200956, 2255642) };  // VR: checked
			return func(this, a_bodyId);
		}

		/**
		 * The caches of the sleeping ones among the bodies aren't used again when they wake.
		 */
		void InvalidateInactiveCachesForBodies(const hkArray<hknpBodyId>& a_bodyIds)
		{
			using func_t = decltype(&hknpWorld::InvalidateInactiveCachesForBodies);
			static REL::Relocation<func_t> func{ REL::RelocationID(1195124, 2255701) };  // VR: checked
			return func(this, a_bodyIds);
		}

		/**
		 * Fills the graph of the next part of a step's first half. The caller runs the graph, empties it and calls again until it stays
		 * empty: then a_solverData is set, for GenerateSolveTasks. bhkWorld::Update steps the game's worlds so, in three calls.
		 */
		void GenerateCollideTasks(const hknpStepInput& a_input, hkTaskGraph* a_graph, hknpSolverData*& a_solverData)
		{
			using func_t = decltype(&hknpWorld::GenerateCollideTasks);
			static REL::Relocation<func_t> func{ REL::RelocationID(1101628, 2255674) };  // VR: checked
			return func(this, a_input, a_graph, a_solverData);
		}

		/**
		 * Fills the graph of the next part of a step's second half, called again like GenerateCollideTasks. The call that leaves the graph
		 * empty ends the solver's data and nulls the pointer.
		 */
		void GenerateSolveTasks(hknpSolverData*& a_solverData, hkTaskGraph* a_graph)
		{
			using func_t = decltype(&hknpWorld::GenerateSolveTasks);
			static REL::Relocation<func_t> func{ REL::RelocationID(635523, 2255675) };  // VR: checked
			return func(this, a_solverData, a_graph);
		}

		/**
		 * The same for the bodies that a_filterInfo collides with by the world's collision filter. a_broadPhaseLayer as in
		 * ActivateBodies.
		 */
		void ActivateFilteredBodiesInAabb16(const hkAabb16& a_box, std::uint32_t a_filterInfo, std::uint8_t a_broadPhaseLayer)
		{
			using func_t = decltype(&hknpWorld::ActivateFilteredBodiesInAabb16);
			static REL::Relocation<func_t> func{ REL::RelocationID(517821, 2255699) };  // VR: checked
			return func(this, a_box, a_filterInfo, a_broadPhaseLayer);
		}

		// members
		// The pointers the world holds a reference on are plain here, since its own destructor releases them.
		hknpBodyManager                                                 bodyManager;                       // 010
		hknpMotionManager                                               motionManager;                     // 0D8
		hknpConstraintManager                                           constraintManager;                 // 120
		hknpModifierManager*                                            modifierManager;                   // 150
		hkBlockStreamAllocator*                                         persistentStreamAllocator;         // 158 - counted
		hkBlockStreamAllocator*                                         stepLocalStreamAllocator;          // 160
		hknpSimulation*                                                 simulation;                        // 168
		hknpSpaceSplitter*                                              spaceSplitter;                     // 170
		hknpBroadPhase*                                                 broadPhase;                        // 178
		hkIntSpaceUtil                                                  intSpaceUtil;                      // 180
		hkSimdFloat32                                                   collisionTolerance;                // 1E0
		hknpCollisionCacheManager*                                      collisionCacheManager;             // 1F0
		hknpCollisionDispatcher*                                        collisionDispatcher;               // 1F8
		hknpCollisionQueryDispatcherBase*                               collisionQueryDispatcher;          // 200
		hkBool                                                          contactCachingEnabled;             // 208
		hkBlockStream<std::int8_t>                                      lastFrameContactData;              // 210
		hknpContactSolverType::Enum                                     contactSolverType;                 // 310
		hknpContactConstraintSolver*                                    contactSolver;                     // 318
		hknpConstraintAtomSolver*                                       constraintAtomSolver;              // 320
		hknpSolverInfo                                                  solverInfo;                        // 330
		hkBool                                                          enableSolverDynamicScheduling;     // 470
		hkArray<hknpSolverVelocity>                                     solverVelocities;                  // 478
		hkArray<hknpSolverSumVelocity>                                  solverSumVelocities;               // 488
		hkBool                                                          deactivationEnabled;               // 498
		hknpDeactivationManager*                                        deactivationManager;               // 4A0
		hkBool                                                          deleteCachesOnDeactivation;        // 4A8
		hknpWorldSignals                                                signals;                           // 4B0
		hkPrimaryCommandDispatcher*                                     commandDispatcher;                 // 598
		hkSecondaryCommandDispatcher*                                   traceDispatcher;                   // 5A0 - counted
		std::uint64_t                                                   userData;                          // 5A8
		hkVector4f                                                      gravity;                           // 5B0
		hkReferencedObject*                                             defaultModifierSet;                // 5C0 - counted
		hknpMaterialLibrary*                                            materialLibrary;                   // 5C8 - counted
		hknpMotionPropertiesLibrary*                                    motionPropertiesLibrary;           // 5D0 - counted
		hknpBodyQualityLibrary*                                         qualityLibrary;                    // 5D8 - counted
		hkBitField                                                      dirtyMaterials;                    // 5E0
		hkBitField                                                      dirtyQualities;                    // 5F8
		hknpShapeManager                                                shapeManager;                      // 610
		hknpShapeTagCodec*                                              shapeTagCodec;                     // 638 - counted
		hknpNullShapeTagCodec*                                          nullShapeTagCodec;                 // 640
		hknpEventDispatcher*                                            eventDispatcher;                   // 648 - counted
		hknpInternalCommandProcessor*                                   internalPhysicsCommandDispatcher;  // 650 - counted
		hkBool                                                          consistencyChecksEnabled;          // 658
		hknpPostCollideTask*                                            postCollideTask;                   // 660
		hknpPostSolveTask*                                              postSolveTask;                     // 668
		hkEnum<SimulationStage, std::uint32_t>                          simulationStage;                   // 670
		hknpSimulationContext*                                          simulationContext;                 // 678
		hknpActionManager*                                              actionManager;                     // 680 - null until it is asked for
		hkEnum<hknpWorldCinfo::SimulationType, std::uint8_t>            simulationType;                    // 688
		hkBool                                                          mergeEventsBeforeDispatch;         // 689
		hkEnum<hknpWorldCinfo::LeavingBroadPhaseBehavior, std::uint8_t> leavingBroadPhaseBehavior;         // 68A
		hknpThreadSafetyCheck                                           threadSafetyCheck;                 // 690
	};
	static_assert(sizeof(hknpWorld) == 0x6D0);

	/**
	 * Bodies that sleep together: they touched each other when they came to rest, and wake together.
	 */
	class hknpDeactivatedIsland
	{
	public:
		// members
		hkBlockStreamBase::Block* cacheBlock;             // 00 - where its caches start in the inactive stream
		std::uint16_t             cacheByteOffset;        // 08
		std::uint16_t             cacheElementIndex;      // 0A
		std::int32_t              numCaches;              // 0C - the collision caches that sleep with it
		hkBlockStreamBase::Range  childCaches;            // 10
		hkArray<hknpBodyId>       bodyIds;                // 20
		hkArray<std::byte>        activationListeners;    // 30 - 0x10 bytes each: a listener and its value
		hkArray<hknpBodyIdPair>   newPairs;               // 40
		std::uint16_t             islandId;               // 50
		std::uint16_t             nextConnectedIsland;    // 52
		std::uint16_t             firstConnectedIsland;   // 54
		std::int16_t              trackedIslandIndex;     // 56 - in hknpDeactivationManager::trackedIslands, -1 without caches
		bool                      isLarge;                // 58 - more bodies than the manager's largeIslandSize
		bool                      isMarkedForActivation;  // 59
		std::uint8_t              pad5A[0x6];             // 5A
	};
	static_assert(sizeof(hknpDeactivatedIsland) == 0x60);

	/**
	 * Puts the world's resting bodies to sleep and wakes them: hknpWorld::deactivationManager.
	 */
	class hknpDeactivationManager
	{
	public:
		/**
		 * How close a motion is to sleep.
		 */
		struct MotionState
		{
		public:
			// members
			std::uint32_t referencePosition;        // 00 - where it was at the start of the window, 10 bits for each axis
			std::uint8_t  referenceOrientation[4];  // 04
			std::int16_t  velocityCosine;           // 08 - smoothed, of its velocity and the one of the step before: low for a body that only jitters
			std::uint8_t  phase;                    // 0A - 0 to 3: in which of four steps it is looked at
			std::uint8_t  numRestFrames;            // 0B - 0 when it was just woken, 0xFF: it never sleeps (SetBodyDeactivationEnabled)
			std::uint16_t maxSpeedSquared[2];       // 0C - of this window and the last one: a float's upper bits (>> 17)
		};
		static_assert(sizeof(MotionState) == 0x10);

		/**
		 * Wakes the body's island at the next step: nothing for a static body or one that is awake already. A body still
		 * waiting to be added (placed this frame) has no island yet, and the call crashes on it.
		 */
		void MarkBodyForActivation(hknpBodyId a_bodyId)
		{
			using func_t = decltype(&hknpDeactivationManager::MarkBodyForActivation);
			static REL::Relocation<func_t> func{ REL::RelocationID(1139629, 2258652) };  // VR: tested
			return func(this, a_bodyId);
		}

		// members
		hknpWorld*                        world;                   // 00 - set after the constructor, which nulls it
		hkArray<MotionState>              motionStates;            // 08 - by hknpBody::motionIndex
		hkArray<hknpDeactivatedIsland*>   deactivatedIslands;      // 18 - by a sleeping body's indexIntoActiveListOrDeactivatedIslandId
		hkArray<std::uint16_t>            freeIslandIds;           // 28
		hkPointerMap<std::uint64_t, int>  bodyLinks;               // 38 - pairs of bodies a constraint ties together, for the islands
		hkArray<hknpBodyId>               bodiesToDeactivate;      // 48
		hkArray<std::uint16_t>            islandsToActivate;       // 58
		hkArray<hknpDeactivatedIsland*>   newIslands;              // 68
		hkArray<std::uint16_t>            trackedIslands;          // 78 - those with caches in the inactive stream, in its order
		std::int32_t                      numGarbageCaches;        // 88 - that woken islands left in the inactive stream
		std::int32_t                      garbageCollectionIndex;  // 8C - how far the clean-up is in trackedIslands, -1 without one
		std::int32_t                      garbageCollectionEnd;    // 90
		std::int32_t                      largeIslandSize;         // 94 - hknpWorldCinfo's
		hkArray<hknpBodyId>               newlyActivatedBodies;    // 98
		hkArray<hknpBodyIdPair>           wokenPairs;              // A8 - the new pairs of the woken islands
		hkArray<hkBlockStreamBase::Range> wokenCacheRanges;        // B8
	};
	static_assert(sizeof(hknpDeactivationManager) == 0xC8);
}
