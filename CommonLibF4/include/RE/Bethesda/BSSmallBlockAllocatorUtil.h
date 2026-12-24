#pragma once

namespace RE
{
	namespace BSSmallBlockAllocatorUtil
	{
		/**
		 * A class of the engine's. Its fields are not mapped.
		 */
		class __declspec(novtable) UserPoolBase
		{
		public:
			static constexpr auto RTTI{ RTTI::BSSmallBlockAllocatorUtil__UserPoolBase };
			static constexpr auto VTABLE{ VTABLE::BSSmallBlockAllocatorUtil__UserPoolBase };

			// add
			virtual ~UserPoolBase();  // 00

			// members
			std::uint8_t unk08[0x30];  // 08
		};
		static_assert(sizeof(UserPoolBase) == 0x38);
	}
}
