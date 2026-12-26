#pragma once

#include "RE/Havok/hkArray.h"
#include "RE/Havok/hkProcess.h"
#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's.
	 */
	class __declspec(novtable) hkStatisticsProcess :
		public hkReferencedObject,  // 00
		public hkProcess            // 10
	{
	public:
		static constexpr auto RTTI{ RTTI::hkStatisticsProcess };
		static constexpr auto VTABLE{ VTABLE::hkStatisticsProcess };

		// members
		hkArray<hkProcessContext*> contexts;      // 40
		hkArray<char>              infoBuffer;    // 50
		hkArray<char>              stringBuffer;  // 60
	};
	static_assert(sizeof(hkStatisticsProcess) == 0x70);
}
