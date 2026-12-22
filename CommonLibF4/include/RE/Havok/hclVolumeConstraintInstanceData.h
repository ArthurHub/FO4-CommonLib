#pragma once

#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hclVolumeConstraintInstanceData :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hclVolumeConstraintInstanceData };
		static constexpr auto VTABLE{ VTABLE::hclVolumeConstraintInstanceData };

		// members
		std::uint8_t unk10[0x70];  // 10
	};
	static_assert(sizeof(hclVolumeConstraintInstanceData) == 0x80);
}
