#pragma once

#include "RE/Havok/hkReferencedObject.h"
#include "RE/Havok/hkSingleton.h"

namespace RE
{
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
		virtual void Unk_04();  // 04
		virtual void Unk_05();  // 05
		virtual void Unk_06();  // 06
		virtual void Unk_07();  // 07
		virtual void Unk_08();  // 08
		virtual void Unk_09();  // 09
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
		virtual void Unk_0A();  // 0A - HavokStreambufFactory::openWriter
	};
	static_assert(sizeof(HavokStreambufFactory) == 0x10);
}
