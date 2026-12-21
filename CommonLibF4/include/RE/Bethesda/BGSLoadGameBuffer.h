#pragma once

namespace RE
{
	class ScrapHeap;

	// A buffer of the save code's, taken from a scrap heap and grown as needed.
	class BGSSaveLoadScrapBuffer
	{
	public:
		// members
		char*         buffer;     // 00
		ScrapHeap*    scrapHeap;  // 08
		std::uint32_t size;       // 10 - what is allocated
	};
	static_assert(sizeof(BGSSaveLoadScrapBuffer) == 0x18);

	class __declspec(novtable) BGSLoadGameBuffer
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSLoadGameBuffer };
		static constexpr auto VTABLE{ VTABLE::BGSLoadGameBuffer };

		virtual ~BGSLoadGameBuffer();

		// add
		virtual std::uint8_t GetVersion(void);  // 01

		// Copies the next a_size bytes to a_data and moves on. The game passes the width of one value as
		// a_valueSize, for a byte swap that PC builds don't do.
		void LoadDataEndian(void* a_data, std::uint32_t a_size, std::uint32_t a_valueSize)
		{
			using func_t = decltype(&BGSLoadGameBuffer::LoadDataEndian);
			static REL::Relocation<func_t> func{ REL::RelocationID(1451631, 2228270) };
			return func(this, a_data, a_size, a_valueSize);
		}

		// members
		void*         buffer;  // 08 - with unk10 and unk18, a BGSSaveLoadScrapBuffer
		std::uint64_t unk10;   // 10 - the buffer's ScrapHeap*
		std::uint32_t unk18;   // 18 - the buffer's allocated size
		std::uint32_t unk1C;   // 1C
		// RENAMED: was unk20.
		std::uint32_t bufferSize;      // 20 - the bytes in buffer
		std::uint32_t bufferPosition;  // 24
	};
	static_assert(sizeof(BGSLoadGameBuffer) == 0x28);
}
