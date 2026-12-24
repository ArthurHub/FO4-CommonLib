#pragma once

namespace RE
{
	namespace BSStaticTriShapeDB
	{
		/**
		 * A class of the engine's. Its fields are not mapped.
		 */
		class __declspec(novtable) Builder
		{
		public:
			static constexpr auto RTTI{ RTTI::BSStaticTriShapeDB__Builder };
			static constexpr auto VTABLE{ VTABLE::BSStaticTriShapeDB__Builder };

			// add
			virtual ~Builder();  // 00

			// members
			std::uint8_t unk08[0x88];  // 08
		};
		static_assert(sizeof(Builder) == 0x90);
	}
}
