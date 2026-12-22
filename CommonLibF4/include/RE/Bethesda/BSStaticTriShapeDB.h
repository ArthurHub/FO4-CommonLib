#pragma once

namespace RE
{
	namespace BSStaticTriShapeDB
	{
		/**
		 * A class of the engine's.
		 */
		class __declspec(novtable) IBatchRequestIter
		{
		public:
			static constexpr auto RTTI{ RTTI::BSStaticTriShapeDB__IBatchRequestIter };
			static constexpr auto VTABLE{ VTABLE::BSStaticTriShapeDB__IBatchRequestIter };

			// add
			virtual void Unk_00();  // 00
		};
		static_assert(sizeof(IBatchRequestIter) == 0x8);
	}
}
