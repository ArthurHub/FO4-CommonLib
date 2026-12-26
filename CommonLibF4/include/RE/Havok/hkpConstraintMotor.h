#pragma once

#include "RE/Havok/hkBaseTypes.h"
#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	/**
	 * What drives a motorized constraint's axis (hkpRagdollConstraintData::SetMotor takes one). Loaded with the
	 * constraint's data; Clone makes a counted copy in Havok's heap.
	 */
	class __declspec(novtable) hkpConstraintMotor :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkpConstraintMotor };
		static constexpr auto VTABLE{ VTABLE::hkpConstraintMotor };

		enum class MotorType
		{
			kInvalid = 0,
			kPosition = 1,
			kVelocity = 2,
			kSpringDamper = 3,
			kCallback = 4,
			kMax = 5
		};

		// add
		virtual hkpConstraintMotor* Clone() const = 0;  // 04

		// members
		hkEnum<MotorType, std::int8_t> type;  // 10
	};
	static_assert(sizeof(hkpConstraintMotor) == 0x18);

	/**
	 * A motor whose force is held between minForce and maxForce.
	 */
	class __declspec(novtable) hkpLimitedForceConstraintMotor :
		public hkpConstraintMotor  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkpLimitedForceConstraintMotor };
		static constexpr auto VTABLE{ VTABLE::hkpLimitedForceConstraintMotor };

		// members
		float minForce;  // 18
		float maxForce;  // 1C
	};
	static_assert(sizeof(hkpLimitedForceConstraintMotor) == 0x20);

	/**
	 * A motor that drives the axis to a target position, as a damped spring.
	 */
	class __declspec(novtable) hkpPositionConstraintMotor :
		public hkpLimitedForceConstraintMotor  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkpPositionConstraintMotor };
		static constexpr auto VTABLE{ VTABLE::hkpPositionConstraintMotor };

		// override (hkpConstraintMotor)
		hkpConstraintMotor* Clone() const override;  // 04

		// members
		float tau;                           // 20
		float damping;                       // 24
		float proportionalRecoveryVelocity;  // 28
		float constantRecoveryVelocity;      // 2C
	};
	static_assert(sizeof(hkpPositionConstraintMotor) == 0x30);

	/**
	 * A hkpLimitedForceConstraintMotor of the engine's.
	 */
	class __declspec(novtable) hkpCallbackConstraintMotor :
		public hkpLimitedForceConstraintMotor  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkpCallbackConstraintMotor };
		static constexpr auto VTABLE{ VTABLE::hkpCallbackConstraintMotor };

		enum class CallbackType : std::uint32_t
		{
			kHavokDemoSpringDamper = 0,
			kUser0 = 1,
			kUser1 = 2,
			kUser2 = 3,
			kUser3 = 4
		};

		// members
		void*                               callbackFunc;  // 20
		hkEnum<CallbackType, std::uint32_t> callbackType;  // 28
		std::uint64_t                       userData0;     // 30
		std::uint64_t                       userData1;     // 38
		std::uint64_t                       userData2;     // 40
	};
	static_assert(sizeof(hkpCallbackConstraintMotor) == 0x48);

	/**
	 * A hkpLimitedForceConstraintMotor of the engine's.
	 */
	class __declspec(novtable) hkpSpringDamperConstraintMotor :
		public hkpLimitedForceConstraintMotor  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkpSpringDamperConstraintMotor };
		static constexpr auto VTABLE{ VTABLE::hkpSpringDamperConstraintMotor };

		// members
		float springConstant;  // 20
		float springDamping;   // 24
	};
	static_assert(sizeof(hkpSpringDamperConstraintMotor) == 0x28);

	/**
	 * A hkpLimitedForceConstraintMotor of the engine's.
	 */
	class __declspec(novtable) hkpVelocityConstraintMotor :
		public hkpLimitedForceConstraintMotor  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkpVelocityConstraintMotor };
		static constexpr auto VTABLE{ VTABLE::hkpVelocityConstraintMotor };

		// members
		float  tau;                                     // 20
		float  velocityTarget;                          // 24
		hkBool useVelocityTargetFromConstraintTargets;  // 28
	};
	static_assert(sizeof(hkpVelocityConstraintMotor) == 0x30);
}
