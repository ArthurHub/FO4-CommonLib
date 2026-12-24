#pragma once

#include "RE/Bethesda/BSFixedString.h"
#include "RE/Bethesda/BSTHashMap.h"
#include "RE/Bethesda/BSTSmartPointer.h"

namespace RE
{
	namespace BSScript
	{
		class IVMSaveLoadInterface;
		class ObjectTypeInfo;
		class StructTypeInfo;

		namespace Internal
		{
			class WritableTypeTable
			{
			public:
				/**
				 * Adds a_type and its parents to the save's type table, their names to its string table (a_saveLoad's).
				 */
				void AddToTypeTable(BSTSmartPointer<ObjectTypeInfo>& a_type, IVMSaveLoadInterface& a_saveLoad)
				{
					using func_t = decltype(&WritableTypeTable::AddToTypeTable);
					static REL::Relocation<func_t> func{ REL::RelocationID(1432949, 2314820) };  // VR: checked
					return func(this, a_type, a_saveLoad);
				}

				// members
				BSTScrapHashMap<BSFixedString, BSTSmartPointer<ObjectTypeInfo>>* objectTypeMap;  // 00
				BSTScrapHashMap<BSFixedString, BSTSmartPointer<StructTypeInfo>>* structTypeMap;  // 08
			};
			static_assert(sizeof(WritableTypeTable) == 0x10);
		}
	}
}
