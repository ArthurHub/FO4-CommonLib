#pragma once

namespace RE
{
	class hkClass;
	class hkReferencedObject;

	/**
	 * A class of the engine's.
	 */
	class __declspec(novtable) hkRemoteObjectClientSideListener
	{
	public:
		static constexpr auto RTTI{ RTTI::hkRemoteObjectClientSideListener };
		static constexpr auto VTABLE{ VTABLE::hkRemoteObjectClientSideListener };

		using SendFunction = void(hkReferencedObject* a_object);

		// add
		virtual ~hkRemoteObjectClientSideListener();                                               // 00
		virtual void ReceiveObjectCallback(hkReferencedObject* a_object, const hkClass* a_class);  // 01

		// members
		SendFunction* sendFunction;  // 08
	};
	static_assert(sizeof(hkRemoteObjectClientSideListener) == 0x10);
}
