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
		virtual ~TESRegionDataManager();  // 00
		virtual void Unk_01();            // 01
		virtual void Unk_02();            // 02 - TESRegionDataManager::ConstructRegionData
		virtual void Unk_03();            // 03 - TESRegionDataManager::IsRegionDataObjects
		virtual void Unk_04();            // 04 - TESRegionDataManager::IsRegionDataWeather
		virtual void Unk_05();            // 05 - TESRegionDataManager::IsRegionDataMap
		virtual void Unk_06();            // 06 - TESRegionDataManager::IsRegionDataLandscape
		virtual void Unk_07();            // 07 - TESRegionDataManager::IsRegionDataGrass
		virtual void Unk_08();            // 08 - TESRegionDataManager::IsRegionDataSound
		virtual void Unk_09();            // 09 - TESRegionDataManager::LoadRegionData

		// members
		std::uint8_t unk08[0x8];  // 08
	};
	static_assert(sizeof(TESRegionDataManager) == 0x10);
}
