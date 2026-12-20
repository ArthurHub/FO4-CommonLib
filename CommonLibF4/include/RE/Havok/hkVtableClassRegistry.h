#pragma once

#include "RE/Havok/hkArray.h"
#include "RE/Havok/hkMap.h"
#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	class hkClass;

	/**
	 * Finds the reflection data of an object by its vtable.
	 */
	class __declspec(novtable) hkVtableClassRegistry :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkVtableClassRegistry };
		static constexpr auto VTABLE{ VTABLE::hkVtableClassRegistry };

		[[nodiscard]] static hkVtableClassRegistry* GetSingleton()
		{
			static REL::Relocation<hkVtableClassRegistry**> singleton{ REL::RelocationID(1281220, 2702926) };  // VR: tested
			return *singleton;
		}

		// add
		virtual void           RegisterVtable(const void* a_vtable, const hkClass* a_class);  // 04
		virtual const hkClass* GetClassFromVtable(const void* a_vtable) const;                // 05 - nullptr when there is none
		virtual const hkClass* GetClassFromVirtualInstance(const void* a_object) const;       // 06
		virtual void           GetClasses(hkArray<const hkClass*>& a_classes) const;          // 07 - puts them behind what is there

		// members
		hkPointerMap<const void*, const hkClass*> vtableToClass;  // 10
	};
	static_assert(sizeof(hkVtableClassRegistry) == 0x20);
}
