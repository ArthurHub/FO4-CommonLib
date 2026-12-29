#pragma once

#include "RE/Bethesda/BSLock.h"

namespace RE
{
	class HeapBlock;

	namespace CompactingStore
	{
		class Store;
	}

	enum class MEM_CONTEXT : std::int32_t;

	class BSSmallBlockAllocator;

	struct HeapStats;
	struct MemoryStats;

	class __declspec(novtable) IMemoryStoreBase
	{
	public:
		static constexpr auto RTTI{ RTTI::IMemoryStoreBase };
		static constexpr auto VTABLE{ VTABLE::IMemoryStoreBase };

		virtual ~IMemoryStoreBase() = default;  // 00

		// add
		virtual std::size_t Size(void const* a_mem) const = 0;                 // 01
		virtual void        GetMemoryStats(MemoryStats* a_stats) = 0;          // 02
		virtual bool        ContainsBlockImpl(const void* a_block) const = 0;  // 03
	};
	static_assert(sizeof(IMemoryStoreBase) == 0x8);

	class __declspec(novtable) IMemoryStore :
		public IMemoryStoreBase  // 0
	{
	public:
		static constexpr auto RTTI{ RTTI::IMemoryStore };
		static constexpr auto VTABLE{ VTABLE::IMemoryStore };

		// NOLINTNEXTLINE(modernize-use-override)
		virtual ~IMemoryStore() = default;  // 00

		// add
		virtual void* AllocateAlignImpl(std::size_t a_size, std::uint32_t a_alignment) = 0;                                                 // 04
		virtual void  DeallocateAlignImpl(void*& a_block) = 0;                                                                              // 05
		virtual void* TryAllocateImpl([[maybe_unused]] std::size_t a_size, [[maybe_unused]] std::uint32_t a_alignment) { return nullptr; }  // 06
	};
	static_assert(sizeof(IMemoryStore) == 0x8);

	class __declspec(novtable) IMemoryHeap :
		public IMemoryStore  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::IMemoryHeap };
		static constexpr auto VTABLE{ VTABLE::IMemoryHeap };

		// NOLINTNEXTLINE(modernize-use-override)
		virtual ~IMemoryHeap() = default;

		// override (IMemoryStore)
		bool  ContainsBlockImpl(const void* a_block) const override { return PointerInHeap(a_block); }                             // 03
		void* AllocateAlignImpl(std::size_t a_size, std::uint32_t a_alignment) override { return Allocate(a_size, a_alignment); }  // 04
		void  DeallocateAlignImpl(void*& a_block) override { Deallocate(a_block, 0); }                                             // 05

		// add
		virtual const char*   GetName() const = 0;                                                      // 07
		virtual void*         Allocate(std::size_t a_size, std::uint32_t a_alignment) = 0;              // 08
		virtual void          Deallocate(void* a_mem, std::uint32_t) = 0;                               // 09
		virtual bool          PointerInHeap(const void* a_pointer) const = 0;                           // 0A
		virtual std::size_t   TotalSize(const void* a_pointer) const = 0;                               // 0B
		virtual void          GetHeapStats(HeapStats* a_stats, bool a_fullBlockInfo) = 0;               // 0C
		virtual bool          ShouldTrySmallBlockPools(std::size_t a_size, MEM_CONTEXT a_context) = 0;  // 0D
		virtual std::uint32_t GetPageSize() const = 0;                                                  // 0E
	};
	static_assert(sizeof(IMemoryHeap) == 0x8);

	class __declspec(novtable) ScrapHeap :
		public IMemoryStore  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ScrapHeap };
		static constexpr auto VTABLE{ VTABLE::ScrapHeap };

		struct Block
		{
		public:
			// members
			std::size_t sizeFlags;  // 00
			Block*      prev;       // 08
		};
		static_assert(sizeof(Block) == 0x10);

		struct FreeBlock :
			public Block  // 00
		{
		public:
			// members
			FreeBlock* left;   // 10
			FreeBlock* right;  // 18
		};
		static_assert(sizeof(FreeBlock) == 0x20);

		struct FreeTreeNode :
			public FreeBlock  // 00
		{
		public:
			// members
			FreeTreeNode** root;            // 20
			FreeTreeNode*  leftNode;        // 28
			FreeTreeNode*  rightNode;       // 30
			std::size_t    parentAndBlack;  // 38
		};
		static_assert(sizeof(FreeTreeNode) == 0x40);

		// NOLINTNEXTLINE(modernize-use-equals-default)
		~ScrapHeap() override { REX::W32::VirtualFree(baseAddress, 0, REX::W32::MEM_RELEASE); }  // 00

		// override (IMemoryStore)
		std::size_t Size(void const* a_mem) const override { return *static_cast<const std::size_t*>(a_mem) & ~(std::size_t{ 3 } << 62); }  // 01
		void        GetMemoryStats(MemoryStats*) override { return; }                                                                       // 02
		bool        ContainsBlockImpl(const void* a_block) const override { return baseAddress <= a_block && a_block <= endAddress; }       // 03
		void*       AllocateAlignImpl(std::size_t a_size, std::uint32_t a_alignment) override { return Allocate(a_size, a_alignment); }     // 04
		void        DeallocateAlignImpl(void*& a_block) override { Deallocate(a_block), a_block = nullptr; }                                // 05

		ScrapHeap() = default;

		/**
		 * A scrap heap that reserves a_reserveSize bytes of address space (rounded up to 64 KB) and commits a_minCommit
		 * (at least 64 KB) to begin with, through the engine's constructor. The destructor gives the space back.
		 */
		ScrapHeap(std::size_t a_reserveSize, std::size_t a_minCommit) { ctor(a_reserveSize, a_minCommit); }

		/**
		 * Frees what the heap keeps free and decommits its unused pages, unless SetKeepPages asked to keep them.
		 */
		void Clean()
		{
			using func_t = decltype(&ScrapHeap::Clean);
			static REL::Relocation<func_t> func{ REL::RelocationID(550677, 2267990) };  // VR: tested
			return func(this);
		}

		void* Allocate(std::size_t a_size, std::size_t a_alignment)
		{
			using func_t = decltype(&ScrapHeap::Allocate);
			static REL::Relocation<func_t> func{ REL::RelocationID(1085394, 2267983) };
			return func(this, a_size, a_alignment);
		}

		void Deallocate(void* a_mem)
		{
			using func_t = decltype(&ScrapHeap::Deallocate);
			static REL::Relocation<func_t> func{ REL::RelocationID(923307, 2267984) };
			return func(this, a_mem);
		}

		/**
		 * Asks Clean to keep the committed pages: counts the requests (keepPagesRequest), one ClearKeepPages each.
		 */
		void SetKeepPages()
		{
			using func_t = decltype(&ScrapHeap::SetKeepPages);
			static REL::Relocation<func_t> func{ REL::RelocationID(1255203, 2267988) };  // VR: tested
			return func(this);
		}

		/**
		 * Takes back one SetKeepPages request, then runs Clean.
		 */
		void ClearKeepPages()
		{
			using func_t = decltype(&ScrapHeap::ClearKeepPages);
			static REL::Relocation<func_t> func{ REL::RelocationID(111657, 2267989) };  // VR: tested
			return func(this);
		}

		/**
		 * Does nothing on every runtime (an empty function of the engine's).
		 */
		void SetMaxMemory(std::uint32_t a_maxMemory)
		{
			using func_t = decltype(&ScrapHeap::SetMaxMemory);
			static REL::Relocation<func_t> func{ REL::RelocationID(1507719, 2720931) };  // VR: tested
			return func(this, a_maxMemory);
		}

		/**
		 * The block after a_block in the heap's space (its header plus its size on), or null for the last block.
		 */
		[[nodiscard]] Block* GetSuccessor(Block* a_block)
		{
			using func_t = decltype(&ScrapHeap::GetSuccessor);
			static REL::Relocation<func_t> func{ REL::RelocationID(1241600, 2267992) };  // VR: tested
			return func(this, a_block);
		}

		/**
		 * Puts a free block on its small-block list (sizes up to 0x30) or into the free tree, and counts it in
		 * totalFreeBlocks (and freeSmallBlocks). The block's header must already say it is free.
		 */
		void InsertFreeBlock(FreeBlock* a_block)
		{
			using func_t = decltype(&ScrapHeap::InsertFreeBlock);
			static REL::Relocation<func_t> func{ REL::RelocationID(975239, 2267993) };  // VR: tested
			return func(this, a_block);
		}

		/**
		 * Takes a free block off its small-block list or out of the free tree, and uncounts it.
		 */
		void RemoveFreeBlock(FreeBlock* a_block)
		{
			using func_t = decltype(&ScrapHeap::RemoveFreeBlock);
			static REL::Relocation<func_t> func{ REL::RelocationID(84225, 2267994) };  // VR: tested
			return func(this, a_block);
		}

		// members
		FreeBlock*    smallBlocks[6]{ nullptr };  // 08
		FreeTreeNode* freeList{ nullptr };        // 38
		Block*        lastBlock{ nullptr };       // 40
		std::byte*    baseAddress{ nullptr };     // 48
		std::byte*    endAddress{ nullptr };      // 50
		std::byte*    commitEnd{ nullptr };       // 58
		std::size_t   reserveSize;                // 60
		std::size_t   minCommit{ 1u << 17 };      // 68
		std::size_t   totalAllocated{ 0 };        // 70
		std::uint32_t keepPagesRequest{ 0 };      // 78
		std::uint32_t totalFreeBlocks{ 0 };       // 7C
		std::uint32_t freeSmallBlocks{ 0 };       // 80
		std::uint32_t totalAllocatedBlocks{ 0 };  // 84
		std::uint32_t pmpBarrier{ 0 };            // 88

	private:
		ScrapHeap* ctor(std::size_t a_reserveSize, std::size_t a_minCommit)
		{
			using func_t = decltype(&ScrapHeap::ctor);
			static REL::Relocation<func_t> func{ REL::RelocationID(48809, 2267981) };  // VR: tested
			return func(this, a_reserveSize, a_minCommit);
		}
	};
	static_assert(sizeof(ScrapHeap) == 0x90);

	class MemoryManager
	{
	public:
		struct AutoScrapBuffer
		{
		public:
			AutoScrapBuffer() { Ctor(); }

			// A buffer of a_size bytes from the thread's scrap heap; a_size 0 leaves the empty sentinel, as Ctor() does.
			AutoScrapBuffer(std::size_t a_size, std::size_t a_alignment) { CtorSized(a_size, a_alignment); }

			AutoScrapBuffer(const AutoScrapBuffer&) = delete;

			/**
			 * Takes a_rhs's buffer and leaves a_rhs a fresh empty one (the engine's sentinel, which Dtor skips), as the
			 * engine's own moves do. REL's class results rely on it: they move the result out, then destroy it.
			 */
			AutoScrapBuffer(AutoScrapBuffer&& a_rhs) noexcept
			{
				Ctor();
				std::swap(ptr, a_rhs.ptr);
			}

			~AutoScrapBuffer() { Dtor(); }

			AutoScrapBuffer& operator=(const AutoScrapBuffer&) = delete;

			/**
			 * Swaps the buffers: a_rhs frees this one's old buffer when it is destroyed.
			 */
			AutoScrapBuffer& operator=(AutoScrapBuffer&& a_rhs) noexcept
			{
				std::swap(ptr, a_rhs.ptr);
				return *this;
			}

			[[nodiscard]] void* GetPtr() const noexcept { return ptr; }

			// members
			void* ptr{ nullptr };  // 0

		private:
			AutoScrapBuffer* Ctor()
			{
				using func_t = decltype(&AutoScrapBuffer::Ctor);
				static REL::Relocation<func_t> func{ REL::RelocationID(1571567, 2267865) };
				return func(this);
			}

			AutoScrapBuffer* CtorSized(std::size_t a_size, std::size_t a_alignment)
			{
				using func_t = decltype(&AutoScrapBuffer::CtorSized);
				static REL::Relocation<func_t> func{ REL::RelocationID(1305199, 2267866) };  // VR: tested
				return func(this, a_size, a_alignment);
			}

			void Dtor()
			{
				using func_t = decltype(&AutoScrapBuffer::Dtor);
				static REL::Relocation<func_t> func{ REL::RelocationID(68625, 2267867) };
				return func(this);
			}
		};
		static_assert(sizeof(AutoScrapBuffer) == 0x8);

		struct ThreadScrapHeap
		{
		public:
			// members
			ScrapHeap        heap;                                            // 00
			ThreadScrapHeap* next{ nullptr };                                 // 90
			std::uint32_t    owningThread{ REX::W32::GetCurrentThreadId() };  // 98
		};
		static_assert(sizeof(ThreadScrapHeap) == 0xA0);

		[[nodiscard]] static MemoryManager& GetSingleton()
		{
			using func_t = decltype(&MemoryManager::GetSingleton);
			const REL::Relocation<func_t> func{ REL::RelocationID(343176, 2193197, 343176, 4471522) };
			return func();
		}

		[[nodiscard]] void* Allocate(std::size_t a_size, std::uint32_t a_alignment, bool a_alignmentRequired)
		{
			using func_t = decltype(&MemoryManager::Allocate);
			const REL::Relocation<func_t> func{ REL::RelocationID(652767, 2267872) };
			return func(this, a_size, a_alignment, a_alignmentRequired);
		}

		void Deallocate(void* a_mem, bool a_alignmentRequired)
		{
			using func_t = decltype(&MemoryManager::Deallocate);
			const REL::Relocation<func_t> func{ REL::RelocationID(1582181, 2267874) };
			return func(this, a_mem, a_alignmentRequired);
		}

		[[nodiscard]] ScrapHeap* GetThreadScrapHeap()
		{
			using func_t = decltype(&MemoryManager::GetThreadScrapHeap);
			const REL::Relocation<func_t> func{ REL::RelocationID(1495205, 2267850) };
			return func(this);
		}

		[[nodiscard]] void* Reallocate(void* a_oldMem, std::size_t a_newSize, std::uint32_t a_alignment, bool a_alignmentRequired)
		{
			using func_t = decltype(&MemoryManager::Reallocate);
			const REL::Relocation<func_t> func{ REL::RelocationID(1502917, 2267873) };
			return func(this, a_oldMem, a_newSize, a_alignment, a_alignmentRequired);
		}

		/**
		 * Gives back the small-block pools' unused pages.
		 */
		void CleanPools()
		{
			using func_t = decltype(&MemoryManager::CleanPools);
			static REL::Relocation<func_t> func{ REL::RelocationID(1069766, 2267846) };  // VR: tested
			return func(this);
		}

		void RegisterMemoryManager()
		{
			using func_t = decltype(&MemoryManager::RegisterMemoryManager);
			const REL::Relocation<func_t> func{ REL::RelocationID(453212, 2228356) };
			return func(this);
		}

		/**
		 * Cleans the compacting store, when there is one; it moves blocks only on a thread that allows it (a thread-local
		 * flag), as the memory problem passes do.
		 */
		void CleanCompactingStore(bool a_arg)
		{
			using func_t = decltype(&MemoryManager::CleanCompactingStore);
			static REL::Relocation<func_t> func{ REL::RelocationID(364987, 2267847) };  // VR: tested
			return func(this, a_arg);
		}

		/**
		 * The out-of-memory handler an allocation runs when a_heap couldn't give a_size bytes: runs memory problem pass
		 * a_pass (ProcessMemoryProblemImpl) and returns the next pass to run. It frees the game's caches.
		 */
		std::int32_t ProcessMemoryProblem(IMemoryHeap* a_heap, std::int32_t a_pass, bool* a_arg3, std::size_t a_size)
		{
			using func_t = decltype(&MemoryManager::ProcessMemoryProblem);
			static REL::Relocation<func_t> func{ REL::RelocationID(96031, 2267864) };  // VR: tested
			return func(this, a_heap, a_pass, a_arg3, a_size);
		}

		/**
		 * Runs memory problem pass a_pass (0 to 7: purges, pool and compacting store cleanups) for a_heap; returns the
		 * next pass.
		 */
		std::int32_t ProcessMemoryProblemImpl(IMemoryHeap* a_heap, std::int32_t a_pass, bool* a_arg3)
		{
			using func_t = decltype(&MemoryManager::ProcessMemoryProblemImpl);
			static REL::Relocation<func_t> func{ REL::RelocationID(706180, 2228358) };  // VR: tested
			return func(this, a_heap, a_pass, a_arg3);
		}

		/**
		 * The manager's start-up step that makes its heaps (MemoryHeap allocations of 0x2B0 bytes). It runs once, from
		 * the manager's construction: a second call makes a second set.
		 */
		void SpecifyMemoryLayout()
		{
			using func_t = decltype(&MemoryManager::SpecifyMemoryLayout);
			static REL::Relocation<func_t> func{ REL::RelocationID(433356, 2228360) };  // VR: tested
			return func(this);
		}

		/**
		 * The manager's start-up step that constructs the engine's one global BSSmallBlockAllocator in place (1 GB of
		 * address space, 4 MB pages), not pools of this manager's own. It runs once, from the manager's construction; a
		 * second call re-constructs the live allocator.
		 */
		void SpecifyPools()
		{
			using func_t = decltype(&MemoryManager::SpecifyPools);
			static REL::Relocation<func_t> func{ REL::RelocationID(1410259, 2228357) };  // VR: tested
			return func(this);
		}

		/**
		 * The manager's lazy construction: the first thread to move a_state from 0 to 1 constructs the manager in
		 * a_storage, sets a_state to 2; the others wait for 2. Returns at once on a thread that has run it.
		 */
		static void UpdateInitState(MemoryManager* a_storage, std::uint32_t* a_state)
		{
			using func_t = decltype(&MemoryManager::UpdateInitState);
			static REL::Relocation<func_t> func{ REL::RelocationID(597736, 2267875) };  // VR: tested
			return func(a_storage, a_state);
		}

		/**
		 * The usable size of a block Allocate returned: at least what was asked for.
		 */
		[[nodiscard]] std::size_t Size(void* a_block)
		{
			using func_t = decltype(&MemoryManager::Size);
			static REL::Relocation<func_t> func{ REL::RelocationID(1453698, 2267858) };  // VR: verified
			return func(this, a_block);
		}

		/**
		 * Makes the small block pools, once at the start of the game.
		 */
		void CreatePoolStore()
		{
			using func_t = decltype(&MemoryManager::CreatePoolStore);
			static REL::Relocation<func_t> func{ REL::VariantID(1557709, 2267868, 0x1B91730) };  // VR: checked
			return func(this);
		}

		// members
		bool                    initialized{ false };                    // 000
		std::uint16_t           numHeaps{ 0 };                           // 002
		std::uint16_t           numPhysicalHeaps{ 0 };                   // 004
		IMemoryHeap**           heaps{ nullptr };                        // 008
		bool*                   allowOtherContextAllocs{ nullptr };      // 010
		IMemoryHeap*            heapsByContext[127]{ nullptr };          // 018
		ThreadScrapHeap*        threadScrapHeap{ nullptr };              // 410
		IMemoryHeap**           physicalHeaps{ nullptr };                // 418
		IMemoryHeap*            bigAllocHeap{ nullptr };                 // 420
		IMemoryHeap*            emergencyHeap{ nullptr };                // 428
		BSSmallBlockAllocator*  smallBlockAllocator{ nullptr };          // 430
		CompactingStore::Store* compactingStore{ nullptr };              // 438
		IMemoryHeap*            externalHavokAllocator{ nullptr };       // 440
		bool                    specialHeaps{ false };                   // 448
		bool                    allowPoolUse{ true };                    // 449
		std::uint32_t           sysAllocBytes{ 0 };                      // 44C
		std::uint32_t           mallocBytes{ 0 };                        // 450
		std::uint32_t           alignmentForPools{ 4 };                  // 454
		std::uint32_t           mainThreadMemoryProblemPassSignal{ 0 };  // 458
		std::size_t             failedAllocationSize{ 0 };               // 460
		std::uint32_t           numMemoryProblemPassesRun{ 0 };          // 468
		std::size_t             timeOfLastMemoryProblemPass{ 0 };        // 470
		IMemoryHeap*            defaultHeap{ nullptr };                  // 478
	};
	static_assert(sizeof(MemoryManager) == 0x480);

	[[nodiscard]] inline void* malloc(std::size_t a_size)
	{
		auto& mem = MemoryManager::GetSingleton();
		return mem.Allocate(a_size, 0, false);
	}

	template <class T>
	[[nodiscard]] T* malloc()
	{
		return static_cast<T*>(malloc(sizeof(T)));
	}

	[[nodiscard]] inline void* aligned_alloc(std::size_t a_alignment, std::size_t a_size)
	{
		auto& mem = MemoryManager::GetSingleton();
		return mem.Allocate(a_size, static_cast<std::uint32_t>(a_alignment), true);
	}

	template <class T>
	[[nodiscard]] T* aligned_alloc()
	{
		return static_cast<T*>(aligned_alloc(alignof(T), sizeof(T)));
	}

	[[nodiscard]] inline void* calloc(std::size_t a_num, std::size_t a_size)
	{
		const auto ret = malloc(a_num * a_size);
		if (ret) {
			std::memset(ret, 0, a_num * a_size);
		}
		return ret;
	}

	template <class T>
	[[nodiscard]] T* calloc(std::size_t a_num)
	{
		return static_cast<T*>(calloc(a_num, sizeof(T)));
	}

	[[nodiscard]] inline void* realloc(void* a_ptr, std::size_t a_newSize)
	{
		auto& mem = MemoryManager::GetSingleton();
		return mem.Reallocate(a_ptr, a_newSize, 0, false);
	}

	[[nodiscard]] inline void* aligned_realloc(void* a_ptr, std::size_t a_alignment, std::size_t a_newSize)
	{
		auto& mem = MemoryManager::GetSingleton();
		return mem.Reallocate(a_ptr, a_newSize, static_cast<std::uint32_t>(a_alignment), true);
	}

	inline void free(void* a_ptr)
	{
		auto& mem = MemoryManager::GetSingleton();
		return mem.Deallocate(a_ptr, false);
	}

	inline void aligned_free(void* a_ptr)
	{
		auto& mem = MemoryManager::GetSingleton();
		return mem.Deallocate(a_ptr, true);
	}

	/**
	 * The engine's page heap: blocks in address space it reserves and commits itself, its free blocks in 32 lists
	 * (from 0A8) and 32 trees (from 1A8). The slots it adds are the page steps MemoryHeap implements.
	 */
	class __declspec(novtable) AbstractHeap :
		public IMemoryHeap  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::AbstractHeap };
		static constexpr auto VTABLE{ VTABLE::AbstractHeap };

		// add
		virtual void*       DoHeapAllocation(std::size_t a_reserveSize, std::size_t a_commitSize) = 0;  // 0F
		virtual void        Unk_10(void* a_base) = 0;                                                   // 10
		virtual std::size_t CreateMorePages(void* a_base, std::size_t a_offset, std::size_t a_size);    // 11
		virtual std::size_t CleanExtraPages(void* a_top, std::size_t a_offset, std::size_t a_size);     // 12
		virtual void        DecommitPages(void* a_block);                                               // 13
		virtual void        Unk_14();                                                                   // 14

		// members
		std::uint8_t  criticalSection[0x28];  // 08 - a Windows CRITICAL_SECTION
		const char*   name;                   // 30
		std::size_t   minFreeBlockSize;       // 38
		std::uint32_t pageSize;               // 40
		std::uint32_t pageSizeFlag;           // 44
		std::size_t   memHeapSize;            // 48
		std::size_t   initialSize;            // 50
		std::size_t   currentSize;            // 58
		std::size_t   wastedMemory;           // 60
		std::size_t   memAllocated;           // 68
		std::size_t   memAllocatedHigh;       // 70 - the most there was
		std::size_t   blockMemAllocated;      // 78
		char*         memHeap;                // 80
		std::int32_t  numBlocks;              // 88
		HeapBlock*    blockHead;              // 90
		HeapBlock*    blockTail;              // 98
		std::int32_t  numFreeBlocks;          // A0
		bool          allowDecommits;         // A4
		bool          supportsSwapping;       // A5
		HeapBlock*    smallFreeLists[32];     // A8 - by size, 0x10 apart
		HeapBlock*    largeFreeTrees[32];     // 1A8
	};
	static_assert(sizeof(AbstractHeap) == 0x2A8);

	/**
	 * The engine's MemoryHeap: an AbstractHeap whose pages are VirtualAlloc's. MemoryManager::SpecifyMemoryLayout makes
	 * its heaps of this class.
	 */
	class __declspec(novtable) MemoryHeap :
		public AbstractHeap  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::MemoryHeap };
		static constexpr auto VTABLE{ VTABLE::MemoryHeap };

		// override (AbstractHeap)
		/**
		 * Reserves a_reserveSize bytes of address space and commits the first a_commitSize; null when either fails.
		 */
		void* DoHeapAllocation(std::size_t a_reserveSize, std::size_t a_commitSize) override;  // 0F

		/**
		 * Releases the whole space DoHeapAllocation reserved at a_base.
		 */
		void Unk_10(void* a_base) override;  // 10

		/**
		 * Commits a_size bytes (rounded up to the page size) at a_base + a_offset; the bytes committed, or 0.
		 */
		std::size_t CreateMorePages(void* a_base, std::size_t a_offset, std::size_t a_size) override;  // 11

		/**
		 * Decommits a_size bytes (rounded down to the page size) ending at a_top + a_offset, when that is a page or more;
		 * the bytes decommitted, or 0.
		 */
		std::size_t CleanExtraPages(void* a_top, std::size_t a_offset, std::size_t a_size) override;  // 12

		/**
		 * Decommits the whole pages inside a free block (a_block, a HeapBlock: its size word at 00, 0x20 bytes of
		 * header) and marks the block decommitted (bit 61 of its size word). 1.10.163's and VR's build the page mask in 32 bits, so
		 * for a block above 4 GB it decommits nothing (it still marks the block); 1.10.984+ use a 64-bit mask.
		 */
		void DecommitPages(void* a_block) override;  // 13

		// members
		bool         unk2A8;     // 2A8
		std::uint8_t pad2A9[7];  // 2A9
	};
	static_assert(sizeof(MemoryHeap) == 0x2B0);

	/**
	 * A IMemoryHeap of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) ZeroOverheadHeap :
		public IMemoryHeap  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ZeroOverheadHeap };
		static constexpr auto VTABLE{ VTABLE::ZeroOverheadHeap };

		// members
		std::uint8_t unk08[0x30];  // 08
	};
	static_assert(sizeof(ZeroOverheadHeap) == 0x38);

	/**
	 * The ZeroOverheadHeap of the engine's memory unit tests. It adds no fields.
	 */
	class __declspec(novtable) UnitTestZeroOverheadHeap :
		public ZeroOverheadHeap  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::UnitTestZeroOverheadHeap };
		static constexpr auto VTABLE{ VTABLE::UnitTestZeroOverheadHeap };
	};
	static_assert(sizeof(UnitTestZeroOverheadHeap) == 0x38);

	namespace CompactingStore
	{
		/**
		 * A IMemoryStoreBase of the engine's. Its fields are not mapped.
		 */
		class __declspec(novtable) Store :
			public IMemoryStoreBase  // 00
		{
		public:
			static constexpr auto RTTI{ RTTI::CompactingStore__Store };
			static constexpr auto VTABLE{ VTABLE::CompactingStore__Store };

			// members
			std::uint8_t unk08[0x298];  // 08
		};
		static_assert(sizeof(Store) == 0x2A0);
	}

	/**
	 * A IMemoryStore of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) BSSmallBlockAllocator :
		public IMemoryStore  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSSmallBlockAllocator };
		static constexpr auto VTABLE{ VTABLE::BSSmallBlockAllocator };

		struct Unk08
		{
		public:
			// members
			std::uint64_t     unk00[4];  // 00
			BSCriticalSection unk20;     // 20
		};
		static_assert(sizeof(Unk08) == 0x48);

		// members
		Unk08             unk08[0x40];    // 0008
		BSCriticalSection unk1208;        // 1208
		std::uint8_t      unk1230[0x38];  // 1230
	};
	static_assert(sizeof(BSSmallBlockAllocator) == 0x1268);

	/**
	 * A MemoryHeap of the engine's. It adds no fields to MemoryHeap.
	 */
	class __declspec(novtable) UnitTestMemoryHeap :
		public MemoryHeap  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::UnitTestMemoryHeap };
		static constexpr auto VTABLE{ VTABLE::UnitTestMemoryHeap };
	};
	static_assert(sizeof(UnitTestMemoryHeap) == 0x2B0);

	namespace CompactingStore
	{
		/**
		 * A class of the engine's. It has no fields.
		 */
		class __declspec(novtable) MoveCallback
		{
		public:
			static constexpr auto RTTI{ RTTI::CompactingStore__MoveCallback };
			static constexpr auto VTABLE{ VTABLE::CompactingStore__MoveCallback };

			// add
			virtual void Unk_00() = 0;  // 00
			virtual void Unk_01();      // 01
		};
		static_assert(sizeof(MoveCallback) == 0x8);

		/**
		 * A MoveCallback of the engine's. It adds no fields.
		 */
		class __declspec(novtable) NoopMoveCallback :
			public CompactingStore::MoveCallback  // 00
		{
		public:
			static constexpr auto RTTI{ RTTI::CompactingStore__NoopMoveCallback };
			static constexpr auto VTABLE{ VTABLE::CompactingStore__NoopMoveCallback };
		};
		static_assert(sizeof(NoopMoveCallback) == 0x8);
	}
}

#define F4_HEAP_REDEFINE_HELPER(...)                                                                          \
	[[nodiscard]] void* operator new(std::size_t a_count, std::align_val_t a_alignment)                       \
	{                                                                                                         \
		const auto mem = RE::aligned_alloc(static_cast<std::size_t>(a_alignment), a_count);                   \
		if (mem) {                                                                                            \
			return mem;                                                                                       \
		} else {                                                                                              \
			stl::report_and_fail("out of memory"sv);                                                          \
		}                                                                                                     \
	}                                                                                                         \
                                                                                                              \
	[[nodiscard]] void* operator new[](std::size_t a_count, std::align_val_t a_alignment)                     \
	{                                                                                                         \
		const auto mem = RE::aligned_alloc(static_cast<std::size_t>(a_alignment), a_count);                   \
		if (mem) {                                                                                            \
			return mem;                                                                                       \
		} else {                                                                                              \
			stl::report_and_fail("out of memory"sv);                                                          \
		}                                                                                                     \
	}                                                                                                         \
                                                                                                              \
	[[nodiscard]] void* operator new(std::size_t, void* a_ptr) noexcept { return a_ptr; }                     \
	[[nodiscard]] void* operator new[](std::size_t, void* a_ptr) noexcept { return a_ptr; }                   \
	[[nodiscard]] void* operator new(std::size_t, std::align_val_t, void* a_ptr) noexcept { return a_ptr; }   \
	[[nodiscard]] void* operator new[](std::size_t, std::align_val_t, void* a_ptr) noexcept { return a_ptr; } \
                                                                                                              \
	void operator delete(void*, void*) noexcept { return; }                                                   \
	void operator delete[](void*, void*) noexcept { return; }                                                 \
                                                                                                              \
	void operator delete(void* a_ptr, std::align_val_t) { RE::aligned_free(a_ptr); }                          \
	void operator delete[](void* a_ptr, std::align_val_t) { RE::aligned_free(a_ptr); }                        \
	void operator delete(void* a_ptr, std::size_t, std::align_val_t) { RE::aligned_free(a_ptr); }             \
	void operator delete[](void* a_ptr, std::size_t, std::align_val_t) { RE::aligned_free(a_ptr); }

#define F4_HEAP_REDEFINE_NEW(...)                                         \
	[[nodiscard]] void* operator new(std::size_t a_count)                 \
	{                                                                     \
		const auto mem = RE::malloc(a_count);                             \
		if (mem) {                                                        \
			return mem;                                                   \
		} else {                                                          \
			stl::report_and_fail("out of memory"sv);                      \
		}                                                                 \
	}                                                                     \
                                                                          \
	[[nodiscard]] void* operator new[](std::size_t a_count)               \
	{                                                                     \
		const auto mem = RE::malloc(a_count);                             \
		if (mem) {                                                        \
			return mem;                                                   \
		} else {                                                          \
			stl::report_and_fail("out of memory"sv);                      \
		}                                                                 \
	}                                                                     \
                                                                          \
	void operator delete(void* a_ptr) { RE::free(a_ptr); }                \
	void operator delete[](void* a_ptr) { RE::free(a_ptr); }              \
	void operator delete(void* a_ptr, std::size_t) { RE::free(a_ptr); }   \
	void operator delete[](void* a_ptr, std::size_t) { RE::free(a_ptr); } \
                                                                          \
	F4_HEAP_REDEFINE_HELPER(__VA_ARGS__)

#define F4_HEAP_REDEFINE_ALIGNED_NEW(...)                                         \
	[[nodiscard]] void* operator new(std::size_t a_count)                         \
	{                                                                             \
		const auto mem = RE::aligned_alloc(alignof(__VA_ARGS__), a_count);        \
		if (mem) {                                                                \
			return mem;                                                           \
		} else {                                                                  \
			stl::report_and_fail("out of memory"sv);                              \
		}                                                                         \
	}                                                                             \
                                                                                  \
	[[nodiscard]] void* operator new[](std::size_t a_count)                       \
	{                                                                             \
		const auto mem = RE::aligned_alloc(alignof(__VA_ARGS__), a_count);        \
		if (mem) {                                                                \
			return mem;                                                           \
		} else {                                                                  \
			stl::report_and_fail("out of memory"sv);                              \
		}                                                                         \
	}                                                                             \
                                                                                  \
	void operator delete(void* a_ptr) { RE::aligned_free(a_ptr); }                \
	void operator delete[](void* a_ptr) { RE::aligned_free(a_ptr); }              \
	void operator delete(void* a_ptr, std::size_t) { RE::aligned_free(a_ptr); }   \
	void operator delete[](void* a_ptr, std::size_t) { RE::aligned_free(a_ptr); } \
                                                                                  \
	F4_HEAP_REDEFINE_HELPER(__VA_ARGS__)
