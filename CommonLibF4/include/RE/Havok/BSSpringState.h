#pragma once

namespace RE
{
	struct BSSpringState
	{
	public:
		// members
		float springConstant;    // 00 - default 10
		float IN_ValueToSmooth;  // 04
		float current;           // 08
		float equilibrium;       // 0C
		float velocity;          // 10
	};
	static_assert(sizeof(BSSpringState) == 0x14);
}
