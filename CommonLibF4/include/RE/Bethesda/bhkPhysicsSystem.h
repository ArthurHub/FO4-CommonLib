#pragma once

// bhkPhysicsSystem — Bethesda's physics body group manager
//
// A bhkPhysicsSystem groups related physics bodies together (e.g., a door =
// hinge body + frame body + constraint). Bethesda uses this for lifecycle
// management: creating instances in the world, tracking body IDs, handling
// world transitions, and managing constraints between grouped bodies.
//
// Relationship hierarchy:
//   TESObjectREFR → NiAVObject → bhkNPCollisionObject → bhkPhysicsSystem
//   bhkPhysicsSystem → hknpPhysicsSystemData (serialized template)
//   bhkPhysicsSystem → instance (runtime bodies in a specific hknpWorld)
//
// The system has two layers:
//   1. Data (at +0x10): serialized template with body shapes, materials,
//      constraint descriptors. Loaded from .nif files.
//   2. Instance (at +0x18): runtime state with actual body IDs in the
//      current hknpWorld. Created by CreateInstance(), destroyed on
//      cell transition.
//
// For modding, you mainly use this to:
//   - Query which bodies belong to an object (GetBodyId, ContainsBodyId)
//   - Add/remove grouped bodies from the world (AddToWorld)
//   - Handle cell transitions (ChangeWorld recreates the instance)
//
// RE'd from bhkPhysicsSystem methods at 0x141e0c320..0x141e0c740
// and hknpPhysicsSystem__addToWorld at 0x141565770 (Fallout4VR.exe).
//
// Usage:
//   // Get the physics system from a collision object
//   auto* colObj = static_cast<RE::bhkNPCollisionObject*>(niObject->GetCollisionObject());
//   auto* physSystem = colObj->spSystem.get();
//
//   // Check if it's active in the current world
//   if (physSystem->HasInstanceInWorld(bhkWorld)) {
//       // Get body IDs
//       RE::hknpBodyId bodyId;
//       physSystem->GetBodyId(&bodyId, 0);  // first body in the system
//   }
//
//   // Query if a specific body belongs to this system
//   if (physSystem->ContainsBodyId(someBodyId)) {
//       // This body is part of this physics system
//   }

#include "RE/Bethesda/BSTArray.h"
#include "RE/Havok/hkArray.h"
#include "RE/Havok/hkMemoryAllocator.h"
#include "RE/Havok/hkMemoryRouter.h"
#include "RE/Havok/hkRefPtr.h"
#include "RE/Havok/hkSimdFloat.h"
#include "RE/Havok/hkStringPtr.h"
#include "RE/Havok/hknpBodyId.h"
#include "RE/Havok/hknpMaterial.h"
#include "RE/NetImmerse/NiObject.h"

namespace RE
{
	class bhkWorld;
	class hkTransformf;
	class hknpBSWorld;
	class hknpPhysicsSystem;
	class hknpWorld;
	class NiCloningProcess;
	struct hknpBodyCinfo;
	struct hknpMotionCinfo;
	struct hknpMotionProperties;

	/// Internal instance data created when a bhkPhysicsSystem is added to a world.
	/// Lives at bhkPhysicsSystem+0x18 when active.
	///
	/// This is a ref-counted object with body ID tracking: the first fields of a hknpPhysicsSystem,
	/// which bhkPhysicsSystem::GetInstance gives.
	struct hknpPhysicsSystemInstance
	{
	public:
		void*         vtable;            // 00 — vtable pointer
		std::uint32_t refCountAndFlags;  // 08 — ref count in lower 16 bits
		std::uint16_t pad0C;             // 0C
		std::uint16_t pad0E;             // 0E
		std::uint64_t pad10;             // 10

		/// Pointer to the hknpWorld this instance is active in.
		/// Compared with bhkWorld+0x60 to check if instance is in a specific world.
		hknpWorld* world;  // 18

		/// Array of body IDs in this system (uint32_t each).
		/// Indexed by body index within the system (0-based).
		/// 0x7FFFFFFF entries mean "invalid/not created".
		std::uint32_t* bodyIds;  // 20

		/// Number of bodies in this system.
		std::int32_t bodyCount;  // 28

		std::uint32_t pad2C;  // 2C
	};
	static_assert(sizeof(hknpPhysicsSystemInstance) == 0x30);

	/// Serialized constraint descriptor within hknpPhysicsSystemData.
	/// Stride: 0x18 bytes per constraint.
	struct hknpPhysicsSystemConstraintDesc
	{
	public:
		void*        constraintData;  // 00 — hkpConstraintData* (polymorphic, ref-counted)
		std::int32_t bodyIndexA;      // 08 — index into body array (NOT body ID)
		std::int32_t bodyIndexB;      // 0C — index into body array
		std::uint8_t flags;           // 10 — constraint flags (bit 0: activation mode)
		std::uint8_t pad11[7];        // 11
	};
	static_assert(sizeof(hknpPhysicsSystemConstraintDesc) == 0x18);

	/// Serialized physics system data (loaded from .nif).
	/// Lives at bhkPhysicsSystem+0x10.
	///
	/// Contains the template for body shapes, materials, and constraints.
	/// Used to create runtime instances via CreateInstance().
	///
	/// RETYPED: is a hkReferencedObject now, with AddReference and RemoveReference; vtable and pad08 are its.
	struct __declspec(novtable) hknpPhysicsSystemData :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hknpPhysicsSystemData };
		static constexpr auto VTABLE{ VTABLE::hknpPhysicsSystemData };

		/// Makes an empty one from Havok's heap, with the calling thread's hkMemoryRouter and one reference, which
		/// is the caller's (RemoveReference of hkReferencedObject gives it back).
		[[nodiscard]] static hknpPhysicsSystemData* Create()
		{
			using func_t = hknpPhysicsSystemData* (*)(void*);
			static REL::Relocation<func_t> func{ REL::RelocationID(265717, 2189410) };  // VR: tested
			void*                          memory = hkMemoryRouter::GetInstance().heap->BlockAlloc(0x78);
			return memory ? func(memory) : nullptr;
		}

		hkArray<hknpMaterial>         materials;         // 10 - RENAMED: was materialCinfos (void*), materialCount and materialCapacityAndFlags
		hkArray<hknpMotionProperties> motionProperties;  // 20
		hkArray<hknpMotionCinfo>      motionCinfos;      // 30
		hkArray<hknpBodyCinfo>        bodyCinfos;        // 40

		hkArray<hknpPhysicsSystemConstraintDesc> constraintCinfos;  // 50 - with body indices for IDs. RENAMED: was constraintDescs (a pointer), constraintCount and pad5C

		hkArray<hkRefPtr<const hkReferencedObject>> referencedObjects;  // 60
		hkStringPtr                                 name;               // 70

		/**
		 * Makes a_out a copy of a_in for a reference of another scale: shapes, masses, offsets and constraints. The name is the engine's; it
		 * is a function of its own file there, not of the class. Returns a_out.
		 */
		static hknpPhysicsSystemData* ScaleSystem(hknpPhysicsSystemData& a_out, const hknpPhysicsSystemData& a_in, const hkSimdFloat32& a_scale)
		{
			using func_t = decltype(&hknpPhysicsSystemData::ScaleSystem);
			static REL::Relocation<func_t> func{ REL::RelocationID(1350542, 2278059) };  // VR: checked
			return func(a_out, a_in, a_scale);
		}
	};
	static_assert(sizeof(hknpPhysicsSystemData) == 0x78);

	/// bhkPhysicsSystem — Bethesda wrapper that groups physics bodies and constraints.
	///
	/// Owned by bhkNPCollisionObject (via NiPointer at +0x20).
	/// Manages the lifecycle of grouped physics bodies within a cell's physics world.
	///
	/// Key lifecycle:
	///   1. Loaded from .nif → data pointer (at +0x10) populated
	///   2. Cell loads → CreateInstance() creates runtime bodies in hknpWorld
	///   3. Cell unloads → instance destroyed, bodies removed
	///   4. Cell transition → ChangeWorld() recreates instance in new world
	///
	/// RETYPED: is a NiObject now, so NiPointer holds it; vtable, refCountAndFlags, pad0C and pad0E are NiObject's.
	class __declspec(novtable) bhkPhysicsSystem :
		public NiObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::bhkPhysicsSystem };
		static constexpr auto VTABLE{ VTABLE::bhkPhysicsSystem };
		static constexpr auto Ni_RTTI{ Ni_RTTI::bhkPhysicsSystem };

		/// Serialized physics system data (shapes, materials, constraint descriptors).
		/// Loaded from the .nif file. Persists across cell transitions.
		hknpPhysicsSystemData* data;  // 10

		/// Runtime instance with live body IDs in the current hknpWorld.
		/// nullptr when not instantiated (between cell transitions).
		/// Created by CreateInstance(), destroyed by ChangeWorld/destructor.
		// RETYPED: was hknpPhysicsSystemInstance*, the same object's first fields.
		hknpPhysicsSystem* instance;  // 18

		/// Activation flag passed to hknpPhysicsSystem::addToWorld.
		/// Controls whether bodies start active or sleeping.
		std::uint8_t activationFlag;  // 20

		std::uint8_t pad21[7];  // 21

		F4_HEAP_REDEFINE_NEW(bhkPhysicsSystem);

		// =====================================================================
		// Methods
		// =====================================================================

		/// A system without an instance. It takes a reference on the data and has none on itself yet: put it in a
		/// NiPointer. Make it with new.
		explicit bhkPhysicsSystem(hknpPhysicsSystemData& a_data)
		{
			using func_t = bhkPhysicsSystem* (*)(bhkPhysicsSystem*, hknpPhysicsSystemData&);
			static REL::Relocation<func_t> func{ REL::RelocationID(1338184, 2278008) };  // VR: tested
			func(this, a_data);
		}

		/// The instance with its own type, or nullptr.
		[[nodiscard]] hknpPhysicsSystem* GetInstance() const { return instance; }

		/// Fill a clone: a_destination shares this system's data, or gets a scaled copy of it when the clone has another
		/// scale.
		void CopyMembers(bhkPhysicsSystem* a_destination, NiCloningProcess& a_cloning)
		{
			using func_t = decltype(&bhkPhysicsSystem::CopyMembers);
			static REL::Relocation<func_t> func{ REL::RelocationID(301764, 2278007) };  // VR: verified
			func(this, a_destination, a_cloning);
		}

		/// Make a system of its own from some of this one's bodies, by their indices. nullptr for no indices.
		[[nodiscard]] bhkPhysicsSystem* CreateUniqueSystem(const BSScrapArray<std::uint32_t>& a_bodyIndices)  // 28
		{
			using func_t = bhkPhysicsSystem* (*)(bhkPhysicsSystem*, const BSScrapArray<std::uint32_t>&);
			return CallVirtual<func_t>(0x28, a_bodyIndices);
		}

		/// Take some of the instance's bodies out of the simulation, with the constraints between them.
		bool RemoveSubSystemFromWorld(const hkArrayBase<hknpBodyId>& a_bodyIds)  // 29
		{
			using func_t = bool (*)(bhkPhysicsSystem*, const hkArrayBase<hknpBodyId>&);
			return CallVirtual<func_t>(0x29, a_bodyIds);
		}

		/// How many bodies the data describes. 0 without data.
		[[nodiscard]] std::uint32_t GetNumBodies() const
		{
			using func_t = std::uint32_t (*)(const bhkPhysicsSystem*);
			static REL::Relocation<func_t> func{ REL::RelocationID(312579, 2278026) };  // VR: tested
			return data ? func(this) : 0;
		}

		/// Take the instance's bodies out of the simulation. AddToWorld puts them back.
		/// @return False when there is no instance
		bool RemoveFromWorld()
		{
			using func_t = bool (*)(bhkPhysicsSystem*);
			static REL::Relocation<func_t> func{ REL::VariantID(1563419, 2278020, 0x1E0C5E0) };  // VR: tested
			return func(this);
		}

		/// Create a runtime instance of this physics system in the given world.
		/// Allocates bodies and constraints from the serialized data template.
		///
		/// @param a_world     The bhkWorld to create bodies in
		/// @param a_transform Initial world transform for the system
		/// @return True if instance was created successfully
		///
		/// Only works if: data != nullptr (have template) AND instance == nullptr (not already active).
		/// If instance already exists in a different world, calls ChangeWorld internally.
		bool CreateInstance(bhkWorld& a_world, hkTransformf& a_transform)
		{
			using func_t = bool (*)(bhkPhysicsSystem*, bhkWorld&, hkTransformf&);
			static REL::Relocation<func_t> func{ REL::RelocationID(1245299, 2278009) };  // VR: checked
			return func(this, a_world, a_transform);
		}

		/// Check if this system has an active instance in the given world.
		///
		/// @param a_world  The bhkWorld to check against
		/// @return True if instance exists and is in this world
		///
		/// Internally compares instance->world with bhkWorld+0x60 (the hknpWorld pointer).
		bool HasInstanceInWorld(bhkWorld& a_world)
		{
			using func_t = bool (*)(bhkPhysicsSystem*, bhkWorld&);
			static REL::Relocation<func_t> func{ REL::RelocationID(792872, 2278011) };  // VR: checked
			return func(this, a_world);
		}

		/// Get the hknpBodyId of a body in this system by index.
		///
		/// @param a_outBodyId  [out] Receives the body ID (0x7FFFFFFF if invalid)
		/// @param a_index      Body index within the system (0-based)
		/// @return a_outBodyId
		///
		/// The body index corresponds to the order bodies appear in the .nif data.
		/// For example, a door might have index 0 = door panel, index 1 = frame.
		hknpBodyId* GetBodyId(hknpBodyId* a_outBodyId, std::int32_t a_index)
		{
			using func_t = hknpBodyId* (*)(bhkPhysicsSystem*, hknpBodyId*, std::int32_t);
			static REL::Relocation<func_t> func{ REL::RelocationID(526734, 2278013) };  // VR: checked
			return func(this, a_outBodyId, a_index);
		}

		/// Check if a specific body ID belongs to this physics system.
		///
		/// @param a_bodyId  Body ID to search for
		/// @return True if the body is part of this system
		///
		/// Iterates the instance's body ID array (linear scan).
		/// Returns false if no instance exists.
		bool ContainsBodyId(hknpBodyId a_bodyId)
		{
			using func_t = bool (*)(bhkPhysicsSystem*, hknpBodyId);
			static REL::Relocation<func_t> func{ REL::RelocationID(260599, 2278014) };  // VR: checked
			return func(this, a_bodyId);
		}

		/// Add this system's bodies to the physics world simulation.
		/// Only works if an instance exists (CreateInstance was called).
		///
		/// Internally calls hknpPhysicsSystem::addToWorld which validates each
		/// body ID, checks if it's already active, and adds inactive bodies.
		///
		/// @return True if bodies were added
		bool AddToWorld()
		{
			using func_t = bool (*)(bhkPhysicsSystem*);
			static REL::Relocation<func_t> func{ REL::RelocationID(512878, 2278019) };  // VR: checked
			return func(this);
		}

		/// Transition this system to a different physics world.
		/// Removes bodies from the old world, destroys the old instance,
		/// and creates a new instance in the target world.
		///
		/// @param a_newWorld   Target bhkWorld
		/// @param a_transform Transform for the new instance
		/// @return True if world change succeeded
		bool ChangeWorld(bhkWorld& a_newWorld, hkTransformf& a_transform)
		{
			using func_t = bool (*)(bhkPhysicsSystem*, bhkWorld&, hkTransformf&);
			static REL::Relocation<func_t> func{ REL::RelocationID(153808, 2278021) };  // VR: checked
			return func(this, a_newWorld, a_transform);
		}

		/// Get the material creation info for a body at the given index.
		/// Returns a pointer into the data's material array (stride 0x50). There has to be data.
		///
		/// @param a_index  Material index
		/// @return Pointer to material cinfo data
		void* GetMaterialCinfo(std::int32_t a_index)
		{
			using func_t = void* (*)(bhkPhysicsSystem*, std::int32_t);
			static REL::Relocation<func_t> func{ REL::RelocationID(139822, 2278024) };  // VR: checked
			return func(this, a_index);
		}

		/**
		 * The world of its instance, or nullptr. The game has the same code as getWorld and accessWorld.
		 */
		[[nodiscard]] hknpWorld* GetWorld() const noexcept { return instance ? reinterpret_cast<hknpPhysicsSystemInstance*>(instance)->world : nullptr; }

		/**
		 * The bhkWorld of its instance's world (the hknpBSWorld's own pointer at 0x6D0), or nullptr.
		 */
		[[nodiscard]] bhkWorld* GetBhkWorld() const
		{
			using func_t = decltype(&bhkPhysicsSystem::GetBhkWorld);
			static REL::Relocation<func_t> func{ REL::RelocationID(779111, 2278018) };  // VR: tested
			return func(this);
		}

		[[nodiscard]] bool IsSameInstance(const hknpPhysicsSystem* a_instance) const noexcept { return instance == a_instance; }

		/**
		 * The body template a_index of the data. There has to be data.
		 */
		[[nodiscard]] hknpBodyCinfo* GetBodyCinfo(std::uint32_t a_index)
		{
			using func_t = decltype(&bhkPhysicsSystem::GetBodyCinfo);
			static REL::Relocation<func_t> func{ REL::RelocationID(1549476, 2278022) };  // VR: tested
			return func(this, a_index);
		}

		/**
		 * The motion template a_index of the data. There has to be data.
		 */
		[[nodiscard]] hknpMotionCinfo* GetMotionCinfo(std::uint32_t a_index)
		{
			using func_t = decltype(&bhkPhysicsSystem::GetMotionCinfo);
			static REL::Relocation<func_t> func{ REL::RelocationID(844641, 2278023) };  // VR: tested
			return func(this, a_index);
		}

		/**
		 * The constraint template a_index of the data. There has to be data.
		 */
		[[nodiscard]] hknpPhysicsSystemConstraintDesc* GetConstraintCinfo(std::uint32_t a_index)
		{
			using func_t = decltype(&bhkPhysicsSystem::GetConstraintCinfo);
			static REL::Relocation<func_t> func{ REL::RelocationID(1017277, 2278025) };  // VR: tested
			return func(this, a_index);
		}

		[[nodiscard]] std::uint32_t GetNumConstraintCinfo() const noexcept { return data ? static_cast<std::uint32_t>(data->constraintCinfos.size()) : 0; }

		[[nodiscard]] std::uint32_t GetNumMotionCinfo() const noexcept { return data ? static_cast<std::uint32_t>(data->motionCinfos.size()) : 0; }

	private:
		/// The class's own virtual functions come after NiObject's, which has two more on VR.
		template <class F, class... Args>
		decltype(auto) CallVirtual(std::size_t a_flatIndex, Args&&... a_args)
		{
			const auto* table = *reinterpret_cast<const std::uintptr_t* const*>(this);
			return reinterpret_cast<F>(table[REL::Module::IsVR() ? a_flatIndex + 2 : a_flatIndex])(this, std::forward<Args>(a_args)...);
		}
	};
	static_assert(sizeof(bhkPhysicsSystem) == 0x28);

	/**
	 * A bhkPhysicsSystem of the engine's. It adds no fields to bhkPhysicsSystem.
	 */
	class __declspec(novtable) bhkRagdollSystem :
		public bhkPhysicsSystem  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::bhkRagdollSystem };
		static constexpr auto VTABLE{ VTABLE::bhkRagdollSystem };
		static constexpr auto Ni_RTTI{ Ni_RTTI::bhkRagdollSystem };
	};
	static_assert(sizeof(bhkRagdollSystem) == 0x28);
}
