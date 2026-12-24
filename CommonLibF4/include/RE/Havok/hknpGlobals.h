#pragma once

#include "RE/Havok/hkReferencedObject.h"
#include "RE/Havok/hkSingleton.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hknpGlobals :
		public hkReferencedObject,       // 00
		public hkSingleton<hknpGlobals>  // 10
	{
	public:
		static constexpr auto RTTI{ RTTI::hknpGlobals };
		static constexpr auto VTABLE{ VTABLE::hknpGlobals };

		// members
		std::uint8_t unk10[0x100];  // 10
	};
	static_assert(sizeof(hknpGlobals) == 0x110);
}
