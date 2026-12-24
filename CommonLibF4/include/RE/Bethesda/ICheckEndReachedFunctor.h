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
		virtual ~ICheckEndReachedFunctor();                                                     // 00
		virtual bool IsEndReached(PathFollowerStateUpdateData& a_pathFollowerStateUpdateData);  // 01
		virtual void Unk_02();                                                                  // 02
		virtual void Unk_03();                                                                  // 03
	};
	static_assert(sizeof(ICheckEndReachedFunctor) == 0x8);

	/**
	 * A ICheckEndReachedFunctor of the engine's. Its fields are not mapped.
	 */
	struct __declspec(novtable) CheckGoalReachedFunctor :
		public ICheckEndReachedFunctor  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::CheckGoalReachedFunctor };
		static constexpr auto VTABLE{ VTABLE::CheckGoalReachedFunctor };

		// members
		std::uint8_t unk08[0x8];  // 08
	};
	static_assert(sizeof(CheckGoalReachedFunctor) == 0x10);

	/**
	 * A ICheckEndReachedFunctor of the engine's. Its fields are not mapped.
	 */
	struct __declspec(novtable) CheckParameterReachedFunctor :
		public ICheckEndReachedFunctor  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::CheckParameterReachedFunctor };
		static constexpr auto VTABLE{ VTABLE::CheckParameterReachedFunctor };

		// members
		std::uint8_t unk08[0x8];  // 08
	};
	static_assert(sizeof(CheckParameterReachedFunctor) == 0x10);

	/**
	 * A ICheckEndReachedFunctor of the engine's. It adds no fields to ICheckEndReachedFunctor.
	 */
	struct __declspec(novtable) CheckStoppedMovingFunctor :
		public ICheckEndReachedFunctor  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::CheckStoppedMovingFunctor };
		static constexpr auto VTABLE{ VTABLE::CheckStoppedMovingFunctor };
	};
	static_assert(sizeof(CheckStoppedMovingFunctor) == 0x8);
}
