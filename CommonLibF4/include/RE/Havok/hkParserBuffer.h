#pragma once

#include "RE/Havok/hkArray.h"
#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	class hkStreamReader;

	/**
	 * A hkReferencedObject of the engine's.
	 */
	class __declspec(novtable) hkParserBuffer :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkParserBuffer };
		static constexpr auto VTABLE{ VTABLE::hkParserBuffer };

		// members
		std::int32_t    bufferStart;  // 10 - the position in the stream of the buffer's first character
		std::int32_t    lexemeStart;  // 14
		std::int32_t    pos;          // 18
		std::uint32_t   pad1C;        // 1C
		hkArray<char>   buffer;       // 20
		hkStreamReader* reader;       // 30
		std::int32_t    row;          // 38
		std::int32_t    column;       // 3C
	};
	static_assert(sizeof(hkParserBuffer) == 0x40);
}
