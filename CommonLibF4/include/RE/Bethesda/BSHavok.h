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

#include "RE/Havok/hkVector4.h"

namespace RE
{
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
	class bhkIWorldStepListener;
	class hknpWorld;
	enum class COL_LAYER : std::uint32_t;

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

		/// Register a listener that gets called every physics step.
		/// The listener array is stored at bhkWorld+0x18.
		///
		/// @param a_listener  Listener to add (must outlive the bhkWorld)
		void AddPhysicsStepListener(bhkIWorldStepListener& a_listener)
		{
			using func_t = decltype(&bhkWorld::AddPhysicsStepListener);
			static REL::Relocation<func_t> func{ REL::ID(137330) };
			return func(this, a_listener);
		}

		/// Set the physics simulation timestep.
		///
		/// @param a_deltaTime  Time step in seconds (typically 1/60 or 1/90 for VR)
		/// @param a_param2     Purpose not fully RE'd (typically false)
		/// @param a_param3     Purpose not fully RE'd (typically false)
		void SetDeltaTime(float a_deltaTime, bool a_param2, bool a_param3)
		{
			using func_t = decltype(&bhkWorld::SetDeltaTime);
			static REL::Relocation<func_t> func{ REL::ID(12890) };
			return func(this, a_deltaTime, a_param2, a_param3);
		}

		/// Get the world's gravity vector.
		/// Default is approximately {0, 0, -9.81} in Havok space.
		void GetGravity()
		{
			using func_t = decltype(&bhkWorld::GetGravity);
			static REL::Relocation<func_t> func{ REL::ID(386279) };
			return func(this);
		}

		/// Change the motion type of a NiAVObject's physics body.
		/// This is the Bethesda-level way to switch between STATIC/DYNAMIC/KEYFRAMED.
		///
		/// @param a_object  Scene graph object with attached physics
		/// @param a_type    Target motion type (STATIC=0, DYNAMIC=1, KEYFRAMED=2)
		/// @param a_param3  Purpose not fully RE'd
		/// @param a_param4  Purpose not fully RE'd
		/// @param a_param5  Purpose not fully RE'd
		/// Static in the game: the object is the first argument, and no world is passed.
		static bool SetMotion(NiAVObject* a_object, hknpMotionPropertiesId::Preset a_type, bool a_param3, bool a_param4, bool a_param5)
		{
			using func_t = decltype(&bhkWorld::SetMotion);
			static REL::Relocation<func_t> func{ REL::RelocationID(357289, 2277723) };  // VR: checked
			return func(a_object, a_type, a_param3, a_param4, a_param5);
		}

		/// Enable or disable collision for a NiAVObject's physics body.
		///
		/// @param a_object  Scene graph object with attached physics
		/// @param a_enable  True to enable collisions, false to disable
		/// @param a_param3  Purpose not fully RE'd
		/// @param a_param4  Purpose not fully RE'd
		void EnableCollision(NiAVObject* a_object, bool a_enable, bool a_param3, bool a_param4)
		{
			using func_t = decltype(&bhkWorld::EnableCollision);
			static REL::Relocation<func_t> func{ REL::RelocationID(50037, 2277730) };
			return func(this, a_object, a_enable, a_param3, a_param4);
		}

		/// Set the physics world origin offset.
		/// Used during cell transitions to re-center the physics world and prevent
		/// floating-point precision issues far from the origin.
		void SetOrigin(NiPoint3& a_origin)
		{
			using func_t = decltype(&bhkWorld::SetOrigin);
			static REL::Relocation<func_t> func{ REL::ID(54519) };
			return func(this, a_origin);
		}

		// members
		// +0x10: Start of Bethesda-specific members
		// +0x18: Physics step listener array
		// +0x60: hknpWorld* — the underlying Havok 2014 physics world
		// Remaining layout TODO — 0x170 bytes of unmapped state
		std::byte pad[0x180 - 0x10];  // 10
	};
	static_assert(sizeof(bhkWorld) == 0x180);

	// The game's helpers for the Havok bodies of a scene graph.
	namespace bhkUtilFunctions
	{
		// Moves the first collision object found under a_child onto a_root.
		inline void MoveFirstCollisionObjectToRoot(NiAVObject& a_root, NiAVObject* a_child)
		{
			using func_t = decltype(&MoveFirstCollisionObjectToRoot);
			static REL::Relocation<func_t> func{ REL::RelocationID(270518, 0) };  // VR: checked
			return func(a_root, a_child);
		}

		// Sets the collision layer of the Havok bodies under a_object.
		inline void SetLayer(NiAVObject* a_object, COL_LAYER a_layer)
		{
			using func_t = decltype(&SetLayer);
			static REL::Relocation<func_t> func{ REL::RelocationID(715635, 0) };  // VR: checked
			return func(a_object, a_layer);
		}
	}
}
