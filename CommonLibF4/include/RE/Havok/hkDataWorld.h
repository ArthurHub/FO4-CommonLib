#pragma once

#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's. It adds no fields to hkReferencedObject.
	 */
	class __declspec(novtable) hkDataWorld :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkDataWorld };
		static constexpr auto VTABLE{ VTABLE::hkDataWorld };

		// add
		virtual void NewClass();                 // 04 - PDB: hkDataWorldDict::newClass(hkDataClass::Cinfo&)
		virtual void NewObject();                // 05 - PDB: hkDataWorldDict::newObject(hkDataClass&,bool)
		virtual void NewArray();                 // 06 - PDB: hkDataWorldDict::newArray(hkDataObject&,_hkDataObject_MemberHandle*,hkDataClass_MemberInfo&)
		virtual void GetType();                  // 07 - returns a 4-byte class: 0 native, 1 dict
		virtual void GetContents();              // 08 - PDB: hkDataWorldDict::getContents(void)
		virtual void FindAllClasses();           // 09 - PDB: hkDataWorldDict::findAllClasses(hkArray<hkDataClassImpl*,hkContainerTempAllocator>&)
		virtual void FindClass();                // 0A - PDB: hkDataWorldDict::findClass(char*)
		virtual void FindObject();               // 0B - PDB: hkDataWorldNative::findObject(hkDataObject_Handle&)
		virtual void GetTypeManager();           // 0C
		virtual void RenameClass();              // 0D - PDB: hkDataWorldDict::renameClass(hkDataClass&,char*)
		virtual void RemoveClass();              // 0E - PDB: hkDataWorldDict::removeClass(hkDataClass&)
		virtual void SetClassVersion();          // 0F - PDB: hkDataWorldDict::setClassVersion(hkDataClass&,int)
		virtual void SetClassParent();           // 10 - PDB: hkDataWorldDict::setClassParent(hkDataClass&,hkDataClass&)
		virtual void AddClassMember();           // 11 - PDB: hkDataWorldDict::addClassMember(hkDataClass&,char*,hkTypeManager::Type*,void*)
		virtual void SetClassMemberDefault();    // 12 - PDB: hkDataWorldDict::setClassMemberDefault(hkDataClass&,char*,void*)
		virtual void RenameClassMember();        // 13 - PDB: hkDataWorldDict::renameClassMember(hkDataClass&,char*,char*)
		virtual void RemoveClassMember();        // 14 - PDB: hkDataWorldDict::removeClassMember(hkDataClass&,char*)
		virtual void FindObjectsByBaseClass();   // 15 - PDB: hkDataWorldDict::findObjectsByBaseClass(char*,hkArray<hkDataObjectImpl*,hkContainerTempAllocator>&)
		virtual void FindObjectsByExactClass();  // 16 - PDB: hkDataWorldDict::findObjectsByExactClass(char*,hkArray<hkDataObjectImpl*,hkContainerTempAllocator>&)
		virtual void CastObject();               // 17 - takes two arguments
		virtual void CopyClassFromWorld();       // 18 - takes two arguments
	};
	static_assert(sizeof(hkDataWorld) == 0x10);

	/**
	 * A hkDataWorld of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hkDataWorldDict :
		public hkDataWorld  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkDataWorldDict };
		static constexpr auto VTABLE{ VTABLE::hkDataWorldDict };

		// members
		std::uint8_t unk10[0x110];  // 10
	};
	static_assert(sizeof(hkDataWorldDict) == 0x120);

	/**
	 * A hkDataWorld of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hkDataWorldNative :
		public hkDataWorld  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkDataWorldNative };
		static constexpr auto VTABLE{ VTABLE::hkDataWorldNative };

		// add
		virtual void GetTypeFromMemberType();  // 19

		// members
		std::uint8_t unk10[0x158];  // 10
	};
	static_assert(sizeof(hkDataWorldNative) == 0x168);
}
