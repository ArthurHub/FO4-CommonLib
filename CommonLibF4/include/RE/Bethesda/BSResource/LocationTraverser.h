#pragma once

namespace RE
{
	namespace BSResource
	{
		/**
		 * A class of the engine's.
		 */
		class __declspec(novtable) LocationTraverser
		{
		public:
			static constexpr auto RTTI{ RTTI::BSResource__LocationTraverser };
			static constexpr auto VTABLE{ VTABLE::BSResource__LocationTraverser };

			// add
			virtual ~LocationTraverser();  // 00
			virtual void Unk_01();         // 01
		};
		static_assert(sizeof(LocationTraverser) == 0x8);
	}
}
