#pragma once

#include "RE/NetImmerse/NiObject.h"
#include "RE/NetImmerse/NiSkinData.h"
#include "RE/NetImmerse/NiSkinPartition.h"
#include "RE/NetImmerse/NiSmartPointer.h"

namespace RE
{
	class NiAVObject;
	class NiTransform;

	/**
	 * A NiObject of the engine's.
	 */
	class __declspec(novtable) NiSkinInstance :
		public NiObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NiSkinInstance };
		static constexpr auto VTABLE{ VTABLE::NiSkinInstance };

		// members
		NiPointer<NiSkinData>      skinData;                 // 10
		NiPointer<NiSkinPartition> skinPartition;            // 18
		NiAVObject*                rootParent;               // 20
		NiAVObject**               bones;                    // 28
		const NiTransform**        boneWorldTransforms;      // 30
		std::uint32_t              frameID;                  // 38
		std::uint32_t              numMatrices;              // 3C
		std::uint32_t              numRegisters;             // 40
		std::uint32_t              allocatedSize;            // 44
		void*                      boneMatrices;             // 48
		void*                      previousBoneMatrices;     // 50
		void*                      skinToWorldToSkinMatrix;  // 58
		std::uint8_t               unk60[0x38];              // 60
	};
	static_assert(sizeof(NiSkinInstance) == 0x98);
}
