#pragma once

#include "RE/Havok/hkArray.h"
#include "RE/Havok/hkBaseTypes.h"
#include "RE/Havok/hkMatrix3.h"
#include "RE/Havok/hkRefPtr.h"
#include "RE/Havok/hkReferencedObject.h"
#include "RE/Havok/hkStringPtr.h"

namespace RE
{
	class hkaSkeleton;
	class hkbAuxiliaryNodeInfo;
	class hkbBehaviorGraphData;
	class hkbBehaviorGraphInternalState;

	/**
	 * A hkReferencedObject of the engine's.
	 */
	class __declspec(novtable) hkbClientCharacterState :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbClientCharacterState };
		static constexpr auto VTABLE{ VTABLE::hkbClientCharacterState };

		// members
		hkArray<std::uint64_t>                  deformableSkinIds;          // 10
		hkArray<std::uint64_t>                  rigidSkinIds;               // 20
		hkArray<std::int16_t>                   externalEventIds;           // 30
		hkArray<hkbAuxiliaryNodeInfo*>          auxiliaryInfo;              // 40
		hkArray<std::int16_t>                   activeEventIds;             // 50
		hkArray<std::int16_t>                   activeVariableIds;          // 60
		std::uint64_t                           characterId;                // 70
		hkStringPtr                             instanceName;               // 78
		hkStringPtr                             templateName;               // 80
		hkStringPtr                             fullPathToProject;          // 88
		hkStringPtr                             localScriptsPath;           // 90
		hkStringPtr                             remoteScriptsPath;          // 98
		hkRefPtr<hkbBehaviorGraphData>          behaviorData;               // A0
		hkRefPtr<hkbBehaviorGraphInternalState> behaviorInternalState;      // A8
		void*                                   nodeIdToInternalStateMap;   // B0
		hkBool                                  visible;                    // B8
		float                                   elapsedSimulationTime;      // BC
		hkRefPtr<hkaSkeleton>                   skeleton;                   // C0
		hkQsTransformf                          worldFromModel;             // D0
		hkArray<hkQsTransformf>                 poseModelSpace;             // 100
		hkArray<hkQsTransformf>                 rigidAttachmentTransforms;  // 110
	};
	static_assert(sizeof(hkbClientCharacterState) == 0x120);
}
