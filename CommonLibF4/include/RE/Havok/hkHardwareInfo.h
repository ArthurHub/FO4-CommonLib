#pragma once

#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	class __declspec(novtable) hkHardwareInfo :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkHardwareInfo };
		static constexpr auto VTABLE{ VTABLE::hkHardwareInfo };

		/**
		 * The processor's cores, not its threads. When Windows doesn't tell them, its threads, 12 at most.
		 */
		[[nodiscard]] static std::int32_t CalcNumHardwareThreads()
		{
			using func_t = decltype(&hkHardwareInfo::CalcNumHardwareThreads);
			static REL::Relocation<func_t> func{ REL::RelocationID(1392261, 2260765) };  // VR: tested
			return func();
		}

		// members
		std::int32_t  numHardwareThreads;  // 10
		std::uint32_t cpuFeatures;         // 14
	};
	static_assert(sizeof(hkHardwareInfo) == 0x18);
}
