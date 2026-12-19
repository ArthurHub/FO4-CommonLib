#pragma once

#include "RE/Bethesda/BSResource/StreamBase.h"
#include "RE/Bethesda/BSTSmartPointer.h"

namespace RE::BSResource
{
	class __declspec(novtable) AsyncStream :
		public StreamBase  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSResource__AsyncStream };
		static constexpr auto VTABLE{ VTABLE::BSResource__AsyncStream };

		struct PacketAlignedBuffer
		{
		public:
			std::uint64_t resultOffset = 0;        // 00
			std::uint32_t bufferSize = 0;          // 08
			void*         packetBuffer = nullptr;  // 10
			std::uint32_t dataRequestSize = 0;     // 18
			std::uint32_t dataSize = 0;            // 1C
			void*         dataStart = nullptr;     // 20
		};
		static_assert(sizeof(PacketAlignedBuffer) == 0x28);

		// add
		virtual void      DoClone(BSTSmartPointer<AsyncStream>& a_result) const = 0;                                                                 // 05
		virtual ErrorCode DoStartRead(void* a_buffer, std::uint64_t a_bytes, std::uint64_t a_offset) const = 0;                                      // 06
		virtual ErrorCode DoStartPacketAlignedBufferedRead(PacketAlignedBuffer* a_buffer, std::uint64_t a_bytes, std::uint64_t a_offset) const = 0;  // 07
		virtual ErrorCode DoStartWrite(const void* a_buffer, std::uint64_t a_bytes, std::uint64_t a_offset) const = 0;                               // 08
		virtual ErrorCode DoTruncate(std::uint64_t a_bytes) const = 0;                                                                               // 09
		virtual ErrorCode DoPrefetchAt(
			[[maybe_unused]] std::uint64_t a_bytes,
			[[maybe_unused]] std::uint64_t a_pos,
			[[maybe_unused]] std::uint32_t a_priority) const { return ErrorCode::kUnsupported; }  // 0A
		virtual ErrorCode DoWait(std::uint64_t& a_transferred, bool a_block) = 0;                 // 0B

		/**
		 * A member on the running game, as GetMember(&AsyncStream::minPacketSize). StreamBase is 8 larger on 1.11.x, so a
		 * member of this class read directly is 1.10.x's and VR's only.
		 */
		template <class T>
		[[nodiscard]] T& GetMember(T AsyncStream::*a_member) noexcept
		{
			return REL::RelocateMember<T>(this, MemberOffset(&(this->*a_member)));
		}

		template <class T>
		[[nodiscard]] const T& GetMember(T AsyncStream::*a_member) const noexcept
		{
			return REL::RelocateMember<const T>(this, MemberOffset(&(this->*a_member)));
		}

		// members, at 1.10.x's and VR's offsets
		std::uint32_t minPacketSize = 0;  // 10

	private:
		[[nodiscard]] std::ptrdiff_t MemberOffset(const void* a_member) const noexcept
		{
			const auto offset = static_cast<const std::byte*>(a_member) - reinterpret_cast<const std::byte*>(this);
			return offset + (REL::Module::IsAE() && offset >= 0x10 ? 0x8 : 0);
		}
	};
	static_assert(sizeof(AsyncStream) == 0x18);
}
