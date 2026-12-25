#pragma once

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
		MultiCellVisibilityData() = delete;
		MultiCellVisibilityData(const MultiCellVisibilityData&) = delete;
		MultiCellVisibilityData& operator=(const MultiCellVisibilityData&) = delete;

		[[nodiscard]] static MultiCellVisibilityData* GetSingleton()
		{
			static REL::Relocation<MultiCellVisibilityData**> singleton{ REL::RelocationID(787073, 2689095, 787073, 4796381) };  // VR: checked
			return *singleton;
		}

		/**
		 * Registers an object that moves, so that it isn't culled by the cell it was placed in.
		 */
		void RegisterDynamicObject(NiAVObject* a_object)
		{
			using func_t = decltype(&MultiCellVisibilityData::RegisterDynamicObject);
			static REL::Relocation<func_t> func{ REL::RelocationID(272586, 2317373) };  // VR: checked
			return func(this, a_object);
		}

		void UnregisterDynamicObject(NiAVObject* a_object)
		{
			using func_t = decltype(&MultiCellVisibilityData::UnregisterDynamicObject);
			static REL::Relocation<func_t> func{ REL::RelocationID(697930, 2317374) };  // VR: checked
			return func(this, a_object);
		}

		/**
		 * Whether the cell with this form ID is culled by its precomputed visibility now.
		 */
		[[nodiscard]] bool IsCellVisibilityActive(std::uint32_t a_cellID)
		{
			using func_t = decltype(&MultiCellVisibilityData::IsCellVisibilityActive);
			static REL::Relocation<func_t> func{ REL::RelocationID(708710, 2317378) };  // VR: checked
			return func(this, a_cellID);
		}
	};
}
