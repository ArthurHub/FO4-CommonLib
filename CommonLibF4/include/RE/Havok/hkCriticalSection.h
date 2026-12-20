#pragma once

namespace RE
{
	class hkCriticalSection
	{
	public:
		explicit hkCriticalSection(std::int32_t a_spinCount = 0)
		{
			using func_t = void (*)(hkCriticalSection*, std::int32_t);
			static REL::Relocation<func_t> func{ REL::RelocationID(1042911, 2258580) };  // VR: checked
			func(this, a_spinCount);
		}

		~hkCriticalSection() { REX::W32::DeleteCriticalSection(&section); }

		hkCriticalSection(const hkCriticalSection&) = delete;
		hkCriticalSection& operator=(const hkCriticalSection&) = delete;

		void Enter() { REX::W32::EnterCriticalSection(&section); }
		void Leave() { REX::W32::LeaveCriticalSection(&section); }

		// members
		REX::W32::CRITICAL_SECTION section;  // 00
	};
	static_assert(sizeof(hkCriticalSection) == 0x28);

	/**
	 * Holds a critical section for its own lifetime.
	 */
	class hkCriticalSectionLock
	{
	public:
		explicit hkCriticalSectionLock(hkCriticalSection* a_section) :
			section(a_section)
		{
			section->Enter();
		}

		~hkCriticalSectionLock() { section->Leave(); }

		hkCriticalSectionLock(const hkCriticalSectionLock&) = delete;
		hkCriticalSectionLock& operator=(const hkCriticalSectionLock&) = delete;

		// members
		hkCriticalSection* section;  // 00
	};
	static_assert(sizeof(hkCriticalSectionLock) == 0x8);
}
