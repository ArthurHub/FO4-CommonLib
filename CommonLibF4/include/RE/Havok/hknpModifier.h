#pragma once

#include "RE/Bethesda/BSTSingleton.h"

namespace RE
{
	/**
	 * A class of the engine's.
	 */
	class __declspec(novtable) hknpModifier
	{
	public:
		static constexpr auto RTTI{ RTTI::hknpModifier };
		static constexpr auto VTABLE{ VTABLE::hknpModifier };

		// add
		virtual ~hknpModifier();                   // 00
		virtual void Unk_01();                     // 01
		virtual void ManifoldCreatedCallback();    // 02 - PDB: hknpTriggerModifier::manifoldCreatedCallback(hknpSimulationThreadContext&,hknpModifierSharedData&,hknpCdBody&,hknpCdBody&,hknpModifier::ManifoldCreatedCallbackInput*)
		virtual void ManifoldProcessCallback();    // 03 - PDB: hknpTriggerModifier::manifoldProcessCallback(hknpSimulationThreadContext&,hknpModifierSharedData&,hknpCdBody&,hknpCdBody&,hknpManifold*)
		virtual void ManifoldDestroyedCallback();  // 04 - PDB: hknpContactImpulseEventCreator::manifoldDestroyedCallback(hknpSimulationThreadContext&,hknpModifierSharedData&,hknpCdBodyBase&,hknpCdBodyBase&,hknpManifoldCollisionCache*,hknpCollisionCacheDestructReason::Enum)
		virtual void PostContactJacobianSetup();   // 05 - PDB: hknpTriggerModifier::postContactJacobianSetup(hknpSimulationThreadContext&,hknpSolverInfo&,hknpCdBodyBase&,hknpCdBodyBase&,hknpManifoldCollisionCache*,hknpManifold*,hknpContactJacobian*,int)
		virtual void PostContactJacobianReused();  // 06 - PDB: hknpSoftContactModifier::postContactJacobianReused(hknpSimulationThreadContext&,hknpSolverInfo&,hknpCdBodyBase&,hknpCdBodyBase&,hknpManifoldCollisionCache*,hknpStreamContactJacobian*)
		virtual void PostContactSolve();           // 07 - PDB: hknpContactImpulseEventCreator::postContactSolve(hknpSimulationThreadContext&,hknpModifier::ContactSolverCallbackInput&,hkVector4f&,float)
		virtual void PostContactImpulseClipped();  // 08 - PDB: hknpContactImpulseClippedEventCreator::postContactImpulseClipped(hknpSimulationThreadContext&,hknpModifier::ContactSolverCallbackInput&,float&,float&)
		virtual void PostConstraintExport();       // 09 - PDB: hknpConstraintForceEventCreator::postConstraintExport(hknpSimulationThreadContext&,hknpModifier::ConstraintSolverCallbackInput&,hkpSolverResults*)
		virtual void Unk_0A();                     // 0A
		virtual void Unk_0B();                     // 0B
		virtual void Unk_0C();                     // 0C
		virtual void Unk_0D();                     // 0D
	};
	static_assert(sizeof(hknpModifier) == 0x8);

	/**
	 * A hknpModifier of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hknpBSMoveLimitModifier :
		public hknpModifier,                             // 00
		public BSTSingletonSDM<hknpBSMoveLimitModifier>  // 08
	{
	public:
		static constexpr auto RTTI{ RTTI::hknpBSMoveLimitModifier };
		static constexpr auto VTABLE{ VTABLE::hknpBSMoveLimitModifier };

		// members
		std::uint8_t unk09[0x7];  // 09
	};
	static_assert(sizeof(hknpBSMoveLimitModifier) == 0x10);

	/**
	 * A hknpModifier of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hknpBackfaceCollisionModifier :
		public hknpModifier,                                   // 00
		public BSTSingletonSDM<hknpBackfaceCollisionModifier>  // 08
	{
	public:
		static constexpr auto RTTI{ RTTI::hknpBackfaceCollisionModifier };
		static constexpr auto VTABLE{ VTABLE::hknpBackfaceCollisionModifier };

		// members
		std::uint8_t unk09[0x7];  // 09
	};
	static_assert(sizeof(hknpBackfaceCollisionModifier) == 0x10);

	/**
	 * A hknpModifier of the engine's. It adds no fields to hknpModifier.
	 */
	class __declspec(novtable) hknpConstraintForceEventCreator :
		public hknpModifier  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hknpConstraintForceEventCreator };
		static constexpr auto VTABLE{ VTABLE::hknpConstraintForceEventCreator };
	};
	static_assert(sizeof(hknpConstraintForceEventCreator) == 0x8);

	/**
	 * A hknpModifier of the engine's. It adds no fields to hknpModifier.
	 */
	class __declspec(novtable) hknpConstraintForceExceededEventCreator :
		public hknpModifier  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hknpConstraintForceExceededEventCreator };
		static constexpr auto VTABLE{ VTABLE::hknpConstraintForceExceededEventCreator };
	};
	static_assert(sizeof(hknpConstraintForceExceededEventCreator) == 0x8);

	/**
	 * A hknpModifier of the engine's. It adds no fields to hknpModifier.
	 */
	class __declspec(novtable) hknpContactImpulseClippedEventCreator :
		public hknpModifier  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hknpContactImpulseClippedEventCreator };
		static constexpr auto VTABLE{ VTABLE::hknpContactImpulseClippedEventCreator };
	};
	static_assert(sizeof(hknpContactImpulseClippedEventCreator) == 0x8);

	/**
	 * A hknpModifier of the engine's. It adds no fields to hknpModifier.
	 */
	class __declspec(novtable) hknpContactImpulseEventCreator :
		public hknpModifier  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hknpContactImpulseEventCreator };
		static constexpr auto VTABLE{ VTABLE::hknpContactImpulseEventCreator };
	};
	static_assert(sizeof(hknpContactImpulseEventCreator) == 0x8);

	/**
	 * A hknpModifier of the engine's. It adds no fields to hknpModifier.
	 */
	class __declspec(novtable) hknpManifoldEventCreator :
		public hknpModifier  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hknpManifoldEventCreator };
		static constexpr auto VTABLE{ VTABLE::hknpManifoldEventCreator };
	};
	static_assert(sizeof(hknpManifoldEventCreator) == 0x8);

	/**
	 * A hknpModifier of the engine's. It adds no fields to hknpModifier.
	 */
	class __declspec(novtable) hknpMassChangerModifier :
		public hknpModifier  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hknpMassChangerModifier };
		static constexpr auto VTABLE{ VTABLE::hknpMassChangerModifier };
	};
	static_assert(sizeof(hknpMassChangerModifier) == 0x8);

	/**
	 * A hknpModifier of the engine's. It adds no fields to hknpModifier.
	 */
	class __declspec(novtable) hknpRestitutionModifier :
		public hknpModifier  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hknpRestitutionModifier };
		static constexpr auto VTABLE{ VTABLE::hknpRestitutionModifier };
	};
	static_assert(sizeof(hknpRestitutionModifier) == 0x8);

	/**
	 * A hknpModifier of the engine's. It adds no fields to hknpModifier.
	 */
	class __declspec(novtable) hknpSoftContactModifier :
		public hknpModifier  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hknpSoftContactModifier };
		static constexpr auto VTABLE{ VTABLE::hknpSoftContactModifier };
	};
	static_assert(sizeof(hknpSoftContactModifier) == 0x8);

	/**
	 * A hknpModifier of the engine's. It adds no fields to hknpModifier.
	 */
	class __declspec(novtable) hknpSurfaceVelocityModifier :
		public hknpModifier  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hknpSurfaceVelocityModifier };
		static constexpr auto VTABLE{ VTABLE::hknpSurfaceVelocityModifier };
	};
	static_assert(sizeof(hknpSurfaceVelocityModifier) == 0x8);

	/**
	 * A hknpModifier of the engine's. It adds no fields to hknpModifier.
	 */
	class __declspec(novtable) hknpTriggerModifier :
		public hknpModifier  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hknpTriggerModifier };
		static constexpr auto VTABLE{ VTABLE::hknpTriggerModifier };
	};
	static_assert(sizeof(hknpTriggerModifier) == 0x8);
}
