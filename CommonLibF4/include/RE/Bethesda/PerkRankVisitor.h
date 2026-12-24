#pragma once

namespace RE
{
	/**
	 * A class of the engine's.
	 */
	class __declspec(novtable) PerkRankVisitor
	{
	public:
		static constexpr auto RTTI{ RTTI::PerkRankVisitor };
		static constexpr auto VTABLE{ VTABLE::PerkRankVisitor };

		// add
		virtual BSContainer::ForEachResult operator()(PerkRankData* a_data);  // 00
	};
	static_assert(sizeof(PerkRankVisitor) == 0x8);
}
