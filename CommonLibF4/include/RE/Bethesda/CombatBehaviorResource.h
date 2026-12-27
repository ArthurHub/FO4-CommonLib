#pragma once

#include "RE/Bethesda/BSFixedString.h"
#include "RE/Bethesda/BSTArray.h"
#include "RE/Bethesda/BSTTuple.h"
#include "RE/NetImmerse/NiRefObject.h"

namespace RE
{
	class CombatBehaviorController;
	class CombatBehaviorThread;

	/**
	 * A NiRefObject of the engine's.
	 */
	class __declspec(novtable) CombatBehaviorResource :
		public NiRefObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::CombatBehaviorResource };
		static constexpr auto VTABLE{ VTABLE::CombatBehaviorResource };

		// members
		CombatBehaviorController*                                controller;          // 10
		BSFixedString                                            resourceID;          // 18
		CombatBehaviorThread*                                    owner;               // 20
		BSTArray<CombatBehaviorThread*>                          interruptedThreads;  // 28
		BSTArray<BSTTuple<std::uint32_t, CombatBehaviorThread*>> requests;            // 40 - with their priority
	};
	static_assert(sizeof(CombatBehaviorResource) == 0x58);
}
