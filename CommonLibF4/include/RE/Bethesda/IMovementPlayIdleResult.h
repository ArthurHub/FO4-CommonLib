#pragma once

namespace RE
{
	/**
	 * A class of the engine's.
	 */
	class __declspec(novtable) IMovementPlayIdleResult
	{
	public:
		static constexpr auto RTTI{ RTTI::IMovementPlayIdleResult };
		static constexpr auto VTABLE{ VTABLE::IMovementPlayIdleResult };

		// add
		virtual ~IMovementPlayIdleResult();  // 00
		virtual void Unk_01();               // 01
		virtual void Unk_02();               // 02
		virtual void Unk_03();               // 03
	};
	static_assert(sizeof(IMovementPlayIdleResult) == 0x8);

	/**
	 * A IMovementPlayIdleResult of the engine's. It adds no fields to IMovementPlayIdleResult.
	 */
	class __declspec(novtable) NullMovementSelectIdleResult :
		public IMovementPlayIdleResult  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NullMovementSelectIdleResult };
		static constexpr auto VTABLE{ VTABLE::NullMovementSelectIdleResult };
	};
	static_assert(sizeof(NullMovementSelectIdleResult) == 0x8);
}
