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

		/**
		 * Sets the velocity, and the acceleration it means over a_deltaTime for what the body pushes. It takes the write lock;
		 * during a step the change waits for the character's own update.
		 */
		void SetLinearVelocity(const hkVector4f& a_velocity, float a_deltaTime)
		{
			using func_t = decltype(&bhkCharacterRigidBody::SetLinearVelocity);
			static REL::Relocation<func_t> func{ REL::RelocationID(660783, 2281011) };  // VR: checked
			return func(this, a_velocity, a_deltaTime);
		}

		// members
		hkRefPtr<hknpBSCharacterRigidBody> rigidBody;  // 10
	};
	static_assert(sizeof(bhkCharacterRigidBody) == 0x18);
}
