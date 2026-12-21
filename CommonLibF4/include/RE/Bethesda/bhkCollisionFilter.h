#pragma once

#include "RE/Bethesda/BSFixedString.h"
#include "RE/Havok/hknpCollisionFilter.h"

namespace RE
{
	/**
	 * The game's collision layers: which COL_LAYER collides with which. One static instance, made at the start;
	 * each world's collision filter (hknpWorld::GetCollisionFilter) is this instance.
	 */
	class __declspec(novtable) bhkCollisionFilter :
		public hknpCollisionFilter  // 000
	{
	public:
		static constexpr auto RTTI{ RTTI::bhkCollisionFilter };
		static constexpr auto VTABLE{ VTABLE::bhkCollisionFilter };

		[[nodiscard]] static bhkCollisionFilter* GetSingleton()
		{
			static REL::Relocation<bhkCollisionFilter**> singleton{ REL::RelocationID(469495, 2690149, 469495, 4797438) };  // VR: tested
			return *singleton;
		}

		// members
		std::uint32_t unk018;          // 018
		std::uint32_t unk01C;          // 01C - 10 from the constructor
		std::uint8_t  unk020[0x380];   // 020
		std::uint64_t unk3A0;          // 3A0
		std::uint64_t unk3A8;          // 3A8
		BSFixedString layerNames[64];  // 3B0 - by COL_LAYER: "UNIDENTIFIED", "STATIC", ...
		std::uint8_t  unk5B0[0x100];   // 5B0
		BSFixedString unk6B0[32];      // 6B0
	};
	static_assert(sizeof(bhkCollisionFilter) == 0x7B0);
}
