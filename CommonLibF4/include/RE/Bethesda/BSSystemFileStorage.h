#pragma once

#include "RE/Bethesda/BSStorage.h"
#include "RE/Bethesda/BSSystemFile.h"

namespace RE
{
	/**
	 * A BSStorage over a file on disk: 0x38 with the same offsets on all four runtimes. The constructor opens file with the
	 * access mode it is given and sets the three flags from it; Read and Write check them and clear ok on an error.
	 */
	class __declspec(novtable) BSSystemFileStorage :
		public BSStorage  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSSystemFileStorage };
		static constexpr auto VTABLE{ VTABLE::BSSystemFileStorage };

		// members
		BSSystemFile file;      // 20
		bool         readable;  // 30 - access mode read or read-write
		bool         writable;  // 31 - access mode read-write or write
		bool         ok;        // 32 - the file opened, and no read or write failed since
	};
	static_assert(sizeof(BSSystemFileStorage) == 0x38);
}
