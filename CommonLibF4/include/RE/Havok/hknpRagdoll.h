#pragma once

#include "RE/Bethesda/bhkPhysicsSystem.h"
#include "RE/Havok/hkArray.h"
#include "RE/Havok/hkMatrix3.h"
#include "RE/Havok/hkMemoryRouter.h"
#include "RE/Havok/hkRefPtr.h"
#include "RE/Havok/hkReferencedObject.h"
#include "RE/Havok/hkbRagdollControlData.h"
#include "RE/Havok/hknpPhysicsSystem.h"
#include "RE/Havok/hknpWorld.h"

namespace RE
{
	class hkaSkeleton;
	class hknpWorld;
	class hkTransformf;

	/**
	 * A ragdoll's template: the physics system's bodies and constraints, its skeleton, and the body of each bone.
	 * Offsets from Havok's reflection data in the four exes.
	 */
	struct __declspec(novtable) hknpRagdollData :
		public hknpPhysicsSystemData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hknpRagdollData };
		static constexpr auto VTABLE{ VTABLE::hknpRagdollData };

		// members
		hkRefPtr<const hkaSkeleton> skeleton;       // 78
		hkArray<std::int32_t>       boneToBodyMap;  // 80 - an index of the system's bodies, -1 for a bone without one
	};
	static_assert(sizeof(hknpRagdollData) == 0x90);

	/**
	 * A ragdoll in a world: the physics system's bodies and constraints (constraint i joins body i + 1 to its parent),
	 * with the skeleton and the body of each bone. hkbnpRagdollInterface::ragdoll holds a character's.
	 */
	class __declspec(novtable) hknpRagdoll :
		public hknpPhysicsSystem  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hknpRagdoll };
		static constexpr auto VTABLE{ VTABLE::hknpRagdoll };

		/**
		 * Makes one from a_data's bodies and constraints in a_world, placed by a_transform, from Havok's heap, with one
		 * reference, the caller's. a_additionFlags and a_flags are those of hknpWorld::AddBodies and hknpPhysicsSystem.
		 */
		[[nodiscard]] static hknpRagdoll* Create(const hknpRagdollData* a_data, hknpWorld* a_world, const hkTransformf& a_transform, hknpWorld::AdditionMode a_additionMode = hknpWorld::AdditionMode::kAddBodyNow, std::uint8_t a_additionFlags = 0, Flags a_flags = Flags::kDefaultFlags)
		{
			void* memory = hkMemoryRouter::GetInstance().heap->BlockAlloc(0x58);
			return memory ? static_cast<hknpRagdoll*>(memory)->ctor(a_data, a_world, a_transform, a_additionMode, a_additionFlags, a_flags) : nullptr;
		}

		/**
		 * Where a bone is in the world: its body's transform. A bone without a body follows its parent by its reference pose.
		 */
		void GetWorldFromBoneTransform(std::int32_t a_bone, hkQsTransformf& a_transform) const
		{
			using func_t = decltype(&hknpRagdoll::GetWorldFromBoneTransform);
			static REL::Relocation<func_t> func{ REL::RelocationID(556027, 2261469) };  // VR: tested
			return func(this, a_bone, a_transform);
		}

		/**
		 * The world transforms of all the skeleton's bones, in Havok's units; a bone without a body follows its parent.
		 */
		void GetPoseWorldSpace(hkQsTransformf* a_pose) const
		{
			using func_t = decltype(&hknpRagdoll::GetPoseWorldSpace);
			static REL::Relocation<func_t> func{ REL::RelocationID(986685, 2261463) };  // VR: tested
			return func(this, a_pose);
		}

		// members
		hkRefPtr<const hkaSkeleton> skeleton;       // 40 - the data's
		hkArray<std::int32_t>       boneToBodyMap;  // 48 - a copy of the data's

	private:
		hknpRagdoll* ctor(const hknpRagdollData* a_data, hknpWorld* a_world, const hkTransformf& a_transform, hknpWorld::AdditionMode a_additionMode, std::uint8_t a_additionFlags, Flags a_flags)
		{
			using func_t = decltype(&hknpRagdoll::ctor);
			static REL::Relocation<func_t> func{ REL::RelocationID(921077, 2261461) };  // VR: tested
			return func(this, a_data, a_world, a_transform, a_additionMode, a_additionFlags, a_flags);
		}
	};
	static_assert(sizeof(hknpRagdoll) == 0x58);

	/**
	 * Drives a ragdoll's bodies toward a pose: the base of the motor and keyframe-hierarchy controllers.
	 */
	class __declspec(novtable) hknpRagdollController :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hknpRagdollController };
		static constexpr auto VTABLE{ VTABLE::hknpRagdollController };

		// add
		virtual void DriveToPose();  // 04 - pose: the motor controller gives the constraints' motors their targets, the key frame one gives the bodies velocities

		// members
		hkRefPtr<hknpRagdoll>   ragdoll;      // 10
		float                   weight;       // 18 - 0 turns the drive off
		std::uint32_t           pad1C;        // 1C
		hkArray<hkQsTransformf> pose;         // 20 - the target: by bone, in its parent's space
		hkArray<float>          boneWeights;  // 30 - by bone, 1 from the constructor
	};
	static_assert(sizeof(hknpRagdollController) == 0x40);

	/**
	 * Drives a ragdoll through its constraints' motors: the one hkbnpRagdollPoweredConstraintController makes.
	 */
	class __declspec(novtable) hknpRagdollMotorController :
		public hknpRagdollController  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hknpRagdollMotorController };
		static constexpr auto VTABLE{ VTABLE::hknpRagdollMotorController };

		/**
		 * Gives the motors of the ragdoll's limited-hinge and ragdoll constraints their targets in the world (the
		 * constraint of each bone with a body). Does nothing when unk18 isn't above 0 and unk40 is off. Returns how many
		 * constraints it did.
		 */
		std::int32_t UpdateMotors()
		{
			using func_t = decltype(&hknpRagdollMotorController::UpdateMotors);
			static REL::Relocation<func_t> func{ REL::RelocationID(1327219, 2266071) };  // VR: tested
			return func(this);
		}

		// members
		bool motorsEnabled;  // 40 - true from the constructor, and while weight is above 0
	};
	static_assert(sizeof(hknpRagdollMotorController) == 0x48);

	/**
	 * A hknpRagdollController of the engine's.
	 */
	class __declspec(novtable) hknpRagdollKeyFrameHierarchyController :
		public hknpRagdollController  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hknpRagdollKeyFrameHierarchyController };
		static constexpr auto VTABLE{ VTABLE::hknpRagdollKeyFrameHierarchyController };

		/**
		 * The ragdoll to move, as Havok's key frame utility takes it.
		 */
		struct RagdollControl
		{
		public:
			// members
			hknpRagdoll*        ragdoll;             // 00
			hknpWorld*          world;               // 08
			float               deltaTime;           // 10 - of the step the velocities are for: nothing is driven at 0
			std::uint32_t       pad14;               // 14
			const std::int32_t* controlDataIndices;  // 18 - by bone, nullptr: controlData[0] for all
			const float*        boneWeights;         // 20
		};
		static_assert(sizeof(RagdollControl) == 0x28);

		// members
		hkArray<hkbKeyFrameControlData> controlData;         // 40
		RagdollControl                  control;             // 50
		std::uint64_t                   pad78;               // 78
		hkQsTransformf                  worldFromRoot;       // 80
		const hkQsTransformf*           localPose;           // B0 - pose's
		void*                           workElements;        // B8 - C0's
		hkArray<hkVector4f>             workSpace;           // C0 - 0x40 bytes for each bone, of the last step; its size counts the bones
		hkArray<std::int32_t>           controlDataIndices;  // D0 - by bone
	};
	static_assert(sizeof(hknpRagdollKeyFrameHierarchyController) == 0xE0);

	/**
	 * Changes to a ragdoll's data.
	 */
	namespace hknpRagdollUtils
	{
		/**
		 * Raises a bone's inertia to a_factor of that of the bones that hang on it, which makes a chain easier for the solver. On
		 * the data, before the ragdoll is made: the engine does it in CreateRagdollInterface.
		 */
		inline void OptimizeInertias(hknpPhysicsSystemData* a_data, float a_factor)
		{
			using func_t = decltype(&OptimizeInertias);
			static REL::Relocation<func_t> func{ REL::RelocationID(1432050, 2263286) };  // VR: checked
			return func(a_data, a_factor);
		}
	}
}
