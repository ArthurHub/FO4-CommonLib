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

		/**
		 * Zeroes a quality: no flags requested, all supported, and a contact caching threshold of 0.1.
		 */
		void Initialize(float a_unitScale)
		{
			using func_t = decltype(&hknpBodyQuality::Initialize);
			static REL::Relocation<func_t> func{ REL::RelocationID(39932, 2261701) };  // VR: checked
			return func(this, a_unitScale);
		}

		// members
		std::int32_t  priority;                                 // 00
		std::uint32_t supportedFlags;                           // 04
		std::uint32_t requestedFlags;                           // 08
		float         contactCachingRelativeMovementThreshold;  // 0C
	};
	static_assert(sizeof(hknpBodyQuality) == 0x10);

	/**
	 * What hknpBodyQualityLibrary::Initialize sets the qualities from. The world's constructor fills it from its
	 * hknpWorldCinfo: unitScale, the two welding flags, and enableContactCaching when the contact solver is kStream.
	 */
	struct hknpBodyQualityLibraryCinfo
	{
	public:
		// members
		float  unitScale;                        // 00
		hkBool enableWeldingForDefaultObjects;   // 04
		hkBool enableWeldingForCriticalObjects;  // 05
		hkBool enableContactCaching;             // 06
	};
	static_assert(sizeof(hknpBodyQualityLibraryCinfo) == 0x8);

	/**
	 * A world's 32 body qualities, by hknpBodyQualityId.
	 */
	class __declspec(novtable) hknpBodyQualityLibrary :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hknpBodyQualityLibrary };
		static constexpr auto VTABLE{ VTABLE::hknpBodyQualityLibrary };

		/**
		 * Resets the 32 qualities to Havok's presets, which the world's constructor does: quality i gets priority 10 i, and
		 * fixed flags and thresholds (unitScale changes nothing). enableContactCaching adds kEnableContactCaching to the
		 * supported flags of every quality but 5 and 8 to 11; the welding flags add neighbour welding to the requested flags
		 * of quality 3 (default objects) and 7 (critical objects).
		 */
		void Initialize(const hknpBodyQualityLibraryCinfo& a_cinfo)
		{
			using func_t = decltype(&hknpBodyQualityLibrary::Initialize);
			static REL::Relocation<func_t> func{ REL::RelocationID(959194, 2258930) };  // VR: tested
			func(this, a_cinfo);
		}

		// members
		hkSignal1<hknpBodyQualityId> qualityModifiedSignal;  // 10
		std::uint64_t                pad18;                  // 18
		hknpBodyQuality              qualities[32];          // 20
	};
	static_assert(sizeof(hknpBodyQualityLibrary) == 0x220);
}
