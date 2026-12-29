#pragma once

#include "RE/Bethesda/BSLock.h"

namespace RE
{
	/**
	 * A class of the engine's: what a group of tasklets waits with.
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

		// members
		bool unk08;  // 08 - true when made
	};
	static_assert(sizeof(BSTaskletGroupData) == 0x10);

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
		std::uint64_t     unk10;        // 10
		BSCriticalSection unk18;        // 18 - guards the count of the tasks that are done
		std::uint8_t      unk40[0x10];  // 40
	};
	static_assert(sizeof(BSWin32TaskletGroupData) == 0x50);
}
