#pragma once

// BSHavok.h — Bethesda's wrapper around the Havok 2014 physics world
//
// bhkWorld is the main Bethesda physics world object. It wraps hknpWorld and adds
// game-specific functionality (raycasting with NiAVObject resolution, collision
// layer management, physics step listeners, etc.).
//
// Getting a bhkWorld:
//   auto* cell = RE::PlayerCharacter::GetSingleton()->GetParentCell();
//   RE::bhkWorld* bhkWorld = cell->GetbhkWorld();
//
// Getting the underlying hknpWorld:
//   // The hknpWorld pointer is at bhkWorld+0x60
//   auto* hknpWorld = *reinterpret_cast<RE::hknpWorld**>(
//       reinterpret_cast<uintptr_t>(bhkWorld) + 0x60);
//
// Thread safety:
//   bhkWorld methods handle their own locking internally. When calling
//   bhkWorld::PickObject, the world read lock is acquired automatically.
//   For direct hknpWorld access, you may need to manage locking yourself.
//
// Key internal layout:
//   +0x18 = physics step listener array
//   +0x60 = hknpWorld* (the underlying Havok world)
//   +0x68..0x17F = remaining Bethesda-specific state (TODO: map fully)

#include "RE/NetImmerse/NiObject.h"
#include "RE/NetImmerse/NiPoint.h"
#include "RE/NetImmerse/NiTransform.h"

#include "RE/Bethesda/BSLock.h"
#include "RE/Bethesda/BSTArray.h"
#include "RE/Bethesda/BSTHashMap.h"
#include "RE/Havok/hkRefPtr.h"
#include "RE/Havok/hkVector4.h"
#include "RE/Havok/hknpBSWorld.h"
#include "RE/NetImmerse/NiSmartPointer.h"

namespace RE
{
	class NiAVObject;
	struct hkSphere;

	class hkTransformf;

	// The game's own pair of factors between a Havok length and a game unit.
	inline constexpr float HK_TO_BS_SCALE{ 69.99125F };
	inline constexpr float BS_TO_HK_SCALE{ 0.0142875F };

	/**
	 * A Havok position or transform in game units: HK_TO_NI<NiPoint3>(hkVector4f), HK_TO_NI<NiTransform>(hkTransformf).
	 * The rotation keeps its elements: a column of Havok's matrix and a row of NiMatrix3 are the same axis.
	 */
	template <class To, class From>
	[[nodiscard]] To HK_TO_NI(const From& a_hk) noexcept
	{
		if constexpr (std::is_same_v<From, hkVector4f> && (std::is_same_v<To, NiPoint3> || std::is_same_v<To, NiPoint3A>)) {
			return To(a_hk.x * HK_TO_BS_SCALE, a_hk.y * HK_TO_BS_SCALE, a_hk.z * HK_TO_BS_SCALE);
		} else if constexpr (std::is_same_v<From, hkVector4f> && std::is_same_v<To, NiPoint4>) {
			return To(a_hk.x * HK_TO_BS_SCALE, a_hk.y * HK_TO_BS_SCALE, a_hk.z * HK_TO_BS_SCALE, a_hk.w * HK_TO_BS_SCALE);
		} else if constexpr (std::is_same_v<From, hkTransformf> && std::is_same_v<To, NiTransform>) {
			To result;
			result.rotate = a_hk.rotation;
			for (auto& row : result.rotate.entry) {
				row.w = 0.0F;  // Havok keeps other data there
			}
			result.translate = NiPoint3(a_hk.translation.x, a_hk.translation.y, a_hk.translation.z) * HK_TO_BS_SCALE;
			return result;
		} else {
			static_assert(!sizeof(From), "no conversion between these types");
		}
	}

	/**
	 * A position or transform in game units as Havok has it, the other way of HK_TO_NI. Havok's transform has no scale: a
	 * NiTransform's is dropped.
	 */
	template <class To, class From>
	[[nodiscard]] To NI_TO_HK(const From& a_ni) noexcept
	{
		if constexpr (std::is_same_v<To, hkVector4f> && (std::is_same_v<From, NiPoint3> || std::is_same_v<From, NiPoint3A>)) {
			return To(a_ni.x * BS_TO_HK_SCALE, a_ni.y * BS_TO_HK_SCALE, a_ni.z * BS_TO_HK_SCALE, 0.0F);
		} else if constexpr (std::is_same_v<To, hkVector4f> && std::is_same_v<From, NiPoint4>) {
			return To(a_ni.x * BS_TO_HK_SCALE, a_ni.y * BS_TO_HK_SCALE, a_ni.z * BS_TO_HK_SCALE, a_ni.w * BS_TO_HK_SCALE);
		} else if constexpr (std::is_same_v<To, hkTransformf> && std::is_same_v<From, NiTransform>) {
			To result;
			result.rotation = a_ni.rotate;
			for (auto& column : result.rotation.entry) {
				column.w = 0.0F;
			}
			result.translation = NiPoint4(a_ni.translate * BS_TO_HK_SCALE);
			result.translation.w = 1.0F;
			return result;
		} else {
			static_assert(!sizeof(From), "no conversion between these types");
		}
	}

	struct bhkPickData;
	struct hknpWorldCinfo;
	class bhkCharProxyController;
	class bhkCharRigidBodyController;
	class bhkIAddToWorld;
	class bhkNPCollisionObject;

	namespace bhkWorldNS
	{
		// The request record bhkWorld's object wrappers build on the stack for DoObjectRec; its layout is unproven.
		struct ObjectRecData;
	}
	class bhkTrapListener;
	class hclBSWorld;
	class hkbnpPhysicsInterface;
	class hknpPhysicsSystem;
	class hknpShape;
	class hknpWorld;
	class hkTaskGraph;
	class hknpSolverData;
	class hkTaskQueue;
	class TESObjectREFR;
	enum class COL_LAYER : std::uint32_t;

	/**
	 * What bhkWorld::AddPhysicsStepListener takes: the engine calls it before, between and after the parts of each physics
	 * update, from the physics' threads. Ten functions follow the destructor; a listener must have them all.
	 */
	class __declspec(novtable) bhkIWorldStepListener
	{
	public:
		static constexpr auto RTTI{ RTTI::bhkIWorldStepListener };
		static constexpr auto VTABLE{ VTABLE::bhkIWorldStepListener };

		virtual ~bhkIWorldStepListener();  // 00

		// add
		virtual void BeforeWholePhysicsUpdate_GenerateGraphImpl(std::int32_t a_numThreads, hkTaskGraph* a_graph);                                                                        // 01
		virtual void BeforeWholePhysicsUpdate_FinishImpl();                                                                                                                              // 02
		virtual void BeforePhysicsStep_GenerateGraphImpl(std::int32_t a_numThreads, hkTaskGraph* a_graph, float a_fraction, float a_substep);                                            // 03 - before each substep; a_fraction is how much of the update's time is over at its end, 0 to 1
		virtual void BeforePhysicsStep_FinishImpl(float a_fraction, float a_substep);                                                                                                    // 04
		virtual void BetweenPhysicsCollideAndSolve_GenerateGraphImpl(std::int32_t a_numThreads, hkTaskGraph* a_graph, hknpSolverData* a_solverData, float a_fraction, float a_substep);  // 05
		virtual void BetweenPhysicsCollideAndSolve_FinishImpl(hknpSolverData* a_solverData, float a_fraction, float a_substep);                                                          // 06 - RENAMED: was Unk_06(); the PDB's name and arguments (bhkCharRigidBodyManager's)
		virtual void AfterPhysicsStep_GenerateGraphImpl(std::int32_t a_numThreads, hkTaskGraph* a_graph, float a_fraction, float a_substep);                                             // 07 - after each substep
		virtual void AfterPhysicsStep_FinishImpl(float a_fraction, float a_substep);                                                                                                     // 08
		virtual void AfterWholePhysicsUpdate_GenerateGraphImpl(std::int32_t a_numThreads, hkTaskGraph* a_graph);                                                                         // 09
		virtual void AfterWholePhysicsUpdate_FinishImpl();                                                                                                                               // 0A

		// members
		BSTArray<BSTArray<NiPointer<bhkNPCollisionObject>>>* deferredReleaseColObjs;  // 08
	};
	static_assert(sizeof(bhkIWorldStepListener) == 0x10);

	class __declspec(novtable) bhkCharProxyManager :
		public bhkIWorldStepListener  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::bhkCharProxyManager };
		static constexpr auto VTABLE{ VTABLE::bhkCharProxyManager };

		class ThreadLocalCharRBDeferredCmds;

		~bhkCharProxyManager() override;  // 00

		// members
		BSTArray<bhkCharProxyController*>                  proxyControllersA;     // 10
		BSTHashMap<bhkCharProxyController*, std::uint32_t> proxyControllerIndex;  // 28
		BSTArray<ThreadLocalCharRBDeferredCmds>            deferredCommandsA;     // 58
	};
	static_assert(sizeof(bhkCharProxyManager) == 0x70);

	class __declspec(novtable) bhkCharRigidBodyManager :
		public bhkIWorldStepListener  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::bhkCharRigidBodyManager };
		static constexpr auto VTABLE{ VTABLE::bhkCharRigidBodyManager };

		class ThreadLocalCharRBDeferredCmds;

		~bhkCharRigidBodyManager() override;  // 00

		// members
		BSTArray<bhkCharRigidBodyController*>                  rigidBodyControllersA;     // 10
		BSTHashMap<bhkCharRigidBodyController*, std::uint32_t> rigidBodyControllerIndex;  // 28
		BSTArray<ThreadLocalCharRBDeferredCmds>                deferredCommandsA;         // 58
	};
	static_assert(sizeof(bhkCharRigidBodyManager) == 0x70);

	/// bhkWorld — Bethesda's game-level physics world wrapper.
	///
	/// One bhkWorld exists per loaded cell. It owns the hknpWorld and manages
	/// the lifecycle of all physics bodies in that cell.
	///
	/// When the player transitions between cells, the old bhkWorld is destroyed
	/// and a new one is created. Any custom physics bodies (e.g., hand colliders)
	/// must be destroyed before the old world goes away, and recreated in the new one.
	class bhkWorld :
		public NiObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::bhkWorld };
		static constexpr auto VTABLE{ VTABLE::bhkWorld };
		static constexpr auto Ni_RTTI{ Ni_RTTI::bhkWorld };

		// add
		bool Update(std::uint32_t a_updateFlags)  // 28
		{
			return REL::RelocateVirtual<decltype(&bhkWorld::Update)>(0x28, 0x2A, this, a_updateFlags);
		}

		void Init(const hknpWorldCinfo& a_info)  // 29
		{
			REL::RelocateVirtual<decltype(&bhkWorld::Init)>(0x29, 0x2B, this, a_info);
		}

		/// Remove all physics objects attached to a NiAVObject (and optionally its children).
		///
		/// @param a_object   The scene graph node to clean up
		/// @param a_recurse  If true, also remove from all children recursively
		/// @param a_force    If true, force removal even if the object is in use
		/// @return True if any objects were removed
		static bool RemoveObjects(NiAVObject* a_object, bool a_recurse, bool a_force)
		{
			using func_t = decltype(&RemoveObjects);
			static REL::Relocation<func_t> func{ REL::RelocationID(1514984, 2277721) };
			return func(a_object, a_recurse, a_force);
		}

		/// Perform a raycast against the physics world.
		///
		/// This is the preferred raycast method — it handles world locking internally
		/// and resolves hit results to NiAVObject/hknpBody references.
		///
		/// CRASH WARNING: Calling hknpWorld::CastRay directly without holding the
		/// world read lock will crash. Always use this method instead.
		///
		/// @param a_pickData  Raycast parameters and results (see bhkPickData)
		/// @return True if any hit was found
		///
		/// Example:
		///   RE::bhkPickData pick;
		///   pick.SetStartEnd(eyePos, eyePos + lookDir * 1000.0f);
		///   pick.collisionFilter.filter = RE::CollisionLayers::ITEM_PICK_FILTER;
		///   if (bhkWorld->PickObject(pick)) {
		///       RE::NiAVObject* hitObj = pick.GetNiAVObject();
		///       float hitDist = pick.GetHitFraction() * 1000.0f;
		///   }
		bool PickObject(bhkPickData& a_pickData)
		{
			using func_t = decltype(&bhkWorld::PickObject);
			static REL::Relocation<func_t> func{ REL::RelocationID(547249, 2277718) };  // VR: tested
			return func(this, a_pickData);
		}

		/**
		 * Lifts the limit of picks between two updates, for all worlds, or puts it back: PickObject then casts whatever
		 * bhkPickData::maySkip says. The game sets it around the picks of an impact effect.
		 */
		static void SetPickCountOverride(bool a_override)
		{
			using func_t = decltype(&bhkWorld::SetPickCountOverride);
			static REL::Relocation<func_t> func{ REL::RelocationID(1280871, 2277746) };  // VR: tested
			return func(a_override);
		}

		/// Register a listener that gets called every physics step.
		/// The listener array is stored at bhkWorld+0x18.
		///
		/// @param a_listener  Listener to add (must outlive the bhkWorld)
		void AddPhysicsStepListener(bhkIWorldStepListener& a_listener)
		{
			using func_t = decltype(&bhkWorld::AddPhysicsStepListener);
			static REL::Relocation<func_t> func{ REL::RelocationID(137330, 2277747) };  // VR: checked
			return func(this, a_listener);
		}

		/// Set the physics simulation timestep.
		///
		/// @param a_deltaTime  Time step in seconds (typically 1/60 or 1/90 for VR)
		/// @param a_param2     Unused by the game
		/// @param a_param3     Unused by the game
		/// Static in the game: the time is the first argument, and all worlds share it.
		static void SetDeltaTime(float a_deltaTime, bool a_param2, bool a_param3)
		{
			using func_t = decltype(&bhkWorld::SetDeltaTime);
			static REL::Relocation<func_t> func{ REL::RelocationID(12890, 2277709) };  // VR: checked
			return func(a_deltaTime, a_param2, a_param3);
		}

		/**
		 * Sets the solver's strength and iterations for the substep's length, under the world's write lock. Update calls it
		 * each time, so what a mod sets of hknpSolverInfo's tau, damping or numSteps lasts only when set after it.
		 */
		void ScaleSolverInfo()
		{
			using func_t = decltype(&bhkWorld::ScaleSolverInfo);
			static REL::Relocation<func_t> func{ REL::RelocationID(1250504, 2277759) };  // VR: tested
			return func(this);
		}

		/**
		 * Writes the whole Havok world to a file, a hknpWorldSnapshot. It takes no lock: hold the world's.
		 */
		bool SaveSnapshot(const char* a_path)
		{
			using func_t = decltype(&bhkWorld::SaveSnapshot);
			static REL::Relocation<func_t> func{ REL::RelocationID(496515, 2277745) };  // VR: tested
			return func(this, a_path);
		}

		/// Get the world's gravity vector.
		/// Default is approximately {0, 0, -9.81} in Havok space.
		const hkVector4f& GetGravity()
		{
			using func_t = decltype(&bhkWorld::GetGravity);
			static REL::Relocation<func_t> func{ REL::RelocationID(386279, 2277707) };  // VR: checked
			return func(this);
		}

		// a_recurse: with the children. a_force: also without the Havok bit of the object's BSXFlags, which the functions
		// ask for otherwise. They return false only when they did nothing for that reason or without an object.

		/// Put an object's collision objects into this world.
		/// @param a_notify      Purpose read only in part: it counts only for an object that has no collision object itself
		/// @param a_group       The collision group the bodies get, 0 to keep theirs
		/// @param a_addToWorld  Called for each collision object in place of the adding itself; may be nullptr
		bool AddObjects(NiAVObject* a_object, bool a_recurse, bool a_notify, std::uint32_t a_group, bool a_force, const bhkIAddToWorld* a_addToWorld = nullptr)
		{
			using func_t = decltype(&bhkWorld::AddObjects);
			static REL::Relocation<func_t> func{ REL::RelocationID(585426, 2277719) };  // VR: tested
			return func(this, a_object, a_recurse, a_notify, a_group, a_force, a_addToWorld);
		}

		/// Put a_collision's collision objects into this world for a_object, whose controller is moved along.
		/// What the two stand for was read only in part: the Havok bit is asked of the second.
		void AddObjectsAndMoveController(NiAVObject* a_object, NiAVObject* a_collision)
		{
			using func_t = decltype(&bhkWorld::AddObjectsAndMoveController);
			static REL::Relocation<func_t> func{ REL::RelocationID(398592, 2277720) };  // VR: tested
			return func(this, a_object, a_collision);
		}

		static bool SetCollisionGroup(NiAVObject* a_object, std::uint32_t a_group, bool a_recurse, bool a_force)
		{
			using func_t = decltype(&bhkWorld::SetCollisionGroup);
			static REL::Relocation<func_t> func{ REL::RelocationID(717116, 2277722) };  // VR: tested
			return func(a_object, a_group, a_recurse, a_force);
		}

		/**
		 * The walker behind AddObjects, RemoveObjects, SetCollisionGroup and SetMotion: calls a_function with a_object's
		 * collision object and a_data, then, while a_data's byte +0x38 is set, does the same for each child of a node.
		 * A zero dword at a_data +0x08 also sets bits 0x2 and 0x4 and clears 0x10 of each object's flags.
		 */
		static void DoObjectRec(NiAVObject* a_object, bhkWorldNS::ObjectRecData& a_data, void (*a_function)(bhkNPCollisionObject*, bhkWorldNS::ObjectRecData&))
		{
			using func_t = decltype(&bhkWorld::DoObjectRec);
			static REL::Relocation<func_t> func{ REL::RelocationID(1428953, 2277733) };  // VR: tested
			return func(a_object, a_data, a_function);
		}

		/// Does nothing to the bodies: what it calls for each collision object is an empty function on all four exes.
		static bool Enable(NiAVObject* a_object, bool a_enable, bool a_recurse, bool a_force)
		{
			using func_t = decltype(&bhkWorld::Enable);
			static REL::Relocation<func_t> func{ REL::RelocationID(343580, 2277725) };  // VR: verified
			return func(a_object, a_enable, a_recurse, a_force);
		}

		/// Mark the collision objects as a dismembered limb's, or no longer.
		static bool SetDismemberedLimb(NiAVObject* a_object, bool a_dismembered, bool a_recurse)
		{
			using func_t = decltype(&bhkWorld::SetDismemberedLimb);
			static REL::Relocation<func_t> func{ REL::VariantID(1566977, 2277726, 0x1DF9770) };  // VR: tested
			return func(a_object, a_dismembered, a_recurse);
		}

		/// Wake up an object's bodies. The game ignores a_activate: false wakes them up too.
		static bool Activate(NiAVObject* a_object, bool a_activate, bool a_recurse, bool a_force)
		{
			using func_t = decltype(&bhkWorld::Activate);
			static REL::Relocation<func_t> func{ REL::RelocationID(1207639, 2277728) };  // VR: verified
			return func(a_object, a_activate, a_recurse, a_force);
		}

		/// Whether one of an object's bodies is awake.
		static bool IsActive(NiAVObject* a_object, bool a_recurse, bool a_force)
		{
			using func_t = decltype(&bhkWorld::IsActive);
			static REL::Relocation<func_t> func{ REL::RelocationID(848114, 2277729) };  // VR: verified
			return func(a_object, a_recurse, a_force);
		}

		/// Put a system's bodies into the simulation, in the way this world is set to. It takes the world's write lock.
		/// @param a_startActive  Otherwise the bodies sleep until something wakes them
		void AddPhysicsSystem(hknpPhysicsSystem& a_system, bool a_startActive)
		{
			using func_t = decltype(&bhkWorld::AddPhysicsSystem);
			static REL::Relocation<func_t> func{ REL::RelocationID(82382, 2277752) };  // VR: tested
			return func(this, a_system, a_startActive);
		}

		/// Take a system's bodies out of the simulation. They still exist. It takes the world's write lock.
		void RemovePhysicsSystem(hknpPhysicsSystem& a_system)
		{
			using func_t = decltype(&bhkWorld::RemovePhysicsSystem);
			static REL::Relocation<func_t> func{ REL::RelocationID(1039226, 2277753) };  // VR: tested
			return func(this, a_system);
		}

		/// Whether a body is in the simulation, or waits to be.
		bool IsBodyAdded(hknpBodyId a_bodyId)
		{
			using func_t = decltype(&bhkWorld::IsBodyAdded);
			static REL::Relocation<func_t> func{ REL::RelocationID(1062018, 2277997) };  // VR: tested
			return func(this, a_bodyId);
		}

		// The physics clock: what SetDeltaTime made of the last frame's time, in seconds.
		[[nodiscard]] static float GetRawDeltaTime()
		{
			static REL::Relocation<float*> value{ REL::RelocationID(1187008, 2704757) };  // VR: checked
			return *value;
		}

		[[nodiscard]] static float GetSubstepDeltaTime()
		{
			static REL::Relocation<float*> value{ REL::RelocationID(505537, 2704758) };  // VR: checked
			return *value;
		}

		/**
		 * The length of a substep before the time multiplier. SetDeltaTime moves it between 1/60 and 1/30 by the frame rate: it
		 * never gets below 1/60, so a faster game has frames without a step.
		 */
		[[nodiscard]] static float GetBaseSubstepDeltaTime()
		{
			static REL::Relocation<float*> value{ REL::RelocationID(1406151, 2704759) };  // VR: tested
			return *value;
		}

		/// The time left over after the last whole step.
		[[nodiscard]] static float GetRemainderDeltaTime()
		{
			static REL::Relocation<float*> value{ REL::RelocationID(725279, 2704760) };  // VR: checked
			return *value;
		}

		/**
		 * The time the clock has gathered towards the next step, in seconds.
		 */
		[[nodiscard]] static float GetAccumulatedDeltaTime()
		{
			static REL::Relocation<float*> value{ REL::RelocationID(944230, 2704762) };  // VR: tested
			return *value;
		}

		/**
		 * The number of substeps the last frame's update ran.
		 */
		[[nodiscard]] static std::uint32_t GetSubstepCount()
		{
			static REL::Relocation<std::uint32_t*> value{ REL::RelocationID(1163732, 2704764) };  // VR: tested
			return *value;
		}

		/**
		 * Asks Havok's memory system to give back what its allocators hold free. Nothing on a thread without a
		 * hkMemoryRouter.
		 */
		static void GarbageCollectHavokMemory()
		{
			using func_t = decltype(&bhkWorld::GarbageCollectHavokMemory);
			static REL::Relocation<func_t> func{ REL::RelocationID(374215, 2277717) };  // VR: checked
			return func();
		}

		/// Change the motion type of a NiAVObject's physics body.
		/// This is the Bethesda-level way to switch between STATIC/DYNAMIC/KEYFRAMED.
		///
		/// @param a_object  Scene graph object with attached physics
		/// @param a_type    Target motion type (STATIC=0, DYNAMIC=1, KEYFRAMED=2)
		/// @param a_recurse  The objects under it too
		/// @param a_force  Even when its BSXFlags don't say that it has physics
		/// @param a_param5  Handed on, but not read
		/// Static in the game: the object is the first argument, and no world is passed.
		static bool SetMotion(NiAVObject* a_object, hknpMotionPropertiesId::Preset a_type, bool a_recurse, bool a_force, bool a_param5)
		{
			using func_t = decltype(&bhkWorld::SetMotion);
			static REL::Relocation<func_t> func{ REL::RelocationID(357289, 2277723) };  // VR: checked
			return func(a_object, a_type, a_recurse, a_force, a_param5);
		}

		/// Enable or disable collision for a NiAVObject's physics body: clears or sets bit 14 of its collision filter.
		///
		/// @param a_object   Scene graph object with attached physics
		/// @param a_enable   True to enable collisions, false to disable
		/// @param a_recurse  Also the children of a node
		/// @param a_force    Also when a_object's own collision object is missing or its flag 0x2 is clear, which is false otherwise
		/// Static in the game: the object is the first argument, and no world is passed.
		static bool EnableCollision(NiAVObject* a_object, bool a_enable, bool a_recurse, bool a_force)
		{
			using func_t = decltype(&bhkWorld::EnableCollision);
			static REL::Relocation<func_t> func{ REL::RelocationID(50037, 2277730) };  // VR: checked
			return func(a_object, a_enable, a_recurse, a_force);
		}

		/// Moves the center of the broad phase, given in game units, so that its grid covers what is around the player.
		/// Bodies keep their positions, which are not relative to it. Takes the world's write lock.
		void SetOrigin(NiPoint3& a_origin)
		{
			using func_t = void (*)(bhkWorld*, const hkVector4f&);
			static REL::Relocation<func_t> func{ REL::RelocationID(1450435, 2277706) };  // VR: checked
			return func(this, NI_TO_HK<hkVector4f>(a_origin));
		}

		/**
		 * Marks the bodies under a_object to be put where their nodes are, which each node's next Update does; till then nothing has
		 * moved. Without a_always only when its BSXFlags say that it has some; false when nothing was done.
		 */
		static bool UpdatePosition(NiAVObject* a_object, bool a_recurse, bool a_always)
		{
			using func_t = decltype(&bhkWorld::UpdatePosition);
			static REL::Relocation<func_t> func{ REL::RelocationID(1580552, 2277724) };  // VR: checked
			return func(a_object, a_recurse, a_always);
		}

		/**
		 * Has a_listener told of bodies that are added or destroyed. A world has one. It takes the write lock.
		 */
		void AddTrapListener(bhkTrapListener* a_listener)
		{
			using func_t = decltype(&bhkWorld::AddTrapListener);
			static REL::Relocation<func_t> func{ REL::RelocationID(1343159, 2277708) };  // VR: checked
			return func(this, a_listener);
		}

		/**
		 * Where the middle of the world is, in game units.
		 */
		void GetOrigin(NiPoint3& a_origin) const
		{
			using func_t = decltype(&bhkWorld::GetOrigin);
			static REL::Relocation<func_t> func{ REL::RelocationID(666328, 2277705) };  // VR: tested
			return func(this, a_origin);
		}

		// members
		hkRefPtr<hkTaskQueue>                               taskQueue;                 // 010
		BSTArray<bhkIWorldStepListener*>                    stepListenerA;             // 018
		hkRefPtr<hkbnpPhysicsInterface>                     behaviorInterface;         // 030
		BSReadWriteLock                                     charProxyManagerLock;      // 038
		BSReadWriteLock                                     charRigidBodyManagerLock;  // 040
		BSReadWriteLock                                     stepListenerALock;         // 048
		hkVector4f                                          origin;                    // 050 - the broad phase's center, in Havok's units
		hkRefPtr<hknpBSWorld>                               worldNP;                   // 060
		bhkCharProxyManager                                 charProxyManager;          // 068
		bhkCharRigidBodyManager                             charRigidBodyManager;      // 0D8
		hkRefPtr<hclBSWorld>                                clothWorld;                // 148
		char*                                               clothStepBuffer;           // 150
		std::int32_t                                        clothStepBufferSize;       // 158
		REX::EnumSet<hknpWorld::AdditionMode, std::int32_t> additionMode;              // 15C
		bhkTrapListener*                                    trapListener;              // 160
		float                                               originalTau;               // 168
		float                                               originalDamping;           // 16C
		bool                                                globalWindActivated;       // 170
		bool                                                added;                     // 171
		bool                                                enabled;                   // 172
	};
	static_assert(sizeof(bhkWorld) == 0x180);

	/**
	 * The world of the exterior cells, which moves its origin along with the player.
	 */
	class bhkWorldM :
		public bhkWorld  // 000
	{
	public:
		static constexpr auto RTTI{ RTTI::bhkWorldM };
		static constexpr auto VTABLE{ VTABLE::bhkWorldM };
		static constexpr auto Ni_RTTI{ Ni_RTTI::bhkWorldM };

		// members
		hkVector4f worldTotalSize;  // 180
		hkVector4f borderSize;      // 190
		hkVector4f broadPhaseSize;  // 1A0
	};
	static_assert(sizeof(bhkWorldM) == 0x1B0);

	// The game's helpers for the Havok bodies of a scene graph.
	namespace bhkUtilFunctions
	{
		/**
		 * Whether a ray hit the back of a triangle. The shape says so itself in bit 2 of a_result.hitResult, or, for a part
		 * of a compound or a mesh, the triangle is held against the normal of the hit.
		 */
		[[nodiscard]] inline bool IsRaycastResultBackfaceHit(const hknpCollisionResult& a_result, const bhkWorld& a_world)
		{
			using func_t = decltype(&IsRaycastResultBackfaceHit);
			static REL::Relocation<func_t> func{ REL::RelocationID(1077432, 2278102) };  // VR: tested
			return func(a_result, a_world);
		}

		// Adds to the velocity of the dynamic bodies under a_object, in game units a second, or replaces it.
		inline void AddVelocity(NiAVObject* a_object, const NiPoint3& a_velocity, bool a_replace)
		{
			using func_t = decltype(&AddVelocity);
			static REL::Relocation<func_t> func{ REL::RelocationID(413799, 2278095) };  // VR: tested
			return func(a_object, a_velocity, a_replace);
		}

		// The same for the angular velocity, which is scaled to Havok's like a length.
		inline void AddAngularVelocity(NiAVObject* a_object, const NiPoint3& a_velocity, bool a_replace)
		{
			using func_t = decltype(&AddAngularVelocity);
			static REL::Relocation<func_t> func{ REL::RelocationID(54668, 2278097) };  // VR: tested
			return func(a_object, a_velocity, a_replace);
		}

		// The first collision object in the scene graph under a_object, itself included, or nullptr.
		[[nodiscard]] inline bhkNPCollisionObject* FindFirstCollisionObject(const NiAVObject* a_object)
		{
			using func_t = decltype(&FindFirstCollisionObject);
			static REL::Relocation<func_t> func{ REL::RelocationID(507243, 2278093) };  // VR: tested
			return func(a_object);
		}

		// The node a body moves, or nullptr.
		[[nodiscard]] inline NiAVObject* GetAVObjectFromBodyID(const hknpBSWorld* a_world, hknpBodyId a_bodyId)
		{
			using func_t = decltype(&GetAVObjectFromBodyID);
			static REL::Relocation<func_t> func{ REL::RelocationID(962716, 2278085) };  // VR: tested
			return func(a_world, a_bodyId);
		}

		// Moves the first collision object found under a_child onto a_root.
		inline void MoveFirstCollisionObjectToRoot(NiAVObject& a_root, NiAVObject* a_child)
		{
			using func_t = decltype(&MoveFirstCollisionObjectToRoot);
			static REL::Relocation<func_t> func{ REL::RelocationID(270518, 2278114) };  // VR: checked
			return func(a_root, a_child);
		}

		// The material of a shape, or of the part of a compound or mesh that a_shapeKey names, as BGSMaterialType's ID. 0 = none.
		[[nodiscard]] inline std::uint32_t GetMaterialForShape(const hknpShape* a_shape, std::uint32_t a_shapeKey = 0xFFFFFFFF)
		{
			using func_t = decltype(&GetMaterialForShape);
			static REL::Relocation<func_t> func{ REL::RelocationID(1349330, 2278083) };  // VR: tested
			return func(a_shape, a_shapeKey);
		}

		// Sets the collision layer of the Havok bodies under a_object.
		inline void SetLayer(NiAVObject* a_object, COL_LAYER a_layer)
		{
			using func_t = decltype(&SetLayer);
			static REL::Relocation<func_t> func{ REL::RelocationID(715635, 2278105) };  // VR: checked
			return func(a_object, a_layer);
		}

		/**
		 * A scaled copy of a collision shape.
		 */
		[[nodiscard]] inline hknpShape* ScaleShape(const hknpShape& a_shape, const hkVector4f& a_scale)
		{
			using func_t = decltype(&ScaleShape);
			static REL::Relocation<func_t> func{ REL::RelocationID(401718, 2278116) };  // VR: tested
			return func(a_shape, a_scale);
		}

		/**
		 * The mass of all bodies under a_object and the middle of it, in Havok's units.
		 */
		inline void CalculateTotalCenterOfMass(NiAVObject* a_object, hkVector4f& a_centerOfMass, float& a_mass)
		{
			using func_t = decltype(&CalculateTotalCenterOfMass);
			static REL::Relocation<func_t> func{ REL::RelocationID(600660, 2278090) };  // VR: checked
			return func(a_object, a_centerOfMass, a_mass);
		}

		/**
		 * Makes one rigid body of all under a_object, as the game does with what is held or carried: the constraints between them
		 * are turned off.
		 */
		inline void AttachCollisionObjects(NiAVObject* a_object, std::int32_t a_massMode)
		{
			using func_t = decltype(&AttachCollisionObjects);
			static REL::Relocation<func_t> func{ REL::RelocationID(421544, 2278111) };  // VR: checked
			return func(a_object, a_massMode);
		}

		/**
		 * Undoes AttachCollisionObjects: the bodies move by themselves again and their constraints are back.
		 */
		inline void DetachCollisionObjects(NiAVObject* a_object, std::int32_t a_massMode)
		{
			using func_t = decltype(&DetachCollisionObjects);
			static REL::Relocation<func_t> func{ REL::RelocationID(539623, 2278112) };  // VR: checked
			return func(a_object, a_massMode);
		}

		/**
		 * Hands the collision object of a_from, and those of its children, to a_to and its children in the same order.
		 */
		inline void MoveCollisionToNewObject(NiAVObject* a_from, NiAVObject* a_to)
		{
			using func_t = decltype(&MoveCollisionToNewObject);
			static REL::Relocation<func_t> func{ REL::RelocationID(745994, 2278101) };  // VR: checked
			return func(a_from, a_to);
		}

		/**
		 * The highest of a_object and its parents up to a_top that has a collision object, or a_top when none has.
		 */
		[[nodiscard]] inline NiAVObject* FindRootCollisionObject(NiAVObject* a_object, NiAVObject* a_top)
		{
			using func_t = decltype(&FindRootCollisionObject);
			static REL::Relocation<func_t> func{ REL::RelocationID(573142, 2278100) };  // VR: tested
			return func(a_object, a_top);
		}

		/**
		 * Sets the collision layer and the system group of the bodies under a_object; 0 leaves either as it is.
		 */
		inline void SetLayerAndGroup(NiAVObject* a_object, COL_LAYER a_layer, std::uint32_t a_group)
		{
			using func_t = decltype(&SetLayerAndGroup);
			static REL::Relocation<func_t> func{ REL::RelocationID(9899, 2278106) };  // VR: tested
			return func(a_object, a_layer, a_group);
		}

		/**
		 * The bodies that hang together with a_bodyId, by a shared motion or by constraints, and all that hang on those.
		 */
		inline void GatherAttachedAndConstrainedSystemBodies(hknpBSWorld& a_world, hknpBodyId a_bodyId, hkArray<hknpBodyId>& a_bodyIds)
		{
			using func_t = decltype(&GatherAttachedAndConstrainedSystemBodies);
			static REL::Relocation<func_t> func{ REL::RelocationID(775121, 2278115) };  // VR: checked
			return func(a_world, a_bodyId, a_bodyIds);
		}

		/**
		 * The mass of all bodies that share a_bodyId's motion, each as its file has it.
		 */
		[[nodiscard]] inline float ComputeAttachedBodySystemMass(hknpBSWorld& a_world, hknpBodyId a_bodyId)
		{
			using func_t = decltype(&ComputeAttachedBodySystemMass);
			static REL::Relocation<func_t> func{ REL::RelocationID(608304, 2278110) };  // VR: checked
			return func(a_world, a_bodyId);
		}

		/**
		 * How many triangles a shape has, with all parts of a compound.
		 */
		[[nodiscard]] inline std::int32_t GetTriangleCountOfShape(const hknpShape& a_shape)
		{
			using func_t = decltype(&GetTriangleCountOfShape);
			static REL::Relocation<func_t> func{ REL::RelocationID(478279, 2278119) };  // VR: tested
			return func(a_shape);
		}
	}

	// The game's helpers between Havok's bodies and its references.
	namespace TESHavokUtilities
	{
		// The reference a body belongs to, or nullptr.
		[[nodiscard]] inline TESObjectREFR* FindBodyIdRef(hknpBSWorld& a_world, hknpBodyId a_bodyId)
		{
			using func_t = decltype(&FindBodyIdRef);
			static REL::Relocation<func_t> func{ REL::RelocationID(881781, 2208693) };  // VR: tested
			return func(a_world, a_bodyId);
		}

		// The damage a body of that mass does at that speed.
		[[nodiscard]] inline float GetDamageForImpact(float a_mass, float a_speed)
		{
			using func_t = decltype(&GetDamageForImpact);
			static REL::Relocation<func_t> func{ REL::RelocationID(149676, 2208698) };  // VR: tested
			return func(a_mass, a_speed);
		}

		// Marks a body as held by telekinesis, with a value kept as a property of the body. Once: a second value is ignored.
		inline void SetTelekinesisObject(bhkNPCollisionObject* a_object, float a_value)
		{
			using func_t = decltype(&SetTelekinesisObject);
			static REL::Relocation<func_t> func{ REL::RelocationID(1438266, 2208702) };  // VR: tested
			return func(a_object, a_value);
		}

		inline void ClearTelekinesisObject(bhkNPCollisionObject* a_object)
		{
			using func_t = decltype(&ClearTelekinesisObject);
			static REL::Relocation<func_t> func{ REL::RelocationID(1518048, 2208703) };  // VR: tested
			return func(a_object);
		}

		/**
		* Pushes the object's bodies away from a_source (Havok units).
		*/
		inline void AddExplosionImpulse(NiAVObject* a_object, const hkVector4f& a_source, float a_magnitude, void* a_arg4)
		{
			using func_t = decltype(&AddExplosionImpulse);
			static REL::Relocation<func_t> func{ REL::RelocationID(1092820, 2208701) };  // VR: checked
			return func(a_object, a_source, a_magnitude, a_arg4);
		}

		/**
		 * Sets or clears the kNotifyPos of the reference's collision object (bhkNPCollisionObjectBase::Flag), an actor's being the first below
		 * his 3D. Setting it sets kSetLocalPos too, which clearing leaves. True when that changed kNotifyPos.
		 */
		[[nodiscard]] inline bool NotifyReferenceOfDynamicMovement(TESObjectREFR& a_ref, bool a_moving)
		{
			using func_t = decltype(&NotifyReferenceOfDynamicMovement);
			static REL::Relocation<func_t> func{ REL::RelocationID(1134010, 2208695) };  // VR: tested
			return func(a_ref, a_moving);
		}

		/**
		 * The bone below a_root whose collision is the nearest to a sphere, null without one.
		 */
		[[nodiscard]] inline NiAVObject* GetClosestBipedAVObject(NiAVObject* a_root, const hkSphere& a_sphere, bool a_ignoreHead)
		{
			using func_t = decltype(&GetClosestBipedAVObject);
			static REL::Relocation<func_t> func{ REL::RelocationID(840641, 2208700) };  // VR: checked
			return func(a_root, a_sphere, a_ignoreHead);
		}
	}
}
