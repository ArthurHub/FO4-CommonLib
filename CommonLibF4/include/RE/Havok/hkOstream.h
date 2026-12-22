#pragma once

#include "RE/Havok/hkRefPtr.h"
#include "RE/Havok/hkReferencedObject.h"
#include "RE/Havok/hkStreamWriter.h"

namespace RE
{
	/**
	 * Havok's text output stream over an hkStreamWriter (hkMemorySystem::PrintStatistics writes into one).
	 */
	class __declspec(novtable) hkOstream :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkOstream };
		static constexpr auto VTABLE{ VTABLE::hkOstream };

		// members
		hkRefPtr<hkStreamWriter> writer;  // 10
	};
	static_assert(sizeof(hkOstream) == 0x18);
}
