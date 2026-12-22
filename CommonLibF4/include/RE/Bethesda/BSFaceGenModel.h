#pragma once

#include "RE/NetImmerse/NiRefObject.h"

namespace RE
{
	/**
	 * A NiRefObject of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) BSFaceGenModel :
		public NiRefObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSFaceGenModel };
		static constexpr auto VTABLE{ VTABLE::BSFaceGenModel };

		// members
		std::uint8_t unk10[0x10];  // 10
	};
	static_assert(sizeof(BSFaceGenModel) == 0x20);
}
