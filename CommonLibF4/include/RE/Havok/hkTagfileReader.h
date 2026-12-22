#pragma once

#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's. It adds no fields to hkReferencedObject.
	 */
	class __declspec(novtable) hkTagfileReader :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkTagfileReader };
		static constexpr auto VTABLE{ VTABLE::hkTagfileReader };

		// add
		virtual void Unk_04();  // 04
	};
	static_assert(sizeof(hkTagfileReader) == 0x10);
}
