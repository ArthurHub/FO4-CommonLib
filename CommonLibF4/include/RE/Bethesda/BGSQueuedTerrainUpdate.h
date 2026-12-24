#pragma once

namespace RE
{
	/**
	 * A class of the engine's.
	 */
	class __declspec(novtable) BGSQueuedTerrainUpdate
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSQueuedTerrainUpdate };
		static constexpr auto VTABLE{ VTABLE::BGSQueuedTerrainUpdate };

		// add
		virtual ~BGSQueuedTerrainUpdate();  // 00
		virtual void Unk_01();              // 01
		virtual void Perform();             // 02 - PDB: BGSQueuedTerrainUpgrade::Perform(void)
		virtual void Unk_03();              // 03
		virtual void Cancel();              // 04 - PDB: BGSQueuedTerrainUpgrade::Cancel(void)
		virtual void Unk_05();              // 05
	};
	static_assert(sizeof(BGSQueuedTerrainUpdate) == 0x8);

	/**
	 * A BGSQueuedTerrainUpdate of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) BGSQueuedObjectDowngrade :
		public BGSQueuedTerrainUpdate  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSQueuedObjectDowngrade };
		static constexpr auto VTABLE{ VTABLE::BGSQueuedObjectDowngrade };

		// members
		std::uint8_t unk08[0x18];  // 08
	};
	static_assert(sizeof(BGSQueuedObjectDowngrade) == 0x20);

	/**
	 * A BGSQueuedTerrainUpdate of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) BGSQueuedTerrainDowngrade :
		public BGSQueuedTerrainUpdate  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSQueuedTerrainDowngrade };
		static constexpr auto VTABLE{ VTABLE::BGSQueuedTerrainDowngrade };

		// members
		std::uint8_t unk08[0x18];  // 08
	};
	static_assert(sizeof(BGSQueuedTerrainDowngrade) == 0x20);

	/**
	 * A BGSQueuedTerrainUpdate of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) BGSQueuedTerrainUpgrade :
		public BGSQueuedTerrainUpdate  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSQueuedTerrainUpgrade };
		static constexpr auto VTABLE{ VTABLE::BGSQueuedTerrainUpgrade };

		// members
		std::uint8_t unk08[0x30];  // 08
	};
	static_assert(sizeof(BGSQueuedTerrainUpgrade) == 0x38);

	/**
	 * A BGSQueuedTerrainUpdate of the engine's, 0x20 with the same offsets and size on all four runtimes. Its fields are not mapped;
	 * its destructor releases the reference at 18.
	 */
	class __declspec(novtable) BGSQueuedObjectInitialLoad :
		public BGSQueuedTerrainUpdate  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSQueuedObjectInitialLoad };
		static constexpr auto VTABLE{ VTABLE::BGSQueuedObjectInitialLoad };

		// members
		std::uint8_t unk08[0x18];  // 08
	};
	static_assert(sizeof(BGSQueuedObjectInitialLoad) == 0x20);

	/**
	 * A BGSQueuedTerrainUpdate of the engine's, 0x40 with the same offsets and size on all four runtimes. Its fields are not mapped;
	 * its destructor releases the reference at 18.
	 */
	class __declspec(novtable) BGSQueuedObjectUpgrade :
		public BGSQueuedTerrainUpdate  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSQueuedObjectUpgrade };
		static constexpr auto VTABLE{ VTABLE::BGSQueuedObjectUpgrade };

		// members
		std::uint8_t unk08[0x38];  // 08
	};
	static_assert(sizeof(BGSQueuedObjectUpgrade) == 0x40);

	/**
	 * A BGSQueuedTerrainUpdate of the engine's, 0x20 with the same offsets and size on all four runtimes. Its fields are not mapped;
	 * its destructor releases the reference at 18.
	 */
	class __declspec(novtable) BGSQueuedTerrainInitialLoad :
		public BGSQueuedTerrainUpdate  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSQueuedTerrainInitialLoad };
		static constexpr auto VTABLE{ VTABLE::BGSQueuedTerrainInitialLoad };

		// members
		std::uint8_t unk08[0x18];  // 08
	};
	static_assert(sizeof(BGSQueuedTerrainInitialLoad) == 0x20);
}
