#pragma once

#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's. It adds no fields to hkReferencedObject.
	 */
	class __declspec(novtable) hknpVehicleAerodynamics :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hknpVehicleAerodynamics };
		static constexpr auto VTABLE{ VTABLE::hknpVehicleAerodynamics };

		// add
		virtual void CalcAerodynamics();  // 04 - PDB: hknpVehicleDefaultAerodynamics::calcAerodynamics(float,hknpVehicleInstance*,hknpVehicleAerodynamics::AerodynamicsDragOutput&)
	};
	static_assert(sizeof(hknpVehicleAerodynamics) == 0x10);

	/**
	 * A hknpVehicleAerodynamics of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hknpVehicleDefaultAerodynamics :
		public hknpVehicleAerodynamics  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hknpVehicleDefaultAerodynamics };
		static constexpr auto VTABLE{ VTABLE::hknpVehicleDefaultAerodynamics };

		// add
		virtual void Unk_05();  // 05
		virtual void Unk_06();  // 06

		// members
		std::uint8_t unk10[0x20];  // 10
	};
	static_assert(sizeof(hknpVehicleDefaultAerodynamics) == 0x30);
}
