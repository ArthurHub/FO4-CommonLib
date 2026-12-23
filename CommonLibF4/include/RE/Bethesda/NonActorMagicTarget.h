#pragma once

#include "RE/Bethesda/Actor.h"
#include "RE/Bethesda/BSExtraData.h"

namespace RE
{
	/**
	 * The `kMagicTarget` extra data. Its fields are not mapped.
	 */
	class __declspec(novtable) NonActorMagicTarget :
		public BSExtraData,  // 00
		public MagicTarget   // 18
	{
	public:
		static constexpr auto RTTI{ RTTI::NonActorMagicTarget };
		static constexpr auto VTABLE{ VTABLE::NonActorMagicTarget };
		static constexpr auto TYPE{ EXTRA_DATA_TYPE::kMagicTarget };

		// members
		std::uint8_t unk30[0x28];  // 30
	};
	static_assert(sizeof(NonActorMagicTarget) == 0x58);
}
