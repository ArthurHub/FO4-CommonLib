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

	/**
	 * A node that takes a value from its name. Its fields are not mapped.
	 */
	class __declspec(novtable) BSValueNode :
		public BSNiNode  // 000
	{
	public:
		static constexpr auto RTTI{ RTTI::BSValueNode };
		static constexpr auto VTABLE{ VTABLE::BSValueNode };
		static constexpr auto Ni_RTTI{ Ni_RTTI::BSValueNode };

		// members (flat offsets; FO4VR's are 0x40 higher)
		std::uint8_t  unk140;  // 140
		std::uint32_t unk144;  // 144
		std::uint64_t unk148;  // 148
	};
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
	static_assert(sizeof(BSValueNode) == 0x190);
#else
	static_assert(sizeof(BSValueNode) == 0x150);
#endif

	/**
	 * A node that draws its children in their order. Its fields are not mapped; FO4VR has 8 more bytes in them.
	 */
	class __declspec(novtable) BSOrderedNode :
		public BSNiNode  // 000
	{
	public:
		static constexpr auto RTTI{ RTTI::BSOrderedNode };
		static constexpr auto VTABLE{ VTABLE::BSOrderedNode };
		static constexpr auto Ni_RTTI{ Ni_RTTI::BSOrderedNode };

		// members (flat offsets; FO4VR's are 0x40 higher)
		float unk140[4];  // 140
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
		std::uint64_t unk190;  // VR 190 - FO4VR only
#endif
		std::uint8_t unk150;  // 150, VR 198
	};
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
	static_assert(sizeof(BSOrderedNode) == 0x1A0);
#else
	static_assert(sizeof(BSOrderedNode) == 0x160);
#endif
}
