#pragma once

#include "RE/Bethesda/BSTSmartPointer.h"
#include "RE/Bethesda/TESObjectREFRs.h"

namespace RE
{
	/**
	 * A SimpleAnimationGraphManagerHolder of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) AnimationObject :
		public SimpleAnimationGraphManagerHolder,  // 00
		public BSIntrusiveRefCounted               // 18
	{
	public:
		static constexpr auto RTTI{ RTTI::AnimationObject };
		static constexpr auto VTABLE{ VTABLE::AnimationObject };

		// members
		std::uint8_t unk1C[0x2C];  // 1C
	};
	static_assert(sizeof(AnimationObject) == 0x48);
}
