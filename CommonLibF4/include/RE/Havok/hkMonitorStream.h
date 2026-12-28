#pragma once

#include "RE/Havok/hkBaseTypes.h"

namespace RE
{
	/**
	 * A thread's buffer of Havok's timers. It has no memory until Resize gives it some.
	 */
	class hkMonitorStream
	{
	public:
		/**
		 * The calling thread's, or nullptr when the thread isn't one of Havok's.
		 */
		[[nodiscard]] static hkMonitorStream* GetInstancePtr()
		{
			static REL::Relocation<std::uint32_t*> slot{ REL::RelocationID(1467653, 2702743) };  // VR: checked
			return static_cast<hkMonitorStream*>(REX::W32::TlsGetValue(*slot));
		}

		/**
		 * Frees the buffer.
		 */
		void Clear()
		{
			using func_t = decltype(&hkMonitorStream::Clear);
			static REL::Relocation<func_t> func{ REL::RelocationID(667853, 2257312) };  // VR: tested
			func(this);
		}

		/**
		 * Frees the buffer and takes one of a_size bytes from the thread's Havok heap for debug data, unless it has that
		 * size already. 0 or less only frees it.
		 */
		void Resize(std::int32_t a_size)
		{
			using func_t = decltype(&hkMonitorStream::Resize);
			static REL::Relocation<func_t> func{ REL::VariantID(854140, 2257310, 0x1720F40) };  // VR: verified
			func(this, a_size);
		}

		void Reset() { end = *start; }

		// members
		hkPadSpu<char*> start;                       // 00
		hkPadSpu<char*> end;                         // 08
		hkPadSpu<char*> capacity;                    // 10
		hkPadSpu<char*> capacityMinus32;             // 18
		hkBool          isBufferAllocatedOnTheHeap;  // 20
	};
	static_assert(sizeof(hkMonitorStream) == 0x28);
}
