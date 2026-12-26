#pragma once

#include "RE/Havok/hkArray.h"
#include "RE/Havok/hkBaseTypes.h"
#include "RE/Havok/hkClass.h"
#include "RE/Havok/hkContainerTempAllocator.h"
#include "RE/Havok/hkDataObjectImpl.h"
#include "RE/Havok/hkReferencedObject.h"
#include "RE/Havok/hkTypeManager.h"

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

		enum class DataWorldType : std::int32_t
		{
			kNative = 0,
			kDict = 1
		};

		// add
		virtual hkDataClassImpl*                    NewClass(const hkDataClass::Cinfo& a_info);                                                                          // 04 - nullptr on a native world
		virtual hkDataObjectImpl*                   NewObject(const hkDataClass& a_class, bool a_createdDuringPatching);                                                 // 05
		virtual hkDataArrayImpl*                    NewArray(hkDataObject& a_object, _hkDataObject_MemberHandle* a_handle, const hkDataClass_MemberInfo& a_info);        // 06
		virtual hkEnum<DataWorldType, std::int32_t> GetType();                                                                                                           // 07
		virtual hkDataObject                        GetContents();                                                                                                       // 08
		virtual void                                FindAllClasses(hkArray<hkDataClassImpl*, hkContainerTempAllocator>& a_result);                                       // 09
		virtual hkDataClassImpl*                    FindClass(const char* a_name);                                                                                       // 0A
		virtual hkDataObject                        FindObject(const hkDataObject_Handle& a_handle);                                                                     // 0B
		virtual hkTypeManager&                      GetTypeManager();                                                                                                    // 0C
		virtual void                                RenameClass(hkDataClass& a_class, const char* a_newName);                                                            // 0D
		virtual void                                RemoveClass(hkDataClass& a_class);                                                                                   // 0E
		virtual void                                SetClassVersion(hkDataClass& a_class, std::int32_t a_version);                                                       // 0F
		virtual void                                SetClassParent(hkDataClass& a_class, hkDataClass& a_parent);                                                         // 10
		virtual void                                AddClassMember(hkDataClass& a_class, const char* a_name, const hkTypeManager::Type* a_type, const void* a_default);  // 11
		virtual void                                SetClassMemberDefault(hkDataClass& a_class, const char* a_name, const void* a_default);                              // 12
		virtual void                                RenameClassMember(hkDataClass& a_class, const char* a_oldName, const char* a_newName);                               // 13
		virtual void                                RemoveClassMember(hkDataClass& a_class, const char* a_name);                                                         // 14
		virtual void                                FindObjectsByBaseClass(const char* a_className, hkArray<hkDataObjectImpl*, hkContainerTempAllocator>& a_result);     // 15
		virtual void                                FindObjectsByExactClass(const char* a_className, hkArray<hkDataObjectImpl*, hkContainerTempAllocator>& a_result);    // 16
		virtual void                                CastObject(hkDataObject& a_object, hkDataClass& a_class);                                                            // 17
		virtual hkDataClassImpl*                    CopyClassFromWorld(const char* a_name, hkDataWorld& a_world);                                                        // 18 - nullptr on a native world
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
		virtual const hkTypeManager::Type* GetTypeFromMemberType(std::int32_t a_type, std::int32_t a_subtype, const hkClass* a_class);  // 19 - two hkClassMember::Type

		// members
		std::uint8_t unk10[0x158];  // 10
	};
	static_assert(sizeof(hkDataWorldNative) == 0x168);
}
