#pragma once

#include "RE/Bethesda/BSSystemFile.h"
#include "RE/NetImmerse/NiBinaryStream.h"

namespace RE
{
	class __declspec(novtable) NiMemStream :
		public NiBinaryStream  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NiMemStream };
		static constexpr auto VTABLE{ VTABLE::NiMemStream };

		enum class OpenMode;

		/**
		 * Hands the stream's buffer out: bufferTaken is set, so the destructor leaves the buffer to the caller.
		 */
		[[nodiscard]] void* Str() noexcept
		{
			bufferTaken = true;
			return buffer;
		}

		// members
		void*       buffer;           // 10
		std::size_t pos;              // 18
		std::size_t bufferAllocSize;  // 20
		std::size_t currentFilePos;   // 28
		bool        good;             // 30
		bool        bufferTaken;      // 31 - the buffer has been handed out, so the destructor leaves it
	};
	static_assert(sizeof(NiMemStream) == 0x38);
}
