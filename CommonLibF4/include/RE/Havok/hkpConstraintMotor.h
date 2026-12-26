#pragma once

#include "RE/Havok/hkBaseTypes.h"
#include "RE/Havok/hkHeap.h"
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

	protected:
		/**
		 * A block of the Havok heap that is a T: the engine has no constructor of its own for a motor. One reference, the
		 * caller's; every constraint it is given to takes its own.
		 */
		template <class T>
		[[nodiscard]] static T* CreateOnHeap(MotorType a_type)
		{
			auto* motor = static_cast<T*>(hkHeap::Alloc(static_cast<std::int32_t>(sizeof(T))));
			if (motor) {
				std::memset(static_cast<void*>(motor), 0, sizeof(T));
				stl::emplace_vtable<T>(motor);
				motor->memSizeAndRefCount = 0xFFFF0001;
				motor->type = a_type;
			}
			return motor;
		}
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

		/**
		 * One that pushes with at most a_maxForce either way. It keeps nothing of a constraint's, so many can share it.
		 */
		[[nodiscard]] static hkpPositionConstraintMotor* Create(float a_maxForce, float a_tau = 0.8f, float a_damping = 1.0f, float a_proportionalRecoveryVelocity = 2.0f, float a_constantRecoveryVelocity = 1.0f)
		{
			auto* motor = CreateOnHeap<hkpPositionConstraintMotor>(MotorType::kPosition);
			if (motor) {
				motor->minForce = -a_maxForce;
				motor->maxForce = a_maxForce;
				motor->tau = a_tau;
				motor->damping = a_damping;
				motor->proportionalRecoveryVelocity = a_proportionalRecoveryVelocity;
				motor->constantRecoveryVelocity = a_constantRecoveryVelocity;
			}
			return motor;
		}

		// members
		float tau;                           // 20 - 0 to 1: how much of the error a solver step corrects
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

		/**
		 * One whose force is a_constant times the error, less a_damping times the speed, at most a_maxForce either way.
		 */
		[[nodiscard]] static hkpSpringDamperConstraintMotor* Create(float a_maxForce, float a_constant, float a_damping)
		{
			auto* motor = CreateOnHeap<hkpSpringDamperConstraintMotor>(MotorType::kSpringDamper);
			if (motor) {
				motor->minForce = -a_maxForce;
				motor->maxForce = a_maxForce;
				motor->springConstant = a_constant;
				motor->springDamping = a_damping;
			}
			return motor;
		}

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

		/**
		 * One that drives the axis at a_velocity (radians or metres a second), with at most a_maxForce either way.
		 */
		[[nodiscard]] static hkpVelocityConstraintMotor* Create(float a_maxForce, float a_velocity, float a_tau = 0.8f)
		{
			auto* motor = CreateOnHeap<hkpVelocityConstraintMotor>(MotorType::kVelocity);
			if (motor) {
				motor->minForce = -a_maxForce;
				motor->maxForce = a_maxForce;
				motor->tau = a_tau;
				motor->velocityTarget = a_velocity;
			}
			return motor;
		}

		// members
		float  tau;                                     // 20
		float  velocityTarget;                          // 24
		hkBool useVelocityTargetFromConstraintTargets;  // 28
	};
	static_assert(sizeof(hkpVelocityConstraintMotor) == 0x30);
}
