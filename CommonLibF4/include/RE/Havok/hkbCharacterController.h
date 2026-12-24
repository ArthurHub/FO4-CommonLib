#pragma once

#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's. It adds no fields to hkReferencedObject.
	 */
	class __declspec(novtable) hkbCharacterController :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbCharacterController };
		static constexpr auto VTABLE{ VTABLE::hkbCharacterController };

		// add
		virtual void Unk_04();  // 04 - hkbCharacterController::applyVelocityModifiers
		virtual void Unk_05();  // 05
		virtual void Unk_06();  // 06
		virtual void Unk_07();  // 07
		virtual void Unk_08();  // 08
		virtual void Unk_09();  // 09
		virtual void Unk_0A();  // 0A
		virtual void Unk_0B();  // 0B
	};
	static_assert(sizeof(hkbCharacterController) == 0x10);

	/**
	 * A hkbCharacterController of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hkbnpCharacterController :
		public hkbCharacterController  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbnpCharacterController };
		static constexpr auto VTABLE{ VTABLE::hkbnpCharacterController };

		// add
		virtual void Unk_0C();  // 0C
		virtual void Unk_0D();  // 0D

		// members
		std::uint8_t unk10[0x40];  // 10
	};
	static_assert(sizeof(hkbnpCharacterController) == 0x50);

	/**
	 * A hkbnpCharacterController of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hkbnpCharacterProxyController :
		public hkbnpCharacterController  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbnpCharacterProxyController };
		static constexpr auto VTABLE{ VTABLE::hkbnpCharacterProxyController };

		// members
		std::uint8_t unk50[0x10];  // 50
	};
	static_assert(sizeof(hkbnpCharacterProxyController) == 0x60);

	/**
	 * A hkbnpCharacterController of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hkbnpCharacterRigidBodyController :
		public hkbnpCharacterController  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbnpCharacterRigidBodyController };
		static constexpr auto VTABLE{ VTABLE::hkbnpCharacterRigidBodyController };

		// members
		std::uint8_t unk50[0x10];  // 50
	};
	static_assert(sizeof(hkbnpCharacterRigidBodyController) == 0x60);
}
