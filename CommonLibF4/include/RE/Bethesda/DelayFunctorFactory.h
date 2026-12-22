#pragma once

namespace RE
{
	namespace GameScript
	{
		/**
		 * A class of the engine's.
		 */
		class __declspec(novtable) DelayFunctorFactory
		{
		public:
			static constexpr auto RTTI{ RTTI::GameScript__DelayFunctorFactory };
			static constexpr auto VTABLE{ VTABLE::GameScript__DelayFunctorFactory };

			// add
			virtual ~DelayFunctorFactory();  // 00
			virtual void Unk_01();           // 01
			virtual void Unk_02();           // 02
		};
		static_assert(sizeof(DelayFunctorFactory) == 0x8);
	}
}
