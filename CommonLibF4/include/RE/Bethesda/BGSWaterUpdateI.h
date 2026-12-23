#pragma once

#include "RE/Bethesda/BSTSmartPointer.h"

namespace RE
{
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
			virtual ~BGSWaterUpdateI();  // 00
			virtual void Unk_01();       // 01
			virtual void Unk_02();       // 02
			virtual void Unk_03();       // 03 - BGSWaterCollisionManager::BGSWaterUpdateI::IsEnabled
			virtual void Unk_04();       // 04
			virtual void Unk_05();       // 05 - BGSWaterCollisionManager::BGSWaterUpdateI::ResetAllWaterRefData
			virtual void Unk_06();       // 06

			// members
			std::uint8_t unk0C[0x6C];  // 0C
		};
		static_assert(sizeof(BGSWaterUpdateI) == 0x78);
	}
}
