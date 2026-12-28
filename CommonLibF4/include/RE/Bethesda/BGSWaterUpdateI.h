#pragma once

#include "RE/Bethesda/BSTArray.h"
#include "RE/Bethesda/BSTSmartPointer.h"
#include "RE/Havok/hkAabb.h"

namespace RE
{
	class TESWaterForm;
	class bhkNPCollisionObject;

	class NiPoint3;

	namespace BGSWaterCollisionManager
	{
		/**
		 * A BSIntrusiveRefCounted of the engine's.
		 */
		class __declspec(novtable) BGSWaterUpdateI :
			public BSIntrusiveRefCounted  // 08
		{
		public:
			static constexpr auto RTTI{ RTTI::BGSWaterCollisionManager__BGSWaterUpdateI };
			static constexpr auto VTABLE{ VTABLE::BGSWaterCollisionManager__BGSWaterUpdateI };

			// add
			virtual ~BGSWaterUpdateI();              // 00
			virtual void GetWaterHeight();           // 01 - PDB: BGSWaterCollisionManager::bhkPlaceableWater::GetWaterHeight(void)
			virtual void Unk_02();                   // 02
			virtual bool IsEnabled();                // 03
			virtual void Update(float a_deltaTime);  // 04
			virtual void ResetAllWaterRefData();     // 05 - PDB: BGSWaterCollisionManager::BGSWaterUpdateI::ResetAllWaterRefData(void)
			virtual void Unk_06();                   // 06

			// members
			std::uint32_t         flags;                   // 0C - bit 0: disabled
			BSTArray<void*>       objects;                 // 10 - what is in the water, each with its body and strength
			BGSWaterUpdateI*      next;                    // 28 - of all of them
			TESWaterForm*         waterType;               // 30
			void*                 currents;                // 38
			bhkNPCollisionObject* collisionObject;         // 40 - counted
			std::uint8_t          removePostUpdate[0x30];  // 48 - a set of the bodies that have left the water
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
		 * A BGSWaterCollisionManager::BGSWaterUpdateI of the engine's.
		 */
		class __declspec(novtable) AutoWater :
			public BGSWaterCollisionManager::BGSWaterUpdateI  // 00
		{
		public:
			static constexpr auto RTTI{ RTTI::BGSWaterCollisionManager__AutoWater };
			static constexpr auto VTABLE{ VTABLE::BGSWaterCollisionManager__AutoWater };

			// members
			std::uint64_t unk78;  // 78
			hkAabb        aabb;   // 80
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
