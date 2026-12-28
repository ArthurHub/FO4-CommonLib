#pragma once

#include "RE/Bethesda/BSFixedString.h"

namespace RE
{
	class Actor;
	class BGSSaveLoadFile;
	class TESForm;
	class TESObjectREFR;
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
		static constexpr REL::RelocationID ConstructorID{ 1506873, 2228258 };  // VR: checked
		static constexpr REL::RelocationID DestructorID{ 1240703, 2228259 };   // VR: checked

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
			static REL::Relocation<func_t> func{ REL::RelocationID(1413062, 2228260) };  // VR: tested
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
		 * Reads a string SaveString wrote into a_string, which must hold its characters and a terminator, and returns it;
		 * null has the function allocate the string. Named LoadStringA, as the game's own symbols have it: Windows' LoadString macro renames LoadString.
		 */
		[[nodiscard]] char* LoadStringA(char* a_string)
		{
			using func_t = char* (BGSLoadGameBuffer::*)(char*);
			static REL::Relocation<func_t> func{ REL::RelocationID(947002, 2228266) };  // VR: verified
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

	/**
	 * A BGSLoadGameBuffer of the engine's. It adds no fields.
	 */
	class __declspec(novtable) TempLoadGameBuffer :
		public BGSLoadGameBuffer  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::TempLoadGameBuffer };
		static constexpr auto VTABLE{ VTABLE::TempLoadGameBuffer };
	};
	static_assert(sizeof(TempLoadGameBuffer) == 0x28);

	/**
	 * The form a change-form record is loaded into: its ID at 00 and, once resolved, the form at 10. Its own code
	 * reaches the flags at 20, so it is 0x28 and BGSLoadFormBuffer (0x50) adds nothing after it.
	 */
	class BGSLoadFormData
	{
	public:
		/**
		 * The form as a reference, or null: resolves the form ID once when flag 2 at 20 is set and keeps the form at 10.
		 */
		[[nodiscard]] TESObjectREFR* GetReference()
		{
			using func_t = decltype(&BGSLoadFormData::GetReference);
			static REL::Relocation<func_t> func{ REL::RelocationID(1482394, 2228253) };  // VR: tested
			return func(this);
		}

		/**
		 * The form as an actor (form type 0x41), or null; resolves it as GetReference does.
		 */
		[[nodiscard]] Actor* GetActor()
		{
			using func_t = decltype(&BGSLoadFormData::GetActor);
			static REL::Relocation<func_t> func{ REL::RelocationID(511293, 2228254) };  // VR: tested
			return func(this);
		}

		// members
		std::uint32_t formID;            // 00
		std::uint32_t dataSize;          // 04
		std::uint32_t uncompressedSize;  // 08
		TESForm*      form;              // 10
		std::uint32_t changeFlags;       // 18
		std::uint32_t oldChangeFlags;    // 1C
		std::uint16_t flags;             // 20 - bit 1: resolve formID when form is null
		std::uint8_t  formInfo;          // 22
		std::uint8_t  version;           // 23
	};
	static_assert(sizeof(BGSLoadFormData) == 0x28);
	static_assert(offsetof(BGSLoadFormData, form) == 0x10);

	/**
	 * The buffer a form's change record is read from (TESForm::LoadGame and its kin take one): a BGSLoadGameBuffer
	 * and the BGSLoadFormData at 28. Allocated 0x50 on all four runtimes; it adds no fields.
	 */
	class __declspec(novtable) BGSLoadFormBuffer :
		public BGSLoadGameBuffer,  // 00
		public BGSLoadFormData     // 28
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSLoadFormBuffer };
		static constexpr auto VTABLE{ VTABLE::BGSLoadFormBuffer };
	};
	static_assert(sizeof(BGSLoadFormBuffer) == 0x50);
}
