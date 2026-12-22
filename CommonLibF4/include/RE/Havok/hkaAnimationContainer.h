#pragma once

#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hkaAnimationContainer :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkaAnimationContainer };
		static constexpr auto VTABLE{ VTABLE::hkaAnimationContainer };

		// members
		std::uint8_t unk10[0x50];  // 10
	};
	static_assert(sizeof(hkaAnimationContainer) == 0x60);
}
