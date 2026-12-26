#pragma once

#include "RE/Havok/hkBaseTypes.h"
#include "RE/Havok/hkReferencedObject.h"
#include "RE/Havok/hkStringPtr.h"
#include "RE/Havok/hkVector4.h"
#include "RE/Havok/hkbVariableInfo.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's.
	 */
	class __declspec(novtable) hkbSetWordVariableCommand :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbSetWordVariableCommand };
		static constexpr auto VTABLE{ VTABLE::hkbSetWordVariableCommand };

		// members
		std::uint64_t                                       characterId;   // 10
		hkStringPtr                                         variableName;  // 18
		hkbVariableValue                                    value;         // 20
		hkVector4f                                          quadValue;     // 30
		hkEnum<hkbVariableInfo::VariableType, std::uint8_t> type;          // 40
		hkBool                                              global;        // 41
	};
	static_assert(sizeof(hkbSetWordVariableCommand) == 0x50);
}
