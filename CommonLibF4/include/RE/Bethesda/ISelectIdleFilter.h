#pragma once

namespace RE
{
	/**
	 * A class of the engine's.
	 */
	struct __declspec(novtable) ISelectIdleFilter
	{
	public:
		static constexpr auto RTTI{ RTTI::ISelectIdleFilter };
		static constexpr auto VTABLE{ VTABLE::ISelectIdleFilter };

		// add
		virtual ~ISelectIdleFilter();  // 00
		virtual void Unk_01();         // 01
		virtual void Unk_02();         // 02
	};
	static_assert(sizeof(ISelectIdleFilter) == 0x8);

	namespace MovementSelectIdleUtils
	{
		/**
		 * A ISelectIdleFilter of the engine's. Its fields are not mapped.
		 */
		struct __declspec(novtable) SelectClosestIdleToMovementSelectionData :
			public ISelectIdleFilter  // 00
		{
		public:
			static constexpr auto RTTI{ RTTI::MovementSelectIdleUtils__SelectClosestIdleToMovementSelectionData };
			static constexpr auto VTABLE{ VTABLE::MovementSelectIdleUtils__SelectClosestIdleToMovementSelectionData };

			// members
			std::uint8_t unk08[0x20];  // 08
		};
		static_assert(sizeof(SelectClosestIdleToMovementSelectionData) == 0x28);
	}

	namespace MovementSelectIdleUtils
	{
		/**
		 * A ISelectIdleFilter of the engine's. Its fields are not mapped.
		 */
		struct __declspec(novtable) SelectClosestIdleToPath :
			public ISelectIdleFilter  // 00
		{
		public:
			static constexpr auto RTTI{ RTTI::MovementSelectIdleUtils__SelectClosestIdleToPath };
			static constexpr auto VTABLE{ VTABLE::MovementSelectIdleUtils__SelectClosestIdleToPath };

			// members
			std::uint8_t unk08[0x20];  // 08
		};
		static_assert(sizeof(SelectClosestIdleToPath) == 0x28);
	}
}
