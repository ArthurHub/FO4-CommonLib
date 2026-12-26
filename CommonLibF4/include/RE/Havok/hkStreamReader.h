#pragma once

#include "RE/Havok/hkBaseTypes.h"
#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	class hkMemoryTrack;
	class hkSeekableStreamReader;

	/**
	 * Where Havok reads from. A mod can derive its own: it is counted from 1 and deleted with its own delete.
	 */
	class __declspec(novtable) hkStreamReader :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkStreamReader };
		static constexpr auto VTABLE{ VTABLE::hkStreamReader };

		hkStreamReader() { memSizeAndRefCount = 0xFFFF0001; }

		// add
		virtual hkBool                  IsOk() const = 0;                                                                              // 04
		virtual std::int32_t            Read(void* a_buffer, std::int32_t a_numBytes) = 0;                                             // 05 - the number of bytes read
		virtual std::int32_t            Skip(std::int32_t a_numBytes);                                                                 // 06 - the number of bytes skipped
		virtual std::int32_t            Peek([[maybe_unused]] void* a_buffer, [[maybe_unused]] std::int32_t a_numBytes) { return 0; }  // 07
		virtual hkSeekableStreamReader* IsSeekTellSupported() { return nullptr; }                                                      // 08
	};
	static_assert(sizeof(hkStreamReader) == 0x10);

	/**
	 * Reads the bytes away, for a stream that has nothing better.
	 */
	inline std::int32_t hkStreamReader::Skip(std::int32_t a_numBytes)
	{
		char         buffer[0x200];
		std::int32_t left = a_numBytes;
		while (left > 0) {
			const auto read = Read(buffer, (std::min)(left, static_cast<std::int32_t>(sizeof(buffer))));
			if (read <= 0) {
				break;
			}
			left -= read;
		}
		return a_numBytes - left;
	}

	class __declspec(novtable) hkSeekableStreamReader :
		public hkStreamReader  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkSeekableStreamReader };
		static constexpr auto VTABLE{ VTABLE::hkSeekableStreamReader };

		enum class SeekWhence : std::int32_t
		{
			kSet = 0,
			kCur = 1,
			kEnd = 2
		};

		// override (hkStreamReader)
		hkSeekableStreamReader* IsSeekTellSupported() override { return this; }  // 08

		// add
		virtual hkResult     Seek(std::int32_t a_offset, SeekWhence a_whence) = 0;  // 09
		virtual std::int32_t Tell() const = 0;                                      // 0A
	};
	static_assert(sizeof(hkSeekableStreamReader) == 0x10);

	/**
	 * A hkSeekableStreamReader of the engine's.
	 */
	class __declspec(novtable) hkBufferedStreamReader :
		public hkSeekableStreamReader  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkBufferedStreamReader };
		static constexpr auto VTABLE{ VTABLE::hkBufferedStreamReader };

		// members
		hkStreamReader*         stream;          // 10
		hkSeekableStreamReader* seekStream;      // 18 - null when the stream can't seek
		char*                   bufferBegin;     // 20
		std::int32_t            bufferCurrent;   // 28
		std::int32_t            bufferSize;      // 2C
		std::int32_t            bufferCapacity;  // 30
		std::uint32_t           pad34;           // 34
	};
	static_assert(sizeof(hkBufferedStreamReader) == 0x38);

	/**
	 * A hkSeekableStreamReader of the engine's.
	 */
	class __declspec(novtable) hkStdioStreamReader :
		public hkSeekableStreamReader  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkStdioStreamReader };
		static constexpr auto VTABLE{ VTABLE::hkStdioStreamReader };

		// members
		void*        handle;    // 10 - a FILE*
		hkBool       isOk;      // 18
		std::uint8_t pad19[7];  // 19
	};
	static_assert(sizeof(hkStdioStreamReader) == 0x20);

	/**
	 * A hkStreamReader of the engine's.
	 */
	class __declspec(novtable) hkMemoryTrackStreamReader :
		public hkStreamReader  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkMemoryTrackStreamReader };
		static constexpr auto VTABLE{ VTABLE::hkMemoryTrackStreamReader };

		enum class MemoryType : std::int32_t
		{
			kCopy = 0,    // reads a copy of its own
			kTake = 1,    // frees the memory with itself
			kInPlace = 2  // the memory stays the caller's, and must outlive the reader
		};

		// members
		const hkMemoryTrack* track;                   // 10
		std::int32_t         overflowOffset;          // 18
		MemoryType           memoryType;              // 1C
		bool                 unloadSectorsAfterRead;  // 20
		std::uint8_t         pad21[7];                // 21
	};
	static_assert(sizeof(hkMemoryTrackStreamReader) == 0x28);

	/**
	 * A hkStreamReader of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hkReplayStreamReader :
		public hkStreamReader  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkReplayStreamReader };
		static constexpr auto VTABLE{ VTABLE::hkReplayStreamReader };

		// members
		std::uint8_t unk10[0x20];  // 10
	};
	static_assert(sizeof(hkReplayStreamReader) == 0x30);

	namespace BShkbHkxDB
	{
		/**
		 * A hkStreamReader of the engine's. Its fields are not mapped.
		 */
		class __declspec(novtable) StreamAdaptor :
			public hkStreamReader  // 00
		{
		public:
			static constexpr auto RTTI{ RTTI::BShkbHkxDB__StreamAdaptor };
			static constexpr auto VTABLE{ VTABLE::BShkbHkxDB__StreamAdaptor };

			// add
			virtual void Unk_09();  // 09
			virtual void Unk_0A();  // 0A
			virtual void Unk_0B();  // 0B
			virtual void Unk_0C();  // 0C

			// members
			std::uint8_t unk10[0x10];  // 10
		};
		static_assert(sizeof(StreamAdaptor) == 0x20);
	}

	/**
	 * A hkStreamReader of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) HavokFileStreambufReader :
		public hkStreamReader  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::HavokFileStreambufReader };
		static constexpr auto VTABLE{ VTABLE::HavokFileStreambufReader };

		// add
		virtual hkResult Seek(std::int32_t a_number, hkSeekableStreamReader::SeekWhence a_seekWhence);  // 09
		virtual void     Unk_0A();                                                                      // 0A
		virtual void     Unk_0B();                                                                      // 0B

		// members
		std::uint8_t unk10[0x10];  // 10
	};
	static_assert(sizeof(HavokFileStreambufReader) == 0x20);

	/**
	 * A hkSeekableStreamReader of the engine's.
	 */
	class __declspec(novtable) hkMemoryStreamReader :
		public hkSeekableStreamReader  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkMemoryStreamReader };
		static constexpr auto VTABLE{ VTABLE::hkMemoryStreamReader };

		enum class MemoryType : std::int32_t
		{
			kCopy = 0,    // reads a copy of its own
			kTake = 1,    // frees the memory with itself
			kInPlace = 2  // the memory stays the caller's, and must outlive the reader
		};

		// members
		char*        buffer;      // 10
		std::int32_t current;     // 18
		std::int32_t size;        // 1C
		MemoryType   memoryType;  // 20
		hkBool       hitEof;      // 24
		std::uint8_t pad25[3];    // 25
	};
	static_assert(sizeof(hkMemoryStreamReader) == 0x28);
}
