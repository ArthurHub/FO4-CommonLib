#pragma once

#include "RE/Bethesda/BSFixedString.h"

namespace RE
{
	/**
	 * A class of the engine's.
	 */
	class __declspec(novtable) BSByteBuffer
	{
	public:
		static constexpr auto RTTI{ RTTI::BSByteBuffer };
		static constexpr auto VTABLE{ VTABLE::BSByteBuffer };

		// add
		virtual ~BSByteBuffer();  // 00

		// members
		BSFixedString name;        // 08
		float         growFactor;  // 10
		std::uint8_t* data;        // 18
		std::uint64_t capacity;    // 20
		std::uint64_t size;        // 28
	};
	static_assert(sizeof(BSByteBuffer) == 0x30);
}
