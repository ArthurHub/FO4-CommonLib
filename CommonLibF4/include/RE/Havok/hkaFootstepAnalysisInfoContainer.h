#pragma once

#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hkaFootstepAnalysisInfoContainer :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkaFootstepAnalysisInfoContainer };
		static constexpr auto VTABLE{ VTABLE::hkaFootstepAnalysisInfoContainer };

		// members
		std::uint8_t unk10[0x10];  // 10
	};
	static_assert(sizeof(hkaFootstepAnalysisInfoContainer) == 0x20);
}
