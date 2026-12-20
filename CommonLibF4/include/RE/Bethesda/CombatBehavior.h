#pragma once

namespace RE
{
	// The memory a combat behavior tree keeps its nodes' contexts in. It grows by CombatBehaviorStack::CheckBuffer.
	struct CombatBehaviorStack
	{
	public:
		// members
		std::uint8_t* buffer;      // 00
		std::uint32_t bufferSize;  // 08
		std::uint32_t size;        // 0C
	};
	static_assert(sizeof(CombatBehaviorStack) == 0x10);

	// The distances a combatant wants to keep to its target.
	struct CombatRange
	{
	public:
		// members
		float minRange;  // 0
		float maxRange;  // 4
	};
	static_assert(sizeof(CombatRange) == 0x8);
}
