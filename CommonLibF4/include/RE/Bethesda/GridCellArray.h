#pragma once

#include "RE/Bethesda/BSTArray.h"
#include "RE/NetImmerse/NiPoint.h"
#include "RE/NetImmerse/NiSmartPointer.h"

namespace RE
{
	class NiNode;
	class TESObjectCELL;
	class TESObjectREFR;

	namespace BSJobs
	{
		class JobList;
	}

	// A square grid of dimension * dimension items around a center, which moves with the player.
	class __declspec(novtable) GridArray
	{
	public:
		static constexpr auto RTTI{ RTTI::GridArray };
		static constexpr auto VTABLE{ VTABLE::GridArray };

		virtual ~GridArray();  // 00

		// add
		virtual void DetachAll();                                                                                           // 01
		virtual void KillAll();                                                                                             // 02
		virtual bool SetCenter(std::int32_t a_x, std::int32_t a_y);                                                         // 03
		virtual void Shift(std::int32_t a_x, std::int32_t a_y);                                                             // 04
		virtual void Detach(std::uint32_t a_x, std::uint32_t a_y) = 0;                                                      // 05
		virtual void ClearItem(std::uint32_t a_x, std::uint32_t a_y) = 0;                                                   // 06
		virtual void MoveItem(std::uint32_t a_fromX, std::uint32_t a_fromY, std::uint32_t a_toX, std::uint32_t a_toY) = 0;  // 07
		virtual void SwapItem(std::uint32_t a_fromX, std::uint32_t a_fromY, std::uint32_t a_toX, std::uint32_t a_toY) = 0;  // 08

		/**
		 * Puts the grid's center nowhere (both -10000), so the next SetCenter moves it.
		 */
		void Init()
		{
			using func_t = decltype(&GridArray::Init);
			static REL::Relocation<func_t> func{ REL::RelocationID(960320, 2194558) };  // VR: tested
			return func(this);
		}

		// members
		std::int32_t  centerX;    // 08
		std::int32_t  centerY;    // 0C
		std::uint32_t dimension;  // 10
	};
	static_assert(sizeof(GridArray) == 0x18);

	class GridCell
	{
	public:
		// members
		TESObjectCELL* cell;  // 00
	};
	static_assert(sizeof(GridCell) == 0x8);

	// The exterior cells around the player, uGridsToLoad of them on a side: TES::gridCells. A place may hold no cell, or
	// one that isn't attached yet.
	class __declspec(novtable) GridCellArray :
		public GridArray  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::GridCellArray };
		static constexpr auto VTABLE{ VTABLE::GridCellArray };

		struct QueuedAttach
		{
		public:
			enum class ProgressiveAttachState : std::int32_t
			{
				kWorld = 0,
				kModels = 1,
				kRegisterCombinedObjectVisibility = 2,
				kDone = 3
			};

			// members
			TESObjectCELL*         cell;         // 00
			ProgressiveAttachState attachState;  // 08
		};
		static_assert(sizeof(QueuedAttach) == 0x10);

		struct QueuedDetach
		{
		public:
			enum class ProgressiveDetachState : std::int32_t
			{
				kActorsNext = 0,
				kRefsNext = 1,
				kCombinedArtNext = 2,
				kDone = 3
			};

			// members
			TESObjectCELL*         cell;         // 00
			ProgressiveDetachState detachState;  // 08
		};
		static_assert(sizeof(QueuedDetach) == 0x10);

		// The engine keeps the queues off for a scope with it.
		struct AutoDisableQueuedCellAttachDetach
		{
		public:
			// members
			GridCellArray* grid;  // 00
		};
		static_assert(sizeof(AutoDisableQueuedCellAttachDetach) == 0x8);

		~GridCellArray() override;  // 00

		// override (GridArray)
		void KillAll() override;                                                                                         // 02
		bool SetCenter(std::int32_t a_x, std::int32_t a_y) override;                                                     // 03
		void Detach(std::uint32_t a_x, std::uint32_t a_y) override;                                                      // 05
		void ClearItem(std::uint32_t a_x, std::uint32_t a_y) override;                                                   // 06
		void MoveItem(std::uint32_t a_fromX, std::uint32_t a_fromY, std::uint32_t a_toX, std::uint32_t a_toY) override;  // 07
		void SwapItem(std::uint32_t a_fromX, std::uint32_t a_fromY, std::uint32_t a_toX, std::uint32_t a_toY) override;  // 08

		// The place at a_x and a_y, each from 0 to dimension - 1; null past them.
		[[nodiscard]] GridCell* Get(std::uint32_t a_x, std::uint32_t a_y) const
		{
			using func_t = decltype(&GridCellArray::Get);
			static REL::Relocation<func_t> func{ REL::RelocationID(1330136, 2194566) };  // VR: tested
			return func(this, a_x, a_y);
		}

		// The cell at a_x and a_y, null where there is none.
		[[nodiscard]] TESObjectCELL* GetCell(std::uint32_t a_x, std::uint32_t a_y) const
		{
			const auto* item = Get(a_x, a_y);
			return item ? item->cell : nullptr;
		}

		/**
		 * Attaches a cell under a_root by its place in the array, 0 to dimension - 1, not by its coordinates. While the attach queue
		 * is on the cell only goes into it; off, it is loaded first, with its land and its visibility data.
		 */
		void AttachToWorld(NiNode* a_root, std::uint32_t a_x, std::uint32_t a_y)
		{
			using func_t = decltype(&GridCellArray::AttachToWorld);
			static REL::Relocation<func_t> func{ REL::RelocationID(1154471, 2194581) };  // VR: checked
			return func(this, a_root, a_x, a_y);
		}

		/**
		 * Turns the queues of cells to attach and detach on (a_enable) or off; turning them off first finishes what
		 * is queued. The engine counts the calls in cellAttachDetachQueueDisabled.
		 */
		void EnableQueuedCellAttachDetach(bool a_enable)
		{
			using func_t = decltype(&GridCellArray::EnableQueuedCellAttachDetach);
			static REL::Relocation<func_t> func{ REL::RelocationID(661044, 2194586) };  // VR: tested
			return func(this, a_enable);
		}

		/**
		 * Goes on with the queued cell attaches and detaches, a step for each; all of them with a_all.
		 */
		void PerformQueuedCellAttachDetach(bool a_all)
		{
			using func_t = decltype(&GridCellArray::PerformQueuedCellAttachDetach);
			static REL::Relocation<func_t> func{ REL::RelocationID(833533, 2194587) };  // VR: checked
			return func(this, a_all);
		}

		/**
		 * Puts a_cell at a_x, a_y. A null cell goes to ClearItem(a_x, a_y) (slot 06) instead, which empties the place; a
		 * place past the grid writes through a null pointer (VR 0x1DCB20).
		 */
		void Set(std::uint32_t a_x, std::uint32_t a_y, TESObjectCELL* a_cell)
		{
			using func_t = decltype(&GridCellArray::Set);
			static REL::Relocation<func_t> func{ REL::RelocationID(1237183, 2194567) };  // VR: tested
			return func(this, a_x, a_y, a_cell);
		}

		/**
		 * Whether the place at a_x and a_y holds a cell that is attached (TESObjectCELL::IsAttached). Each must be
		 * below dimension: the engine reads through a null pointer past the grid.
		 */
		[[nodiscard]] bool GetAttached(std::uint32_t a_x, std::uint32_t a_y) const
		{
			using func_t = decltype(&GridCellArray::GetAttached);
			static REL::Relocation<func_t> func{ REL::RelocationID(1409547, 2194568) };  // VR: tested
			return func(this, a_x, a_y);
		}

		/**
		 * Whether every place of the grid holds a cell that is loaded (state kLoaded).
		 */
		[[nodiscard]] bool HasAllCellsLoaded() const
		{
			using func_t = decltype(&GridCellArray::HasAllCellsLoaded);
			static REL::Relocation<func_t> func{ REL::RelocationID(1582726, 2194569) };  // VR: tested
			return func(this);
		}

		/**
		 * Whether a cell attach or detach is queued (queuedAttach or queuedDetach isn't empty).
		 */
		[[nodiscard]] bool HasPendingAttachDetach() const
		{
			using func_t = decltype(&GridCellArray::HasPendingAttachDetach);
			static REL::Relocation<func_t> func{ REL::VariantID(611946, 2194570, 0x1DCBF0) };  // VR: tested
			return func(this);
		}

		/**
		 * Attaches the land 3D and the land collision of each cell of the grid.
		 */
		void AttachAllLand3D()
		{
			using func_t = decltype(&GridCellArray::AttachAllLand3D);
			static REL::Relocation<func_t> func{ REL::RelocationID(1354567, 2194578) };  // VR: checked
			return func(this);
		}

		/**
		 * Starts the distant texture blending of the land of each cell of the grid.
		 */
		void UpdateDistantLandBlending()
		{
			using func_t = decltype(&GridCellArray::UpdateDistantLandBlending);
			static REL::Relocation<func_t> func{ REL::VariantID(24329, 2194579, 0x1DD0D0) };  // VR: checked
			return func(this);
		}

		/**
		 * Runs TESObjectCELL::RunReferenceMovement on each cell of the grid, the references it moves going into
		 * a_moved. The main loop's step in an exterior; TES runs the interior's cell itself.
		 */
		void RunReferenceMovement(BSScrapArray<NiPointer<TESObjectREFR>>& a_moved)
		{
			using func_t = decltype(&GridCellArray::RunReferenceMovement);
			static REL::Relocation<func_t> func{ REL::RelocationID(370190, 2194580) };  // VR: checked
			return func(this, a_moved);
		}

		/**
		 * Updates each cell's managed nodes by a_delta seconds: one job of a_jobs per cell, or at once with no job
		 * list. TES::UpdateCellAnimations' step in an exterior. BSJobs::JobList isn't declared.
		 */
		void UpdateManagedNodes(float a_delta, BSJobs::JobList* a_jobs)
		{
			using func_t = decltype(&GridCellArray::UpdateManagedNodes);
			static REL::Relocation<func_t> func{ REL::RelocationID(1486594, 2194582) };  // VR: checked
			return func(this, a_delta, a_jobs);
		}

		// members
		GridCell*              gridCell;                       // 18 - dimension * dimension of them, by x, then y
		std::uint32_t          cellAttachDetachQueueDisabled;  // 20
		BSTArray<QueuedAttach> queuedAttach;                   // 28
		BSTArray<QueuedDetach> queuedDetach;                   // 40
		NiPoint3               worldCenter;                    // 58
		bool                   landAttached;                   // 64
	};
	static_assert(sizeof(GridCellArray) == 0x68);
}
