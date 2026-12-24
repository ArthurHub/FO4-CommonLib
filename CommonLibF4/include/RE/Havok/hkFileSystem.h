#pragma once

#include "RE/Havok/hkReferencedObject.h"
#include "RE/Havok/hkSingleton.h"

namespace RE
{
	class hkStreamWriter;
	/**
	 * A hkReferencedObject of the engine's. It adds no fields to hkReferencedObject.
	 */
	class __declspec(novtable) hkFileSystem :
		public hkReferencedObject,        // 00
		public hkSingleton<hkFileSystem>  // 10
	{
	public:
		static constexpr auto RTTI{ RTTI::hkFileSystem };
		static constexpr auto VTABLE{ VTABLE::hkFileSystem };

		// add
		virtual void OpenReader();      // 04 - PDB: hkWin32FileSystem::openReader(char*,hkFileSystem::OpenFlags)
		virtual void OpenWriter();      // 05 - PDB: hkWin32FileSystem::openWriter(char*,hkFileSystem::OpenFlags)
		virtual void Unk_06();          // 06
		virtual void Unk_07();          // 07
		virtual void Stat();            // 08 - PDB: hkWin32FileSystem::stat(char*,hkFileSystem::Entry&)
		virtual void CreateIterator();  // 09 - PDB: hkWin32FileSystem::createIterator(char*,char*)
	};
	static_assert(sizeof(hkFileSystem) == 0x10);

	/**
	 * A hkFileSystem of the engine's. It adds no fields to hkFileSystem.
	 */
	class __declspec(novtable) hkWin32FileSystem :
		public hkFileSystem  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkWin32FileSystem };
		static constexpr auto VTABLE{ VTABLE::hkWin32FileSystem };
	};
	static_assert(sizeof(hkWin32FileSystem) == 0x10);

	/**
	 * A hkWin32FileSystem of the engine's. It adds no fields to hkWin32FileSystem.
	 */
	class __declspec(novtable) HavokStreambufFactory :
		public hkWin32FileSystem  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::HavokStreambufFactory };
		static constexpr auto VTABLE{ VTABLE::HavokStreambufFactory };

		// add
		virtual hkStreamWriter* OpenWriter(const char* a_name);  // 0A
	};
	static_assert(sizeof(HavokStreambufFactory) == 0x10);
}
