#pragma once

#include "RE/Bethesda/BSTArray.h"
#include "RE/NetImmerse/NiMatrix3.h"
#include "RE/NetImmerse/NiPoint.h"
#include "RE/NetImmerse/NiRefObject.h"
#include "RE/NetImmerse/NiSmartPointer.h"

namespace RE
{
	class BSNavmeshInfo;
	class BSNavmeshObstacleCoverData;
	class bhkNPCollisionObject;

	/**
	 * A NiRefObject of the engine's.
	 */
	class __declspec(novtable) BSNavmeshObstacleData :
		public NiRefObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSNavmeshObstacleData };
		static constexpr auto VTABLE{ VTABLE::BSNavmeshObstacleData };

		// members
		bhkNPCollisionObject*       collisionObject;      // 10 - counted
		BSNavmeshObstacleCoverData* coverData;            // 18
		NiPoint3A                   center;               // 20
		std::uint8_t                unk030[0x10];         // 30
		NiMatrix3                   originalOrientation;  // 40
		NiMatrix3                   orientation;          // 70
		NiPoint3A                   originalMin;          // A0
		NiPoint3A                   originalMax;          // B0
		NiPoint3A                   boxMin;               // C0
		NiPoint3A                   boxMax;               // D0
		NiPoint3A                   aabbMin;              // E0 - in the world
		NiPoint3A                   aabbMax;              // F0
		NiPoint3A                   rotation;             // 100
		std::uint64_t               lastUpdateTime;       // 110
		std::uint32_t               sourceFormID;         // 118 - of the reference it stands for
		float                       sourceScale;          // 11C
		bool                        unk120;               // 120
		bool                        unk121;               // 121
		bool                        unk122;               // 122
		BSTArray<BSNavmeshInfo*>    navmeshInfos;         // 128 - of the meshes it cuts
		std::uint64_t               unk140;               // 140
	};
	static_assert(sizeof(BSNavmeshObstacleData) == 0x150);
}
