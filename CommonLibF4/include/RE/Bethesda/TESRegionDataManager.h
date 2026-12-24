#pragma once

namespace RE
{
	/**
	 * A class of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) TESRegionDataManager
	{
	public:
		static constexpr auto RTTI{ RTTI::TESRegionDataManager };
		static constexpr auto VTABLE{ VTABLE::TESRegionDataManager };

		// add
		virtual ~TESRegionDataManager();                                            // 00
		virtual void           Unk_01();                                            // 01
		virtual void           ConstructRegionData();                               // 02 - PDB: TESRegionDataManager::ConstructRegionData(REGION_DATA_ID)
		virtual TESRegionData* IsRegionDataObjects(TESRegionData* a_regionData);    // 03
		virtual TESRegionData* IsRegionDataWeather(TESRegionData* a_regionData);    // 04
		virtual TESRegionData* IsRegionDataMap(TESRegionData* a_regionData);        // 05
		virtual TESRegionData* IsRegionDataLandscape(TESRegionData* a_regionData);  // 06
		virtual TESRegionData* IsRegionDataGrass(TESRegionData* a_regionData);      // 07
		virtual TESRegionData* IsRegionDataSound(TESRegionData* a_regionData);      // 08
		virtual void           LoadRegionData();                                    // 09 - PDB: TESRegionDataManager::LoadRegionData(TESFile*,TESRegion*)

		// members
		std::uint8_t unk08[0x8];  // 08
	};
	static_assert(sizeof(TESRegionDataManager) == 0x10);
}
