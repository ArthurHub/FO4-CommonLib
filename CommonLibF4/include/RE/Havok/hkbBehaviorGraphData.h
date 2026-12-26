#pragma once

#include "RE/Havok/hkArray.h"
#include "RE/Havok/hkRefPtr.h"
#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	class hkbBehaviorGraphStringData;
	class hkbVariableValueSet;
	struct hkbEventInfo;
	struct hkbVariableBounds;
	struct hkbVariableInfo;

	/**
	 * A hkReferencedObject of the engine's.
	 */
	class __declspec(novtable) hkbBehaviorGraphData :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbBehaviorGraphData };
		static constexpr auto VTABLE{ VTABLE::hkbBehaviorGraphData };

		// members
		hkArray<float>                       attributeDefaults;       // 10
		hkArray<hkbVariableInfo>             variableInfos;           // 20
		hkArray<hkbVariableInfo>             characterPropertyInfos;  // 30
		hkArray<hkbEventInfo>                eventInfos;              // 40
		hkArray<hkbVariableBounds>           variableBounds;          // 50
		hkRefPtr<hkbVariableValueSet>        variableInitialValues;   // 60
		hkRefPtr<hkbBehaviorGraphStringData> stringData;              // 68
	};
	static_assert(sizeof(hkbBehaviorGraphData) == 0x70);
}
