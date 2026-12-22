#pragma once

#include "RE/NetImmerse/NiRefObject.h"

namespace RE
{
	/**
	 * A NiRefObject of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) BSNavmeshObstacleData :
		public NiRefObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSNavmeshObstacleData };
		static constexpr auto VTABLE{ VTABLE::BSNavmeshObstacleData };

		// members
		std::uint8_t unk10[0x140];  // 10
	};
	static_assert(sizeof(BSNavmeshObstacleData) == 0x150);
}
