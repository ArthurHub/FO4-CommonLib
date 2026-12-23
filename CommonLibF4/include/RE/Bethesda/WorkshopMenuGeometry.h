#pragma once

#include "RE/Bethesda/BSTSmartPointer.h"
#include "RE/Bethesda/TESObjectREFRs.h"

namespace RE
{
	/**
	 * A SimpleAnimationGraphManagerHolder of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) WorkshopMenuGeometry :
		public SimpleAnimationGraphManagerHolder,  // 00
		public BSIntrusiveRefCounted               // 18
	{
	public:
		static constexpr auto RTTI{ RTTI::WorkshopMenuGeometry };
		static constexpr auto VTABLE{ VTABLE::WorkshopMenuGeometry };

		// members
		std::uint8_t unk1C[0x14];  // 1C
	};
	static_assert(sizeof(WorkshopMenuGeometry) == 0x30);
}
