#pragma once

#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	class hknpVehicleInstance;

	/**
	 * A hkReferencedObject of the engine's. It adds no fields to hkReferencedObject.
	 */
	class __declspec(novtable) hknpVehicleVelocityDamper :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hknpVehicleVelocityDamper };
		static constexpr auto VTABLE{ VTABLE::hknpVehicleVelocityDamper };

		// add
		virtual void ApplyVelocityDamping(float a_deltaTime, hknpVehicleInstance& a_vehicle);  // 04 - nothing in the default one
	};
	static_assert(sizeof(hknpVehicleVelocityDamper) == 0x10);

	/**
	 * A hknpVehicleVelocityDamper of the engine's.
	 */
	class __declspec(novtable) hknpVehicleDefaultVelocityDamper :
		public hknpVehicleVelocityDamper  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hknpVehicleDefaultVelocityDamper };
		static constexpr auto VTABLE{ VTABLE::hknpVehicleDefaultVelocityDamper };

		// members
		float normalSpinDamping;     // 10
		float collisionSpinDamping;  // 14
		float collisionThreshold;    // 18
	};
	static_assert(sizeof(hknpVehicleDefaultVelocityDamper) == 0x20);
}
