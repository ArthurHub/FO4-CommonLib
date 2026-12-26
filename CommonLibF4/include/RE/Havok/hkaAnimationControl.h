#pragma once

#include "RE/Havok/hkArray.h"
#include "RE/Havok/hkReferencedObject.h"
#include "RE/Havok/hkVector4.h"

namespace RE
{
	class hkaAnimationBinding;
	class hkaDefaultAnimationControlMapperData;
	class hkaSkeletonMapper;

	/**
	 * A hkReferencedObject of the engine's.
	 */
	class __declspec(novtable) hkaAnimationControl :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkaAnimationControl };
		static constexpr auto VTABLE{ VTABLE::hkaAnimationControl };

		// add
		virtual void                     Update(float a_stepDelta);                                                                                                                                           // 04
		virtual void                     GetFutureTime(float a_stepDelta, float& a_localTimeOut, std::int32_t& a_loopsOut) const;                                                                             // 05
		virtual void                     SampleTracks(hkQsTransformf* a_transformTracksOut, float* a_floatTracksOut) const;                                                                                   // 06
		virtual void                     SamplePartialTracks(std::uint32_t a_maxNumTransformTracks, hkQsTransformf* a_transformTracksOut, std::uint32_t a_maxNumFloatTracks, float* a_floatTracksOut) const;  // 07
		virtual void                     GetExtractedMotionDeltaReferenceFrame(float a_deltaTime, hkQsTransformf& a_deltaMotionOut) const;                                                                    // 08
		virtual std::int32_t             GetNumberOfTransformTracks() const;                                                                                                                                  // 09
		virtual std::int32_t             GetNumberOfFloatTracks() const;                                                                                                                                      // 0A
		virtual std::int32_t             GetNumTransformTrackToBoneIndices() const;                                                                                                                           // 0B
		virtual const std::int16_t*      GetTransformTrackToBoneIndices() const;                                                                                                                              // 0C
		virtual std::int32_t             GetNumFloatTrackToFloatSlotIndices() const;                                                                                                                          // 0D
		virtual const std::int16_t*      GetFloatTrackToFloatSlotIndices() const;                                                                                                                             // 0E
		virtual std::int32_t             GetNumPartitionIndices() const;                                                                                                                                      // 0F
		virtual const std::int16_t*      GetPartitionIndices() const;                                                                                                                                         // 10
		virtual const hkaSkeletonMapper* GetSkeletonMapper() const;                                                                                                                                           // 11

		// members
		float                      localTime;              // 10
		float                      weight;                 // 14
		hkArray<std::uint8_t>      transformTrackWeights;  // 18 - 0 to 255
		hkArray<std::uint8_t>      floatTrackWeights;      // 28
		const hkaAnimationBinding* binding;                // 38 - a counted reference
		hkArray<void*>             listeners;              // 40 - hkaAnimationControlListener
		float                      motionTrackWeight;      // 50
		std::uint32_t              pad54;                  // 54
	};
	static_assert(sizeof(hkaAnimationControl) == 0x58);

	/**
	 * A hkaAnimationControl of the engine's.
	 */
	class __declspec(novtable) hkaDefaultAnimationControl :
		public hkaAnimationControl  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkaDefaultAnimationControl };
		static constexpr auto VTABLE{ VTABLE::hkaDefaultAnimationControl };

		enum class EaseStatus : std::int32_t
		{
			kEasingIn = 0,
			kEasedIn = 1,
			kEasingOut = 2,
			kEasedOut = 3
		};

		// members
		float                                 masterWeight;         // 58
		float                                 playbackSpeed;        // 5C
		std::uint32_t                         overflowCount;        // 60 - how often it ran past the end
		std::uint32_t                         underflowCount;       // 64
		std::int32_t                          maxCycles;            // 68 - -1 for no limit
		std::uint32_t                         pad6C;                // 6C
		hkVector4f                            easeInCurve;          // 70
		hkVector4f                            easeOutCurve;         // 80
		float                                 easeInverseDuration;  // 90
		float                                 easeT;                // 94
		EaseStatus                            easeStatus;           // 98
		float                                 cropStartAmount;      // 9C - seconds
		float                                 cropEndAmount;        // A0
		std::uint32_t                         padA4;                // A4
		hkArray<void*>                        defaultListeners;     // A8 - hkaDefaultAnimationControlListener
		hkaDefaultAnimationControlMapperData* mapper;               // B8
	};
	static_assert(sizeof(hkaDefaultAnimationControl) == 0xC0);
}
