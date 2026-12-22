#pragma once

#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hknpFirstPersonGun :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hknpFirstPersonGun };
		static constexpr auto VTABLE{ VTABLE::hknpFirstPersonGun };

		// add
		virtual void Unk_04();  // 04
		virtual void Unk_05();  // 05
		virtual void Unk_06();  // 06
		virtual void Unk_07();  // 07
		virtual void Unk_08();  // 08
		virtual void Unk_09();  // 09

		// members
		std::uint8_t unk10[0x30];  // 10
	};
	static_assert(sizeof(hknpFirstPersonGun) == 0x40);

	/**
	 * A hknpFirstPersonGun of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hknpProjectileGun :
		public hknpFirstPersonGun  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hknpProjectileGun };
		static constexpr auto VTABLE{ VTABLE::hknpProjectileGun };

		// add
		virtual void Unk_0A();  // 0A
		virtual void Unk_0B();  // 0B - hknpProjectileGun::onUpdate
		virtual void Unk_0C();  // 0C - hknpProjectileGun::destroyAgedProjectiles

		// members
		std::uint8_t unk40[0x28];  // 40
	};
	static_assert(sizeof(hknpProjectileGun) == 0x68);

	/**
	 * A hknpFirstPersonGun of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hknpBallGun :
		public hknpFirstPersonGun  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hknpBallGun };
		static constexpr auto VTABLE{ VTABLE::hknpBallGun };

		// members
		std::uint8_t unk40[0x50];  // 40
	};
	static_assert(sizeof(hknpBallGun) == 0x90);
}
