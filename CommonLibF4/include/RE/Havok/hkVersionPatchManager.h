#pragma once

#include "RE/Havok/hkReferencedObject.h"
#include "RE/Havok/hkSingleton.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hkVersionPatchManager :
		public hkReferencedObject,                 // 00
		public hkSingleton<hkVersionPatchManager>  // 10
	{
	public:
		static constexpr auto RTTI{ RTTI::hkVersionPatchManager };
		static constexpr auto VTABLE{ VTABLE::hkVersionPatchManager };

		class ClassWrapper;

		// members
		std::uint8_t unk10[0x50];  // 10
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
	 * A hkVersionPatchManager::ClassWrapper of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hkDefaultClassWrapper :
		public hkVersionPatchManager::ClassWrapper  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkDefaultClassWrapper };
		static constexpr auto VTABLE{ VTABLE::hkDefaultClassWrapper };

		// members
		std::uint8_t unk10[0x8];  // 10
	};
	static_assert(sizeof(hkDefaultClassWrapper) == 0x18);
}
