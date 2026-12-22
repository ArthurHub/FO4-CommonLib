#pragma once

#include "RE/Bethesda/BSResourceNiBinaryStream.h"
#include "RE/Bethesda/BSStringT.h"
#include "RE/NetImmerse/NiBinaryStream.h"

namespace RE
{
	// Where a BSStreamParser reads its text.
	class __declspec(novtable) BSStreamParserData
	{
	public:
		static constexpr auto RTTI{ RTTI::BSStreamParserData };
		static constexpr auto VTABLE{ VTABLE::BSStreamParserData };

		virtual ~BSStreamParserData() = default;  // 00

		// add
		virtual bool            Begin() = 0;      // 01 - false when there is nothing to read
		virtual void            End() = 0;        // 02
		virtual NiBinaryStream* GetStream() = 0;  // 03
	};
	static_assert(sizeof(BSStreamParserData) == 0x8);

	// Splits a stream into tokens, through a buffer of its own.
	template <class T>
	class BSStreamParser
	{
	public:
		explicit BSStreamParser(BSStreamParserData* a_data) :
			data(a_data)
		{
			if (const auto stream = a_data->GetStream(); stream && static_cast<bool>(*stream)) {
				NiBinaryStream::BufferInfo info;
				stream->GetBufferInfo(info);
				streamSizeInBytes = info.fileSize;
			}
		}

		/**
		 * Reads the next token into a_token: it skips the characters of a_delimiters, then takes the text up to the
		 * next one. False when the stream has none left. The engine has it only for char, and reads readPosition
		 * first: a parser the constructor above made starts at its empty readBuffer here.
		 */
		bool GetToken(BSStringT<char>& a_token, const char* a_delimiters)
			requires(std::is_same_v<T, char>)
		{
			if (!readPosition) {
				readPosition = readBuffer;
			}
			using func_t = bool (*)(BSStreamParser<char>*, BSStringT<char>&, const char*);
			static REL::Relocation<func_t> func{ REL::RelocationID(167333, 2287457) };  // VR: tested
			return func(this, a_token, a_delimiters);
		}

		// members
		T                   readBuffer[256]{};        // 000
		T*                  readPosition{ nullptr };  // 100, wchar_t 200
		BSStreamParserData* data;                     // 108, wchar_t 208
		std::uint64_t       streamSizeInBytes{ 0 };   // 110, wchar_t 210
	};
	static_assert(sizeof(BSStreamParser<char>) == 0x118);
	static_assert(sizeof(BSStreamParser<wchar_t>) == 0x218);

	// Reads a text file of the game's data, loose or in an archive; its name starts below Data.
	class BSResourceStreamParser :
		public BSResourceNiBinaryStream,  // 00
		public BSStreamParserData         // 30
	{
	public:
		static constexpr auto RTTI{ RTTI::BSResourceStreamParser };
		static constexpr auto VTABLE{ VTABLE::BSResourceStreamParser };

		explicit BSResourceStreamParser(const char* a_fileName) :
			BSResourceNiBinaryStream(a_fileName)
		{}

		virtual ~BSResourceStreamParser() = default;  // 00

		// override (BSStreamParserData)
		virtual bool            Begin() override { return BSResourceNiBinaryStream::operator bool(); }  // 01
		virtual void            End() override { return; }                                              // 02
		virtual NiBinaryStream* GetStream() override { return this; }                                   // 03

		F4_HEAP_REDEFINE_NEW(BSResourceStreamParser);
	};
	static_assert(sizeof(BSResourceStreamParser) == 0x38);
}
