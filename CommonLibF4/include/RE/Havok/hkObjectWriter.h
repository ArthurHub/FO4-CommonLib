#pragma once

#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's. It adds no fields to hkReferencedObject.
	 */
	class __declspec(novtable) hkObjectWriter :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkObjectWriter };
		static constexpr auto VTABLE{ VTABLE::hkObjectWriter };

		// add
		virtual void Unk_04();  // 04
		virtual void Unk_05();  // 05
	};
	static_assert(sizeof(hkObjectWriter) == 0x10);
}
