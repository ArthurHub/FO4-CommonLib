#pragma once

namespace RE
{
	/**
	 * A class of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) SeenData
	{
	public:
		static constexpr auto RTTI{ RTTI::SeenData };
		static constexpr auto VTABLE{ VTABLE::SeenData };

		// add
		virtual ~SeenData();                                 // 00
		virtual void SaveGame(BGSSaveFormBuffer* a_buffer);  // 01
		virtual void LoadGame();                             // 02 - PDB: IntSeenData::LoadGame(BGSLoadFormBuffer*)

		// members
		std::uint8_t unk08[0x20];  // 08
	};
	static_assert(sizeof(SeenData) == 0x28);

	/**
	 * A SeenData of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) IntSeenData :
		public SeenData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::IntSeenData };
		static constexpr auto VTABLE{ VTABLE::IntSeenData };

		// members
		std::uint8_t unk28[0x10];  // 28
	};
	static_assert(sizeof(IntSeenData) == 0x38);
}
