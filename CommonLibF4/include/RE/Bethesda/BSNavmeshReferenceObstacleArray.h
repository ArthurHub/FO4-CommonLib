#pragma once

#include "RE/NetImmerse/NiRefObject.h"

namespace RE
{
	/**
	 * A NiRefObject of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) BSNavmeshReferenceObstacleArray :
		public NiRefObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSNavmeshReferenceObstacleArray };
		static constexpr auto VTABLE{ VTABLE::BSNavmeshReferenceObstacleArray };

		// members
		std::uint8_t unk10[0x20];  // 10
	};
	static_assert(sizeof(BSNavmeshReferenceObstacleArray) == 0x30);
}
