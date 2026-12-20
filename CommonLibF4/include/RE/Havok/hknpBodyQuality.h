#pragma once

#include "RE/Havok/hkReferencedObject.h"
#include "RE/Havok/hkSignal.h"
#include "RE/Havok/hknpBodyCinfo.h"

namespace RE
{
	/**
	 * How carefully a body collides.
	 */
	struct hknpBodyQuality
	{
	public:
		enum FlagsEnum : std::uint32_t
		{
			kDropManifoldCache = 1u << 0,
			kForceGskExecution = 1u << 1,
			kForceGskSinglePointManifold = 1u << 2,
			kAllowInteriorTriangleCollisions = 1u << 3,
			kEnableSilhouetteManifolds = 1u << 4,
			kUseHigherQualityContactSolving = 1u << 6,
			kEnableNeighborWelding = 1u << 7,
			kEnableMotionWelding = 1u << 8,
			kEnableTriangleWelding = 1u << 9,
			kAnyWelding = kEnableNeighborWelding | kEnableMotionWelding | kEnableTriangleWelding,
			kEnableContactCaching = 1u << 10,
			kRequestLinearOnlyCollisionLookAhead = 1u << 11,
			kForceLinearOnlyCollisionLookAhead = 1u << 12,
			kEnableFrictionEstimation = 1u << 13,
			kClipAngularVelocity = 1u << 16,
			kUseDiscreteAabbExpansion = 1u << 17,
			kMergeFrictionJacobians = 1u << 18
		};

		// members
		std::int32_t  priority;                                 // 00
		std::uint32_t supportedFlags;                           // 04
		std::uint32_t requestedFlags;                           // 08
		float         contactCachingRelativeMovementThreshold;  // 0C
	};
	static_assert(sizeof(hknpBodyQuality) == 0x10);

	/**
	 * A world's 32 body qualities, by hknpBodyQualityId.
	 */
	class __declspec(novtable) hknpBodyQualityLibrary :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hknpBodyQualityLibrary };
		static constexpr auto VTABLE{ VTABLE::hknpBodyQualityLibrary };

		// members
		hkSignal1<hknpBodyQualityId> qualityModifiedSignal;  // 10
		std::uint64_t                pad18;                  // 18
		hknpBodyQuality              qualities[32];          // 20
	};
	static_assert(sizeof(hknpBodyQualityLibrary) == 0x220);
}
