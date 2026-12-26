#pragma once

#include "RE/Havok/hkArray.h"
#include "RE/Havok/hkRefPtr.h"
#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	class hkbNodeInternalStateInfo;
	class hkbVariableValueSet;

	/**
	 * A hkReferencedObject of the engine's.
	 */
	class __declspec(novtable) hkbBehaviorGraphInternalState :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbBehaviorGraphInternalState };
		static constexpr auto VTABLE{ VTABLE::hkbBehaviorGraphInternalState };

		// members
		hkArray<hkbNodeInternalStateInfo*> nodeInternalStateInfos;  // 10
		hkRefPtr<hkbVariableValueSet>      variableValueSet;        // 20
	};
	static_assert(sizeof(hkbBehaviorGraphInternalState) == 0x28);
}
