#pragma once

#include "RE/Havok/hkBaseTypes.h"
#include "RE/Havok/hkRefPtr.h"
#include "RE/Havok/hkReferencedObject.h"
#include "RE/Havok/hkStreamReader.h"

namespace RE
{
	/**
	 * Reads numbers from a stream, with their bytes turned around if need be.
	 */
	class __declspec(novtable) hkIArchive :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkIArchive };
		static constexpr auto VTABLE{ VTABLE::hkIArchive };

		[[nodiscard]] bool IsOk() const { return reader && reader->IsOk(); }

		// members
		hkRefPtr<hkStreamReader> reader;    // 10
		hkBool                   byteSwap;  // 18
	};
	static_assert(sizeof(hkIArchive) == 0x20);

	class __declspec(novtable) hkDisplaySerializeIStream :
		public hkIArchive  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkDisplaySerializeIStream };
		static constexpr auto VTABLE{ VTABLE::hkDisplaySerializeIStream };
	};
	static_assert(sizeof(hkDisplaySerializeIStream) == 0x20);
}
