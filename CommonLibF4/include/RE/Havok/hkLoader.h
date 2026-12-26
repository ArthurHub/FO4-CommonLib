#pragma once

#include "RE/Havok/hkArray.h"
#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	class hkClass;
	class hkResource;
	class hkRootLevelContainer;
	class hkStreamReader;
	class hkTypeInfoRegistry;

	class __declspec(novtable) hkLoader :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkLoader };
		static constexpr auto VTABLE{ VTABLE::hkLoader };

		// add: a_reader's or the file's top object, null when it can't be read. a_finish gives the classes' vtables; without
		// it the game's hkBuiltinTypeRegistry does. The loader owns what it loaded: the object is gone with the loader.
		// The compiler gives the overload declared last the lowest slot.
		virtual hkRootLevelContainer* Load(const char* a_file);                                                              // 0B
		virtual hkRootLevelContainer* Load(hkStreamReader* a_reader);                                                        // 0A
		virtual hkRootLevelContainer* Load(const char* a_file, hkTypeInfoRegistry* a_finish);                                // 09
		virtual hkRootLevelContainer* Load(hkStreamReader* a_reader, hkTypeInfoRegistry* a_finish);                          // 08
		virtual void*                 Load(const char* a_file, const hkClass& a_class);                                      // 07
		virtual void*                 Load(hkStreamReader* a_reader, const hkClass& a_class);                                // 06
		virtual void*                 Load(const char* a_file, const hkClass& a_class, hkTypeInfoRegistry* a_finish);        // 05
		virtual void*                 Load(hkStreamReader* a_reader, const hkClass& a_class, hkTypeInfoRegistry* a_finish);  // 04

		// members
		hkArray<hkResource*> loadedData;  // 10 - each with a reference
	};
	static_assert(sizeof(hkLoader) == 0x20);
}
