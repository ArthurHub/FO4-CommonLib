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
	class __declspec(novtable) hkxAnimatedVector :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkxAnimatedVector };
		static constexpr auto VTABLE{ VTABLE::hkxAnimatedVector };

		// members
		hkArray<float>                           vectors;  // 10
		hkEnum<hkxAttribute::Hint, std::uint8_t> hint;     // 20
	};
	static_assert(sizeof(hkxAnimatedVector) == 0x28);
}
