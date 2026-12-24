#pragma once

#include "RE/Havok/hkArray.h"
#include "RE/Havok/hkMatrix3.h"
#include "RE/Havok/hkRefPtr.h"
#include "RE/Havok/hkReferencedObject.h"
#include "RE/Havok/hkStringPtr.h"

namespace RE
{
	class hkaAnimatedReferenceFrame;
	class hkaAnnotationTrack;

	/**
	 * An animation clip of Havok Animation; its derived class says how its tracks are stored (type).
	 */
	class __declspec(novtable) hkaAnimation :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkaAnimation };
		static constexpr auto VTABLE{ VTABLE::hkaAnimation };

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
		virtual void SampleTracks(float a_time, hkQsTransformf* a_transformTracksOut, float* a_floatTracksOut) const = 0;  // 04
		virtual void SamplePartialTracks();                                                                                // 05 - PDB: hkaReferencePoseAnimation::samplePartialTracks(float,uint,hkQsTransformf*,uint,float*)
		virtual void SampleIndividualTransformTracks();                                                                    // 06 - PDB: hkaInterleavedUncompressedAnimation::sampleIndividualTransformTracks(float,short*,uint,hkQsTransformf*)
		virtual void SampleIndividualFloatTracks();                                                                        // 07 - PDB: hkaReferencePoseAnimation::sampleIndividualFloatTracks(float,short*,uint,float*)
		virtual void Unk_08();                                                                                             // 08
		virtual void Unk_09();                                                                                             // 09
		virtual void Unk_0A();                                                                                             // 0A
		virtual void GetDataChunks();                                                                                      // 0B - PDB: hkaPredictiveCompressedAnimation::getDataChunks(uint,float,hkaAnimation::DataChunk*,int)
		virtual void Unk_0C();                                                                                             // 0C
		virtual void Unk_0D();                                                                                             // 0D
		virtual void Unk_0E();                                                                                             // 0E
		virtual void Unk_0F();                                                                                             // 0F
		virtual void Unk_10();                                                                                             // 10
		virtual void Unk_11();                                                                                             // 11
		virtual void Unk_12();                                                                                             // 12
		virtual void Unk_13();                                                                                             // 13
		virtual void SetSkeleton();                                                                                        // 14 - PDB: hkaReferencePoseAnimation::setSkeleton(hkaSkeleton*)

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
		hkArray<std::uint32_t> transformOffsets;         // 78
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
	 * A hkaAnimation of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hkaLosslessCompressedAnimation :
		public hkaAnimation  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkaLosslessCompressedAnimation };
		static constexpr auto VTABLE{ VTABLE::hkaLosslessCompressedAnimation };

		// members
		std::uint8_t unk38[0xA8];  // 38
	};
	static_assert(sizeof(hkaLosslessCompressedAnimation) == 0xE0);

	/**
	 * A hkaAnimation of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hkaPredictiveCompressedAnimation :
		public hkaAnimation  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkaPredictiveCompressedAnimation };
		static constexpr auto VTABLE{ VTABLE::hkaPredictiveCompressedAnimation };

		// members
		std::uint8_t unk38[0x88];  // 38
	};
	static_assert(sizeof(hkaPredictiveCompressedAnimation) == 0xC0);

	/**
	 * A hkaAnimation of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hkaReferencePoseAnimation :
		public hkaAnimation  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkaReferencePoseAnimation };
		static constexpr auto VTABLE{ VTABLE::hkaReferencePoseAnimation };

		// members
		std::uint8_t unk38[0x8];  // 38
	};
	static_assert(sizeof(hkaReferencePoseAnimation) == 0x40);

	/**
	 * A hkaAnimation of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hkaQuantizedAnimation :
		public hkaAnimation  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkaQuantizedAnimation };
		static constexpr auto VTABLE{ VTABLE::hkaQuantizedAnimation };

		// members
		std::uint8_t unk38[0x20];  // 38
	};
	static_assert(sizeof(hkaQuantizedAnimation) == 0x58);
}
