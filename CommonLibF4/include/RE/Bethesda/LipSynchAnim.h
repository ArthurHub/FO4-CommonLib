#pragma once

#include "RE/Bethesda/BSResource/BSResourceEnums.h"
#include "RE/Bethesda/BSTSmartPointer.h"

namespace RE
{
	enum class SEX : std::uint32_t;

	namespace BSExternalAudioIO
	{
		// The sound data of a file the engine reads for the audio manager: a voice file's, which follows its lip data.
		class ExternalLoad :
			public BSIntrusiveRefCounted  // 00
		{
		public:
			// members
			std::uint32_t bufferSize;    // 04
			std::uint32_t sourceSize;    // 08
			std::uint32_t streamOffset;  // 0C
			void*         buffer;        // 10
		};
		static_assert(sizeof(ExternalLoad) == 0x18);

		class __declspec(novtable) ExternalIOInterface
		{
		public:
			static constexpr auto RTTI{ RTTI::BSExternalAudioIO__ExternalIOInterface };
			static constexpr auto VTABLE{ VTABLE::BSExternalAudioIO__ExternalIOInterface };

			virtual ~ExternalIOInterface() = default;  // 00

			// add
			virtual BSResource::ErrorCode Request(const BSResource::ID& a_file, ExternalLoad*& a_load) = 0;  // 01
		};
		static_assert(sizeof(ExternalIOInterface) == 0x8);

		// The start of a .fuz voice file: "FUZE", then the size of the lip data before the sound.
		struct LipVoiceHeader
		{
		public:
			// members
			std::uint32_t magic;    // 0
			std::uint32_t version;  // 4
			std::uint32_t lipSize;  // 8
		};
		static_assert(sizeof(LipVoiceHeader) == 0xC);
	}

	class LipSynchAnim
	{
	public:
		/**
		 * Fills a_phonemes (at most a_count values, up to 54) with the phoneme weights at a_time seconds of the lip
		 * data, blended between the two nearest frames.
		 */
		bool GetPhonemesForTime(float a_time, float* a_phonemes, std::uint32_t a_count, SEX a_sex) const
		{
			using func_t = decltype(&LipSynchAnim::GetPhonemesForTime);
			static REL::Relocation<func_t> func{ REL::RelocationID(1111855, 2194621) };  // VR: tested
			return func(this, a_time, a_phonemes, a_count, a_sex);
		}

		// members
		std::uint32_t                   numFrames;          // 00
		std::int32_t                    startingFrame;      // 04
		std::uint32_t                   numPhonemeTargets;  // 08
		float**                         phonemesByFrame;    // 10
		float**                         modifiersByFrame;   // 18 - null without gestures
		float*                          frameData;          // 20
		bool                            hasGestures;        // 28
		std::uint32_t                   versionNumber;      // 2C
		BSExternalAudioIO::ExternalLoad voiceData;          // 30
	};
	static_assert(sizeof(LipSynchAnim) == 0x48);

	namespace LipSynchAnimDB
	{
		/**
		 * A BSExternalAudioIO::ExternalIOInterface of the engine's. It adds no fields to BSExternalAudioIO::ExternalIOInterface.
		 */
		class __declspec(novtable) LipAudioInterface :
			public BSExternalAudioIO::ExternalIOInterface  // 00
		{
		public:
			static constexpr auto RTTI{ RTTI::LipSynchAnimDB__LipAudioInterface };
			static constexpr auto VTABLE{ VTABLE::LipSynchAnimDB__LipAudioInterface };
		};
		static_assert(sizeof(LipAudioInterface) == 0x8);
	}
}
