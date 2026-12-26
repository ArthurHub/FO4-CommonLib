#pragma once

#include "RE/Havok/hkArray.h"
#include "RE/Havok/hkBaseTypes.h"
#include "RE/Havok/hkReferencedObject.h"
#include "RE/Havok/hkStringPtr.h"
#include "RE/Havok/hkbWorldEnums.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's.
	 */
	class __declspec(novtable) hkbAuxiliaryNodeInfo :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbAuxiliaryNodeInfo };
		static constexpr auto VTABLE{ VTABLE::hkbAuxiliaryNodeInfo };

		// members
		hkEnum<hkbToolNodeType::NodeType, std::uint16_t> type;                   // 10
		std::uint8_t                                     depth;                  // 12
		hkStringPtr                                      referenceBehaviorName;  // 18
		hkArray<hkStringPtr>                             selfTransitionNames;    // 20
	};
	static_assert(sizeof(hkbAuxiliaryNodeInfo) == 0x30);
}
