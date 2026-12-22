#pragma once

#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hkaAnimationPreviewColorContainer :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkaAnimationPreviewColorContainer };
		static constexpr auto VTABLE{ VTABLE::hkaAnimationPreviewColorContainer };

		// members
		std::uint8_t unk10[0x10];  // 10
	};
	static_assert(sizeof(hkaAnimationPreviewColorContainer) == 0x20);
}
