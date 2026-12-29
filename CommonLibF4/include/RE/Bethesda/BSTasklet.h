#pragma once

#include "RE/Bethesda/BSLock.h"

namespace RE
{
	/**
	 * A class of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) BSTasklet
	{
	public:
		static constexpr auto RTTI{ RTTI::BSTasklet };
		static constexpr auto VTABLE{ VTABLE::BSTasklet };

		// add
		virtual ~BSTasklet();  // 00

		// members
		std::uint8_t unk08[0x8];  // 08
	};
	static_assert(sizeof(BSTasklet) == 0x10);

	/**
	 * A class of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) BSTaskletData
	{
	public:
		static constexpr auto RTTI{ RTTI::BSTaskletData };
		static constexpr auto VTABLE{ VTABLE::BSTaskletData };

		// add
		virtual ~BSTaskletData();  // 00
		virtual void Unk_01();     // 01
		virtual void Unk_02();     // 02
		virtual void Unk_03();     // 03

		// members
		std::uint8_t unk08[0x8];  // 08
	};
	static_assert(sizeof(BSTaskletData) == 0x10);

	/**
	 * A class of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) BSTaskletManager
	{
	public:
		static constexpr auto RTTI{ RTTI::BSTaskletManager };
		static constexpr auto VTABLE{ VTABLE::BSTaskletManager };

		// add
		virtual ~BSTaskletManager();  // 00
		virtual void Unk_01();        // 01
		virtual void Unk_02() = 0;    // 02
		virtual void Unk_03() = 0;    // 03
		virtual void Unk_04() = 0;    // 04
		virtual void Unk_05() = 0;    // 05
		virtual void Unk_06() = 0;    // 06
		virtual void Unk_07() = 0;    // 07
		virtual void Unk_08() = 0;    // 08
		virtual void Unk_09();        // 09

		// members
		std::uint8_t unk08[0x18];  // 08
	};
	static_assert(sizeof(BSTaskletManager) == 0x20);

	/**
	 * A BSTaskletManager of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) BSWin32TaskletManager :
		public BSTaskletManager  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSWin32TaskletManager };
		static constexpr auto VTABLE{ VTABLE::BSWin32TaskletManager };

		// members
		std::uint8_t      unk20[0x60];   // 20
		BSCriticalSection unk80;         // 80
		std::uint8_t      unkA8[0xA08];  // A8
	};
	static_assert(sizeof(BSWin32TaskletManager) == 0xAB0);
}
