#pragma once

#include "RE/Bethesda/BSTEvent.h"
#include "RE/NetImmerse/NiTimeController.h"

namespace RE
{
	/**
	 * A NiInterpController of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) BSProceduralLightningController :
		public NiInterpController,                    // 00
		public BSTEventSource<BSProceduralGeomEvent>  // 48
	{
	public:
		static constexpr auto RTTI{ RTTI::BSProceduralLightningController };
		static constexpr auto VTABLE{ VTABLE::BSProceduralLightningController };

		// members
		std::uint8_t unkA0[0x110];  // A0
	};
	static_assert(sizeof(BSProceduralLightningController) == 0x1B0);
}
