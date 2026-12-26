#pragma once

#include "RE/Havok/hkArray.h"
#include "RE/Havok/hkBaseTypes.h"
#include "RE/Havok/hkReferencedObject.h"
#include "RE/Havok/hkbNode.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's.
	 */
	class __declspec(novtable) hkbLayerGeneratorInternalState :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbLayerGeneratorInternalState };
		static constexpr auto VTABLE{ VTABLE::hkbLayerGeneratorInternalState };

		// members
		std::int32_t                                   numActiveLayers;      // 10
		hkArray<hkbLayerGenerator::LayerInternalState> layerInternalStates;  // 18
		hkBool                                         initSync;             // 28
	};
	static_assert(sizeof(hkbLayerGeneratorInternalState) == 0x30);
}
