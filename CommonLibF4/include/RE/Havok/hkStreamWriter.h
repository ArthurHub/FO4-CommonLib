#pragma once

#include "RE/Havok/hkArray.h"
#include "RE/Havok/hkBaseTypes.h"
#include "RE/Havok/hkReferencedObject.h"
#include "RE/Havok/hkStreamReader.h"

namespace RE
{
	class hkMemoryAllocator;
	class hkMemoryTrack;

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

	/**
	 * A hkStreamWriter of the engine's.
	 */
	class __declspec(novtable) hkMemoryTrackStreamWriter :
		public hkStreamWriter  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkMemoryTrackStreamWriter };
		static constexpr auto VTABLE{ VTABLE::hkMemoryTrackStreamWriter };

		enum class Ownership : std::int32_t
		{
			kTake = 0,  // deletes the target with itself
			kBorrow = 1
		};

		// add
		virtual void Unk_0B();  // 0B

		// members
		hkMemoryTrack* track;      // 10
		Ownership      ownership;  // 18
		std::uint32_t  pad1C;      // 1C
	};
	static_assert(sizeof(hkMemoryTrackStreamWriter) == 0x20);

	/**
	 * A hkStreamWriter of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) HavokFileStreambufWriter :
		public hkStreamWriter  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::HavokFileStreambufWriter };
		static constexpr auto VTABLE{ VTABLE::HavokFileStreambufWriter };

		// members
		std::uint8_t unk10[0x10];  // 10
	};
	static_assert(sizeof(HavokFileStreambufWriter) == 0x20);

	/**
	 * A hkStreamWriter of the engine's.
	 */
	class __declspec(novtable) hkBufferedStreamWriter :
		public hkStreamWriter  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkBufferedStreamWriter };
		static constexpr auto VTABLE{ VTABLE::hkBufferedStreamWriter };

		// members
		hkStreamWriter* stream;          // 10
		char*           buffer;          // 18
		std::int32_t    bufferSize;      // 20
		std::int32_t    bufferCapacity;  // 24
		hkBool          ownsBuffer;      // 28
		std::uint8_t    pad29[7];        // 29
	};
	static_assert(sizeof(hkBufferedStreamWriter) == 0x30);

	/**
	 * A hkStreamWriter of the engine's.
	 */
	class __declspec(novtable) hkWin32StreamWriter :
		public hkStreamWriter  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkWin32StreamWriter };
		static constexpr auto VTABLE{ VTABLE::hkWin32StreamWriter };

		// members
		void* handle;  // 10 - the Win32 file handle
	};
	static_assert(sizeof(hkWin32StreamWriter) == 0x18);

	/**
	 * A stream writer that computes a CRC of type T with the polynomial Polynomial over what is written. It adds no
	 * virtual function; hkCrcStreamWriter<std::uint32_t, 0xEDB88320> is 0x18 by its own Havok sized delete.
	 */
	template <class T, T Polynomial>
	class __declspec(novtable) hkCrcStreamWriter :
		public hkStreamWriter  // 00
	{
	public:
		// members
		T crc;  // 10
	};
	static_assert(sizeof(hkCrcStreamWriter<std::uint32_t, 0xEDB88320>) == 0x18);

	/**
	 * A hkCrcStreamWriter of the engine's. It adds no fields to hkCrcStreamWriter<std::uint32_t, 0xEDB88320>.
	 */
	class __declspec(novtable) hkCrc32StreamWriter :
		public hkCrcStreamWriter<std::uint32_t, 0xEDB88320>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkCrc32StreamWriter };
		static constexpr auto VTABLE{ VTABLE::hkCrc32StreamWriter };
	};
	static_assert(sizeof(hkCrc32StreamWriter) == 0x18);

	/**
	 * A hkStreamWriter of the engine's.
	 */
	class __declspec(novtable) hkArrayStreamWriter :
		public hkStreamWriter  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkArrayStreamWriter };
		static constexpr auto VTABLE{ VTABLE::hkArrayStreamWriter };

		enum class Ownership : std::int32_t
		{
			kTake = 0,  // deletes the target with itself
			kBorrow = 1
		};

		// add
		virtual void Clear();  // 0B - PDB: hkArrayStreamWriter::clear(void)

		// members
		hkArrayBase<char>* array;      // 10
		hkMemoryAllocator* allocator;  // 18 - what the array grows from
		std::int32_t       offset;     // 20
		Ownership          ownership;  // 24
	};
	static_assert(sizeof(hkArrayStreamWriter) == 0x28);

	/**
	 * A hkStreamWriter of the engine's.
	 */
	class __declspec(novtable) hkOffsetOnlyStreamWriter :
		public hkStreamWriter  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkOffsetOnlyStreamWriter };
		static constexpr auto VTABLE{ VTABLE::hkOffsetOnlyStreamWriter };

		// members
		std::int32_t offset;     // 10
		std::int32_t eofOffset;  // 14
	};
	static_assert(sizeof(hkOffsetOnlyStreamWriter) == 0x18);

	/**
	 * A hkStreamWriter of the engine's.
	 */
	class __declspec(novtable) hkSubStreamWriter :
		public hkStreamWriter  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkSubStreamWriter };
		static constexpr auto VTABLE{ VTABLE::hkSubStreamWriter };

		// members
		hkStreamWriter* childStream;  // 10
		std::int32_t    startOffset;  // 18
		std::uint32_t   pad1C;        // 1C
	};
	static_assert(sizeof(hkSubStreamWriter) == 0x20);

	/**
	 * A hkStreamWriter of the engine's.
	 */
	class __declspec(novtable) hkVdbCommandWriter :
		public hkStreamWriter  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkVdbCommandWriter };
		static constexpr auto VTABLE{ VTABLE::hkVdbCommandWriter };

		// members
		hkArray<char>   buffer;    // 10 - from the debug allocator
		hkStreamWriter* writer;    // 20
		std::int32_t    writePos;  // 28
		std::uint8_t    command;   // 2C
		std::uint8_t    pad2D[3];  // 2D
	};
	static_assert(sizeof(hkVdbCommandWriter) == 0x30);
}
