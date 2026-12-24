#pragma once

#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's. It adds no fields to hkReferencedObject.
	 */
	class __declspec(novtable) hknpVehicleEngine :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hknpVehicleEngine };
		static constexpr auto VTABLE{ VTABLE::hknpVehicleEngine };

		// add
		virtual void CalcEngineInfo();  // 04 - PDB: hknpVehicleDefaultEngine::calcEngineInfo(float,hknpVehicleInstance*,hknpVehicleDriverInput::FilteredDriverInputOutput&,hknpVehicleTransmission::TransmissionOutput&,hknpVehicleEngine::EngineOutput&)
	};
	static_assert(sizeof(hknpVehicleEngine) == 0x10);

	/**
	 * A hknpVehicleEngine of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hknpVehicleDefaultEngine :
		public hknpVehicleEngine  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hknpVehicleDefaultEngine };
		static constexpr auto VTABLE{ VTABLE::hknpVehicleDefaultEngine };

		// members
		std::uint8_t unk10[0x28];  // 10
	};
	static_assert(sizeof(hknpVehicleDefaultEngine) == 0x38);
}
