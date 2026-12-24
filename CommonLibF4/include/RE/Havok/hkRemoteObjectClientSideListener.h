#pragma once

namespace RE
{
	/**
	 * A class of the engine's.
	 */
	class __declspec(novtable) hkRemoteObjectClientSideListener
	{
	public:
		static constexpr auto RTTI{ RTTI::hkRemoteObjectClientSideListener };
		static constexpr auto VTABLE{ VTABLE::hkRemoteObjectClientSideListener };

		// add
		virtual ~hkRemoteObjectClientSideListener();  // 00
		virtual void Unk_01();                        // 01

		// members
		std::uint64_t unk08;  // 08
	};
	static_assert(sizeof(hkRemoteObjectClientSideListener) == 0x10);
}
