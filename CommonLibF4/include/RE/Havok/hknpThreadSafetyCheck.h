#pragma once

#include "RE/Havok/hkBaseTypes.h"

namespace RE
{
	/**
	 * Havok's check that no thread writes the world while another uses it. It only counts the users and reports a clash;
	 * it makes nobody wait, so it is no lock. The game's lock is hknpBSWorld's.
	 */
	class hknpThreadSafetyCheck
	{
	public:
		struct State
		{
			std::uint32_t numReaders: 5;       // 00:00
			std::uint32_t numWriters: 3;       // 00:05
			std::uint32_t writerThreadId: 24;  // 00:08 - 0xFFFFFF without a writer
		};
		static_assert(sizeof(State) == 0x4);

		// members
		State                      state;            // 00
		REX::W32::CRITICAL_SECTION criticalSection;  // 08 - a hkCriticalSection, which the world makes and deletes; guards the state
		hkBool                     enabled;          // 30
	};
	static_assert(sizeof(hknpThreadSafetyCheck) == 0x38);
}
