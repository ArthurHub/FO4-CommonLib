#pragma once

#include "RE/Bethesda/BSNavmeshObstacleData.h"
#include "RE/Bethesda/BSTArray.h"
#include "RE/NetImmerse/NiRefObject.h"
#include "RE/NetImmerse/NiSmartPointer.h"

namespace RE
{
	/**
	 * A NiRefObject of the engine's.
	 */
	class __declspec(novtable) BSNavmeshReferenceObstacleArray :
		public NiRefObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSNavmeshReferenceObstacleArray };
		static constexpr auto VTABLE{ VTABLE::BSNavmeshReferenceObstacleArray };

		// members
		std::uint32_t                              sourceFormID;  // 10 - of the reference
		float                                      sourceScale;   // 14
		BSTArray<NiPointer<BSNavmeshObstacleData>> obstacles;     // 18
	};
	static_assert(sizeof(BSNavmeshReferenceObstacleArray) == 0x30);
}
