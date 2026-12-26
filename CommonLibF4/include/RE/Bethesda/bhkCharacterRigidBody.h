#pragma once

#include "RE/Havok/hkRefPtr.h"
#include "RE/NetImmerse/NiObject.h"

namespace RE
{
	class hknpBSCharacterRigidBody;

	/**
	 * The game's side of a hknpBSCharacterRigidBody, in place in a bhkCharRigidBodyController.
	 */
	class __declspec(novtable) bhkCharacterRigidBody :
		public NiObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::bhkCharacterRigidBody };
		static constexpr auto VTABLE{ VTABLE::bhkCharacterRigidBody };
		static constexpr auto Ni_RTTI{ Ni_RTTI::bhkCharacterRigidBody };

		// members
		hkRefPtr<hknpBSCharacterRigidBody> rigidBody;  // 10
	};
	static_assert(sizeof(bhkCharacterRigidBody) == 0x18);
}
