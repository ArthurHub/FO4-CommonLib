#pragma once

#include "RE/NetImmerse/NiObject.h"

namespace RE
{
	/**
	 * A NiObject of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) NiAdditionalGeometryData :
		public NiObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NiAdditionalGeometryData };
		static constexpr auto VTABLE{ VTABLE::NiAdditionalGeometryData };

		// members
		std::uint8_t unk10[0x28];  // 10
	};
	static_assert(sizeof(NiAdditionalGeometryData) == 0x38);
}
