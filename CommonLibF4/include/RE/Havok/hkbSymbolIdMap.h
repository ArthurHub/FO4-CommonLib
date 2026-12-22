#pragma once

#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hkbSymbolIdMap :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbSymbolIdMap };
		static constexpr auto VTABLE{ VTABLE::hkbSymbolIdMap };

		// add
		virtual void Unk_04();  // 04
		virtual void Unk_05();  // 05

		// members
		std::uint8_t unk10[0x20];  // 10
	};
	static_assert(sizeof(hkbSymbolIdMap) == 0x30);
}
