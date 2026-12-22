#pragma once

#include "RE/Bethesda/BSFixedString.h"

namespace RE
{
	class BGSSaveLoadFile;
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

		// The constructor and destructor's IDs: FalloutVRESL builds its own buffers with them.
		static constexpr REL::RelocationID ConstructorID{ 1506873, 2228258 };  // VR: tested
		static constexpr REL::RelocationID DestructorID{ 1240703, 2228259 };   // VR: tested

		// Copies the next a_size bytes to a_data and moves on. The game passes the width of one value as
		// a_valueSize, for a byte swap that PC builds don't do.
		void LoadDataEndian(void* a_data, std::uint32_t a_size, std::uint32_t a_valueSize)
		{
			using func_t = decltype(&BGSLoadGameBuffer::LoadDataEndian);
			static REL::Relocation<func_t> func{ REL::RelocationID(1451631, 2228270) };
			return func(this, a_data, a_size, a_valueSize);
		}

		/**
		 * Reads a buffer from a save file: its size (4 bytes, into bufferSize), then its bytes.
		 */
		void Load(BGSSaveLoadFile* a_file)
		{
			using func_t = decltype(&BGSLoadGameBuffer::Load);
			static REL::Relocation<func_t> func{ REL::RelocationID(1413062, 2228260) };  // VR: checked
			return func(this, a_file);
		}

		/**
		 * Reads a form ID SaveFormID wrote (3 bytes) into a_formID as the form's ID in this load order. True when the
		 * saved ID is lost: it wasn't 0, but its plugin isn't loaded now (a_formID is 0); false otherwise.
		 */
		[[nodiscard]] bool LoadFormID(std::uint32_t& a_formID)
		{
			using func_t = decltype(&BGSLoadGameBuffer::LoadFormID);
			static REL::Relocation<func_t> func{ REL::RelocationID(601668, 2228265) };  // VR: tested
			return func(this, a_formID);
		}

		/**
		 * Reads a string SaveString wrote into a_string, which must hold its characters and a terminator. Named
		 * LoadStringA, as the game's own symbols have it: Windows' LoadString macro renames LoadString.
		 */
		[[nodiscard]] char* LoadStringA(char* a_string)
		{
			using func_t = char* (BGSLoadGameBuffer::*)(char*);
			static REL::Relocation<func_t> func{ REL::RelocationID(947002, 2228266) };  // VR: tested
			return func(this, a_string);
		}

		/**
		 * LoadStringA into a BSFixedString.
		 */
		void LoadStringA(BSFixedString& a_string)
		{
			using func_t = void (BGSLoadGameBuffer::*)(BSFixedString&);
			static REL::Relocation<func_t> func{ REL::RelocationID(55688, 2228267) };  // VR: tested
			return func(this, a_string);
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
