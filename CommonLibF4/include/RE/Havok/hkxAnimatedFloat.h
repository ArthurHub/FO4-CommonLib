#pragma once

#include "RE/Havok/hkArray.h"
#include "RE/Havok/hkBaseTypes.h"
#include "RE/Havok/hkReferencedObject.h"
#include "RE/Havok/hkxAttribute.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's.
	 */
	class __declspec(novtable) hkxAnimatedFloat :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkxAnimatedFloat };
		static constexpr auto VTABLE{ VTABLE::hkxAnimatedFloat };

		// members
		hkArray<float>                           floats;  // 10
		hkEnum<hkxAttribute::Hint, std::uint8_t> hint;    // 20
	};
	static_assert(sizeof(hkxAnimatedFloat) == 0x28);
}
