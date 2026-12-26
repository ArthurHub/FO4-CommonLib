#pragma once

#include "RE/Havok/hkArray.h"
#include "RE/Havok/hkBaseTypes.h"
#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's.
	 */
	class __declspec(novtable) hkbSequenceInternalState :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbSequenceInternalState };
		static constexpr auto VTABLE{ VTABLE::hkbSequenceInternalState };

		// members
		hkArray<std::int32_t> nextSampleEvents;  // 10
		hkArray<std::int32_t> nextSampleReals;   // 20
		hkArray<std::int32_t> nextSampleBools;   // 30
		hkArray<std::int32_t> nextSampleInts;    // 40
		float                 time;              // 50
		hkBool                isEnabled;         // 54
	};
	static_assert(sizeof(hkbSequenceInternalState) == 0x58);
}
