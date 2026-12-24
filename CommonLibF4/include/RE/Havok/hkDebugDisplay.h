#pragma once

#include "RE/Havok/hkReferencedObject.h"
#include "RE/Havok/hkSingleton.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hkDebugDisplay :
		public hkReferencedObject,          // 00
		public hkSingleton<hkDebugDisplay>  // 10
	{
	public:
		static constexpr auto RTTI{ RTTI::hkDebugDisplay };
		static constexpr auto VTABLE{ VTABLE::hkDebugDisplay };

		// members
		std::uint8_t unk10[0x18];  // 10
	};
	static_assert(sizeof(hkDebugDisplay) == 0x28);
}
