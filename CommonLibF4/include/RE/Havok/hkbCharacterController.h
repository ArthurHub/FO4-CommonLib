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
		virtual void ApplyVelocityModifiers();  // 04 - PDB: hkbCharacterController::applyVelocityModifiers(hkbContext&,hkbGeneratorOutput&,hkVector4f&,hkBinaryReal,float,hkVector4f&)
		virtual void Integrate();               // 05 - PDB: hkbnpCharacterProxyController::integrate(hkVector4f&,float)
		virtual void Unk_06();                  // 06
		virtual void GetPosition();             // 07 - PDB: hkbnpCharacterRigidBodyController::getPosition(hkVector4f&)
		virtual void Unk_08();                  // 08
		virtual void GetLinearVelocity();       // 09 - PDB: hkbnpCharacterRigidBodyController::getLinearVelocity(hkVector4f&)
		virtual void CheckSupport();            // 0A - PDB: hkbnpCharacterProxyController::checkSupport(hkVector4f&,float,hkVector4f&)
		virtual void SetCollisionFilterInfo();  // 0B - PDB: hkbnpCharacterController::setCollisionFilterInfo(uint)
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
