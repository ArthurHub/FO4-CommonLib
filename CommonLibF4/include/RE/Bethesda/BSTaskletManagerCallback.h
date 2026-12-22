#pragma once

namespace RE
{
	/**
	 * A class of the engine's.
	 */
	class __declspec(novtable) BSTaskletManagerCallback
	{
	public:
		static constexpr auto RTTI{ RTTI::BSTaskletManagerCallback };
		static constexpr auto VTABLE{ VTABLE::BSTaskletManagerCallback };

		// add
		virtual ~BSTaskletManagerCallback();  // 00
		virtual void Unk_01();                // 01
	};
	static_assert(sizeof(BSTaskletManagerCallback) == 0x8);
}
