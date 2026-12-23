#pragma once

namespace RE
{
	/**
	 * A visitor over a caster's magic items. 0x8 on 1.10.163 and VR; 0x10 on 1.10.984 and later (its sized delete), so a
	 * functor a mod derives from it must not put its own fields at 08 there.
	 */
	class __declspec(novtable) MagicItemTraversalFunctor
	{
	public:
		static constexpr auto RTTI{ RTTI::MagicItemTraversalFunctor };
		static constexpr auto VTABLE{ VTABLE::MagicItemTraversalFunctor };

		// add
		virtual ~MagicItemTraversalFunctor();  // 00
		virtual void Unk_01();                 // 01
	};
	static_assert(sizeof(MagicItemTraversalFunctor) == 0x8);

	/**
	 * A MagicItemTraversalFunctor that stops at the first item its own test (slot 02) accepts: slot 01 counts the items
	 * it visits in unk10 and keeps the accepted one's count in unk08 (the same offsets and size on all four runtimes).
	 */
	class __declspec(novtable) MagicItemFindFunctor :
		public MagicItemTraversalFunctor  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::MagicItemFindFunctor };
		static constexpr auto VTABLE{ VTABLE::MagicItemFindFunctor };

		// add
		virtual void Unk_02();  // 02

		// members
		std::uint32_t unk08;  // 08
		std::uint32_t unk0C;  // 0C
		std::uint32_t unk10;  // 10
		std::uint32_t unk14;  // 14
	};
	static_assert(sizeof(MagicItemFindFunctor) == 0x18);
}
