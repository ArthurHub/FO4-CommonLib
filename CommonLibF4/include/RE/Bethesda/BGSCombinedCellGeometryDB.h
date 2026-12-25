#pragma once

#include "RE/Bethesda/Archive2.h"
#include "RE/Bethesda/BSTEvent.h"
#include "RE/Bethesda/BSTSingleton.h"

namespace RE
{
	class QueuedFile;
	class TESWorldSpace;
	enum class IO_TASK_PRIORITY;

	namespace BGSCombinedCellGeometryDB
	{
		/**
		 * A BSTEventSink of the engine's. Its fields are not mapped.
		 */
		class __declspec(novtable) CDX :
			public BSTEventSink<BSResource::Archive2::ClearRegistryEvent>,  // 00
			public BSTSingletonSDM<BGSCombinedCellGeometryDB::CDX>          // 08
		{
		public:
			static constexpr auto RTTI{ RTTI::BGSCombinedCellGeometryDB__CDX };
			static constexpr auto VTABLE{ VTABLE::BGSCombinedCellGeometryDB__CDX };

			// members
			std::uint8_t unk09[0x2F];  // 09
		};
		static_assert(sizeof(CDX) == 0x38);

		/**
		 * Queues the load of a cell's combined meshes and gives its task in a_task: by the cell's form ID in an interior, by
		 * a_world and the cell's coordinates in an exterior.
		 */
		inline void RequestPreload(std::uint32_t a_cellID, std::int32_t a_cellX, std::int32_t a_cellY, TESWorldSpace* a_world, NiPointer<QueuedFile>& a_task, IO_TASK_PRIORITY a_priority)
		{
			using func_t = decltype(&RequestPreload);
			static REL::Relocation<func_t> func{ REL::RelocationID(870294, 2199269) };  // VR: checked
			return func(a_cellID, a_cellX, a_cellY, a_world, a_task, a_priority);
		}
	}
}
