#pragma once

namespace RE
{
	/**
	 * A class of the engine's.
	 */
	class __declspec(novtable) IStringForwarder
	{
	public:
		static constexpr auto RTTI{ RTTI::IStringForwarder };
		static constexpr auto VTABLE{ VTABLE::IStringForwarder };

		// add
		virtual ~IStringForwarder();  // 00
		virtual void Unk_01();        // 01
	};
	static_assert(sizeof(IStringForwarder) == 0x8);
}
