#pragma once

#include "RE/NetImmerse/NiNode.h"

namespace RE
{
	class __declspec(novtable) BSNiNode :
		public NiNode  // 000
	{
	public:
		static constexpr auto RTTI{ RTTI::BSNiNode };
		static constexpr auto VTABLE{ VTABLE::BSNiNode };
		static constexpr auto Ni_RTTI{ Ni_RTTI::BSNiNode };
	};
	static_assert(sizeof(BSNiNode) == sizeof(NiNode));
}
