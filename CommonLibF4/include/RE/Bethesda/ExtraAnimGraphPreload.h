#pragma once

#include "RE/Bethesda/BSExtraData.h"
#include "RE/Bethesda/TESObjectREFRs.h"

namespace RE
{
	/**
	 * The `kAnimGraphPreload` extra data. Its fields are not mapped.
	 */
	class __declspec(novtable) ExtraAnimGraphPreload :
		public BSExtraData,                       // 00
		public SimpleAnimationGraphManagerHolder  // 18
	{
	public:
		static constexpr auto RTTI{ RTTI::ExtraAnimGraphPreload };
		static constexpr auto VTABLE{ VTABLE::ExtraAnimGraphPreload };
		static constexpr auto TYPE{ EXTRA_DATA_TYPE::kAnimGraphPreload };

		// members
		std::uint8_t unk30[0x138];  // 30
	};
	static_assert(sizeof(ExtraAnimGraphPreload) == 0x168);
}
