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
		virtual void Unk_04();                   // 04
		virtual void Unk_05();                   // 05
		virtual void StepGun();                  // 06 - PDB: hknpProjectileGun::stepGun(float,hknpWorld*,hknpBodyId,hkTransformf&,bool,bool)
		virtual void Unk_07();                   // 07
		virtual void Unk_08();                   // 08
		virtual void Reset(hknpWorld* a_world);  // 09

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
		virtual void Unk_0A();                                                                                                                 // 0A
		virtual void OnUpdate(float a_value, hknpWorld* a_world, hknpBodyId a_bodyId, hkTransformf& a_transform, bool a_flag1, bool a_flag2);  // 0B
		virtual void DestroyAgedProjectiles();                                                                                                 // 0C - PDB: hknpProjectileGun::destroyAgedProjectiles(float)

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
