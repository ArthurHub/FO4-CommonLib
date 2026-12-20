#pragma once

#include "RE/Havok/hkBaseTypes.h"
#include "RE/Havok/hkReferencedObject.h"
#include "RE/Havok/hkStreamReader.h"

namespace RE
{
	/**
	 * Where Havok writes to. A mod can derive its own: it is counted from 1 and deleted with its own delete.
	 */
	class __declspec(novtable) hkStreamWriter :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkStreamWriter };
		static constexpr auto VTABLE{ VTABLE::hkStreamWriter };

		using SeekWhence = hkSeekableStreamReader::SeekWhence;

		hkStreamWriter() { memSizeAndRefCount = 0xFFFF0001; }

		// add
		virtual hkBool       IsOk() const = 0;                                                                                                          // 04
		virtual std::int32_t Write(const void* a_buffer, std::int32_t a_numBytes) = 0;                                                                  // 05 - the number of bytes written
		virtual void         Flush() {}                                                                                                                 // 06
		virtual hkBool       SeekTellSupported() const { return false; }                                                                                // 07
		virtual hkResult     Seek([[maybe_unused]] std::int32_t a_offset, [[maybe_unused]] SeekWhence a_whence) { return { hkResultEnum::kFailure }; }  // 08
		virtual std::int32_t Tell() const { return -1; }                                                                                                // 09
		virtual hkBool       IsBuffered() const { return false; }                                                                                       // 0A
	};
	static_assert(sizeof(hkStreamWriter) == 0x10);
}
