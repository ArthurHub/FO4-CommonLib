#pragma once

#include "RE/Havok/hkArray.h"
#include "RE/Havok/hkBaseTypes.h"
#include "RE/Havok/hkRefPtr.h"
#include "RE/Havok/hkReferencedObject.h"
#include "RE/Havok/hkStringPtr.h"
#include "RE/Havok/hkbWorldEnums.h"

namespace RE
{
	class hkbBehaviorGraphData;

	/**
	 * A hkReferencedObject of the engine's.
	 */
	class __declspec(novtable) hkbBehaviorInfo :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbBehaviorInfo };
		static constexpr auto VTABLE{ VTABLE::hkbBehaviorInfo };

		struct IdToNamePair
		{
		public:
			// members
			hkStringPtr                                      behaviorName;  // 00
			hkStringPtr                                      nodeName;      // 08
			hkEnum<hkbToolNodeType::NodeType, std::uint16_t> toolType;      // 10
			std::uint16_t                                    id;            // 12
		};
		static_assert(sizeof(IdToNamePair) == 0x18);

		// members
		std::uint64_t                  characterId;    // 10
		hkRefPtr<hkbBehaviorGraphData> data;           // 18
		hkArray<IdToNamePair>          idToNamePairs;  // 20
	};
	static_assert(sizeof(hkbBehaviorInfo) == 0x30);
}
