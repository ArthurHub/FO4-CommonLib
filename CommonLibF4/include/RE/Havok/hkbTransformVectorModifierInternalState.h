#pragma once

#include "RE/Havok/hkReferencedObject.h"
#include "RE/Havok/hkVector4.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's.
	 */
	class __declspec(novtable) hkbTransformVectorModifierInternalState :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbTransformVectorModifierInternalState };
		static constexpr auto VTABLE{ VTABLE::hkbTransformVectorModifierInternalState };

		// members
		hkVector4f vectorOut;  // 10
	};
	static_assert(sizeof(hkbTransformVectorModifierInternalState) == 0x20);
}
