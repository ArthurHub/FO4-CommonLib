#pragma once

#include "RE/Havok/hkArray.h"
#include "RE/Havok/hkBaseTypes.h"
#include "RE/Havok/hkBitField.h"
#include "RE/Havok/hkMultiThreadCheck.h"
#include "RE/Havok/hkRefPtr.h"
#include "RE/Havok/hkReferencedObject.h"
#include "RE/Havok/hkbRagdollDriver.h"
#include "RE/Havok/hknpBodyId.h"
#include "RE/Havok/hknpRagdoll.h"

namespace RE
{
	class hkbCharacterController;
	class hkbCharacterSetup;
	class hkBlockStreamAllocator;
	class hkbnpPhysicsInterface;
	class hkCriticalSection;
	class hknpWorld;
	class hkRootLevelContainer;
	class hkTaskQueue;
	class hkThreadPool;
	struct hkbCharacterControllerSetup;
	struct hkbConstraintInstanceSetup;
	struct hkbConstraintSetup;

	/**
	 * Ray casts for Havok Animation: the second base of hkbPhysicsInterface, at 0x10.
	 */
	class __declspec(novtable) hkaRaycastInterface
	{
	public:
		static constexpr auto RTTI{ RTTI::hkaRaycastInterface };
		static constexpr auto VTABLE{ VTABLE::hkaRaycastInterface };

		virtual ~hkaRaycastInterface();  // 00

		// add
		virtual hkBool CastRay(hkVector4f& a_from, hkVector4f& a_to, float& a_hitFraction, hkVector4f& a_normal);                              // 02
		virtual hkBool CastRay(hkVector4f& a_from, hkVector4f& a_to, std::uint32_t a_filterInfo, float& a_hitFraction, hkVector4f& a_normal);  // 01
	};
	static_assert(sizeof(hkaRaycastInterface) == 0x8);

	class __declspec(novtable) hkbSpatialQueryInterface :
		public hkaRaycastInterface  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbSpatialQueryInterface };
		static constexpr auto VTABLE{ VTABLE::hkbSpatialQueryInterface };

		// add
		virtual void GetBodiesInSphere(const hkVector4f& a_center, float a_radius, std::uint32_t a_filterInfo, hkArray<hkReferencedObject*>& a_bodies);  // 03 - handles of the bodies that a ball touches, without those whose material is a trigger's
		virtual void Lock();                                                                                                                             // 04 - for the queries: hkbnpPhysicsInterface's critical section
		virtual void Unlock();                                                                                                                           // 05
	};
	static_assert(sizeof(hkbSpatialQueryInterface) == 0x8);

	/**
	 * Havok Behavior's view of a physics world: makes ragdoll interfaces and controllers, and moves bodies.
	 * The engine's is an hkbnpPhysicsInterface (bhkWorld::behaviorInterface). A virtual added here must not share its name
	 * and parameters with one of hkbSpatialQueryInterface's: it would override that one and take no slot of its own.
	 */
	class __declspec(novtable) hkbPhysicsInterface :
		public hkReferencedObject,       // 00
		public hkbSpatialQueryInterface  // 10
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbPhysicsInterface };
		static constexpr auto VTABLE{ VTABLE::hkbPhysicsInterface };

		// add
		virtual hkbRagdollInterface*    CreateRagdollInterface(hkbCharacterSetup* a_setup, hkRootLevelContainer& a_container);                            // 04
		virtual hkbCharacterController* CreateCharacterController(hkbCharacterControllerSetup& a_setup, void* a_instanceSetup);                           // 05 - a proxy or a rigid body one, as a_setup's cinfo says; a capsule where a_setup names no shape
		virtual hkbRagdollController*   CreateRagdollController(hkbRagdollControllerSetup& a_setup, hkbRagdollControllerInstanceSetup& a_instanceSetup);  // 06
		virtual hkBool                  IsRigidBodyAddedToWorld(hkReferencedObject* a_body);                                                              // 07 - it is in the broadphase
		virtual hkBool                  IsCollisionEnabled(std::uint32_t a_filterInfoA, std::uint32_t a_filterInfoB);                                     // 08
		virtual void                    GetGravity(hkVector4f& a_gravity);                                                                                // 09
		virtual void                    Step(float a_deltaTime);                                                                                          // 0A
		virtual void                    EndFrame();                                                                                                       // 0B
		virtual void                    GetRigidBodyCenterOfMassImpl(hkReferencedObject* a_body, hkVector4f& a_centerOfMass);                             // 0C
		virtual void                    SetRigidBodyTransformImpl(hkReferencedObject* a_body, const hkQsTransformf& a_transform);                         // 0D
		virtual void                    GetRigidBodyTransformImpl(hkReferencedObject* a_body, hkQsTransformf& a_transform);                               // 0E
		virtual void                    GetRigidBodyFutureTransformImpl(hkReferencedObject* a_body, float a_time, hkQsTransformf& a_transform);           // 0F
		virtual void                    GetRigidBodyLocalFrameImpl(hkReferencedObject* a_body);                                                           // 10
		virtual void                    SetRigidBodyLinearVelocityImpl(hkReferencedObject* a_body, const hkVector4f& a_velocity);                         // 11
		virtual void                    GetRigidBodyLinearVelocityImpl(hkReferencedObject* a_body, hkVector4f& a_velocity);                               // 12
		virtual void                    SetRigidBodyAngularVelocityImpl(hkReferencedObject* a_body, const hkVector4f& a_velocity);                        // 13
		virtual void                    GetRigidBodyAngularVelocityImpl(hkReferencedObject* a_body, hkVector4f& a_velocity);                              // 14
		virtual void                    GetRigidBodyTypeImpl(hkReferencedObject* a_body);                                                                 // 15
		virtual void                    SetRigidBodyTypeImpl(hkReferencedObject* a_body, std::int32_t a_type, hkbRagdollInterface* a_ragdoll);            // 16
		virtual std::uint32_t           GetRigidBodyCollisionFilterInfoImpl(hkReferencedObject* a_body);                                                  // 17
		virtual void                    SetRigidBodyCollisionFilterInfoImpl(hkReferencedObject* a_body, std::uint32_t a_filterInfo);                      // 18
		virtual void                    DisableRigidBodyCollisionImpl(hkReferencedObject* a_bodyA, hkReferencedObject* a_bodyB, std::int32_t a_disable);  // 19
		virtual std::uint64_t*          GetRigidBodyPropertyImpl(std::uint64_t* a_value, hkReferencedObject* a_body, std::uint16_t a_key);                // 1A - fills a_value and returns it, 0 without the property: hkbnpPhysicsInterface has 1403 (the mass) and 1404
		virtual void                    SetRigidBodyPropertyImpl(hkReferencedObject* a_body, std::uint16_t a_key, const void* a_value);                   // 1B
		virtual void                    CreateConstraintImpl(hkbConstraintSetup& a_setup, hkbConstraintInstanceSetup& a_instanceSetup);                   // 1C
		virtual void                    RemoveConstraintImpl(hkReferencedObject* a_constraint);                                                           // 1D
	};
	static_assert(sizeof(hkbPhysicsInterface) == 0x18);

	/**
	 * Havok Behavior's interface to an hknpWorld: bhkWorld::behaviorInterface.
	 */
	class __declspec(novtable) hkbnpPhysicsInterface :
		public hkbPhysicsInterface  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbnpPhysicsInterface };
		static constexpr auto VTABLE{ VTABLE::hkbnpPhysicsInterface };

		// add
		virtual void AddEntity(hkReferencedObject* a_entity);      // 1E
		virtual void RemoveEntity(hkReferencedObject* a_entity);   // 1F
		virtual void DestroyEntity(hkReferencedObject* a_entity);  // 20

		// members
		hkRefPtr<hknpWorld>          world;                        // 18
		hkTaskQueue*                 taskQueue;                    // 20 - counted by hand. RETYPED: this one, the next two and criticalSection were void*
		hkThreadPool*                threadPool;                   // 28 - counted by hand
		hkBlockStreamAllocator*      stepLocalAllocator;           // 30
		hkMultiThreadCheck           multiThreadCheck;             // 38
		std::uint32_t                pad44;                        // 44
		hkCriticalSection*           criticalSection;              // 48
		hkArray<hkReferencedObject*> newRbHandles;                 // 50 - made since EndFrame, which lets go of them. RETYPED: this one and the next three were hkArray<std::byte>
		hkArray<hkReferencedObject*> newConstraintHandles;         // 60 - made since EndFrame, which lets go of them
		hkArray<hkReferencedObject*> referencedRbHandles;          // 70
		hkArray<hkReferencedObject*> referencedConstraintHandles;  // 80
		hkArray<void*>               referencedBodiesLocalFrames;  // 90
	};
	static_assert(sizeof(hkbnpPhysicsInterface) == 0xA0);

	/**
	 * A character's ragdoll in an hknpWorld: hkbCharacter::ragdollInterface and hkbRagdollDriver::ragdollInterface.
	 */
	class __declspec(novtable) hkbnpRagdollInterface :
		public hkbRagdollInterface  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbnpRagdollInterface };
		static constexpr auto VTABLE{ VTABLE::hkbnpRagdollInterface };

		/**
		 * Marks the bone of a_body disabled (or enabled again), for UpdateConstraints, which leaves the constraints of a
		 * disabled bone as they are. Does nothing for a body that isn't one of the ragdoll's bones.
		 */
		void SetRigidBodyDisabled(hknpBodyId a_body, bool a_disabled)
		{
			using func_t = decltype(&hkbnpRagdollInterface::SetRigidBodyDisabled);
			static REL::Relocation<func_t> func{ REL::RelocationID(742339, 2258496) };  // VR: tested
			return func(this, a_body, a_disabled);
		}

		/**
		 * The mass a bone's body has in its file, 0 for a body that isn't the ragdoll's.
		 */
		[[nodiscard]] float GetOriginalMassOfBody(hknpBodyId a_bodyId) const
		{
			using func_t = decltype(&hkbnpRagdollInterface::GetOriginalMassOfBody);
			static REL::Relocation<func_t> func{ REL::RelocationID(1550916, 2258503) };  // VR: checked
			return func(this, a_bodyId);
		}

		/**
		 * What SetRigidBodyDisabled set for the bone.
		 */
		[[nodiscard]] bool IsRigidBodyDisabled(hknpBodyId a_bodyId) const
		{
			using func_t = decltype(&hkbnpRagdollInterface::IsRigidBodyDisabled);
			static REL::Relocation<func_t> func{ REL::RelocationID(1432816, 2258497) };  // VR: checked
			return func(this, a_bodyId);
		}

		// members
		hkRefPtr<hkbnpPhysicsInterface> physicsInterface;  // 10 - the constructor's
		hkRefPtr<hknpRagdoll>           ragdoll;           // 18 - made by the constructor from the ragdoll data
		hkArray<void*>                  scaledObjects;     // 20
		hkArray<void*>                  rigidBodyHandles;  // 30
		hkBitField                      disabledBones;     // 40 - a bit per bone of the ragdoll's skeleton: SetRigidBodyDisabled
		hkBool                          addedToWorld;      // 58
	};
	static_assert(sizeof(hkbnpRagdollInterface) == 0x60);
	static_assert(offsetof(hkbnpRagdollInterface, ragdoll) == 0x18);

	/**
	 * The ragdoll driver's powered controller (hkbRagdollDriver::ragdollPoweredController): moves the ragdoll through
	 * its constraints' motors, with its motor controller.
	 */
	class __declspec(novtable) hkbnpRagdollPoweredConstraintController :
		public hkbRagdollController  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbnpRagdollPoweredConstraintController };
		static constexpr auto VTABLE{ VTABLE::hkbnpRagdollPoweredConstraintController };

		/**
		 * Gives the motors of the ragdoll's constraints their strength for this step: a_controlData's maxForce, tau, damping and
		 * recovery velocities by a_boneToData (an index of a_controlData per bone); a_boneWeights scale maxForce.
		 */
		void UpdateJointMotors(hkbPoweredRagdollControlData* a_controlData, std::int32_t* a_boneToData, float* a_boneWeights)
		{
			using func_t = decltype(&hkbnpRagdollPoweredConstraintController::UpdateJointMotors);
			static REL::Relocation<func_t> func{ REL::RelocationID(372677, 2263272) };  // VR: tested
			return func(this, a_controlData, a_boneToData, a_boneWeights);
		}

		// members
		hknpRagdollMotorController* motorController;  // 10 - made by the constructor for the interface's ragdoll
	};
	static_assert(sizeof(hkbnpRagdollPoweredConstraintController) == 0x18);

	/**
	 * A hkbPhysicsInterface of the engine's. It adds no fields to hkbPhysicsInterface.
	 */
	class __declspec(novtable) hkbNullPhysicsInterface :
		public hkbPhysicsInterface  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbNullPhysicsInterface };
		static constexpr auto VTABLE{ VTABLE::hkbNullPhysicsInterface };
	};
	static_assert(sizeof(hkbNullPhysicsInterface) == 0x18);
}
