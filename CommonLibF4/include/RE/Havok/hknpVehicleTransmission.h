#pragma once

#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's. It adds no fields to hkReferencedObject.
	 */
	class __declspec(novtable) hknpVehicleTransmission :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hknpVehicleTransmission };
		static constexpr auto VTABLE{ VTABLE::hknpVehicleTransmission };

		// add
		virtual void CalcTransmission();  // 04 - PDB: hknpVehicleDefaultTransmission::calcTransmission(float,hknpVehicleInstance*,hknpVehicleTransmission::TransmissionOutput&)
	};
	static_assert(sizeof(hknpVehicleTransmission) == 0x10);

	/**
	 * A hknpVehicleTransmission of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hknpVehicleDefaultTransmission :
		public hknpVehicleTransmission  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hknpVehicleDefaultTransmission };
		static constexpr auto VTABLE{ VTABLE::hknpVehicleDefaultTransmission };

		// add
		virtual void CalcMainTransmittedTorque();  // 05 - PDB: hknpVehicleDefaultTransmission::calcMainTransmittedTorque(hknpVehicleInstance*,hknpVehicleTransmission::TransmissionOutput&)
		virtual void Unk_06();                     // 06
		virtual void Unk_07();                     // 07
		virtual void Unk_08();                     // 08
		virtual void Unk_09();                     // 09

		// members
		std::uint8_t unk10[0x38];  // 10
	};
	static_assert(sizeof(hknpVehicleDefaultTransmission) == 0x48);
}
