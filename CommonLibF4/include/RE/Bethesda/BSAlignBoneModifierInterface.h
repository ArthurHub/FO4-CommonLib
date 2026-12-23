#pragma once

#include "RE/Bethesda/BSIAlignBoneModifierSingleton.h"
#include "RE/Bethesda/BSTSingleton.h"

namespace RE
{
	/**
	 * A BSIAlignBoneModifierSingleton of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) BSAlignBoneModifierInterface :
		public BSIAlignBoneModifierSingleton,                 // 00
		public BSTSingletonSDM<BSAlignBoneModifierInterface>  // 08
	{
	public:
		static constexpr auto RTTI{ RTTI::BSAlignBoneModifierInterface };
		static constexpr auto VTABLE{ VTABLE::BSAlignBoneModifierInterface };

		// members
		std::uint8_t unk09[0x7];  // 09
	};
	static_assert(sizeof(BSAlignBoneModifierInterface) == 0x10);
}
