#pragma once

#include "RE/Havok/hkArray.h"
#include "RE/Havok/hkReferencedObject.h"
#include "RE/Havok/hkVector4.h"

namespace RE
{
	class hkReferencedObject;
	class hkbVariableValue;

	/**
	 * A hkReferencedObject of the engine's.
	 */
	class __declspec(novtable) hkbVariableValueSet :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbVariableValueSet };
		static constexpr auto VTABLE{ VTABLE::hkbVariableValueSet };

		// members
		hkArray<hkbVariableValue>    wordVariableValues;     // 10
		hkArray<hkVector4f>          quadVariableValues;     // 20
		hkArray<hkReferencedObject*> variantVariableValues;  // 30
	};
	static_assert(sizeof(hkbVariableValueSet) == 0x40);
}
