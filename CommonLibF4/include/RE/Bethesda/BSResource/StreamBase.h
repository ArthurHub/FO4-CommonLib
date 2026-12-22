#pragma once

#include "RE/Bethesda/BSResource/BSResourceEnums.h"
#include "RE/Bethesda/MemoryManager.h"

namespace RE::BSResource
{
	/**
	 * The base of the engine's streams. 1.11.x's is 8 bytes larger, so a mod can't make a stream for it from this class or
	 * a class derived from it: the object would be too small. The engine's own streams are read with the accessors.
	 */
	class __declspec(novtable) StreamBase
	{
	public:
		inline static constexpr auto RTTI = { RTTI::BSResource__StreamBase };
		inline static constexpr auto VTABLE = { VTABLE::BSResource__StreamBase };

		enum : std::uint32_t
		{
			kWritable = 1 << 0,
			kBuffered = 1 << 1,
			kFullReadHint = 1 << 2,
			kUnk3 = 1 << 3,
			kUnk4 = 1 << 4,
			kRefCountBeg = 0x1000,
			kRefCountMask = (std::uint32_t)0xFFFFF000
		};

		StreamBase();
		StreamBase(const StreamBase& a_rhs);
		StreamBase(StreamBase&& a_rhs);
		StreamBase(std::uint32_t a_totalSize, bool writable);
		virtual ~StreamBase() = default;  // 00

		// add
		virtual ErrorCode                   DoOpen() = 0;             // 01
		virtual void                        DoClose() = 0;            // 02
		[[nodiscard]] virtual std::uint64_t DoGetKey() const;         // 03 - { return 0; }
		virtual ErrorCode                   DoGetInfo(Info& a_info);  // 04 - { return ErrorCode::kUnsupported; }

		F4_HEAP_REDEFINE_NEW(StreamBase);

		std::uint32_t      DecRef();
		std::uint32_t      IncRef();
		[[nodiscard]] bool IsWritable() const;

		/**
		 * The stream's size on the running game: 64 bits long on 1.11.x, 32 before.
		 */
		[[nodiscard]] std::uint64_t GetTotalSize() const noexcept
		{
			return REL::Module::IsAE() ? REL::RelocateMember<const std::uint64_t>(this, 0x08) : totalSize;
		}

		/**
		 * The flags on the running game, with the reference count above them.
		 */
		[[nodiscard]] std::uint32_t&       GetFlags() noexcept { return REL::RelocateMember<std::uint32_t>(this, REL::Module::IsAE() ? 0x10 : 0x0C); }
		[[nodiscard]] const std::uint32_t& GetFlags() const noexcept { return REL::RelocateMember<const std::uint32_t>(this, REL::Module::IsAE() ? 0x10 : 0x0C); }

		/**
		 * Clears the buffered, full-read-hint and fourth flags (bits 1 to 3) and closes the stream through DoClose;
		 * the writable flag and the reference count stay. The engine's Close, written here: the flags move on 1.11.x.
		 */
		void Close()
		{
			std::atomic_ref flagsRef{ GetFlags() };
			flagsRef.fetch_and(~std::uint32_t{ 0xE });
			DoClose();
		}

		// members, at 1.10.x's and VR's offsets
		std::uint32_t totalSize;  // 08
		std::uint32_t flags;      // 0C
	};
	static_assert(sizeof(StreamBase) == 0x10);
}
