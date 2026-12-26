#pragma once

#include "RE/Havok/hkArray.h"
#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's.
	 */
	class __declspec(novtable) hkaAnimationPreviewColorContainer :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkaAnimationPreviewColorContainer };
		static constexpr auto VTABLE{ VTABLE::hkaAnimationPreviewColorContainer };

		// members
		hkArray<std::uint32_t> previewColor;  // 10
	};
	static_assert(sizeof(hkaAnimationPreviewColorContainer) == 0x20);
}
