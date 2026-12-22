#pragma once

namespace RE
{
	namespace BSScript
	{
		/**
		 * A class of the engine's.
		 */
		struct __declspec(novtable) IFindBoundObjectFunctor
		{
		public:
			static constexpr auto RTTI{ RTTI::BSScript__IFindBoundObjectFunctor };
			static constexpr auto VTABLE{ VTABLE::BSScript__IFindBoundObjectFunctor };

			// add
			virtual ~IFindBoundObjectFunctor();  // 00
			virtual void Unk_01();               // 01
		};
		static_assert(sizeof(IFindBoundObjectFunctor) == 0x8);
	}
}
