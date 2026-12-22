#pragma once

namespace RE
{
	/**
	 * A class of the engine's.
	 */
	class __declspec(novtable) IRaceSubGraphDataFunctor
	{
	public:
		static constexpr auto RTTI{ RTTI::IRaceSubGraphDataFunctor };
		static constexpr auto VTABLE{ VTABLE::IRaceSubGraphDataFunctor };

		// add
		virtual void Unk_00();  // 00
	};
	static_assert(sizeof(IRaceSubGraphDataFunctor) == 0x8);
}
