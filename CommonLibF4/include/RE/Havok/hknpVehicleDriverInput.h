#pragma once

#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's. It adds no fields to hkReferencedObject.
	 */
	class __declspec(novtable) hknpVehicleDriverInput :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hknpVehicleDriverInput };
		static constexpr auto VTABLE{ VTABLE::hknpVehicleDriverInput };

		// add
		virtual void CalcDriverInput();  // 04 - PDB: hknpVehicleDefaultAnalogDriverInput::calcDriverInput(float,hknpVehicleInstance*,hknpVehicleDriverInputStatus*,hknpVehicleDriverInput::FilteredDriverInputOutput&)
	};
	static_assert(sizeof(hknpVehicleDriverInput) == 0x10);

	/**
	 * A hknpVehicleDriverInput of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hknpVehicleDefaultAnalogDriverInput :
		public hknpVehicleDriverInput  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hknpVehicleDefaultAnalogDriverInput };
		static constexpr auto VTABLE{ VTABLE::hknpVehicleDefaultAnalogDriverInput };

		// add
		virtual void Unk_05();             // 05
		virtual void Unk_06();             // 06
		virtual void Unk_07();             // 07
		virtual void CalcSteeringInput();  // 08 - PDB: hknpVehicleDefaultAnalogDriverInput::calcSteeringInput(float,hknpVehicleInstance*,hknpVehicleDriverInputAnalogStatus*,hknpVehicleDriverInput::FilteredDriverInputOutput&)

		// members
		std::uint8_t unk10[0x10];  // 10
	};
	static_assert(sizeof(hknpVehicleDefaultAnalogDriverInput) == 0x20);
}
