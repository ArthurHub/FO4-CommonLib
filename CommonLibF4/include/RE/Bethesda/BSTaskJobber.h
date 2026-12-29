#pragma once

#include "RE/Bethesda/BSLock.h"
#include "RE/Bethesda/BSTArray.h"
#include "RE/Bethesda/BSTSmartPointer.h"
#include "RE/NetImmerse/NiSmartPointer.h"

namespace RE
{
	class BSDynamicTriShape;
	class BSNavmesh;
	class BSNavmeshInfo;

	/**
	 * A class of the engine's.
	 */
	class __declspec(novtable) BSTaskJobber
	{
	public:
		static constexpr auto RTTI{ RTTI::BSTaskJobber };
		static constexpr auto VTABLE{ VTABLE::BSTaskJobber };

		class Task;

		// add
		virtual ~BSTaskJobber();  // 00

		/**
		 * Puts the tasks that wait into the job lists and submits those, without waiting for their end. Nothing while another thread adds
		 * to the jobber.
		 */
		void Flush()
		{
			using func_t = decltype(&BSTaskJobber::Flush);
			static REL::Relocation<func_t> func{ REL::RelocationID(955202, 2269116) };  // VR: checked
			return func(this);
		}

		// members
		void*                  jobLists[2];         // 08 - the one that is filled and the one that runs
		Task**                 jobListAddingHeads;  // 18
		Task***                jobListAddingTails;  // 20
		Task*                  yieldingTaskHead;    // 28
		Task**                 yieldingTaskTail;    // 30
		std::uint32_t          maxJobs;             // 38
		std::uint32_t          whichJobListAdding;  // 3C
		std::uint32_t          addedCount[2];       // 40
		BSNonReentrantSpinLock listLock;            // 48
		BSNonReentrantSpinLock addLock;             // 4C
		bool                   sharedSlots;         // 50
	};
	static_assert(sizeof(BSTaskJobber) == 0x58);

	/**
	 * A class of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) BSTaskJobber::Task
	{
	public:
		static constexpr auto RTTI{ RTTI::BSTaskJobber__Task };
		static constexpr auto VTABLE{ VTABLE::BSTaskJobber__Task };

		// add
		virtual ~Task();         // 00
		virtual void Process();  // 01

		// members
		std::uint8_t unk08[0x10];  // 08
	};
	static_assert(sizeof(BSTaskJobber::Task) == 0x18);

	/**
	 * A BSTaskJobber::Task of the engine's.
	 */
	class __declspec(novtable) BSProceduralLightningTasklet :
		public BSTaskJobber::Task  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSProceduralLightningTasklet };
		static constexpr auto VTABLE{ VTABLE::BSProceduralLightningTasklet };

		// members
		std::uint64_t                unk18;            // 18
		std::uint8_t                 lightning[0x70];  // 20 - the bolt's vertices, UVs, colors, triangles and branches
		NiPointer<BSDynamicTriShape> shape;            // 90
		std::uint8_t                 unk98[0x24];      // 98 - what the bolt is made and animated from
		std::int32_t                 refCount;         // BC
		bool                         complete;         // C0
		std::uint8_t                 unkC1[0xF];       // C1
	};
	static_assert(sizeof(BSProceduralLightningTasklet) == 0xD0);

	/**
	 * A BSTaskJobber::Task of the engine's.
	 */
	class __declspec(novtable) ObstacleTaskData :
		public BSTaskJobber::Task  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ObstacleTaskData };
		static constexpr auto VTABLE{ VTABLE::ObstacleTaskData };

		// members
		BSNavmeshInfo*             info;              // 18
		BSTSmartPointer<BSNavmesh> sourceMesh;        // 20
		BSTSmartPointer<BSNavmesh> newNavmesh;        // 28
		std::uint8_t               operations[0x18];  // 30 - a BSTArray: what each obstacle does to the mesh, and how it went
	};
	static_assert(sizeof(ObstacleTaskData) == 0x48);
}
