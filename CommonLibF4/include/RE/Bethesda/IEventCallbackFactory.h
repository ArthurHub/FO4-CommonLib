#pragma once

namespace RE
{
	namespace REFREventCallbacks
	{
		/**
		 * A class of the engine's.
		 */
		class __declspec(novtable) IEventCallbackFactory
		{
		public:
			static constexpr auto RTTI{ RTTI::REFREventCallbacks__IEventCallbackFactory };
			static constexpr auto VTABLE{ VTABLE::REFREventCallbacks__IEventCallbackFactory };

			// add
			virtual ~IEventCallbackFactory();  // 00
			virtual void Unk_01();             // 01
			virtual void Unk_02();             // 02
			virtual void Unk_03();             // 03
			virtual void Unk_04();             // 04
		};
		static_assert(sizeof(IEventCallbackFactory) == 0x8);
	}
}
