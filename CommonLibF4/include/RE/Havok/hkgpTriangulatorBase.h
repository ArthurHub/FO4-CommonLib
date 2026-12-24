#pragma once

#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's. It adds no fields to hkReferencedObject.
	 */
	class __declspec(novtable) hkgpTriangulatorBase :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkgpTriangulatorBase };
		static constexpr auto VTABLE{ VTABLE::hkgpTriangulatorBase };
	};
	static_assert(sizeof(hkgpTriangulatorBase) == 0x10);
}
