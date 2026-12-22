#pragma once

namespace RE
{
	/**
	 * A class of the engine's.
	 */
	class __declspec(novtable) BSCompanionIListener
	{
	public:
		static constexpr auto RTTI{ RTTI::BSCompanionIListener };
		static constexpr auto VTABLE{ VTABLE::BSCompanionIListener };

		// add
		virtual ~BSCompanionIListener();  // 00
		virtual void Unk_01();            // 01
	};
	static_assert(sizeof(BSCompanionIListener) == 0x8);
}
