#pragma once

#include "RE/Bethesda/BSFixedString.h"
#include "RE/Bethesda/BSTHashMap.h"
#include "RE/Bethesda/BSTObjectArena.h"

namespace RE
{
	class BSStorage;

	namespace BSScript
	{
		namespace Internal
		{
			enum class StringIndexSize;

			class WritableStringTable
			{
			public:
				/**
				 * Adds a_string to the table unless it is there already. The table exists only while a save is
				 * written.
				 */
				void AddToStringTable(const BSFixedString& a_string)
				{
					using func_t = decltype(&WritableStringTable::AddToStringTable);
					static REL::Relocation<func_t> func{ REL::RelocationID(178219, 2314802) };  // VR: checked
					return func(this, a_string);
				}

				/**
				 * Writes the table to a save: the count, then each string. False when a write fails.
				 */
				bool Write(BSStorage& a_storage)
				{
					using func_t = decltype(&WritableStringTable::Write);
					static REL::Relocation<func_t> func{ REL::VariantID(1387067, 2314804, 0x26DCFC0) };  // VR: checked
					return func(this, a_storage);
				}

				/**
				 * Writes the index a_string has in the table. False when the table hasn't got it or the write fails.
				 */
				bool WriteString(BSStorage& a_storage, const BSFixedString& a_string)
				{
					using func_t = decltype(&WritableStringTable::WriteString);
					static REL::Relocation<func_t> func{ REL::RelocationID(934731, 2314805) };  // VR: checked
					return func(this, a_storage, a_string);
				}

				// members
				msvc::unique_ptr<BSTObjectArena<BSFixedString>>                 stringTable;         // 00
				msvc::unique_ptr<BSTScrapHashMap<BSFixedString, std::uint32_t>> stringReferenceMap;  // 08
				REX::EnumSet<StringIndexSize, std::int32_t>                     indexSize;           // 10
			};
			static_assert(sizeof(WritableStringTable) == 0x18);
		}
	}
}
