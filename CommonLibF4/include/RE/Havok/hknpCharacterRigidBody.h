#pragma once

#include "RE/Havok/hkArray.h"
#include "RE/Havok/hkRefPtr.h"
#include "RE/Havok/hkReferencedObject.h"
#include "RE/Havok/hkVector4.h"
#include "RE/Havok/hknpBodyId.h"
#include "RE/Havok/hknpCharacterRigidBodyListener.h"

namespace RE
{
	class hknpShape;
	class hknpWorld;

	/**
	 * Havok's character with a rigid body: a dynamic body that keeps upright, of a bhkCharRigidBodyController. Its body has a
	 * material of its own, made from the cinfo's friction.
	 */
	class __declspec(novtable) hknpCharacterRigidBody :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hknpCharacterRigidBody };
		static constexpr auto VTABLE{ VTABLE::hknpCharacterRigidBody };

		// add
		virtual void Unk_04();                  // 04
		virtual void CheckSupport();            // 05 - PDB: hknpCharacterRigidBody::checkSupport(hkStepInfo&,hknpCharacterSurfaceInfo&)
		virtual void FindSupportingContacts();  // 06 - PDB: hknpBSCharacterRigidBody::findSupportingContacts(hkStepInfo&,hkArray<int,hkContainerHeapAllocator>&)
		virtual void GetGround();               // 07 - PDB: hknpBSCharacterRigidBody::getGround(hkArray<int,hkContainerHeapAllocator>&,hknpCharacterSurfaceInfo&)

		// members
		hknpBodyId                               bodyId;                            // 10
		std::uint32_t                            pad14;                             // 14
		const hknpShape*                         shape;                             // 18
		hknpWorld*                               world;                             // 20
		hkRefPtr<hknpCharacterRigidBodyListener> listener;                          // 28
		hkVector4f                               up;                                // 30
		float                                    maxSlopeCosine;                    // 40 - of the cinfo's maxSlope
		float                                    maxSpeedForSimplexSolver;          // 44
		float                                    supportDistance;                   // 48
		float                                    hardSupportDistance;               // 4C
		hkVector4f                               linearAccelerationToMassModifier;  // 50 - zero from the constructor
		float                                    maxForce;                          // 60
		std::uint32_t                            pad64;                             // 64
		hkArray<std::byte>                       unk68;                             // 68 - element type unproven
		std::uint64_t                            pad78;                             // 78
	};
	static_assert(sizeof(hknpCharacterRigidBody) == 0x80);

	/**
	 * A hknpCharacterRigidBody of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hknpBSCharacterRigidBody :
		public hknpCharacterRigidBody  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hknpBSCharacterRigidBody };
		static constexpr auto VTABLE{ VTABLE::hknpBSCharacterRigidBody };

		// members
		std::uint8_t unk80[0x40];  // 80
	};
	static_assert(sizeof(hknpBSCharacterRigidBody) == 0xC0);
}
