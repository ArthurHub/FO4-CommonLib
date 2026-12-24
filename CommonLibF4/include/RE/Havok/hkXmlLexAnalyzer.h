#pragma once

#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hkXmlLexAnalyzer :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkXmlLexAnalyzer };
		static constexpr auto VTABLE{ VTABLE::hkXmlLexAnalyzer };

		// members
		std::uint8_t unk10[0x48];  // 10
	};
	static_assert(sizeof(hkXmlLexAnalyzer) == 0x58);
}
