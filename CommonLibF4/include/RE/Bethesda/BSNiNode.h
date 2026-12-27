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
	 * A node that takes a value from its name.
	 */
	class __declspec(novtable) BSValueNode :
		public BSNiNode  // 000
	{
	public:
		static constexpr auto RTTI{ RTTI::BSValueNode };
		static constexpr auto VTABLE{ VTABLE::BSValueNode };
		static constexpr auto Ni_RTTI{ Ni_RTTI::BSValueNode };

		// members (flat offsets; FO4VR's are 0x40 higher)
		std::uint8_t  valueFlags;  // 140 - bit 0: the world rotation stays the identity
		std::int32_t  value;       // 144
		std::uint64_t unk148;      // 148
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
		NiBound staticBound;  // 140
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
		std::uint64_t unk190;  // VR 190 - FO4VR only
#endif
		bool hasStaticBound;  // 150 - VR 198; staticBound is taken in place of the children's
	};
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
	static_assert(sizeof(BSOrderedNode) == 0x1A0);
#else
	static_assert(sizeof(BSOrderedNode) == 0x160);
#endif

	/**
	 * A BSNiNode of the engine's.
	 */
	class __declspec(novtable) BSRangeNode :
		public BSNiNode  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSRangeNode };
		static constexpr auto VTABLE{ VTABLE::BSRangeNode };

		// members
		std::uint16_t unk140;    // 140, VR 180
		std::uint8_t  minValue;  // 142, VR 182 - shown from this value to maxValue, hidden otherwise
		std::uint8_t  maxValue;  // 143, VR 183
	};
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
	static_assert(sizeof(BSRangeNode) == 0x190);
#else
	static_assert(sizeof(BSRangeNode) == 0x150);
#endif

	/**
	 * A BSRangeNode of the engine's. It adds no fields to BSRangeNode.
	 */
	class __declspec(novtable) BSBlastNode :
		public BSRangeNode  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSBlastNode };
		static constexpr auto VTABLE{ VTABLE::BSBlastNode };
		static constexpr auto Ni_RTTI{ Ni_RTTI::BSBlastNode };
	};
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
	static_assert(sizeof(BSBlastNode) == 0x190);
#else
	static_assert(sizeof(BSBlastNode) == 0x150);
#endif

	/**
	 * A BSRangeNode of the engine's. It adds no fields to BSRangeNode.
	 */
	class __declspec(novtable) BSDamageStage :
		public BSRangeNode  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSDamageStage };
		static constexpr auto VTABLE{ VTABLE::BSDamageStage };
		static constexpr auto Ni_RTTI{ Ni_RTTI::BSDamageStage };
	};
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
	static_assert(sizeof(BSDamageStage) == 0x190);
#else
	static_assert(sizeof(BSDamageStage) == 0x150);
#endif

	/**
	 * A BSRangeNode of the engine's. It adds no fields to BSRangeNode.
	 */
	class __declspec(novtable) BSDebrisNode :
		public BSRangeNode  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSDebrisNode };
		static constexpr auto VTABLE{ VTABLE::BSDebrisNode };
		static constexpr auto Ni_RTTI{ Ni_RTTI::BSDebrisNode };
	};
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
	static_assert(sizeof(BSDebrisNode) == 0x190);
#else
	static_assert(sizeof(BSDebrisNode) == 0x150);
#endif
}
