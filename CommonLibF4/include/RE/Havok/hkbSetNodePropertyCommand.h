#pragma once

#include "RE/Havok/hkReferencedObject.h"
#include "RE/Havok/hkStringPtr.h"
#include "RE/Havok/hkbVariableInfo.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's.
	 */
	class __declspec(novtable) hkbSetNodePropertyCommand :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbSetNodePropertyCommand };
		static constexpr auto VTABLE{ VTABLE::hkbSetNodePropertyCommand };

		// members
		std::uint64_t    characterId;    // 10
		hkStringPtr      nodeName;       // 18
		hkStringPtr      propertyName;   // 20
		hkbVariableValue propertyValue;  // 28
		std::int32_t     padding;        // 2C
	};
	static_assert(sizeof(hkbSetNodePropertyCommand) == 0x30);
}
