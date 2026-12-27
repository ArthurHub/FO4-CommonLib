#pragma once

namespace RE
{
	class BGSTerrainNode;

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
	 * A BGSQueuedTerrainUpdate of the engine's.
	 */
	class __declspec(novtable) BGSQueuedObjectDowngrade :
		public BGSQueuedTerrainUpdate  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSQueuedObjectDowngrade };
		static constexpr auto VTABLE{ VTABLE::BGSQueuedObjectDowngrade };

		// members
		BGSTerrainNode* node;      // 08
		std::uint32_t   unk10;     // 10 - 2 when made
		bool            invalid;   // 14
		void*           newBlock;  // 18 - a handle into BGSBtoDB
	};
	static_assert(sizeof(BGSQueuedObjectDowngrade) == 0x20);

	/**
	 * A BGSQueuedTerrainUpdate of the engine's.
	 */
	class __declspec(novtable) BGSQueuedTerrainDowngrade :
		public BGSQueuedTerrainUpdate  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSQueuedTerrainDowngrade };
		static constexpr auto VTABLE{ VTABLE::BGSQueuedTerrainDowngrade };

		// members
		BGSTerrainNode* node;      // 08
		std::uint32_t   unk10;     // 10 - 1 when made
		bool            invalid;   // 14
		void*           newChunk;  // 18 - a handle
	};
	static_assert(sizeof(BGSQueuedTerrainDowngrade) == 0x20);

	/**
	 * A BGSQueuedTerrainUpdate of the engine's.
	 */
	class __declspec(novtable) BGSQueuedTerrainUpgrade :
		public BGSQueuedTerrainUpdate  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSQueuedTerrainUpgrade };
		static constexpr auto VTABLE{ VTABLE::BGSQueuedTerrainUpgrade };

		// members
		BGSTerrainNode* node;          // 08
		std::uint32_t   unk10;         // 10 - 1 when made
		bool            invalid;       // 14
		void*           newChunks[4];  // 18 - for each child of the node a handle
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
		BGSTerrainNode* node;      // 08
		std::uint64_t   unk10;     // 10
		void*           newBlock;  // 18 - a handle into BGSBtoDB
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
		BGSTerrainNode* node;             // 08
		std::uint32_t   unk10;            // 10 - 2 when made
		bool            invalid;          // 14
		void*           newBlocks[4];     // 18 - for each child of the node a handle into BGSBtoDB
		bool            blockMissing[4];  // 38 - the request failed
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
		BGSTerrainNode* node;      // 08
		std::uint64_t   unk10;     // 10
		void*           newChunk;  // 18 - a handle
	};
	static_assert(sizeof(BGSQueuedTerrainInitialLoad) == 0x20);
}
