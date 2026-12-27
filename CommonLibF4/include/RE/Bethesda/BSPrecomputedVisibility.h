#pragma once

#include "RE/Bethesda/IOTask.h"

namespace RE
{
	class NiAVObject;
}

namespace RE::BSPrecomputedVisibility
{
	/**
	 * The precomputed visibility (previs) of the loaded cells. Its fields are not mapped.
	 */
	class MultiCellVisibilityData
	{
	public:
		class TomeCollectionBuildTask;
		MultiCellVisibilityData() = delete;
		MultiCellVisibilityData(const MultiCellVisibilityData&) = delete;
		MultiCellVisibilityData& operator=(const MultiCellVisibilityData&) = delete;

		[[nodiscard]] static MultiCellVisibilityData* GetSingleton()
		{
			static REL::Relocation<MultiCellVisibilityData**> singleton{ REL::RelocationID(787073, 2689095, 787073, 4796381) };  // VR: tested
			return *singleton;
		}

		/**
		 * Registers an object that moves, so that it isn't culled by the cell it was placed in.
		 */
		void RegisterDynamicObject(NiAVObject* a_object)
		{
			using func_t = decltype(&MultiCellVisibilityData::RegisterDynamicObject);
			static REL::Relocation<func_t> func{ REL::RelocationID(272586, 2317373) };  // VR: tested
			return func(this, a_object);
		}

		void UnregisterDynamicObject(NiAVObject* a_object)
		{
			using func_t = decltype(&MultiCellVisibilityData::UnregisterDynamicObject);
			static REL::Relocation<func_t> func{ REL::RelocationID(697930, 2317374) };  // VR: tested
			return func(this, a_object);
		}

		/**
		 * Whether the cell with this form ID is culled by its precomputed visibility now.
		 */
		[[nodiscard]] bool IsCellVisibilityActive(std::uint32_t a_cellID)
		{
			using func_t = decltype(&MultiCellVisibilityData::IsCellVisibilityActive);
			static REL::Relocation<func_t> func{ REL::RelocationID(708710, 2317378) };  // VR: tested
			return func(this, a_cellID);
		}
	};
}

namespace RE
{
	namespace BSPrecomputedVisibility
	{
		/**
		 * An IOTask of the engine's. Its fields are not mapped.
		 */
		class __declspec(novtable) MultiCellVisibilityData::TomeCollectionBuildTask :
			public IOTask  // 00
		{
		public:
			static constexpr auto RTTI{ RTTI::BSPrecomputedVisibility__MultiCellVisibilityData__TomeCollectionBuildTask };
			static constexpr auto VTABLE{ VTABLE::BSPrecomputedVisibility__MultiCellVisibilityData__TomeCollectionBuildTask };

			// override (IOTask)
			~TomeCollectionBuildTask() override;  // 00
			void Run() override;                  // 02
			void Finish() override;               // 03
			void Unk_08() override;               // 08

			// members
			std::uint8_t unk40[0x28];  // 40
		};
		static_assert(sizeof(MultiCellVisibilityData::TomeCollectionBuildTask) == 0x68);
	}
}
