#pragma once

namespace RE
{
	/**
	 * A class of the engine's.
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
	 * A MagicItemTraversalFunctor of the engine's. It adds no fields to MagicItemTraversalFunctor.
	 */
	class __declspec(novtable) MagicItemFindFunctor :
		public MagicItemTraversalFunctor  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::MagicItemFindFunctor };
		static constexpr auto VTABLE{ VTABLE::MagicItemFindFunctor };

		// add
		virtual void Unk_02();  // 02
	};
	static_assert(sizeof(MagicItemFindFunctor) == 0x8);
}
