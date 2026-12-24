#pragma once

#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's. Its fields are not mapped.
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
		std::uint8_t unk10[0x70];  // 10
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
