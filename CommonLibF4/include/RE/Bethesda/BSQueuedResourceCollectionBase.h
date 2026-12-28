#pragma once

#include "RE/Bethesda/Archive2.h"
#include "RE/Bethesda/BSFixedString.h"
#include "RE/Bethesda/BSLock.h"
#include "RE/Bethesda/BSResource/BSResourceEnums.h"
#include "RE/Bethesda/BSResource/Entry.h"
#include "RE/Bethesda/BSStringT.h"
#include "RE/Bethesda/BSTArray.h"
#include "RE/Bethesda/BSTEvent.h"
#include "RE/Bethesda/BSTSingleton.h"
#include "RE/Bethesda/IOTask.h"
#include "RE/NetImmerse/NiSmartPointer.h"

namespace RE
{
	class QueuedFile;
	class TESObjectCELL;

	class BSTriShape;
	/**
	 * A QueuedFile of the engine's.
	 */
	class __declspec(novtable) BSQueuedResourceCollectionBase :
		public QueuedFile,                            // 00
		public BSResource::IEntryDB::PostFlushNotify  // 60
	{
	public:
		static constexpr auto RTTI{ RTTI::BSQueuedResourceCollectionBase };
		static constexpr auto VTABLE{ VTABLE::BSQueuedResourceCollectionBase };

		// add
		virtual void DoOnCanceled();            // 0D - PDB: BGSCombinedCellGeometryDB::LoadTask::DoOnCanceled(void)
		virtual void DoOnCollectionFinished();  // 0E
		virtual void DoRequestHandles();        // 0F - PDB: BGSArtObjectCloneTask::DoRequestHandles(void)
		virtual void Unk_10();                  // 10
		virtual void DoClearHandles();          // 11
		virtual void DoOnRequeue();             // 12 - PDB: BSTextureDB::QueuedHandles::DoOnRequeue(IO_TASK_PRIORITY,IO_TASK_PRIORITY)
		virtual void Unk_13();                  // 13
		virtual void DoForceLoad();             // 14 - PDB: BSQueuedResourceCollection<BSResource::EntryDB<BSModelDB::DBTraits>,2>::DoForceLoad(void)

		// members
		std::uint32_t busyCount;        // 78 - the resources that aren't loaded yet
		std::uint32_t collectionState;  // 7C - 5 when made
		bool          warnOnError;      // 80
	};
	static_assert(sizeof(BSQueuedResourceCollectionBase) == 0x88);

	// the DB traits of the resource databases that queue with BSQueuedResourceCollection
	namespace BSMaterialDB
	{
		struct DBTraits;
	}

	namespace BSStaticTriShapeDB
	{
		struct DBTraits;
	}

	namespace BShkbHkxDB
	{
		struct DBTraits;
	}

	namespace BSFaceGenDB::TRI
	{
		struct DBTraits;
	}

	namespace BGSCombinedCellGeometryDB::ModelDB
	{
		struct DBTraits;
	}

	/**
	 * A collection of up to N requests queued on one resource database (DB is BSResource::EntryDB<X::DBTraits>).
	 * The requests sit in a small array (N inline, then the heap); the pending ones form a list through their indices.
	 */
	template <class DB, std::uint32_t N>
	class __declspec(novtable) BSQueuedResourceCollection :
		public BSQueuedResourceCollectionBase  // 00
	{
	public:
		using db_type = DB;

		struct QueuedEntry
		{
		public:
			// members
			void*         entry;  // 00 - the database's entry; its state is the EntryBase::ctrl at +0C
			std::uint64_t unk08;  // 08
			std::uint32_t next;   // 10 - the next pending request's index, -1 at the end
			std::uint32_t pad14;  // 14
		};
		static_assert(sizeof(QueuedEntry) == 0x18);

		// add
		virtual void Unk_15();  // 15

		// members
		BSTSmallArray<QueuedEntry, N> entries;  // 88
		std::uint32_t                 pending;  // B0 (N 1), C8 (N 2) - the first pending request's index, -1 if none
	};
	static_assert(sizeof(BSQueuedResourceCollection<BSResource::EntryDB<BSMaterialDB::DBTraits>, 1>) == 0xB8);
	static_assert(sizeof(BSQueuedResourceCollection<BSResource::EntryDB<BSMaterialDB::DBTraits>, 2>) == 0xD0);

	namespace BShkbHkxDB
	{
		/**
		 * A BSQueuedResourceCollection of the engine's. Its fields are not mapped.
		 */
		class __declspec(novtable) QueuedHandles :
			public BSQueuedResourceCollection<BSResource::EntryDB<BShkbHkxDB::DBTraits>, 2>  // 00
		{
		public:
			static constexpr auto RTTI{ RTTI::BShkbHkxDB__QueuedHandles };
			static constexpr auto VTABLE{ VTABLE::BShkbHkxDB__QueuedHandles };

			// members
			std::uint8_t unkD0[0x10];  // D0
		};
		static_assert(sizeof(QueuedHandles) == 0xE0);
	}

	/**
	 * A BShkbHkxDB::QueuedHandles of the engine's.
	 */
	class __declspec(novtable) IAnimationGraphManagerLoadingTask :
		public BShkbHkxDB::QueuedHandles  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::IAnimationGraphManagerLoadingTask };
		static constexpr auto VTABLE{ VTABLE::IAnimationGraphManagerLoadingTask };

		// add
		virtual void Unk_16();              // 16
		virtual void ReportTaskFinished();  // 17 - PDB: SimpleAnimationGraphManagerLoadingTask::ReportTaskFinished(void)

		// members
		BSStaticStringT<260> projects[2];   // E0
		std::uint32_t        projectCount;  // 310
	};
	static_assert(sizeof(IAnimationGraphManagerLoadingTask) == 0x318);

	namespace AnimationSystemUtils
	{
		/**
		 * A IAnimationGraphManagerLoadingTask of the engine's. Its fields are not mapped.
		 */
		class __declspec(novtable) QueuedReferenceAnimationTask :
			public IAnimationGraphManagerLoadingTask  // 00
		{
		public:
			static constexpr auto RTTI{ RTTI::AnimationSystemUtils__QueuedReferenceAnimationTask };
			static constexpr auto VTABLE{ VTABLE::AnimationSystemUtils__QueuedReferenceAnimationTask };

			// members
			std::uint8_t unk318[0x8];  // 318
		};
		static_assert(sizeof(QueuedReferenceAnimationTask) == 0x320);
	}

	namespace BGSCombinedCellGeometryDB::ModelDB
	{
		/**
		 * A BSQueuedResourceCollection of the engine's. It adds no fields to BSQueuedResourceCollection<BSResource::EntryDB<BGSCombinedCellGeometryDB::ModelDB::DBTraits>, 2>.
		 */
		class __declspec(novtable) QueuedHandles :
			public BSQueuedResourceCollection<BSResource::EntryDB<BGSCombinedCellGeometryDB::ModelDB::DBTraits>, 2>  // 00
		{
		public:
			static constexpr auto RTTI{ RTTI::BGSCombinedCellGeometryDB__ModelDB__QueuedHandles };
			static constexpr auto VTABLE{ VTABLE::BGSCombinedCellGeometryDB__ModelDB__QueuedHandles };
		};
		static_assert(sizeof(QueuedHandles) == 0xD0);
	}

	namespace BGSCombinedCellGeometryDB
	{
		/**
		 * The task that loads a cell's combined geometry: a ModelDB::QueuedHandles whose own fields (D0 on) are not
		 * mapped. Allocated 0x140 on all four runtimes.
		 */
		class __declspec(novtable) LoadTask :
			public ModelDB::QueuedHandles  // 00
		{
		public:
			static constexpr auto RTTI{ RTTI::BGSCombinedCellGeometryDB__LoadTask };
			static constexpr auto VTABLE{ VTABLE::BGSCombinedCellGeometryDB__LoadTask };

			/**
			 * The form IDs of the references merged into the meshes this loads. IsCombinedObjectRef says yes to them once the cell
			 * has the meshes.
			 */
			[[nodiscard]] BSTArray<std::uint32_t>& GetReferences() noexcept { return REL::RelocateMember<BSTArray<std::uint32_t>>(this, 0x100); }

			/**
			 * Builds what the game draws from one mesh of the cell's file, on a loading thread: a BSMergeInstancedTriShape or a copy
			 * with every object's triangles in it. a_shape still has its BSPackedCombinedGeomDataExtra; what is drawn hasn't.
			 */
			void ProcessTriShape(BSTriShape* a_shape)
			{
				using func_t = decltype(&LoadTask::ProcessTriShape);
				static REL::Relocation<func_t> func{ REL::RelocationID(1050164, 2199414) };  // VR: checked
				return func(this, a_shape);
			}

			// members
			std::uint8_t unkD0[0x70];  // D0
		};
		static_assert(sizeof(LoadTask) == 0x140);

		/**
		 * Asks for a cell's combined meshes, or looks how far they are: the first call makes a_task and queues it, and
		 * a_handle, the database's handle of 8 bytes, holds the meshes when the result is success.
		 */
		[[nodiscard]] inline BSResource::ErrorCode UpdateRequest(void* a_handle, NiPointer<QueuedFile>& a_task, const TESObjectCELL* a_cell, IO_TASK_PRIORITY a_priority)
		{
			using func_t = decltype(&UpdateRequest);
			static REL::Relocation<func_t> func{ REL::RelocationID(739340, 2199268) };  // VR: checked
			return func(a_handle, a_task, a_cell, a_priority);
		}
	}

	namespace BSFaceGenDB::TRI
	{
		/**
		 * A BSQueuedResourceCollection of the engine's. It adds no fields to BSQueuedResourceCollection<BSResource::EntryDB<BSFaceGenDB::TRI::DBTraits>, 2>.
		 */
		class __declspec(novtable) QueuedHandles :
			public BSQueuedResourceCollection<BSResource::EntryDB<BSFaceGenDB::TRI::DBTraits>, 2>  // 00
		{
		public:
			static constexpr auto RTTI{ RTTI::BSFaceGenDB__TRI__QueuedHandles };
			static constexpr auto VTABLE{ VTABLE::BSFaceGenDB__TRI__QueuedHandles };
		};
		static_assert(sizeof(QueuedHandles) == 0xD0);
	}

	namespace BSMaterialDB
	{
		/**
		 * A BSQueuedResourceCollection of the engine's. It adds no fields to BSQueuedResourceCollection<BSResource::EntryDB<BSMaterialDB::DBTraits>, 2>.
		 */
		class __declspec(novtable) QueuedHandles :
			public BSQueuedResourceCollection<BSResource::EntryDB<BSMaterialDB::DBTraits>, 2>  // 00
		{
		public:
			static constexpr auto RTTI{ RTTI::BSMaterialDB__QueuedHandles };
			static constexpr auto VTABLE{ VTABLE::BSMaterialDB__QueuedHandles };
		};
		static_assert(sizeof(QueuedHandles) == 0xD0);
	}

	namespace BSStaticTriShapeDB
	{
		/**
		 * A BSQueuedResourceCollection of the engine's. It adds no fields to BSQueuedResourceCollection<BSResource::EntryDB<BSStaticTriShapeDB::DBTraits>, 2>.
		 */
		class __declspec(novtable) QueuedHandles :
			public BSQueuedResourceCollection<BSResource::EntryDB<BSStaticTriShapeDB::DBTraits>, 2>  // 00
		{
		public:
			static constexpr auto RTTI{ RTTI::BSStaticTriShapeDB__QueuedHandles };
			static constexpr auto VTABLE{ VTABLE::BSStaticTriShapeDB__QueuedHandles };
		};
		static_assert(sizeof(QueuedHandles) == 0xD0);
	}

	/**
	 * A IAnimationGraphManagerLoadingTask of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) SimpleAnimationGraphManagerLoadingTask :
		public IAnimationGraphManagerLoadingTask  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::SimpleAnimationGraphManagerLoadingTask };
		static constexpr auto VTABLE{ VTABLE::SimpleAnimationGraphManagerLoadingTask };

		// members
		std::uint8_t unk318[0x8];  // 318
	};
	static_assert(sizeof(SimpleAnimationGraphManagerLoadingTask) == 0x320);

	namespace nsInventory3DManager
	{
		/**
		 * A BSQueuedResourceCollection of the engine's.
		 */
		class __declspec(novtable) NewInventoryMenuItemMaterialSwapMaterialLoadTask :
			public BSQueuedResourceCollection<BSResource::EntryDB<BSMaterialDB::DBTraits>, 1>  // 00
		{
		public:
			static constexpr auto RTTI{ RTTI::nsInventory3DManager__NewInventoryMenuItemMaterialSwapMaterialLoadTask };
			static constexpr auto VTABLE{ VTABLE::nsInventory3DManager__NewInventoryMenuItemMaterialSwapMaterialLoadTask };

			// members
			BSTArray<BSFixedString> materialsToLoad;  // B8
		};
		static_assert(sizeof(NewInventoryMenuItemMaterialSwapMaterialLoadTask) == 0xD0);
	}

	namespace BSStaticTriShapeDB
	{
		/**
		 * A class of the engine's. Its fields are not mapped.
		 */
		class __declspec(novtable) Manager :
			public BSTEventSink<BSResource::Archive2::ClearRegistryEvent>,  // 00
			public BSTSingletonSDM<BSStaticTriShapeDB::Manager>             // 08
		{
		public:
			static constexpr auto RTTI{ RTTI::BSStaticTriShapeDB__Manager };
			static constexpr auto VTABLE{ VTABLE::BSStaticTriShapeDB__Manager };

			// override (BSTEventSink<BSResource::Archive2::ClearRegistryEvent>)
			~Manager() override;                                                                                                                                                      // 00
			BSEventNotifyControl ProcessEvent(const BSResource::Archive2::ClearRegistryEvent& a_event, BSTEventSource<BSResource::Archive2::ClearRegistryEvent>* a_source) override;  // 01

			// members
			std::uint64_t unk10[0x10];  // 10
		};
		static_assert(sizeof(Manager) == 0x90);
	}
}
