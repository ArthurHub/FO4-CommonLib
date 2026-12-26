#pragma once

#include "RE/Havok/hkArray.h"
#include "RE/Havok/hkBaseTypes.h"
#include "RE/Havok/hkRefPtr.h"
#include "RE/Havok/hkReferencedObject.h"
#include "RE/Havok/hkSingleton.h"
#include "RE/Havok/hkStringPtr.h"

namespace RE
{
	class hkStreamReader;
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

		enum class Result : std::int32_t
		{
			kOk = 0,
			kError = 1,
			kNotImplemented = 2
		};

		enum class OpenFlags : std::int32_t
		{
			kNone = 0,
			kBuffered = 1,
			kTruncate = 2,  // an existing file is emptied

			kDefaultRead = kBuffered,
			kDefaultWrite = kBuffered | kTruncate
		};

		/**
		 * A file or folder, as Stat and an Iterator give it.
		 */
		struct Entry
		{
		public:
			enum class Flag : std::uint32_t
			{
				kFile = 1,
				kFolder = 2,
				kUnknown = 4
			};

			// members
			hkFileSystem*                fileSystem;    // 00
			hkStringPtr                  path;          // 08
			std::uint64_t                modifiedTime;  // 10 - 0 when it isn't known
			std::int64_t                 size;          // 18 - in bytes
			hkFlags<Flag, std::uint32_t> flags;         // 20
		};
		static_assert(sizeof(Entry) == 0x28);

		struct Iterator
		{
		public:
			class Impl;

			// members
			hkRefPtr<hkFileSystem> fileSystem;  // 00
			const char*            wildcard;    // 08
			hkRefPtr<Impl>         impl;        // 10
			Entry                  entry;       // 18
			hkArray<hkStringPtr>   todo;        // 40 - folders still to visit
		};
		static_assert(sizeof(Iterator) == 0x50);

		// add
		virtual hkRefPtr<hkStreamReader> OpenReader(const char* a_name, OpenFlags a_flags);          // 04
		virtual hkRefPtr<hkStreamWriter> OpenWriter(const char* a_name, OpenFlags a_flags);          // 05
		virtual Result                   Remove(const char* a_path);                                 // 06
		virtual Result                   Mkdir(const char* a_path);                                  // 07
		virtual Result                   Stat(const char* a_path, Entry& a_entryOut);                // 08
		virtual hkRefPtr<Iterator::Impl> CreateIterator(const char* a_top, const char* a_wildcard);  // 09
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

	/**
	 * A folder's listing, as hkFileSystem::CreateIterator gives it.
	 */
	class __declspec(novtable) hkFileSystem::Iterator::Impl :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkFileSystem__Iterator__Impl };
		static constexpr auto VTABLE{ VTABLE::hkFileSystem__Iterator__Impl };

		// add
		virtual bool Advance(Entry& a_entryOut) = 0;  // 04 - false at the end
	};
	static_assert(sizeof(hkFileSystem::Iterator::Impl) == 0x10);
}
