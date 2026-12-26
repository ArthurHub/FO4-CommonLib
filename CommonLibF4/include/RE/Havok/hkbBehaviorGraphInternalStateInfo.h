#pragma once

#include "RE/Havok/hkArray.h"
#include "RE/Havok/hkRefPtr.h"
#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	class hkbAuxiliaryNodeInfo;
	class hkbBehaviorGraphInternalState;

	/**
	 * A hkReferencedObject of the engine's.
	 */
	class __declspec(novtable) hkbBehaviorGraphInternalStateInfo :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbBehaviorGraphInternalStateInfo };
		static constexpr auto VTABLE{ VTABLE::hkbBehaviorGraphInternalStateInfo };

		// members
		std::uint64_t                           characterId;        // 10
		hkRefPtr<hkbBehaviorGraphInternalState> internalState;      // 18
		hkArray<hkbAuxiliaryNodeInfo*>          auxiliaryNodeInfo;  // 20
		hkArray<std::int16_t>                   activeEventIds;     // 30
		hkArray<std::int16_t>                   activeVariableIds;  // 40
	};
	static_assert(sizeof(hkbBehaviorGraphInternalStateInfo) == 0x50);
}
