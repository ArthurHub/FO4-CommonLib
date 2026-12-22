#pragma once

namespace RE
{
	/**
	 * A class of the engine's.
	 */
	class __declspec(novtable) IPackageData
	{
	public:
		static constexpr auto RTTI{ RTTI::IPackageData };
		static constexpr auto VTABLE{ VTABLE::IPackageData };

		// add
		virtual ~IPackageData();  // 00
		virtual void Unk_01();    // 01
		virtual void Unk_02();    // 02
		virtual void Unk_03();    // 03
		virtual void Unk_04();    // 04
		virtual void Unk_05();    // 05
		virtual void Unk_06();    // 06
		virtual void Unk_07();    // 07
		virtual void Unk_08();    // 08
		virtual void Unk_09();    // 09
		virtual void Unk_0A();    // 0A
		virtual void Unk_0B();    // 0B
		virtual void Unk_0C();    // 0C
	};
	static_assert(sizeof(IPackageData) == 0x8);
}
