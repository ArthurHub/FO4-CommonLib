#pragma once

#include "RE/NetImmerse/NiObject.h"

namespace RE
{
	/**
	 * A NiObject of the engine's.
	 */
	class __declspec(novtable) NiSkinPartition :
		public NiObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NiSkinPartition };
		static constexpr auto VTABLE{ VTABLE::NiSkinPartition };

		// members
		std::uint32_t numPartitions;  // 10
		void*         partitions;     // 18
		void*         vertexData;     // 20 - of all partitions, while it is kept for the CPU
		std::uint32_t vertexCount;    // 28
	};
	static_assert(sizeof(NiSkinPartition) == 0x30);
}
