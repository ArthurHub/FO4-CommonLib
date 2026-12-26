#pragma once

#include "RE/Havok/hkArray.h"
#include "RE/Havok/hkMatrix4.h"
#include "RE/Havok/hkRefPtr.h"
#include "RE/Havok/hkReferencedObject.h"
#include "RE/Havok/hkVector4.h"
#include "RE/Havok/hkbRigidBodySetup.h"

namespace RE
{
	class hkReferencedObject;
	class hkbCharacterStringData;
	class hkbFootIkDriverInfo;
	class hkbHandIkDriverInfo;
	class hkbMirroredSkeletonInfo;
	class hkbVariableValueSet;
	struct hkbVariableInfo;

	/**
	 * A hkReferencedObject of the engine's.
	 */
	class __declspec(novtable) hkbCharacterData :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbCharacterData };
		static constexpr auto VTABLE{ VTABLE::hkbCharacterData };

		// members
		hkbCharacterControllerSetup       characterControllerSetup;   // 10
		hkVector4f                        modelUpMS;                  // 40
		hkVector4f                        modelForwardMS;             // 50
		hkVector4f                        modelRightMS;               // 60
		hkArray<hkbVariableInfo>          characterPropertyInfos;     // 70
		hkArray<std::int32_t>             numBonesPerLod;             // 80
		hkRefPtr<hkbVariableValueSet>     characterPropertyValues;    // 90
		hkRefPtr<hkbFootIkDriverInfo>     footIkDriverInfo;           // 98
		hkRefPtr<hkbHandIkDriverInfo>     handIkDriverInfo;           // A0
		hkRefPtr<hkReferencedObject>      aiControlDriverInfo;        // A8
		hkRefPtr<hkbCharacterStringData>  stringData;                 // B0
		hkRefPtr<hkbMirroredSkeletonInfo> mirroredSkeletonInfo;       // B8
		hkArray<std::int16_t>             boneAttachmentBoneIndices;  // C0
		hkArray<hkMatrix4f>               boneAttachmentTransforms;   // D0
		float                             scale;                      // E0 - default 1
		std::int16_t                      numHands;                   // E4
		std::int16_t                      numFloatSlots;              // E6
	};
	static_assert(sizeof(hkbCharacterData) == 0xF0);
}
