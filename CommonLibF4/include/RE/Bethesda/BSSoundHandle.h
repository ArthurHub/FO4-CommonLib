#pragma once

namespace RE
{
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

		// a_volume is 0 to 1, and is set at once when the rest is 0. What each of those three does is not known.
		bool FadeVolume(float a_volume, std::uint16_t a_unk1, std::uint16_t a_unk2, std::uint16_t a_unk3)
		{
			using func_t = decltype(&BSSoundHandle::FadeVolume);
			static REL::Relocation<func_t> func{ REL::RelocationID(1033816, 2267058) };  // VR: tested
			return func(this, a_volume, a_unk1, a_unk2, a_unk3);
		}

		[[nodiscard]] std::uint64_t GetDuration() const
		{
			using func_t = decltype(&BSSoundHandle::GetDuration);
			static REL::Relocation<func_t> func{ REL::RelocationID(1192939, 2267062) };  // VR: tested
			return func(this);
		}

		// Whether the sound is a LOOP_TYPE::kEnvFast or kEnvSlow.
		[[nodiscard]] bool IsEnvelopeLoop() const
		{
			using func_t = decltype(&BSSoundHandle::IsEnvelopeLoop);
			static REL::Relocation<func_t> func{ REL::RelocationID(529498, 2267051) };  // VR: tested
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
			static REL::Relocation<func_t> func{ REL::RelocationID(1514207, 2267046) };  // VR: tested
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
			static REL::Relocation<func_t> func{ REL::RelocationID(1154607, 2267048) };  // VR: tested
			return func(this);
		}

		// Pause, Play, Stop and the setters reach the sound on the audio thread, a moment later. Those that return a bool
		// return false for an empty handle only.
		bool Pause()
		{
			using func_t = decltype(&BSSoundHandle::Pause);
			static REL::Relocation<func_t> func{ REL::RelocationID(1168427, 2267044) };  // VR: tested
			return func(this);
		}

		bool Play()
		{
			using func_t = decltype(&BSSoundHandle::Play);
			static REL::Relocation<func_t> func{ REL::RelocationID(384073, 2267042) };  // VR: tested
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
			static REL::Relocation<func_t> func{ REL::VariantID(940583, 2267059, 0x1B4AE90) };  // VR: tested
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
			static REL::Relocation<func_t> func{ REL::RelocationID(1179144, 2267066) };  // VR: tested
			return func(this, a_object);
		}

		void SetOutputModel(const BSISoundOutputModel* a_outputModel)
		{
			using func_t = decltype(&BSSoundHandle::SetOutputModel);
			static REL::Relocation<func_t> func{ REL::RelocationID(170407, 2267053) };  // VR: tested
			return func(this, a_outputModel);
		}

		bool SetPosition(const NiPoint3& a_position)
		{
			using func_t = decltype(&BSSoundHandle::SetPosition);
			static REL::Relocation<func_t> func{ REL::RelocationID(1538508, 2267064) };  // VR: tested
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
			static REL::Relocation<func_t> func{ REL::RelocationID(422259, 2267057) };  // VR: tested
			return func(this, a_volume);
		}

		bool Stop()
		{
			using func_t = decltype(&BSSoundHandle::Stop);
			static REL::Relocation<func_t> func{ REL::RelocationID(1340948, 2267045) };  // VR: tested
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
			static REL::Relocation<func_t> func{ REL::RelocationID(1437963, 2267421) };  // VR: checked
			return func(this, a_frequency);
		}

		/**
		 * Sets the category's volume, 0 to 1.
		 */
		void SetVolume(float a_volume)
		{
			using func_t = decltype(&BSSoundCategoryHandle::SetVolume);
			static REL::Relocation<func_t> func{ REL::VariantID(826593, 2267420, 0x1B70CA0) };  // VR: checked
			return func(this, a_volume);
		}

		// members
		BSISoundCategory* category{ nullptr };  // 0
	};
	static_assert(sizeof(BSSoundCategoryHandle) == 0x8);
}
