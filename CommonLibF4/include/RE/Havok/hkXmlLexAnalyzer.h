#pragma once

#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's.
	 */
	class __declspec(novtable) hkXmlLexAnalyzer :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkXmlLexAnalyzer };
		static constexpr auto VTABLE{ VTABLE::hkXmlLexAnalyzer };

		// members
		std::uint64_t buffer[8];  // 10 - an inline hkParserBuffer
		std::int32_t  state;      // 50
		std::uint32_t pad54;      // 54
	};
	static_assert(sizeof(hkXmlLexAnalyzer) == 0x58);
}
