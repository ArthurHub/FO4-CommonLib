#pragma once

#include "RE/NetImmerse/NiObject.h"

namespace RE
{
	/**
	 * A NiObject of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) NiGeometryData :
		public NiObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NiGeometryData };
		static constexpr auto VTABLE{ VTABLE::NiGeometryData };

		// members
		std::uint8_t unk10[0x60];  // 10
	};
	static_assert(sizeof(NiGeometryData) == 0x70);
}
