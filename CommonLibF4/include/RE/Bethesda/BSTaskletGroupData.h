#pragma once

namespace RE
{
	/**
	 * A class of the engine's. 0x8 on 1.10.163 and VR; 0x10 on 1.10.984 and later (its sized delete), so a class a mod
	 * derives from it must not put its own fields at 08 there.
	 */
	class __declspec(novtable) BSTaskletGroupData
	{
	public:
		static constexpr auto RTTI{ RTTI::BSTaskletGroupData };
		static constexpr auto VTABLE{ VTABLE::BSTaskletGroupData };

		// add
		virtual ~BSTaskletGroupData();     // 00
		virtual void WaitForCompletion();  // 01 - PDB: BSWin32TaskletGroupData::WaitForCompletion(bool)
		virtual void Cancel();             // 02 - PDB: BSWin32TaskletGroupData::Cancel(void)
		virtual void ForceProcess();       // 03 - PDB: BSWin32TaskletGroupData::ForceProcess(float)
		virtual void Unk_04();             // 04
	};
	static_assert(sizeof(BSTaskletGroupData) == 0x8);

	/**
	 * A BSTaskletGroupData of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) BSWin32TaskletGroupData :
		public BSTaskletGroupData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSWin32TaskletGroupData };
		static constexpr auto VTABLE{ VTABLE::BSWin32TaskletGroupData };

		// members
		std::uint8_t unk08[0x48];  // 08
	};
	static_assert(sizeof(BSWin32TaskletGroupData) == 0x50);
}
