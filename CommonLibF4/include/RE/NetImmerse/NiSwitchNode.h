#pragma once

#include "RE/NetImmerse/NiNode.h"
#include "RE/NetImmerse/NiTArray.h"

namespace RE
{
	/**
	 * A node that draws one of its children: the one at index (-1 when made). Its culling (OnVisible) reads index and
	 * goes on with that child only.
	 */
	class __declspec(novtable) NiSwitchNode :
		public NiNode  // 000
	{
	public:
		static constexpr auto RTTI{ RTTI::NiSwitchNode };
		static constexpr auto VTABLE{ VTABLE::NiSwitchNode };
		static constexpr auto Ni_RTTI{ Ni_RTTI::NiSwitchNode };

		struct SWITCH_RUNTIME_DATA
		{
			std::uint16_t                    flags;  // 00 - the constructor sets bits 0 and 1
			std::int32_t                     index;  // 04
			float                            unk08;  // 08
			std::uint32_t                    unk0C;  // 0C
			NiTPrimitiveArray<std::uint32_t> unk10;  // 10 - one entry per child
		};
		static_assert(sizeof(SWITCH_RUNTIME_DATA) == 0x28);

		[[nodiscard]] SWITCH_RUNTIME_DATA& GetSwitchRuntimeData() noexcept
		{
			return REL::RelocateMember<SWITCH_RUNTIME_DATA>(this, 0x140, 0x180);
		}

		[[nodiscard]] const SWITCH_RUNTIME_DATA& GetSwitchRuntimeData() const noexcept
		{
			return REL::RelocateMember<SWITCH_RUNTIME_DATA>(this, 0x140, 0x180);
		}

		/**
		 * The child the node draws, or null when index is outside the children's slots.
		 */
		[[nodiscard]] NiAVObject* GetActiveChild() const
		{
			const auto  i = GetSwitchRuntimeData().index;
			const auto& slots = GetRuntimeData().children;
			return i >= 0 && static_cast<std::uint32_t>(i) < slots.capacity() ? slots[static_cast<std::uint16_t>(i)].get() : nullptr;
		}

		// members (flat offsets in the comments; FO4VR's are 0x40 higher)
		SWITCH_RUNTIME_DATA switchData;  // 140, VR 180
	};
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
	static_assert(sizeof(NiSwitchNode) == 0x1B0);
#else
	static_assert(sizeof(NiSwitchNode) == 0x170);
#endif
}
