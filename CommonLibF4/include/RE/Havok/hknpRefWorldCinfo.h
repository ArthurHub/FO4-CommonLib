#pragma once

#include "RE/Havok/hkReferencedObject.h"
#include "RE/Havok/hknpWorldCinfo.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's.
	 */
	class __declspec(novtable) hknpRefWorldCinfo :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hknpRefWorldCinfo };
		static constexpr auto VTABLE{ VTABLE::hknpRefWorldCinfo };

		// members
		hknpWorldCinfo info;  // 10
	};
	static_assert(sizeof(hknpRefWorldCinfo) == 0x110);
}
