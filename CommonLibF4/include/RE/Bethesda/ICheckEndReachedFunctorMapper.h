#pragma once

namespace RE
{
	/**
	 * A class of the engine's.
	 */
	class __declspec(novtable) ICheckEndReachedFunctorMapper
	{
	public:
		static constexpr auto RTTI{ RTTI::ICheckEndReachedFunctorMapper };
		static constexpr auto VTABLE{ VTABLE::ICheckEndReachedFunctorMapper };

		// add
		virtual void Unk_00();  // 00
		virtual void Unk_01();  // 01
		virtual void Unk_02();  // 02
	};
	static_assert(sizeof(ICheckEndReachedFunctorMapper) == 0x8);
}
