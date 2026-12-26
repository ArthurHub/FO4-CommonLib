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
	class __declspec(novtable) hkxAnimatedMatrix :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkxAnimatedMatrix };
		static constexpr auto VTABLE{ VTABLE::hkxAnimatedMatrix };

		// members
		hkArray<float>                           matrices;  // 10
		hkEnum<hkxAttribute::Hint, std::uint8_t> hint;      // 20
	};
	static_assert(sizeof(hkxAnimatedMatrix) == 0x28);
}
