#pragma once

namespace RE
{
	namespace CombatMathUtilities
	{
		/**
		 * A few shapes for the combat's checks: a small array. Its fields are not mapped.
		 */
		class ShapeCollection
		{
		public:
			static constexpr auto RTTI{ RTTI::CombatMathUtilities__ShapeCollection };

			// members
			std::uint8_t unk00[0x150];  // 00
		};
		static_assert(sizeof(ShapeCollection) == 0x150);
	}
}
