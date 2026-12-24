#pragma once

#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's. It adds no fields to hkReferencedObject.
	 */
	class __declspec(novtable) hkClassNameRegistry :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkClassNameRegistry };
		static constexpr auto VTABLE{ VTABLE::hkClassNameRegistry };

		// add
		virtual void Unk_04();          // 04
		virtual void GetClassByName();  // 05 - PDB: hkStaticClassNameRegistry::getClassByName(char*)
		virtual void GetClasses();      // 06 - PDB: hkDynamicClassNameRegistry::getClasses(hkArray<hkClass*,hkContainerHeapAllocator>&)
	};
	static_assert(sizeof(hkClassNameRegistry) == 0x10);

	/**
	 * A hkClassNameRegistry of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hkDynamicClassNameRegistry :
		public hkClassNameRegistry  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkDynamicClassNameRegistry };
		static constexpr auto VTABLE{ VTABLE::hkDynamicClassNameRegistry };

		// add
		virtual void Unk_07();         // 07
		virtual void RegisterClass();  // 08 - PDB: hkDynamicClassNameRegistry::registerClass(hkClass*,char*)
		virtual void RegisterList();   // 09 - PDB: hkDynamicClassNameRegistry::registerList(hkClass**)
		virtual void Unk_0A();         // 0A
		virtual void Merge();          // 0B - PDB: hkDynamicClassNameRegistry::merge(hkStringMap<hkClass*,hkContainerHeapAllocator>&)

		// members
		std::uint8_t unk10[0x20];  // 10
	};
	static_assert(sizeof(hkDynamicClassNameRegistry) == 0x30);

	/**
	 * A hkClassNameRegistry of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hkStaticClassNameRegistry :
		public hkClassNameRegistry  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkStaticClassNameRegistry };
		static constexpr auto VTABLE{ VTABLE::hkStaticClassNameRegistry };

		// members
		std::uint8_t unk10[0x18];  // 10
	};
	static_assert(sizeof(hkStaticClassNameRegistry) == 0x28);
}
