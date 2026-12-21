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

		// The world's own calls around its reads and writes. With the check off they do nothing.
		void AcquireReadAccess()
		{
			using func_t = decltype(&hknpThreadSafetyCheck::AcquireReadAccess);
			static REL::Relocation<func_t> func{ REL::RelocationID(1316439, 2255605) };  // VR: tested
			return func(this);
		}

		void ReleaseReadAccess()
		{
			using func_t = decltype(&hknpThreadSafetyCheck::ReleaseReadAccess);
			static REL::Relocation<func_t> func{ REL::RelocationID(598242, 2255606) };  // VR: tested
			return func(this);
		}

		void AcquireWriteAccess()
		{
			using func_t = decltype(&hknpThreadSafetyCheck::AcquireWriteAccess);
			static REL::Relocation<func_t> func{ REL::RelocationID(1116209, 2255607) };  // VR: tested
			return func(this);
		}

		void ReleaseWriteAccess()
		{
			using func_t = decltype(&hknpThreadSafetyCheck::ReleaseWriteAccess);
			static REL::Relocation<func_t> func{ REL::RelocationID(743529, 2255608) };  // VR: tested
			return func(this);
		}

		// members
		State                      state;            // 00
		REX::W32::CRITICAL_SECTION criticalSection;  // 08 - a hkCriticalSection, which the world makes and deletes; guards the state
		hkBool                     enabled;          // 30
	};
	static_assert(sizeof(hknpThreadSafetyCheck) == 0x38);
}
