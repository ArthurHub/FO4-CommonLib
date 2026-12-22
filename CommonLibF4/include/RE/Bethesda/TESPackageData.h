#pragma once

namespace RE
{
	/**
	 * A class of the engine's.
	 */
	class __declspec(novtable) TESPackageData
	{
	public:
		static constexpr auto RTTI{ RTTI::TESPackageData };
		static constexpr auto VTABLE{ VTABLE::TESPackageData };

		// add
		virtual ~TESPackageData();  // 00
		virtual void Unk_01();      // 01
		virtual void Unk_02();      // 02
		virtual void Unk_03();      // 03
		virtual void Unk_04();      // 04
		virtual void Unk_05();      // 05
	};
	static_assert(sizeof(TESPackageData) == 0x8);
}
