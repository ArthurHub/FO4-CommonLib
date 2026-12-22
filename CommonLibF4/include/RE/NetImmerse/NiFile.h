#pragma once

#include "RE/Bethesda/BSSystemFile.h"
#include "RE/NetImmerse/NiBinaryStream.h"

namespace RE
{
	class __declspec(novtable) NiFile :
		public NiBinaryStream  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NiFile };
		static constexpr auto VTABLE{ VTABLE::NiFile };

		enum class OpenMode : std::int32_t
		{
			kReadOnly,
			kWriteOnly,
			kAppendOnly,
			kReadWrite,
		};

		using NiBinaryStream::Seek;

		// add
		virtual void          Seek(std::int64_t a_offset, std::int32_t a_origin);  // 07
		virtual std::uint64_t GetFileSize();                                       // 08

		/**
		 * Reads up to a_bytes from the file into a_buffer, past the stream's buffer, and moves currentFilePos on;
		 * returns the bytes read.
		 */
		std::size_t DiskRead(void* a_buffer, std::size_t a_bytes)
		{
			using func_t = decltype(&NiFile::DiskRead);
			static REL::Relocation<func_t> func{ REL::RelocationID(274551, 2268565) };  // VR: checked
			return func(this, a_buffer, a_bytes);
		}

		// members
		std::size_t                          bufferAllocSize;  // 10
		std::size_t                          bufferReadSize;   // 18
		std::size_t                          pos;              // 20
		std::size_t                          currentFilePos;   // 28
		char*                                buffer;           // 30
		BSSystemFile                         systemFile;       // 38
		REX::EnumSet<OpenMode, std::int32_t> mode;             // 48
		bool                                 good;             // 4C
	};
	static_assert(sizeof(NiFile) == 0x50);
}
