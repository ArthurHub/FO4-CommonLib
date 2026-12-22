#pragma once

namespace RE
{
	/**
	 * A class of the engine's.
	 */
	class __declspec(novtable) CombatQueuedEvent
	{
	public:
		static constexpr auto RTTI{ RTTI::CombatQueuedEvent };
		static constexpr auto VTABLE{ VTABLE::CombatQueuedEvent };

		// add
		virtual ~CombatQueuedEvent();  // 00
		virtual void Unk_01();         // 01
	};
	static_assert(sizeof(CombatQueuedEvent) == 0x8);
}
