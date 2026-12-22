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
		virtual void Unk_02();              // 02
		virtual void Unk_03();              // 03
		virtual void Unk_04();              // 04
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
}
