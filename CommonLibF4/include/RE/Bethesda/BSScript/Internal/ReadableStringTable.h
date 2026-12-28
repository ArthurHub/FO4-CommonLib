#pragma once

#include "RE/Bethesda/BSContainer.h"
#include "RE/Bethesda/BSFixedString.h"
#include "RE/Bethesda/BSLock.h"
#include "RE/Bethesda/BSTArray.h"
#include "RE/Bethesda/BSTEvent.h"
#include "RE/Bethesda/BSTHashMap.h"
#include "RE/Bethesda/BSTObjectArena.h"
#include "RE/Bethesda/BSTSmartPointer.h"
#include "RE/Bethesda/BSTTuple.h"
#include "RE/Bethesda/MemoryManager.h"

namespace RE
{
	class BSStorage;

	namespace BSScript
	{
		namespace Internal
		{
			enum class StringIndexSize
			{
				kSmall,
				kLarge
			};

			class ReadableStringTable
			{
			public:
				class StringEntry
				{
				public:
					// members
					const char*   originalData;     // 00
					BSFixedString convertedString;  // 08
				};
				static_assert(sizeof(StringEntry) == 0x10);

				class StringTableScrapPage
				{
				public:
					/**
					 * Reads a string of a_length bytes to the page's free part and points a_entry at it. False when the storage can't be read.
					 * It doesn't check that the page has the room. 1.10.984 and later have it inlined where the table is read: a hook on it
					 * sees nothing there.
					 */
					bool ReadStringIntoBuffer(BSStorage& a_storage, std::uint32_t a_length, StringEntry& a_entry)
					{
						using func_t = decltype(&StringTableScrapPage::ReadStringIntoBuffer);
						static REL::Relocation<func_t> func{ REL::RelocationID(1442270, 2314798) };  // VR: checked
						return func(this, a_storage, a_length, a_entry);
					}

					// members
					char              buffer[0x1000];  // 0000
					char*             curr;            // 1000
					const char* const end;             // 1008
				};
				static_assert(sizeof(StringTableScrapPage) == 0x1010);

				// members
				msvc::unique_ptr<BSTObjectArena<StringTableScrapPage, BSTObjectArenaScrapAlloc, 1>> scrapPages;  // 00
				msvc::unique_ptr<BSScrapArray<StringEntry>>                                         entries;     // 08
				REX::EnumSet<StringIndexSize, std::int32_t>                                         indexSize;   // 10
			};
			static_assert(sizeof(ReadableStringTable) == 0x18);
		}
	}
}
