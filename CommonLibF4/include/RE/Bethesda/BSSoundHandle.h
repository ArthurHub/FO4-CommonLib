#pragma once

namespace RE
{
	class BSSoundHandle;
	class BGSSoundDescriptorForm;

	class BSIAudioEffectChain;

	class BSISoundCategory;
	class BSISoundOutputModel;
	class NiAVObject;
	class NiPoint3;

	class BSSoundHandle
	{
	public:
		// What the last call on the handle asked for. With assumeSuccess set, IsPlaying and IsPaused answer from it.
		enum class ASSUMED_STATE : std::uint8_t
		{
			kInitialized = 0,
			kPlaying = 1,
			kStopped = 2,
			kPaused = 3
		};

		enum class LOOP_TYPE : std::uint32_t
		{
			kNone = 0,
			kWholeFile = 1,
			kEnvFast = 2,
			kEnvSlow = 3
		};

		~BSSoundHandle() noexcept {}  // NOLINT(modernize-use-equals-default)

		void ClearFollowedObject()
		{
			using func_t = decltype(&BSSoundHandle::ClearFollowedObject);
			static REL::Relocation<func_t> func{ REL::RelocationID(208569, 2267067) };  // VR: tested
			return func(this);
		}

		bool FadeInPlay(std::uint16_t a_milliseconds)
		{
			using func_t = decltype(&BSSoundHandle::FadeInPlay);
			static REL::Relocation<func_t> func{ REL::RelocationID(353528, 2267075) };
			return func(this, a_milliseconds);
		}

		bool FadeOutAndRelease(std::uint16_t a_milliseconds)
		{
			using func_t = decltype(&BSSoundHandle::FadeOutAndRelease);
			static REL::Relocation<func_t> func{ REL::RelocationID(260328, 2267076) };
			return func(this, a_milliseconds);
		}

		bool FadeTo(std::uint16_t a_attenuation, std::uint16_t a_milliseconds)
		{
			using func_t = decltype(&BSSoundHandle::FadeTo);
			static REL::Relocation<func_t> func{ REL::RelocationID(446556, 2267074) };  // VR: tested
			return func(this, a_attenuation, a_milliseconds);
		}

		/**
		 * Fades the volume to a_volume (0 to 1) over a_fadeTime. With a hold time it then stays for that long and goes back to where
		 * it was over a_returnTime; with 0 it stays for good. Times are in milliseconds.
		 */
		bool FadeVolume(float a_volume, std::uint16_t a_fadeTime, std::uint16_t a_holdTime, std::uint16_t a_returnTime)
		{
			using func_t = decltype(&BSSoundHandle::FadeVolume);
			static REL::Relocation<func_t> func{ REL::RelocationID(1033816, 2267058) };  // VR: tested
			return func(this, a_volume, a_fadeTime, a_holdTime, a_returnTime);
		}

		[[nodiscard]] std::uint64_t GetDuration() const
		{
			using func_t = decltype(&BSSoundHandle::GetDuration);
			static REL::Relocation<func_t> func{ REL::RelocationID(1192939, 2267062) };  // VR: checked
			return func(this);
		}

		// Whether the sound is a LOOP_TYPE::kEnvFast or kEnvSlow.
		[[nodiscard]] bool IsEnvelopeLoop() const
		{
			using func_t = decltype(&BSSoundHandle::IsEnvelopeLoop);
			static REL::Relocation<func_t> func{ REL::RelocationID(529498, 2267051) };  // VR: verified
			return func(this);
		}

		[[nodiscard]] bool IsPaused() const
		{
			using func_t = decltype(&BSSoundHandle::IsPaused);
			static REL::Relocation<func_t> func{ REL::RelocationID(543387, 2267047) };  // VR: tested
			return func(this);
		}

		[[nodiscard]] bool IsPlaying() const
		{
			using func_t = decltype(&BSSoundHandle::IsPlaying);
			static REL::Relocation<func_t> func{ REL::RelocationID(1514207, 2267046) };  // VR: verified
			return func(this);
		}

		/**
		 * The sound's playback position as the audio manager keeps it; 0 for an empty handle.
		 */
		[[nodiscard]] std::uint32_t GetPlaybackPosition() const
		{
			using func_t = decltype(&BSSoundHandle::GetPlaybackPosition);
			static REL::Relocation<func_t> func{ REL::RelocationID(115053, 2267069) };  // VR: tested
			return func(this);
		}

		// Whether the engine still has the sound.
		[[nodiscard]] bool IsValid() const
		{
			using func_t = decltype(&BSSoundHandle::IsValid);
			static REL::Relocation<func_t> func{ REL::RelocationID(1154607, 2267048) };  // VR: verified
			return func(this);
		}

		// Pause, Play, Stop and the setters reach the sound on the audio thread, a moment later. Those that return a bool
		// return false for an empty handle only.
		bool Pause()
		{
			using func_t = decltype(&BSSoundHandle::Pause);
			static REL::Relocation<func_t> func{ REL::RelocationID(1168427, 2267044) };  // VR: verified
			return func(this);
		}

		bool Play()
		{
			using func_t = decltype(&BSSoundHandle::Play);
			static REL::Relocation<func_t> func{ REL::RelocationID(384073, 2267042) };  // VR: verified
			return func(this);
		}

		bool PlayAfter(std::uint64_t a_delay)
		{
			using func_t = decltype(&BSSoundHandle::PlayAfter);
			static REL::Relocation<func_t> func{ REL::RelocationID(557072, 2267043) };  // VR: tested
			return func(this, a_delay);
		}

		// Gives the sound back to the engine and empties the handle.
		bool Release(bool a_unk1 = true)
		{
			using func_t = decltype(&BSSoundHandle::Release);
			static REL::Relocation<func_t> func{ REL::RelocationID(1511135, 2267072) };  // VR: tested
			return func(this, a_unk1);
		}

		bool SetFrequency(float a_frequency)
		{
			using func_t = decltype(&BSSoundHandle::SetFrequency);
			static REL::Relocation<func_t> func{ REL::VariantID(940583, 2267059, 0x1B4AE90) };  // VR: verified
			return func(this, a_frequency);
		}

		bool SetFrequencyVariance(std::uint8_t a_variance)
		{
			using func_t = decltype(&BSSoundHandle::SetFrequencyVariance);
			static REL::Relocation<func_t> func{ REL::VariantID(1552262, 2267060, 0x1B4AEE0) };  // VR: tested
			return func(this, a_variance);
		}

		void SetObjectToFollow(const NiAVObject* a_object)
		{
			using func_t = decltype(&BSSoundHandle::SetObjectToFollow);
			static REL::Relocation<func_t> func{ REL::RelocationID(1179144, 2267066) };  // VR: verified
			return func(this, a_object);
		}

		void SetOutputModel(const BSISoundOutputModel* a_outputModel)
		{
			using func_t = decltype(&BSSoundHandle::SetOutputModel);
			static REL::Relocation<func_t> func{ REL::RelocationID(170407, 2267053) };  // VR: verified
			return func(this, a_outputModel);
		}

		bool SetPosition(const NiPoint3& a_position)
		{
			using func_t = decltype(&BSSoundHandle::SetPosition);
			static REL::Relocation<func_t> func{ REL::RelocationID(1538508, 2267064) };  // VR: verified
			return func(this, a_position);
		}

		bool SetStaticAttenuation(std::uint16_t a_attenuation)
		{
			using func_t = decltype(&BSSoundHandle::SetStaticAttenuation);
			static REL::Relocation<func_t> func{ REL::RelocationID(581557, 2267061) };  // VR: tested
			return func(this, a_attenuation);
		}

		bool SetVolume(float a_volume)
		{
			using func_t = decltype(&BSSoundHandle::SetVolume);
			static REL::Relocation<func_t> func{ REL::RelocationID(422259, 2267057) };  // VR: checked
			return func(this, a_volume);
		}

		bool Stop()
		{
			using func_t = decltype(&BSSoundHandle::Stop);
			static REL::Relocation<func_t> func{ REL::RelocationID(1340948, 2267045) };  // VR: verified
			return func(this);
		}

		/**
		 * Moves the playback to a_milliseconds from the sound's start. Nothing for an empty handle.
		 */
		void Seek(std::uint64_t a_milliseconds)
		{
			using func_t = decltype(&BSSoundHandle::Seek);
			static REL::Relocation<func_t> func{ REL::RelocationID(1524823, 2267068) };  // VR: checked
			return func(this, a_milliseconds);
		}

		/**
		 * Moves the sound to another category, whose volume it follows then. Nothing for an empty handle.
		 */
		void SetSoundCategory(BSISoundCategory* a_category, std::uint16_t a_unk2)
		{
			using func_t = decltype(&BSSoundHandle::SetSoundCategory);
			static REL::Relocation<func_t> func{ REL::RelocationID(1140884, 2267052) };  // VR: checked
			return func(this, a_category, a_unk2);
		}

		/**
		 * What SetCompletionCallback calls, with its context.
		 */
		using CompletionCallback_t = void (*)(void*, bool);

		/**
		 * The volume SetVolume or a fade gave the sound, 0 to 1; 0 for an empty handle or a sound that is gone.
		 */
		[[nodiscard]] float GetVolume() const
		{
			using func_t = decltype(&BSSoundHandle::GetVolume);
			static REL::Relocation<func_t> func{ REL::RelocationID(688691, 2267056) };  // VR: tested
			return func(this);
		}

		/**
		 * How the sound loops; kNone for an empty handle too.
		 */
		[[nodiscard]] LOOP_TYPE GetLoopType() const
		{
			using func_t = decltype(&BSSoundHandle::GetLoopType);
			static REL::Relocation<func_t> func{ REL::RelocationID(622751, 2267050) };  // VR: tested
			return func(this);
		}

		/**
		 * Whether the sound's file is open, so that GetDuration knows its length. Always true while the audio system runs disabled.
		 */
		[[nodiscard]] bool IsReady() const
		{
			using func_t = decltype(&BSSoundHandle::IsReady);
			static REL::Relocation<func_t> func{ REL::RelocationID(926805, 2267063) };  // VR: checked
			return func(this);
		}

		/**
		 * Sets the priority that decides which sounds play when there are too many: 255 is the highest.
		 */
		void SetPriority(std::uint8_t a_priority)
		{
			using func_t = decltype(&BSSoundHandle::SetPriority);
			static REL::Relocation<func_t> func{ REL::RelocationID(605963, 2267077) };  // VR: tested
			return func(this, a_priority);
		}

		/**
		 * Makes the sound come from the line between its position and a_end instead of a point, as a beam's hum does.
		 */
		bool SetBeamEnd(const NiPoint3& a_end)
		{
			using func_t = decltype(&BSSoundHandle::SetBeamEnd);
			static REL::Relocation<func_t> func{ REL::RelocationID(567778, 2267065) };  // VR: tested
			return func(this, a_end);
		}

		/**
		 * Keeps the sound where the listener is (true) instead of at its own position or object.
		 */
		void SetFollowsListener(bool a_follow)
		{
			using func_t = decltype(&BSSoundHandle::SetFollowsListener);
			static REL::Relocation<func_t> func{ REL::RelocationID(1431146, 2267070) };  // VR: tested
			return func(this, a_follow);
		}

		/**
		 * Runs the sound through an effect chain, a BGSAudioEffectChain's such as the voice filter of a power armor helmet;
		 * null for none.
		 */
		void SetEffectChain(const BSIAudioEffectChain* a_chain)
		{
			using func_t = decltype(&BSSoundHandle::SetEffectChain);
			static REL::Relocation<func_t> func{ REL::RelocationID(342806, 2267054) };  // VR: tested
			return func(this, a_chain);
		}

		/**
		 * Which of the audio platform's reverbs the sound is sent to; 0 is the one of the player's surroundings.
		 */
		void SetReverbIndex(std::uint8_t a_index)
		{
			using func_t = decltype(&BSSoundHandle::SetReverbIndex);
			static REL::Relocation<func_t> func{ REL::RelocationID(515611, 2267055) };  // VR: tested
			return func(this, a_index);
		}

		/**
		 * Calls a_callback(a_context, ...) once, on the audio thread, when the engine deletes the sound. Its bool is false when the
		 * sound is gone already; with no audio system it is called at once, on the caller's thread. A second callback is ignored.
		 */
		void SetCompletionCallback(CompletionCallback_t a_callback, void* a_context)
		{
			using func_t = decltype(&BSSoundHandle::SetCompletionCallback);
			static REL::Relocation<func_t> func{ REL::RelocationID(21409, 2267071) };  // VR: tested
			return func(this, a_callback, a_context);
		}

		// members
		std::uint32_t soundID{ static_cast<std::uint32_t>(-1) };  // 0 - -1 for none
		bool          assumeSuccess{ false };                     // 4
		std::int8_t   state{ 0 };                                 // 5 - ASSUMED_STATE
	};
	static_assert(sizeof(BSSoundHandle) == 0x8);

	/**
	 * Changes a sound category together with the sounds that play in it, which BSISoundCategory's own setters leave as they are.
	 */
	class BSSoundCategoryHandle
	{
	public:
		/**
		 * Sets the category's playback speed, 1 the plain one.
		 */
		void SetFrequency(float a_frequency)
		{
			using func_t = decltype(&BSSoundCategoryHandle::SetFrequency);
			static REL::Relocation<func_t> func{ REL::RelocationID(1437963, 2267421) };  // VR: tested
			return func(this, a_frequency);
		}

		/**
		 * Sets the category's volume, 0 to 1.
		 */
		void SetVolume(float a_volume)
		{
			using func_t = decltype(&BSSoundCategoryHandle::SetVolume);
			static REL::Relocation<func_t> func{ REL::VariantID(826593, 2267420, 0x1B70CA0) };  // VR: tested
			return func(this, a_volume);
		}

		/**
		 * Turns the category down by a_attenuation, in hundredths of a decibel, over a_milliseconds; 0 ends it.
		 * Without a_exclusive the categories under it follow; the two kinds are kept apart, so end one with the same value.
		 */
		void FadeTo(bool a_exclusive, std::uint16_t a_attenuation, std::uint16_t a_milliseconds)
		{
			using func_t = decltype(&BSSoundCategoryHandle::FadeTo);
			static REL::Relocation<func_t> func{ REL::RelocationID(919698, 2267419) };  // VR: tested
			return func(this, a_exclusive, a_attenuation, a_milliseconds);
		}

		/**
		 * Fades the category's sounds out and pauses them until Unpause.
		 * Without a_exclusive the categories under it follow; the two kinds are kept apart, so end one with the same value.
		 */
		void Pause(bool a_exclusive, std::uint16_t a_milliseconds)
		{
			using func_t = decltype(&BSSoundCategoryHandle::Pause);
			static REL::Relocation<func_t> func{ REL::RelocationID(1292780, 2267415) };  // VR: tested
			return func(this, a_exclusive, a_milliseconds);
		}

		/**
		 * Ends a Pause of the same a_exclusive and fades the sounds in.
		 */
		void Unpause(bool a_exclusive, std::uint16_t a_milliseconds)
		{
			using func_t = decltype(&BSSoundCategoryHandle::Unpause);
			static REL::Relocation<func_t> func{ REL::RelocationID(1199701, 2267416) };  // VR: tested
			return func(this, a_exclusive, a_milliseconds);
		}

		/**
		 * Fades the category's sounds to silence until Unmute; they go on playing unheard.
		 * Without a_exclusive the categories under it follow; the two kinds are kept apart, so end one with the same value.
		 */
		void Mute(bool a_exclusive, std::uint16_t a_milliseconds)
		{
			using func_t = decltype(&BSSoundCategoryHandle::Mute);
			static REL::Relocation<func_t> func{ REL::RelocationID(1106268, 2267417) };  // VR: tested
			return func(this, a_exclusive, a_milliseconds);
		}

		/**
		 * Ends a Mute of the same a_exclusive.
		 */
		void Unmute(bool a_exclusive, std::uint16_t a_milliseconds)
		{
			using func_t = decltype(&BSSoundCategoryHandle::Unmute);
			static REL::Relocation<func_t> func{ REL::RelocationID(1012886, 2267418) };  // VR: tested
			return func(this, a_exclusive, a_milliseconds);
		}

		// members
		BSISoundCategory* category{ nullptr };  // 0
	};
	static_assert(sizeof(BSSoundCategoryHandle) == 0x8);

	/**
	 * Plays an addon node's sound in a loop, at its 3D.
	 */
	inline void PlayAddonLoopingSound(BSSoundHandle& a_handle, BGSSoundDescriptorForm& a_sound, float a_volume, NiAVObject& a_object)
	{
		using func_t = decltype(&PlayAddonLoopingSound);
		static REL::Relocation<func_t> func{ REL::RelocationID(160635, 2197230) };  // VR: checked
		return func(a_handle, a_sound, a_volume, a_object);
	}
}
