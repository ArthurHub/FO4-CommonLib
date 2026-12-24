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
		virtual void Unk_04();  // 04
		virtual void Unk_05();  // 05 - hknpCharacterRigidBody::checkSupport
		virtual void Unk_06();  // 06
		virtual void Unk_07();  // 07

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
