#pragma once

#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hkaDefaultAnimationControlMapperData :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkaDefaultAnimationControlMapperData };
		static constexpr auto VTABLE{ VTABLE::hkaDefaultAnimationControlMapperData };

		// members
		std::uint8_t unk10[0x38];  // 10
	};
	static_assert(sizeof(hkaDefaultAnimationControlMapperData) == 0x48);
}
