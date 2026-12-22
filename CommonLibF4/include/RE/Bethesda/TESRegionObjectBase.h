#pragma once

namespace RE
{
	/**
	 * A class of the engine's.
	 */
	class __declspec(novtable) TESRegionObjectBase
	{
	public:
		static constexpr auto RTTI{ RTTI::TESRegionObjectBase };
		static constexpr auto VTABLE{ VTABLE::TESRegionObjectBase };

		// add
		virtual ~TESRegionObjectBase();  // 00
		virtual void Unk_01();           // 01
		virtual void Unk_02();           // 02
	};
	static_assert(sizeof(TESRegionObjectBase) == 0x8);

	/**
	 * A TESRegionObjectBase of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) TESRegionGrassObject :
		public TESRegionObjectBase  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::TESRegionGrassObject };
		static constexpr auto VTABLE{ VTABLE::TESRegionGrassObject };

		// add
		virtual void Unk_03();  // 03
		virtual void Unk_04();  // 04
		virtual void Unk_05();  // 05 - TESRegionGrassObject::Copy
		virtual void Unk_06();  // 06 - TESRegionGrassObject::GetGenerateChance

		// members
		std::uint8_t unk08[0x10];  // 08
	};
	static_assert(sizeof(TESRegionGrassObject) == 0x18);

	/**
	 * A TESRegionObjectBase of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) TESRegionObject :
		public TESRegionObjectBase  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::TESRegionObject };
		static constexpr auto VTABLE{ VTABLE::TESRegionObject };

		// members
		std::uint8_t unk08[0x48];  // 08
	};
	static_assert(sizeof(TESRegionObject) == 0x50);
}
