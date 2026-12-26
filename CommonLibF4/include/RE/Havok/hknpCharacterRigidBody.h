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
	struct hknpEvent;
	struct hknpEventHandlerInput;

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

		/**
		 * Something the character's body touches.
		 */
		struct ContactPointInfo
		{
		public:
			// members
			hkVector4f    position;             // 00
			hkVector4f    normal;               // 10 - w is the distance
			hknpBodyId    bodyId;               // 20 - of what it touches
			std::uint32_t unk24[3];             // 24
			bool          isAddedAsConstraint;  // 30 - not from the body's own contact: the vertical one for a steep slope
			std::uint8_t  unk31[0xF];           // 31
		};
		static_assert(sizeof(ContactPointInfo) == 0x40);

		// add
		virtual void OnManifoldProcessedEvent(const hknpEventHandlerInput& a_input, const hknpEvent& a_event);  // 04 - on the narrow phase's threads: gathers contacts; the listener may refuse one, and a slope steeper than allowed gets a second, vertical contact
		virtual void CheckSupport();                                                                            // 05 - PDB: hknpCharacterRigidBody::checkSupport(hkStepInfo&,hknpCharacterSurfaceInfo&)
		virtual void FindSupportingContacts();                                                                  // 06 - PDB: hknpBSCharacterRigidBody::findSupportingContacts(hkStepInfo&,hkArray<int,hkContainerHeapAllocator>&)
		virtual void GetGround();                                                                               // 07 - PDB: hknpBSCharacterRigidBody::getGround(hkArray<int,hkContainerHeapAllocator>&,hknpCharacterSurfaceInfo&)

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
		hkArray<ContactPointInfo>                contacts;                          // 68 - of this step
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
		hkArray<ContactPointInfo> unk80;                // 80 - a second list, used with contacts to find the ground
		hkArray<ContactPointInfo> dynamicBodyContacts;  // 90 - bhkCharRigidBodyController::AddDynamicBodyContact
		std::uint64_t             unkA0;                // A0
		bool                      isSubscribed;         // A8 - to the world's signals
		std::uint8_t              padA9[7];             // A9
		void*                     deferredCommands;     // B0 - the thread's, of bhkCharRigidBodyManager, during its update
		std::uint64_t             unkB8;                // B8
	};
	static_assert(sizeof(hknpBSCharacterRigidBody) == 0xC0);
}
