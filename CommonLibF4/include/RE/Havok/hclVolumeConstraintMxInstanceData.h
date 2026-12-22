#pragma once

#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hclVolumeConstraintMxInstanceData :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hclVolumeConstraintMxInstanceData };
		static constexpr auto VTABLE{ VTABLE::hclVolumeConstraintMxInstanceData };

		// members
		std::uint8_t unk10[0x70];  // 10
	};
	static_assert(sizeof(hclVolumeConstraintMxInstanceData) == 0x80);
}
