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
			virtual void Create();             // 01 - PDB: REFREventCallbacks::ConcreteEventCallbackFactory<TerminalRunResultsCallback>::Create(BSTSmartPointer<REFREventCallbacks::IEventCallback,BSTSmartPointerIntrusiveRefCount>&)
			virtual void Unk_02();             // 02
			virtual void Unk_03();             // 03
			virtual void SetNext();            // 04 - PDB: REFREventCallbacks::ConcreteEventCallbackFactory<TerminalRunResultsCallback>::SetNext(REFREventCallbacks::IEventCallbackFactory*)
		};
		static_assert(sizeof(IEventCallbackFactory) == 0x8);
	}
}
