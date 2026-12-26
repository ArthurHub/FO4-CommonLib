#pragma once

#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	class hknpCharacterRigidBody;
	class hknpSolverData;

	/**
	 * A hkReferencedObject of the engine's. It adds no fields to hkReferencedObject.
	 */
	class __declspec(novtable) hknpCharacterRigidBodyListener :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hknpCharacterRigidBodyListener };
		static constexpr auto VTABLE{ VTABLE::hknpCharacterRigidBodyListener };

		// add
		virtual bool ContactPointCallback(hknpCharacterRigidBody* a_body, void* a_contact);                        // 04 - a hknpCharacterRigidBody::ContactPointInfo: false drops the contact, for the solver too
		virtual void AddContacts(hknpCharacterRigidBody* a_body, hknpSolverData* a_solverData, void* a_contacts);  // 05 - after the collide, into a hkArray<hknpCharacterRigidBody::ContactPointInfo>*: contacts of the listener's own for the solver, each of them asked about in 04; hknpCharacterRigidBody's, the game's hknpBSCharacterRigidBody has its own way
		virtual void OnPostSolve(hknpCharacterRigidBody* a_body);                                                  // 06 - after each step's solve
	};
	static_assert(sizeof(hknpCharacterRigidBodyListener) == 0x10);
}
