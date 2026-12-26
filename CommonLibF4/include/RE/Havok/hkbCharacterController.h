#pragma once

#include "RE/Havok/hkReferencedObject.h"
#include "RE/Havok/hkVector4.h"
#include "RE/Havok/hknpBodyId.h"
#include "RE/Havok/hknpCharacterSurfaceInfo.h"

namespace RE
{
	class hkbnpPhysicsInterface;
	class hknpCharacterProxy;
	class hknpCharacterRigidBody;
	class hknpWorld;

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
		virtual void ApplyVelocityModifiers();                   // 04 - PDB: hkbCharacterController::applyVelocityModifiers(hkbContext&,hkbGeneratorOutput&,hkVector4f&,hkBinaryReal,float,hkVector4f&)
		virtual void Integrate();                                // 05 - PDB: hkbnpCharacterProxyController::integrate(hkVector4f&,float)
		virtual bool IsRigidBody() const;                        // 06 - false for a proxy
		virtual void GetPosition();                              // 07 - PDB: hkbnpCharacterRigidBodyController::getPosition(hkVector4f&)
		virtual void SetPosition(const hkVector4f& a_position);  // 08
		virtual void GetLinearVelocity();                        // 09 - PDB: hkbnpCharacterRigidBodyController::getLinearVelocity(hkVector4f&)
		virtual void CheckSupport();                             // 0A - PDB: hkbnpCharacterProxyController::checkSupport(hkVector4f&,float,hkVector4f&)
		virtual void SetCollisionFilterInfo();                   // 0B - PDB: hkbnpCharacterController::setCollisionFilterInfo(uint)
	};
	static_assert(sizeof(hkbCharacterController) == 0x10);

	/**
	 * A hkbCharacterController of the engine's.
	 */
	class __declspec(novtable) hkbnpCharacterController :
		public hkbCharacterController  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbnpCharacterController };
		static constexpr auto VTABLE{ VTABLE::hkbnpCharacterController };

		// add
		virtual hknpWorld* GetWorld() const;   // 0C
		virtual hknpBodyId GetBodyId() const;  // 0D

		// members
		hkbnpPhysicsInterface*   physicsInterface;  // 10
		std::uint64_t            pad18;             // 18
		hknpCharacterSurfaceInfo surfaceInfo;       // 20 - what it stands on, of the last CheckSupport
	};
	static_assert(sizeof(hkbnpCharacterController) == 0x50);

	/**
	 * A hkbnpCharacterController of the engine's.
	 */
	class __declspec(novtable) hkbnpCharacterProxyController :
		public hkbnpCharacterController  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbnpCharacterProxyController };
		static constexpr auto VTABLE{ VTABLE::hkbnpCharacterProxyController };

		// members
		hknpCharacterProxy* proxy;  // 50
		std::uint64_t       pad58;  // 58
	};
	static_assert(sizeof(hkbnpCharacterProxyController) == 0x60);

	/**
	 * A hkbnpCharacterController of the engine's.
	 */
	class __declspec(novtable) hkbnpCharacterRigidBodyController :
		public hkbnpCharacterController  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbnpCharacterRigidBodyController };
		static constexpr auto VTABLE{ VTABLE::hkbnpCharacterRigidBodyController };

		// members
		hknpCharacterRigidBody* rigidBody;  // 50
		std::uint64_t           pad58;      // 58
	};
	static_assert(sizeof(hkbnpCharacterRigidBodyController) == 0x60);
}
