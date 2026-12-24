#pragma once

#include "RE/Bethesda/BSResource/Stream.h"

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
			virtual bool Next(BSResource::ID& a_id);  // 00
		};
		static_assert(sizeof(IBatchRequestIter) == 0x8);
	}

	namespace BSStaticTriShapeDB
	{
		/**
		 * A BSResource::Stream of the engine's. Its fields are not mapped.
		 */
		class __declspec(novtable) CsgStream :
			public BSResource::Stream  // 00
		{
		public:
			static constexpr auto RTTI{ RTTI::BSStaticTriShapeDB__CsgStream };
			static constexpr auto VTABLE{ VTABLE::BSStaticTriShapeDB__CsgStream };

			// members
			std::uint8_t unk10[0x90];  // 10
		};
		// 0xA0 on 1.10.163 and 1.10.984, 0xA8 on 1.11.x: BSResource::Stream is larger there
		static_assert(sizeof(CsgStream) == 0xA0);
	}
}
