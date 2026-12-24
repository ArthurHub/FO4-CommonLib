#pragma once

namespace RE
{
	/**
	 * A class of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) BSDiscBootSystemUtility
	{
	public:
		static constexpr auto RTTI{ RTTI::BSDiscBootSystemUtility };
		static constexpr auto VTABLE{ VTABLE::BSDiscBootSystemUtility };

		// add
		virtual ~BSDiscBootSystemUtility();  // 00
		virtual void Unk_01();               // 01 - BSDiscBootSystemUtility::Initialize
		virtual void Unk_02();               // 02

		// members
		std::uint8_t unk08[0xA0];  // 08
	};
	static_assert(sizeof(BSDiscBootSystemUtility) == 0xA8);
}
