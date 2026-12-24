#pragma once

#include "RE/NetImmerse/NiRefObject.h"

namespace RE
{
	/**
	 * A NiRefObject of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) TESWaterNormals :
		public NiRefObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::TESWaterNormals };
		static constexpr auto VTABLE{ VTABLE::TESWaterNormals };

		// members
		std::uint8_t unk10[0x38];  // 10
	};
	static_assert(sizeof(TESWaterNormals) == 0x48);
}
