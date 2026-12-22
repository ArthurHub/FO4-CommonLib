#pragma once

#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hkaFootstepAnalysisInfo :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkaFootstepAnalysisInfo };
		static constexpr auto VTABLE{ VTABLE::hkaFootstepAnalysisInfo };

		// members
		std::uint8_t unk10[0xC0];  // 10
	};
	static_assert(sizeof(hkaFootstepAnalysisInfo) == 0xD0);
}
