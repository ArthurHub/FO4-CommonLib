#pragma once

namespace RE
{
	/**
	 * A class of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) InitActionI
	{
	public:
		static constexpr auto RTTI{ RTTI::InitActionI };
		static constexpr auto VTABLE{ VTABLE::InitActionI };

		// add
		virtual ~InitActionI();  // 00
		virtual void Unk_01();   // 01
		virtual void Unk_02();   // 02
		virtual void Unk_03();   // 03 - InitActionI::SaveGame
		virtual void Unk_04();   // 04
		virtual void Unk_05();   // 05
		virtual void Unk_06();   // 06

		// members
		std::uint8_t unk08[0x8];  // 08
	};
	static_assert(sizeof(InitActionI) == 0x10);
}
