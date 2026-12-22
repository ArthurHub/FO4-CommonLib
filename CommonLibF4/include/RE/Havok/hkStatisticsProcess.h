#pragma once

#include "RE/Havok/hkProcess.h"
#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hkStatisticsProcess :
		public hkReferencedObject,  // 00
		public hkProcess            // 10
	{
	public:
		static constexpr auto RTTI{ RTTI::hkStatisticsProcess };
		static constexpr auto VTABLE{ VTABLE::hkStatisticsProcess };

		// members
		std::uint8_t unk40[0x30];  // 40
	};
	static_assert(sizeof(hkStatisticsProcess) == 0x70);
}
