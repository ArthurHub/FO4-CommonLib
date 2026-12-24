#pragma once

namespace RE
{
	/**
	 * A class of the engine's.
	 */
	class __declspec(novtable) NiAllocator
	{
	public:
		static constexpr auto RTTI{ RTTI::NiAllocator };
		static constexpr auto VTABLE{ VTABLE::NiAllocator };

		// add
		virtual ~NiAllocator();  // 00
		virtual void Unk_01();   // 01
		virtual void Unk_02();   // 02
		virtual void Unk_03();   // 03
		virtual void Unk_04();   // 04
		virtual void Unk_05();   // 05
		virtual void Unk_06();   // 06
		virtual void Unk_07();   // 07
		virtual void Unk_08();   // 08
		virtual void Unk_09();   // 09
	};
	static_assert(sizeof(NiAllocator) == 0x8);

	/**
	 * A NiAllocator of the engine's. It adds no fields to NiAllocator.
	 */
	class __declspec(novtable) BSNiAllocator :
		public NiAllocator  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSNiAllocator };
		static constexpr auto VTABLE{ VTABLE::BSNiAllocator };
	};
	static_assert(sizeof(BSNiAllocator) == 0x8);

	/**
	 * A NiAllocator of the engine's. It adds no fields to NiAllocator.
	 */
	class __declspec(novtable) NiStandardAllocator :
		public NiAllocator  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NiStandardAllocator };
		static constexpr auto VTABLE{ VTABLE::NiStandardAllocator };
	};
	static_assert(sizeof(NiStandardAllocator) == 0x8);

	/**
	 * Gamebryo's fixed-size block allocator; only its chunk is declared.
	 */
	class NiFixedAllocator
	{
	public:
		struct Chunk;
	};

	/**
	 * One chunk of a NiFixedAllocator: blocksAvailable free blocks of one size in data, each free block's first byte
	 * the index of the next free one. The allocator keeps them in an array at a stride of 0x10.
	 */
	struct NiFixedAllocator::Chunk
	{
	public:
		/**
		 * Allocates a_blocks blocks of a_blockSize bytes (NiExternalAlignedMalloc, 8-aligned), all free: block i's first
		 * byte is i + 1, firstAvailableBlock 0.
		 */
		void Init(std::size_t a_blockSize, std::uint8_t a_blocks)
		{
			using func_t = decltype(&Chunk::Init);
			static REL::Relocation<func_t> func{ REL::VariantID(777837, 2268650, 0x1BA6670) };  // VR: checked
			return func(this, a_blockSize, a_blocks);
		}

		// members
		std::uint8_t* data;                 // 00
		std::uint8_t  firstAvailableBlock;  // 08
		std::uint8_t  blocksAvailable;      // 09
	};
	static_assert(sizeof(NiFixedAllocator::Chunk) == 0x10);
}
