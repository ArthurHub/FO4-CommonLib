#pragma once

#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's. It adds no fields to hkReferencedObject.
	 */
	class __declspec(novtable) hkLocalFrameCollector :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkLocalFrameCollector };
		static constexpr auto VTABLE{ VTABLE::hkLocalFrameCollector };

		// add
		virtual void Unk_04();  // 04
	};
	static_assert(sizeof(hkLocalFrameCollector) == 0x10);
}
