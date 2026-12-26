#pragma once

#include "RE/Havok/hkArray.h"
#include "RE/Havok/hkMatrix3.h"
#include "RE/Havok/hkRefPtr.h"
#include "RE/Havok/hkStringPtr.h"
#include "RE/Havok/hkbNode.h"

namespace RE
{
	class hkaAnimationBinding;
	class hkaDefaultAnimationControl;
	class hkbClipTriggerArray;
	class hkbContext;
	class hkbGeneratorOutput;

	/**
	 * Havok Behavior's node that plays one animation clip (animationName). Update and Generate bind the clip's own
	 * functions, its vtable's slots 8 and 23 on every runtime.
	 */
	class __declspec(novtable) hkbClipGenerator :
		public hkbGenerator  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbClipGenerator };
		static constexpr auto VTABLE{ VTABLE::hkbClipGenerator };

		enum class ClipFlags : std::uint32_t
		{
			kContinueMotionAtEnd = 1u << 0,
			kSyncHalfCycleInPingPongMode = 1u << 1,
			kMirror = 1u << 2,
			kForceDensePose = 1u << 3,
			kDontConvertAnnotationsToTriggers = 1u << 4,
			kIgnoreMotion = 1u << 5
		};

		struct Echo
		{
		public:
			// members
			alignas(0x10) float offsetLocalTime;  // 00
			float weight;                         // 04
			float dwdt;                           // 08
		};
		static_assert(sizeof(Echo) == 0x10);

		hkbClipGenerator() = delete;
		hkbClipGenerator(const hkbClipGenerator&) = delete;
		hkbClipGenerator& operator=(const hkbClipGenerator&) = delete;

		// hkbClipGenerator::update, the clip's own: a_timestep in seconds.
		void Update(hkbContext& a_context, float a_timestep)
		{
			using func_t = decltype(&hkbClipGenerator::Update);
			static REL::Relocation<func_t> func{ REL::VariantID(935260, 2261061, 0x192D0D0) };  // VR: tested
			return func(this, a_context, a_timestep);
		}

		// hkbClipGenerator::generate, the clip's own: writes the clip's pose into a_output. A clip has no children, so
		// a_activeChildrenOutput isn't read.
		void Generate(hkbContext& a_context, const hkbGeneratorOutput** a_activeChildrenOutput, hkbGeneratorOutput& a_output, float a_timeOffset)
		{
			using func_t = decltype(&hkbClipGenerator::Generate);
			static REL::Relocation<func_t> func{ REL::VariantID(1091200, 2261065, 0x192D9A0) };  // VR: tested
			return func(this, a_context, a_activeChildrenOutput, a_output, a_timeOffset);
		}

		enum class PlaybackMode : std::int8_t
		{
			kSinglePlay = 0,
			kLooping = 1,
			kUserControlled = 2,
			kPingPong = 3
		};

		~hkbClipGenerator() override;  // 00

		/**
		 * The clip's own activate: takes a reference on its triggers and makes its animation control and binding.
		 */
		void Activate(const hkbContext& a_context) override  // 07
		{
			using func_t = void (*)(hkbClipGenerator*, const hkbContext&);
			static REL::Relocation<func_t> func{ REL::RelocationID(752071, 2261060) };  // VR: tested
			return func(this, a_context);
		}

		/**
		 * The clip's own deactivate: releases what Activate made.
		 */
		void Deactivate(const hkbContext& a_context) override  // 0A
		{
			using func_t = void (*)(hkbClipGenerator*, const hkbContext&);
			static REL::Relocation<func_t> func{ REL::VariantID(707979, 2261062, 0x192D510) };  // VR: tested
			return func(this, a_context);
		}

		// members
		hkStringPtr                          animationBundleName;                 // 088
		hkStringPtr                          animationName;                       // 090
		hkRefPtr<hkbClipTriggerArray>        triggers;                            // 098
		std::uint32_t                        userPartitionMask;                   // 0A0
		float                                cropStartAmountLocalTime;            // 0A4
		float                                cropEndAmountLocalTime;              // 0A8
		float                                startTime;                           // 0AC
		float                                playbackSpeed;                       // 0B0
		float                                enforcedDuration;                    // 0B4
		float                                userControlledTimeFraction;          // 0B8
		std::int16_t                         animationBindingIndex;               // 0BC
		PlaybackMode                         mode;                                // 0BE
		std::int8_t                          flags;                               // 0BF
		hkArray<void*>                       animDatas;                           // 0C0
		hkRefPtr<hkaDefaultAnimationControl> animationControl;                    // 0D0
		hkRefPtr<hkbClipTriggerArray>        originalTriggers;                    // 0D8
		void*                                mapperData;                          // 0E0
		hkaAnimationBinding*                 binding;                             // 0E8
		std::int32_t                         numAnimationTracks;                  // 0F0
		hkQsTransformf                       extractedMotion;                     // 100
		hkArray<void*>                       echos;                               // 130
		float                                localTime;                           // 140
		float                                time;                                // 144
		float                                previousUserControlledTimeFraction;  // 148
		std::int32_t                         bufferSize;                          // 14C
		bool                                 atEnd;                               // 150
		bool                                 ignoreStartTime;                     // 151
		bool                                 pingPongBackward;                    // 152
	};
	static_assert(sizeof(hkbClipGenerator) == 0x160);
}
