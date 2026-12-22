#pragma once

namespace RE
{
	class NiColor
	{
	public:
		/**
		 * Lowers each component above 1 (or NaN) to 1, as the game's NiColor::Clamp does; nothing is raised.
		 */
		void Clamp() noexcept
		{
			for (float* component : { &r, &g, &b }) {
				if (!(*component <= 1.0f)) {
					*component = 1.0f;
				}
			}
		}

		// members
		float r;  // 0
		float g;  // 4
		float b;  // 8
	};
	static_assert(sizeof(NiColor) == 0xC);

	class NiColorA
	{
	public:
		// members
		float r;  // 0
		float g;  // 4
		float b;  // 8
		float a;  // C
	};
	static_assert(sizeof(NiColorA) == 0x10);
}
