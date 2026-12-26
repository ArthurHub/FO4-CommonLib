#pragma once

#include "RE/Havok/hkArray.h"
#include "RE/Havok/hkCriticalSection.h"
#include "RE/Havok/hkMap.h"
#include "RE/Havok/hkReferencedObject.h"
#include "RE/Havok/hkSingleton.h"

namespace RE
{
	class hkClassNameRegistry;
	class hkDataClassImpl;
	class hkDataWorld;

	/**
	 * A hkReferencedObject of the engine's.
	 */
	class __declspec(novtable) hkVersionPatchManager :
		public hkReferencedObject,                 // 00
		public hkSingleton<hkVersionPatchManager>  // 10
	{
	public:
		static constexpr auto RTTI{ RTTI::hkVersionPatchManager };
		static constexpr auto VTABLE{ VTABLE::hkVersionPatchManager };

		class ClassWrapper;

		/**
		 * The change of one class between two versions; a null name on one side is a class that came or went.
		 */
		struct PatchInfo
		{
		public:
			// members
			const char*   oldName;        // 00
			const char*   newName;        // 08
			std::int32_t  oldVersion;     // 10
			std::int32_t  newVersion;     // 14
			const void*   components;     // 18
			std::int32_t  numComponents;  // 20
			std::uint32_t pad24;          // 24
		};
		static_assert(sizeof(PatchInfo) == 0x28);

		// members
		void*                                     uidFromClassVersion;  // 10
		hkArray<const PatchInfo*>                 patchInfos;           // 18
		hkPointerMap<std::uint64_t, std::int32_t> patchIndexFromUid;    // 28
		hkCriticalSection                         section;              // 38
	};
	static_assert(sizeof(hkVersionPatchManager) == 0x60);

	/**
	 * A hkReferencedObject of the engine's. It adds no fields to hkReferencedObject.
	 */
	class __declspec(novtable) hkVersionPatchManager::ClassWrapper :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkVersionPatchManager__ClassWrapper };
		static constexpr auto VTABLE{ VTABLE::hkVersionPatchManager__ClassWrapper };

		// add
		virtual void WrapClass();  // 04 - PDB: hkDefaultClassWrapper::wrapClass(hkDataWorld*,char*)
	};
	static_assert(sizeof(hkVersionPatchManager::ClassWrapper) == 0x10);

	/**
	 * A hkVersionPatchManager::ClassWrapper of the engine's.
	 */
	class __declspec(novtable) hkDefaultClassWrapper :
		public hkVersionPatchManager::ClassWrapper  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkDefaultClassWrapper };
		static constexpr auto VTABLE{ VTABLE::hkDefaultClassWrapper };

		// members
		const hkClassNameRegistry* nameRegistry;  // 10 - a counted reference
	};
	static_assert(sizeof(hkDefaultClassWrapper) == 0x18);
}
