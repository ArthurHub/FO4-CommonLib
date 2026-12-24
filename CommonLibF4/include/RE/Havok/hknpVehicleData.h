#pragma once

#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hknpVehicleData :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hknpVehicleData };
		static constexpr auto VTABLE{ VTABLE::hknpVehicleData };

		// add
		virtual void Init();  // 04 - PDB: hknpVehicleData::init(hkArray<hknpVehicleSuspension::SuspensionWheelParameters,hkContainerHeapAllocator>&,hkTransformf&,hknpMotion&)

		// members
		std::uint8_t unk10[0x1A0];  // 10
	};
	static_assert(sizeof(hknpVehicleData) == 0x1B0);
}
