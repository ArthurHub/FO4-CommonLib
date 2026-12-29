#pragma once

#include "RE/Bethesda/BSResource/BSResourceEnums.h"
#include "RE/NetImmerse/NiPoint.h"

namespace RE
{
	class BSGameSound;

	class BSISoundCategory;
	class BSISoundOutputModel;

	/**
	 * One sound that plays. The audio thread owns and changes it: from any other, go through BSSoundHandle.
	 */
	class __declspec(novtable) BSGameSound
	{
	public:
		static constexpr auto RTTI{ RTTI::BSGameSound };
		static constexpr auto VTABLE{ VTABLE::BSGameSound };

		// add
		virtual void OutputModelChangedImpl();                   // 00
		virtual ~BSGameSound();                                  // 01
		virtual void Unk_02();                                   // 02
		virtual void GetCurrentPlaybackPosition();               // 03 - PDB: BSXAudio2GameSound::GetCurrentPlaybackPosition(void)
		virtual void Unk_04();                                   // 04
		virtual void SyncOpen();                                 // 05 - PDB: BSXAudio2GameSound::SyncOpen(void)
		virtual bool StartAsyncOpen();                           // 06
		virtual bool TestAsyncOpenReady();                       // 07
		virtual void FinishAsyncOpen();                          // 08 - PDB: BSXAudio2GameSound::FinishAsyncOpen(void)
		virtual void HandleExternalOpen();                       // 09 - PDB: BSXAudio2GameSound::HandleExternalOpen(void)
		virtual bool Prepare();                                  // 0A
		virtual void Copy();                                     // 0B - PDB: BSGameSound::Copy(BSGameSound*,bool)
		virtual void UpdateEmitterPosition();                    // 0C
		virtual bool Update();                                   // 0D
		virtual void DoApplyFrequency();                         // 0E
		virtual void Seek();                                     // 0F - PDB: BSXAudio2GameSound::Seek(uint)
		virtual void WaitForSyncedSeek();                        // 10 - PDB: BSXAudio2GameSound::WaitForSyncedSeek(void)
		virtual void SeekForClone(const BSGameSound& a_source);  // 11
		virtual void PlayImpl();                                 // 12 - PDB: BSXAudio2GameSound::PlayImpl(void)
		virtual void PauseImpl();                                // 13 - PDB: BSXAudio2GameSound::PauseImpl(void)
		virtual void StopImpl();                                 // 14 - PDB: BSXAudio2GameSound::StopImpl(bool)
		virtual void StartSyncedPlaybackImpl();                  // 15 - PDB: BSXAudio2GameSound::StartSyncedPlaybackImpl(BSGameSound&)
		virtual void StopSyncedPlaybackImpl();                   // 16 - PDB: BSXAudio2GameSound::StopSyncedPlaybackImpl(BSGameSound&)
		virtual void SetVolumeImpl();                            // 17 - PDB: BSXAudio2GameSound::SetVolumeImpl(void)
		virtual void RecalcAttenuationCurveImpl();               // 18 - PDB: BSXAudio2GameSound::RecalcAttenuationCurveImpl(void)
		virtual void DoApplyEffectChain();                       // 19
		virtual void DoApplyReverbIndex();                       // 1A
		virtual void SetEmitterPositionImpl();                   // 1B - PDB: BSXAudio2GameSound::SetEmitterPositionImpl(NiPoint3&)
		virtual void Unk_1C();                                   // 1C

		/**
		 * Works out the factor on the sound's own frequency, from its output model's override or its category, and keeps it at +B0. A
		 * started sound whose category blocks speed changes keeps its last one. The audio thread calls it for each playing sound.
		 */
		float UpdateFrequencyModifier()
		{
			using func_t = decltype(&BSGameSound::UpdateFrequencyModifier);
			static REL::Relocation<func_t> func{ REL::RelocationID(157156, 2267454) };  // VR: checked
			return func(this);
		}

		/**
		 * Works out the sound's own frequency, 1 the plain speed, from its descriptor's percentage and a random part of its
		 * variance, and keeps it at +AC. The audio thread calls it as the sound is made or its frequency set.
		 */
		void CalcInitialFrequency()
		{
			using func_t = decltype(&BSGameSound::CalcInitialFrequency);
			static REL::Relocation<func_t> func{ REL::RelocationID(1456559, 2267475) };  // VR: checked
			return func(this);
		}

		/**
		 * Stops the sound. On the audio thread only: BSSoundHandle::Stop is for every other one.
		 */
		void Stop(bool a_fade)
		{
			using func_t = decltype(&BSGameSound::Stop);
			static REL::Relocation<func_t> func{ REL::RelocationID(872335, 2267467) };  // VR: checked
			return func(this, a_fade);
		}

		// members
		std::byte            unk08[0x28];           // 08 - a BSTSmallArray
		NiPoint3             lineEnd;               // 30 - BSSoundHandle::SetBeamEnd
		NiPoint3             emitterPosition;       // 3C
		BSResource::ID       resourceID;            // 48
		void*                messageList[2];        // 58 - head and tail of the messages waiting for it
		void*                source;                // 68
		BSISoundCategory*    category;              // 70
		BSISoundOutputModel* outputModel;           // 78
		void*                effectChain;           // 80
		std::uint64_t        lastPositionSetTime;   // 88
		std::uint32_t        soundID;               // 90 - as in BSSoundHandle
		std::uint32_t        outputFlags;           // 94
		std::uint32_t        flags;                 // 98
		std::uint32_t        sourceID;              // 9C
		std::uint32_t        alternateID;           // A0
		float                volume;                // A4
		float                distance;              // A8 - to the listener; FLT_MAX until it is worked out
		float                initialFrequency;      // AC
		float                frequencyModifier;     // B0
		std::uint16_t        staticAttenuation;     // B4 - the descriptor's
		std::uint16_t        systemAttenuation;     // B6 - the sound system's; what BSAudioManager::FadeTo changes
		std::uint16_t        distanceAttenuation;   // B8
		std::uint16_t        faderAttenuation;      // BA - the fader's
		std::uint8_t         frequencyPct;          // BC
		std::uint8_t         frequencyVariancePct;  // BD
		std::uint8_t         priority;              // BE
		std::uint8_t         unkBF;                 // BF
		std::uint8_t         reverbIndex;           // C0
	};
	static_assert(sizeof(BSGameSound) == 0xC8);

	/**
	 * A BSGameSound of the engine's.
	 */
	class __declspec(novtable) BSNullImplGameSound :
		public BSGameSound  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSNullImplGameSound };
		static constexpr auto VTABLE{ VTABLE::BSNullImplGameSound };

		// members
		NiPoint3 position;  // C8
	};
	static_assert(sizeof(BSNullImplGameSound) == 0xD8);
}
