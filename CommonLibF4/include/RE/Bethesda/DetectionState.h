#pragma once

#include "RE/NetImmerse/NiRefObject.h"

namespace RE
{
	/**
	 * A NiRefObject of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) DetectionState :
		public NiRefObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::DetectionState };
		static constexpr auto VTABLE{ VTABLE::DetectionState };

		// members
		std::uint8_t unk10[0x48];  // 10
	};
	static_assert(sizeof(DetectionState) == 0x58);
}
