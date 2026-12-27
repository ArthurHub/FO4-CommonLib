#pragma once

namespace RE
{
	/**
	 * Only what is nested in it is declared.
	 */
	class BSTArrayBase
	{
	public:
		class IAllocatorFunctor;
	};

	/**
	 * A class of the engine's. It has no fields.
	 */
	class __declspec(novtable) BSTArrayBase::IAllocatorFunctor
	{
	public:
		static constexpr auto RTTI{ RTTI::BSTArrayBase__IAllocatorFunctor };
		static constexpr auto VTABLE{ VTABLE::BSTArrayBase__IAllocatorFunctor };

		// add
		virtual void Unk_00() = 0;  // 00
		virtual void Unk_01() = 0;  // 01
		virtual void Unk_02() = 0;  // 02
		virtual void Unk_03();      // 03
	};
	static_assert(sizeof(BSTArrayBase::IAllocatorFunctor) == 0x8);
}
