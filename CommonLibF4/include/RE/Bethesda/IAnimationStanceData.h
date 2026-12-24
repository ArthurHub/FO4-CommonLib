#pragma once

#include "RE/Bethesda/BSTSmartPointer.h"

namespace RE
{
	/**
	 * The stance data of an actor's animation (Actor's stanceData): a reference-counted interface. Its engine classes
	 * are AnimationStanceData<NiPoint3> and AnimationStanceData<AnimationBoneTransform>; the 1.11.221 PDB names their
	 * slot 01 AddNodeLocationData, 04 GenerateNodeLocationDataArray and 05 GenerateFireLocationDataArray.
	 */
	class __declspec(novtable) IAnimationStanceData :
		public BSIntrusiveRefCounted  // 08
	{
	public:
		static constexpr auto RTTI{ RTTI::IAnimationStanceData };
		static constexpr auto VTABLE{ VTABLE::IAnimationStanceData };

		virtual ~IAnimationStanceData();  // 00

		// add
		virtual void AddNodeLocationData() = 0;            // 01 - PDB: AnimationStanceData<NiPoint3>::AddNodeLocationData(uint,AnimationBoneTransformData*)
		virtual void Unk_02() = 0;                         // 02
		virtual void Unk_03() = 0;                         // 03
		virtual void GenerateNodeLocationDataArray() = 0;  // 04 - PDB: AnimationStanceData<NiPoint3>::GenerateNodeLocationDataArray(NiAVObject*,BSTArray<BSTTuple<uint,AnimationStanceNodeLocationData<NiPoint3>>,BSTArrayHeapAllocator>&)
		virtual void GenerateFireLocationDataArray() = 0;  // 05 - PDB: AnimationStanceData<NiPoint3>::GenerateFireLocationDataArray(uint,NiAVObject*,NiPoint3&,BSTArray<BSTTuple<uint,AnimationStanceFireLocationData<NiPoint3>>,BSTArrayHeapAllocator>&)
		virtual void Unk_06() = 0;                         // 06
		virtual void Unk_07() = 0;                         // 07
	};
	static_assert(sizeof(IAnimationStanceData) == 0x10);
}
