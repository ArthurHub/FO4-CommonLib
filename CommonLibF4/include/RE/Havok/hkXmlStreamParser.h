#pragma once

#include "RE/Havok/hkArray.h"
#include "RE/Havok/hkMap.h"
#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's.
	 */
	class __declspec(novtable) hkXmlStreamParser :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkXmlStreamParser };
		static constexpr auto VTABLE{ VTABLE::hkXmlStreamParser };

		enum class Token : std::int32_t
		{
			kQuestionBlock = 0,
			kBlockStart = 1,
			kBlockStartEnd = 2,
			kBlockEnd = 3,
			kText = 4,
			kWhitespace = 5,
			kError = 6,
			kEof = 7
		};

		struct SubString
		{
		public:
			// members
			std::int32_t start;  // 0
			std::int32_t end;    // 4
		};
		static_assert(sizeof(SubString) == 0x8);

		// members
		hkStringMap<std::int32_t> attributes;  // 10 - their indices, by name
		hkArray<const char*>      keys;        // 28
		hkArray<char>             keyStorage;  // 38
		std::uint64_t             lexer[11];   // 48 - an inline hkXmlLexAnalyzer
		hkArray<SubString>        lexemes;     // A0
		Token                     token;       // B0
		std::uint32_t             padB4;       // B4
	};
	static_assert(sizeof(hkXmlStreamParser) == 0xB8);
}
