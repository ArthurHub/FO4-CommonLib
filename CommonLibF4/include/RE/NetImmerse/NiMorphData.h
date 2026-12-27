#pragma once

#include "RE/NetImmerse/NiObject.h"

namespace RE
{
	/**
	 * A NiObject of the engine's.
	 */
	class __declspec(novtable) NiMorphData :
		public NiObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NiMorphData };
		static constexpr auto VTABLE{ VTABLE::NiMorphData };

		// members
		std::uint32_t numTargets;            // 10
		std::uint32_t numVerticesPerTarget;  // 14
		void*         morphTargets;          // 18
		bool          relativeTargets;       // 20
	};
	static_assert(sizeof(NiMorphData) == 0x28);
}
