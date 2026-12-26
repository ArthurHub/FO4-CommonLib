#pragma once

#include "RE/Havok/hkArray.h"
#include "RE/Havok/hkBaseTypes.h"
#include "RE/Havok/hkMatrix3.h"
#include "RE/Havok/hkRefPtr.h"
#include "RE/Havok/hkReferencedObject.h"
#include "RE/Havok/hkStringPtr.h"

namespace RE
{
	class hkaAnimatedReferenceFrame;
	class hkaAnnotationTrack;
	class hkaSkeleton;

	/**
	 * An animation clip of Havok Animation; its derived class says how its tracks are stored (type).
	 */
	class __declspec(novtable) hkaAnimation :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkaAnimation };
		static constexpr auto VTABLE{ VTABLE::hkaAnimation };

		struct TrackAnnotation;

		/**
		 * A piece of an animation's data, for a reader that loads it by parts.
		 */
		struct DataChunk
		{
		public:
			// members
			const std::uint8_t* data;  // 00
			std::uint32_t       size;  // 08
		};
		static_assert(sizeof(DataChunk) == 0x10);

		enum class AnimationType : std::int32_t
		{
			kUnknown = 0,
			kInterleaved = 1,
			kMirrored = 2,
			kSplineCompressed = 3,
			kQuantizedCompressed = 4,
			kPredictiveCompressed = 5,
			kReferencePose = 6
		};

		~hkaAnimation() override;  // 00

		// add
		virtual void               SampleTracks(float a_time, hkQsTransformf* a_transformTracksOut, float* a_floatTracksOut) const = 0;                                                                                  // 04
		virtual void               SamplePartialTracks(float a_time, std::uint32_t a_maxNumTransformTracks, hkQsTransformf* a_transformTracksOut, std::uint32_t a_maxNumFloatTracks, float* a_floatTracksOut) const;     // 05
		virtual void               SampleIndividualTransformTracks(float a_time, const std::int16_t* a_tracks, std::uint32_t a_numTracks, hkQsTransformf* a_transformOut) const;                                         // 06
		virtual void               SampleIndividualFloatTracks(float a_time, const std::int16_t* a_tracks, std::uint32_t a_numTracks, float* a_out) const;                                                               // 07
		virtual std::int32_t       GetSizeInBytes() const;                                                                                                                                                               // 08
		virtual std::int32_t       GetNumOriginalFrames() const;                                                                                                                                                         // 09
		virtual std::int32_t       GetNumDataChunks() const;                                                                                                                                                             // 0A - the exe's versions read no arguments
		virtual void               GetDataChunks(std::uint32_t a_frame, float a_delta, DataChunk* a_dataChunks, std::int32_t a_numDataChunks) const;                                                                     // 0B
		virtual std::int32_t       GetMaxSizeOfCombinedDataChunks() const;                                                                                                                                               // 0C
		virtual std::int32_t       GetMaxDecompressionTempBytes() const;                                                                                                                                                 // 0D
		virtual void               GetExtractedMotionReferenceFrame(float a_time, hkQsTransformf& a_motionOut) const;                                                                                                    // 0E
		virtual void               GetExtractedMotionDeltaReferenceFrame(float a_time, float a_nextTime, std::int32_t a_loops, hkQsTransformf& a_deltaMotionOut, float a_cropStartAmount, float a_cropEndAmount) const;  // 0F
		virtual std::uint32_t      GetNumAnnotations(float a_startTime, float a_deltaTime) const;                                                                                                                        // 10
		virtual std::uint32_t      GetAnnotations(float a_startTime, float a_deltaTime, TrackAnnotation* a_annotationsOut, std::uint32_t a_maxAnnotations) const;                                                        // 11
		virtual bool               RequiresSkeleton() const;                                                                                                                                                             // 12
		virtual const hkaSkeleton* GetSkeleton() const;                                                                                                                                                                  // 13
		virtual void               SetSkeleton(const hkaSkeleton* a_skeleton);                                                                                                                                           // 14

		// members
		AnimationType                             type;                     // 10
		float                                     duration;                 // 14 - seconds
		std::int32_t                              numberOfTransformTracks;  // 18
		std::int32_t                              numberOfFloatTracks;      // 1C
		hkRefPtr<const hkaAnimatedReferenceFrame> extractedMotion;          // 20
		hkArray<hkaAnnotationTrack>               annotationTracks;         // 28
	};
	static_assert(sizeof(hkaAnimation) == 0x38);

	/**
	 * An animation stored uncompressed: every frame's transform of every track, then the float tracks.
	 */
	class __declspec(novtable) hkaInterleavedUncompressedAnimation :
		public hkaAnimation  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkaInterleavedUncompressedAnimation };
		static constexpr auto VTABLE{ VTABLE::hkaInterleavedUncompressedAnimation };

		~hkaInterleavedUncompressedAnimation() override;  // 00

		// members
		hkArray<hkQsTransformf> transforms;  // 38
		hkArray<float>          floats;      // 48
	};
	static_assert(sizeof(hkaInterleavedUncompressedAnimation) == 0x58);

	/**
	 * An animation stored as spline-compressed blocks.
	 */
	class __declspec(novtable) hkaSplineCompressedAnimation :
		public hkaAnimation  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkaSplineCompressedAnimation };
		static constexpr auto VTABLE{ VTABLE::hkaSplineCompressedAnimation };

		struct AnimationCompressionParams
		{
		public:
			// members
			std::uint16_t maxFramesPerBlock;         // 00
			hkBool        enableSampleSingleTracks;  // 02
		};
		static_assert(sizeof(AnimationCompressionParams) == 0x4);

		struct TrackCompressionParams
		{
		public:
			enum class RotationQuantization : std::uint8_t
			{
				kPolar32 = 0,
				kThreecomp40 = 1,
				kThreecomp48 = 2,
				kThreecomp24 = 3,
				kStraight16 = 4,
				kUncompressed = 5
			};

			enum class ScalarQuantization : std::uint8_t
			{
				kBits8 = 0,
				kBits16 = 1
			};

			// members
			float                                      rotationTolerance;            // 00
			float                                      translationTolerance;         // 04
			float                                      scaleTolerance;               // 08
			float                                      floatingTolerance;            // 0C
			std::uint16_t                              rotationDegree;               // 10
			std::uint16_t                              translationDegree;            // 12
			std::uint16_t                              scaleDegree;                  // 14
			std::uint16_t                              floatingDegree;               // 16
			hkEnum<RotationQuantization, std::uint8_t> rotationQuantizationType;     // 18
			hkEnum<ScalarQuantization, std::uint8_t>   translationQuantizationType;  // 19
			hkEnum<ScalarQuantization, std::uint8_t>   scaleQuantizationType;        // 1A
			hkEnum<ScalarQuantization, std::uint8_t>   floatQuantizationType;        // 1B
		};
		static_assert(sizeof(TrackCompressionParams) == 0x1C);

		~hkaSplineCompressedAnimation() override;  // 00

		// members
		std::int32_t           numFrames;                // 38
		std::int32_t           numBlocks;                // 3C
		std::int32_t           maxFramesPerBlock;        // 40
		std::int32_t           maskAndQuantizationSize;  // 44
		float                  blockDuration;            // 48
		float                  blockInverseDuration;     // 4C
		float                  frameDuration;            // 50
		hkArray<std::uint32_t> blockOffsets;             // 58
		hkArray<std::uint32_t> floatBlockOffsets;        // 68
		hkArray<std::uint32_t> transformOffsets;         // 78 - empty unless compressed for it: SampleIndividualTransformTracks then reads a null pointer
		hkArray<std::uint32_t> floatOffsets;             // 88
		hkArray<std::uint8_t>  data;                     // 98
		std::int32_t           endian;                   // A8
	};
	static_assert(sizeof(hkaSplineCompressedAnimation) == 0xB0);

	/**
	 * Binds an animation's tracks to the bones and float slots of a skeleton (by originalSkeletonName).
	 */
	class __declspec(novtable) hkaAnimationBinding :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkaAnimationBinding };
		static constexpr auto VTABLE{ VTABLE::hkaAnimationBinding };

		enum class BlendHint : std::int8_t
		{
			kNormal = 0,
			kAdditiveDeprecated = 1,
			kAdditive = 2
		};

		~hkaAnimationBinding() override;  // 00

		// members
		hkStringPtr            originalSkeletonName;          // 10
		hkRefPtr<hkaAnimation> animation;                     // 18
		hkArray<std::int16_t>  transformTrackToBoneIndices;   // 20
		hkArray<std::int16_t>  floatTrackToFloatSlotIndices;  // 30
		hkArray<std::int16_t>  partitionIndices;              // 40
		BlendHint              blendHint;                     // 50
	};
	static_assert(sizeof(hkaAnimationBinding) == 0x58);

	/**
	 * A hkaAnimation of the engine's.
	 */
	class __declspec(novtable) hkaLosslessCompressedAnimation :
		public hkaAnimation  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkaLosslessCompressedAnimation };
		static constexpr auto VTABLE{ VTABLE::hkaLosslessCompressedAnimation };

		enum class LosslessTrackType : std::int32_t
		{
			kClear = 0,
			kStatic = 1,
			kDynamic = 2
		};

		// members
		hkArray<float>         dynamicTranslations;        // 38
		hkArray<float>         staticTranslations;         // 48
		hkArray<std::uint64_t> translationTypeAndOffsets;  // 58
		hkArray<hkQuaternionf> dynamicRotations;           // 68
		hkArray<hkQuaternionf> staticRotations;            // 78
		hkArray<std::uint16_t> rotationTypeAndOffsets;     // 88
		hkArray<float>         dynamicScales;              // 98
		hkArray<float>         staticScales;               // A8
		hkArray<std::uint64_t> scaleTypeAndOffsets;        // B8
		hkArray<float>         floats;                     // C8
		std::int32_t           numFrames;                  // D8
	};
	static_assert(sizeof(hkaLosslessCompressedAnimation) == 0xE0);

	/**
	 * A hkaAnimation of the engine's.
	 */
	class __declspec(novtable) hkaPredictiveCompressedAnimation :
		public hkaAnimation  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkaPredictiveCompressedAnimation };
		static constexpr auto VTABLE{ VTABLE::hkaPredictiveCompressedAnimation };

		enum class StorageClass : std::int32_t
		{
			kStatic = 0,
			kReference = 1,
			kDynamicRange = 2,
			kDynamicFixed = 3
		};

		enum class IntArrayID : std::int32_t
		{
			kBlockOffsets = 0,
			kFirstFloatBlockOffsets = 1,
			kIsAnimatedBitmap = 2,
			kIsFixedRangeBitmap = 3,
			kDynamicBoneTrackIndex = 4,
			kDynamicFloatTrackIndex = 5,
			kStaticBoneTrackIndex = 6,
			kStaticFloatTrackIndex = 7,
			kRenormQuaternionIndex = 8,
			kNumIntArrays = 9
		};

		enum class FloatArrayID : std::int32_t
		{
			kStaticValues = 0,
			kDynamicScales = 1,
			kDynamicOffsets = 2,
			kNumFloatArrays = 3
		};

		struct TrackCompressionParams
		{
		public:
			// members
			float staticTranslationTolerance;   // 00
			float staticRotationTolerance;      // 04
			float staticScaleTolerance;         // 08
			float staticFloatTolerance;         // 0C
			float dynamicTranslationTolerance;  // 10
			float dynamicRotationTolerance;     // 14
			float dynamicScaleTolerance;        // 18
			float dynamicFloatTolerance;        // 1C
		};
		static_assert(sizeof(TrackCompressionParams) == 0x20);

		// members
		hkArray<std::uint8_t>  compressedData;                      // 38
		hkArray<std::uint16_t> intData;                             // 48
		std::int32_t           intArrayOffsets[9];                  // 58
		hkArray<float>         floatData;                           // 80
		std::int32_t           floatArrayOffsets[3];                // 90
		std::int32_t           numBones;                            // 9C
		std::int32_t           numFloatSlots;                       // A0
		std::int32_t           numFrames;                           // A4
		std::int32_t           firstFloatBlockScaleAndOffsetIndex;  // A8
		void*                  skeleton;                            // B0
		std::int32_t           maxCompressedBytesPerFrame;          // B8
	};
	static_assert(sizeof(hkaPredictiveCompressedAnimation) == 0xC0);

	/**
	 * A hkaAnimation of the engine's.
	 */
	class __declspec(novtable) hkaReferencePoseAnimation :
		public hkaAnimation  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkaReferencePoseAnimation };
		static constexpr auto VTABLE{ VTABLE::hkaReferencePoseAnimation };

		// members
		hkRefPtr<hkaSkeleton> skeleton;  // 38
	};
	static_assert(sizeof(hkaReferencePoseAnimation) == 0x40);

	/**
	 * A hkaAnimation of the engine's.
	 */
	class __declspec(novtable) hkaQuantizedAnimation :
		public hkaAnimation  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkaQuantizedAnimation };
		static constexpr auto VTABLE{ VTABLE::hkaQuantizedAnimation };

		struct TrackCompressionParams
		{
		public:
			// members
			float rotationTolerance;     // 00
			float translationTolerance;  // 04
			float scaleTolerance;        // 08
			float floatingTolerance;     // 0C
		};
		static_assert(sizeof(TrackCompressionParams) == 0x10);

		// members
		hkArray<std::uint8_t> data;      // 38
		std::uint32_t         endian;    // 48
		void*                 skeleton;  // 50
	};
	static_assert(sizeof(hkaQuantizedAnimation) == 0x58);
}
