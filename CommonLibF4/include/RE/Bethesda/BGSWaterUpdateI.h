#pragma once

#include "RE/Bethesda/BSTSmartPointer.h"

namespace RE
{
	class NiPoint3;

	namespace BGSWaterCollisionManager
	{
		/**
		 * A BSIntrusiveRefCounted of the engine's. Its fields are not mapped.
		 */
		class __declspec(novtable) BGSWaterUpdateI :
			public BSIntrusiveRefCounted  // 08
		{
		public:
			static constexpr auto RTTI{ RTTI::BGSWaterCollisionManager__BGSWaterUpdateI };
			static constexpr auto VTABLE{ VTABLE::BGSWaterCollisionManager__BGSWaterUpdateI };

			// add
			virtual ~BGSWaterUpdateI();           // 00
			virtual void GetWaterHeight();        // 01 - PDB: BGSWaterCollisionManager::bhkPlaceableWater::GetWaterHeight(void)
			virtual void Unk_02();                // 02
			virtual bool IsEnabled();             // 03
			virtual void Unk_04();                // 04
			virtual void ResetAllWaterRefData();  // 05 - PDB: BGSWaterCollisionManager::BGSWaterUpdateI::ResetAllWaterRefData(void)
			virtual void Unk_06();                // 06

			// members
			std::uint8_t unk0C[0x6C];  // 0C
		};
		static_assert(sizeof(BGSWaterUpdateI) == 0x78);

		/**
		 * Plays the sound, model and ripple of something that hits water with a_strength.
		 */
		inline void PlaySplashEffects(float a_strength, const NiPoint3& a_position)
		{
			using func_t = decltype(&PlaySplashEffects);
			static REL::Relocation<func_t> func{ REL::RelocationID(954961, 2213848) };  // VR: checked
			return func(a_strength, a_position);
		}
	}

	namespace BGSWaterCollisionManager
	{
		/**
		 * A BGSWaterCollisionManager::BGSWaterUpdateI of the engine's. Its fields are not mapped.
		 */
		class __declspec(novtable) AutoWater :
			public BGSWaterCollisionManager::BGSWaterUpdateI  // 00
		{
		public:
			static constexpr auto RTTI{ RTTI::BGSWaterCollisionManager__AutoWater };
			static constexpr auto VTABLE{ VTABLE::BGSWaterCollisionManager__AutoWater };

			// members
			std::uint8_t unk78[0x28];  // 78
		};
		static_assert(sizeof(AutoWater) == 0xA0);
	}

	namespace BGSWaterCollisionManager
	{
		/**
		 * A BGSWaterCollisionManager::BGSWaterUpdateI of the engine's. It adds no fields to BGSWaterCollisionManager::BGSWaterUpdateI.
		 */
		class __declspec(novtable) bhkPlaceableWater :
			public BGSWaterCollisionManager::BGSWaterUpdateI  // 00
		{
		public:
			static constexpr auto RTTI{ RTTI::BGSWaterCollisionManager__bhkPlaceableWater };
			static constexpr auto VTABLE{ VTABLE::BGSWaterCollisionManager__bhkPlaceableWater };
		};
		static_assert(sizeof(bhkPlaceableWater) == 0x78);
	}

	namespace BGSWaterCollisionManager
	{
		/**
		 * A BGSWaterCollisionManager::BGSWaterUpdateI of the engine's. It adds no fields to BGSWaterCollisionManager::BGSWaterUpdateI.
		 */
		class __declspec(novtable) bhkWaterfall :
			public BGSWaterCollisionManager::BGSWaterUpdateI  // 00
		{
		public:
			static constexpr auto RTTI{ RTTI::BGSWaterCollisionManager__bhkWaterfall };
			static constexpr auto VTABLE{ VTABLE::BGSWaterCollisionManager__bhkWaterfall };
		};
		static_assert(sizeof(bhkWaterfall) == 0x78);
	}
}
