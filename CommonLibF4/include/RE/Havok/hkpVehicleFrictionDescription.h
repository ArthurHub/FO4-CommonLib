#pragma once

#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hkpVehicleFrictionDescription :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkpVehicleFrictionDescription };
		static constexpr auto VTABLE{ VTABLE::hkpVehicleFrictionDescription };

		// members
		std::uint8_t unk10[0xD0];  // 10
	};
	static_assert(sizeof(hkpVehicleFrictionDescription) == 0xE0);
}
