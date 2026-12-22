#pragma once

namespace RE
{
	/**
	 * A class of the engine's.
	 */
	struct __declspec(novtable) ICheckEndReachedFunctor
	{
	public:
		static constexpr auto RTTI{ RTTI::ICheckEndReachedFunctor };
		static constexpr auto VTABLE{ VTABLE::ICheckEndReachedFunctor };

		// add
		virtual ~ICheckEndReachedFunctor();  // 00
		virtual void Unk_01();               // 01
		virtual void Unk_02();               // 02
		virtual void Unk_03();               // 03
	};
	static_assert(sizeof(ICheckEndReachedFunctor) == 0x8);
}
