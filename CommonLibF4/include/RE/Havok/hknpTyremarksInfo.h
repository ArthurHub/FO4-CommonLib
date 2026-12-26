#pragma once

#include "RE/Havok/hkArray.h"
#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	class hknpTyremarksWheel;

	/**
	 * A hkReferencedObject of the engine's.
	 */
	class __declspec(novtable) hknpTyremarksInfo :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hknpTyremarksInfo };
		static constexpr auto VTABLE{ VTABLE::hknpTyremarksInfo };

		// add
		virtual void Unk_04();                   // 04
		virtual void GetWheelTyremarksStrips();  // 05 - PDB: hknpTyremarksInfo::getWheelTyremarksStrips(hknpVehicleInstance*,int,hkVector4f*)

		// members
		float                        minTyremarkEnergy;  // 10
		float                        maxTyremarkEnergy;  // 14
		hkArray<hknpTyremarksWheel*> tyremarksWheel;     // 18
	};
	static_assert(sizeof(hknpTyremarksInfo) == 0x28);
}
