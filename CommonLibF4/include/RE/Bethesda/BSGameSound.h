#pragma once

namespace RE
{
	/**
	 * A class of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) BSGameSound
	{
	public:
		static constexpr auto RTTI{ RTTI::BSGameSound };
		static constexpr auto VTABLE{ VTABLE::BSGameSound };

		// add
		virtual void OutputModelChangedImpl();      // 00
		virtual ~BSGameSound();                     // 01
		virtual void Unk_02();                      // 02
		virtual void GetCurrentPlaybackPosition();  // 03 - PDB: BSXAudio2GameSound::GetCurrentPlaybackPosition(void)
		virtual void Unk_04();                      // 04
		virtual void SyncOpen();                    // 05 - PDB: BSXAudio2GameSound::SyncOpen(void)
		virtual bool StartAsyncOpen();              // 06
		virtual bool TestAsyncOpenReady();          // 07
		virtual void FinishAsyncOpen();             // 08 - PDB: BSXAudio2GameSound::FinishAsyncOpen(void)
		virtual void HandleExternalOpen();          // 09 - PDB: BSXAudio2GameSound::HandleExternalOpen(void)
		virtual bool Prepare();                     // 0A
		virtual void Copy();                        // 0B - PDB: BSGameSound::Copy(BSGameSound*,bool)
		virtual void Unk_0C();                      // 0C
		virtual bool Update();                      // 0D
		virtual void DoApplyFrequency();            // 0E
		virtual void Seek();                        // 0F - PDB: BSXAudio2GameSound::Seek(uint)
		virtual void WaitForSyncedSeek();           // 10 - PDB: BSXAudio2GameSound::WaitForSyncedSeek(void)
		virtual void Unk_11();                      // 11
		virtual void PlayImpl();                    // 12 - PDB: BSXAudio2GameSound::PlayImpl(void)
		virtual void PauseImpl();                   // 13 - PDB: BSXAudio2GameSound::PauseImpl(void)
		virtual void StopImpl();                    // 14 - PDB: BSXAudio2GameSound::StopImpl(bool)
		virtual void StartSyncedPlaybackImpl();     // 15 - PDB: BSXAudio2GameSound::StartSyncedPlaybackImpl(BSGameSound&)
		virtual void StopSyncedPlaybackImpl();      // 16 - PDB: BSXAudio2GameSound::StopSyncedPlaybackImpl(BSGameSound&)
		virtual void SetVolumeImpl();               // 17 - PDB: BSXAudio2GameSound::SetVolumeImpl(void)
		virtual void RecalcAttenuationCurveImpl();  // 18 - PDB: BSXAudio2GameSound::RecalcAttenuationCurveImpl(void)
		virtual void Unk_19();                      // 19
		virtual void DoApplyReverbIndex();          // 1A
		virtual void SetEmitterPositionImpl();      // 1B - PDB: BSXAudio2GameSound::SetEmitterPositionImpl(NiPoint3&)
		virtual void Unk_1C();                      // 1C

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

		// members
		std::uint8_t unk08[0xC0];  // 08
	};
	static_assert(sizeof(BSGameSound) == 0xC8);

	/**
	 * A BSGameSound of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) BSNullImplGameSound :
		public BSGameSound  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSNullImplGameSound };
		static constexpr auto VTABLE{ VTABLE::BSNullImplGameSound };

		// members
		std::uint8_t unkC8[0x10];  // C8
	};
	static_assert(sizeof(BSNullImplGameSound) == 0xD8);
}
