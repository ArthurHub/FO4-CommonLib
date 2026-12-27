#pragma once

#include "RE/NetImmerse/NiObject.h"
#include "RE/NetImmerse/NiTransform.h"

namespace RE
{
	/**
	 * A NiObject of the engine's.
	 */
	class __declspec(novtable) NiSkinData :
		public NiObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NiSkinData };
		static constexpr auto VTABLE{ VTABLE::NiSkinData };

		// members
		NiTransform   rootParentToSkin;  // 10
		void*         boneData;          // 50 - for each bone its transform from the skin, bound and weights
		std::uint32_t numBones;          // 58
	};
	static_assert(sizeof(NiSkinData) == 0x60);
}
