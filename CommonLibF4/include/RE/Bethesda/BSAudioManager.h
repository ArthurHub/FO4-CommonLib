#pragma once

#include "RE/Bethesda/BSAudioUtil.h"
#include "RE/Bethesda/BSFixedString.h"
#include "RE/Bethesda/BSSoundHandle.h"
#include "RE/Bethesda/BSTArray.h"
#include "RE/Bethesda/BSTEvent.h"
#include "RE/Bethesda/BSTHashMap.h"
#include "RE/Bethesda/BSTList.h"
#include "RE/Bethesda/FormComponents.h"
#include "RE/NetImmerse/NiAVObject.h"
#include "RE/NetImmerse/NiPoint.h"
#include "RE/NetImmerse/NiSmartPointer.h"

namespace RE
{
	namespace BSExternalAudioIO
	{
		class ExternalIOInterface;
	}

	class BSAudio;
	class BSAudioManagerThread;
	class BSGameSound;
	class BSMultisound;
	class BSSoundInfo;
	class SoundMessageList;
	class SoundMessageStack;

	class BSAudioCallbacks
	{
	public:
		using IDCallback_t = bool (*)(std::uint32_t, const BSISoundDescriptor**);
		using NameCallback_t = bool (*)(const char*, const BSISoundDescriptor**);
		using PostProcessCallback = void (*)();

		// members
		IDCallback_t        idCallback;           // 00
		NameCallback_t      nameCallback;         // 08
		PostProcessCallback postProcessCallback;  // 10
	};
	static_assert(sizeof(BSAudioCallbacks) == 0x18);

	class BSAudioInit
	{
	public:
		// members
		BSAudioCallbacks                              audioCallbacks;         // 00
		BSFixedString                                 systemName;             // 18
		BSFixedString                                 missingAssetSoundFile;  // 20
		const BSExternalAudioIO::ExternalIOInterface* extIOInterface;         // 28
		std::uint32_t                                 initialCacheSize;       // 30
		std::uint32_t                                 maxAudioCacheSize;      // 34
		std::uint32_t                                 maxSizeForCachedSound;  // 38
		std::uint32_t                                 audioHWThread;          // 3C
		std::uint32_t                                 streamingThreshold;     // 40
		float                                         defaultMasterVolume;    // 44
		bool                                          runDisabled;            // 48
		bool                                          enableAudioCache;       // 49
		bool                                          enableAsyncLoads;       // 4A
	};
	static_assert(sizeof(BSAudioInit) == 0x50);

	class BSAudioManager
	{
	public:
		struct SyncedPlaybackManager
		{
		public:
			// members
			BSTArray<BSTSmallArray<std::uint32_t, 2>*> syncFamilies;  // 00
		};
		static_assert(sizeof(SyncedPlaybackManager) == 0x18);

		enum class State : std::uint32_t
		{
			kManagerInitialized = 1 << 0,
			kPlatformInitialized = 1 << 1,
			kPlatformInitFailed = 1 << 2,
			kCacheEnabled = 1 << 3,
			kShuttingDown = 1 << 4,
			kRunDisabled = 1 << 5
		};

		[[nodiscard]] static BSAudioManager* GetSingleton()
		{
			static REL::Relocation<BSAudioManager**> singleton{ REL::RelocationID(1321158, 2703058) };
			return *singleton;
		}

		// The platform the manager plays through: a BSXAudio2Audio, or one that plays nothing when that failed to start.
		[[nodiscard]] static BSAudio* GetPlatformSingleton()
		{
			using func_t = decltype(&BSAudioManager::GetPlatformSingleton);
			static REL::Relocation<func_t> func{ REL::RelocationID(1117951, 2267094) };  // VR: tested
			return func();
		}

		[[nodiscard]] float GetListenerDistance(const NiPoint3& a_position)
		{
			using func_t = decltype(&BSAudioManager::GetListenerDistance);
			static REL::Relocation<func_t> func{ REL::RelocationID(1442297, 2267159) };  // VR: tested
			return func(this, a_position);
		}

		/**
		 * The square of a point's distance from the listener (BSAudio::GetListenerPosition of the audio singleton).
		 */
		[[nodiscard]] float GetListenerDistanceSq(const NiPoint3& a_position)
		{
			using func_t = decltype(&BSAudioManager::GetListenerDistanceSq);
			static REL::Relocation<func_t> func{ REL::RelocationID(910376, 2267160) };  // VR: tested
			return func(this, a_position);
		}

		// Gives a handle of a new sound, which Play starts. False, with an empty handle, when the descriptor has nothing to play.
		bool GetSoundHandle(BSSoundHandle& a_handle, const BSISoundDescriptor* a_descriptor, float a_distance, std::uint32_t a_usageFlags, BSISoundDescriptor::ExtraResolutionData* a_data = nullptr)
		{
			using func_t = decltype(&BSAudioManager::GetSoundHandle);
			static REL::Relocation<func_t> func{ REL::RelocationID(1419045, 2267105) };  // VR: tested
			return func(this, a_handle, a_descriptor, a_distance, a_usageFlags, a_data);
		}

		void GetSoundHandleByFile(BSSoundHandle& a_handle, const BSResource::ID& a_file, std::uint32_t a_usageFlags, std::uint8_t a_priority)
		{
			using func_t = decltype(&BSAudioManager::GetSoundHandleByFile);
			static REL::Relocation<func_t> func{ REL::RelocationID(37039, 2267103) };  // VR: tested
			return func(this, a_handle, a_file, a_usageFlags, a_priority);
		}

		void GetSoundHandleByName(BSSoundHandle& a_handle, const char* a_soundName, float a_distance, std::uint32_t a_usageFlags, BSISoundDescriptor::ExtraResolutionData* a_data)
		{
			using func_t = decltype(&BSAudioManager::GetSoundHandleByName);
			static REL::Relocation<func_t> func{ REL::RelocationID(196484, 2267104) };
			return func(this, a_handle, a_soundName, a_distance, a_usageFlags, a_data);
		}

		/**
		 * Queues a message for the audio thread that plays the sound a_soundID (BSSoundHandle::soundID); nothing while
		 * the manager isn't initialized. BSSoundHandle::Play sends it.
		 */
		void Play(std::uint32_t a_soundID)
		{
			using func_t = decltype(&BSAudioManager::Play);
			static REL::Relocation<func_t> func{ REL::RelocationID(590936, 2267115) };  // VR: tested
			return func(this, a_soundID);
		}

		/**
		 * Queues a message that stops the sound a_soundID, as Play does.
		 */
		void Stop(std::uint32_t a_soundID)
		{
			using func_t = decltype(&BSAudioManager::Stop);
			static REL::Relocation<func_t> func{ REL::RelocationID(1520436, 2267119) };  // VR: tested
			return func(this, a_soundID);
		}

		/**
		 * Queues a message that resumes the paused sound a_soundID, as Play does.
		 */
		void UnPause(std::uint32_t a_soundID)
		{
			using func_t = decltype(&BSAudioManager::UnPause);
			static REL::Relocation<func_t> func{ REL::VariantID(1001784, 2267118, 0x1B4DBE0) };  // VR: tested
			return func(this, a_soundID);
		}

		/**
		 * Queues a message that fades the sound a_soundID to a_attenuation over a_milliseconds. BSSoundHandle::FadeTo
		 * sends it with a_unk4 0.
		 */
		void FadeTo(std::uint32_t a_soundID, std::uint16_t a_attenuation, std::uint16_t a_milliseconds, std::uint32_t a_unk4)
		{
			using func_t = decltype(&BSAudioManager::FadeTo);
			static REL::Relocation<func_t> func{ REL::RelocationID(455914, 2267120) };  // VR: tested
			return func(this, a_soundID, a_attenuation, a_milliseconds, a_unk4);
		}

		/**
		 * Queues a message that plays the sound a_soundID once a_delay milliseconds (at most 10000) have passed, as Play
		 * does. BSSoundHandle::PlayAfter sends it.
		 */
		void PlayAfter(std::uint32_t a_soundID, std::uint64_t a_delay)
		{
			using func_t = decltype(&BSAudioManager::PlayAfter);
			static REL::Relocation<func_t> func{ REL::RelocationID(1108952, 2267116) };  // VR: tested
			return func(this, a_soundID, a_delay);
		}

		/**
		 * Queues a message that pauses the sound a_soundID, as Play does; UnPause resumes it.
		 */
		void Pause(std::uint32_t a_soundID)
		{
			using func_t = decltype(&BSAudioManager::Pause);
			static REL::Relocation<func_t> func{ REL::RelocationID(483658, 2267117) };  // VR: tested
			return func(this, a_soundID);
		}

		/**
		 * Queues the messages that fade the sound a_soundID in: a message of type 6, Play's, then FadeTo to attenuation 0
		 * over a_milliseconds. BSSoundHandle::FadeInPlay sends them.
		 */
		void FadeInPlay(std::uint32_t a_soundID, std::uint16_t a_milliseconds)
		{
			using func_t = decltype(&BSAudioManager::FadeInPlay);
			static REL::Relocation<func_t> func{ REL::RelocationID(615316, 2267121) };  // VR: tested
			return func(this, a_soundID, a_milliseconds);
		}

		/**
		 * Queues a message that makes the sound a_soundID follow a_object (movingRefrMap holds it once the audio thread
		 * has run it). BSSoundHandle::SetObjectToFollow sends it.
		 */
		void SetObjectToFollow(std::uint32_t a_soundID, const NiAVObject* a_object)
		{
			using func_t = decltype(&BSAudioManager::SetObjectToFollow);
			static REL::Relocation<func_t> func{ REL::RelocationID(581772, 2267144) };  // VR: tested
			return func(this, a_soundID, a_object);
		}

		/**
		 * While a category change crossfades the sound's category (the sound's +0x90), writes its current attenuation
		 * to a_attenuation and returns true; false, a_attenuation untouched, otherwise. Reads no member of the manager.
		 */
		bool CategoryAttenOverride(BSGameSound& a_sound, std::uint16_t& a_attenuation)
		{
			using func_t = decltype(&BSAudioManager::CategoryAttenOverride);
			static REL::Relocation<func_t> func{ REL::RelocationID(293963, 2267126) };  // VR: tested
			return func(this, a_sound, a_attenuation);
		}

		/**
		* Registers a_sink with the audio system's master volume event source (a_register true) or unregisters it.
		* The source is a static of its own; the manager's members aren't read.
		*/
		void MasterVolumeChangedSinkRegistrar(bool a_register, BSTEventSink<BSAudioUtil::MasterVolumeChangedEvent>* a_sink)
		{
			using func_t = decltype(&BSAudioManager::MasterVolumeChangedSinkRegistrar);
			static REL::Relocation<func_t> func{ REL::RelocationID(724173, 2267163) };  // VR: tested
			return func(this, a_register, a_sink);
		}

		/**
		* Sets the master volume (clamped) and sends it as a MasterVolumeChangedEvent to the master volume source.
		*/
		void SetMasterVolume(float a_volume)
		{
			using func_t = decltype(&BSAudioManager::SetMasterVolume);
			static REL::Relocation<func_t> func{ REL::RelocationID(1255857, 2267162) };  // VR: tested
			return func(this, a_volume);
		}

		/**
		 * Stops every sound. The game passes false and 1000.
		 */
		void KillAll(bool a_unk1, std::uint64_t a_milliseconds)
		{
			using func_t = decltype(&BSAudioManager::KillAll);
			static REL::Relocation<func_t> func{ REL::RelocationID(580105, 2267108) };  // VR: tested
			return func(this, a_unk1, a_milliseconds);
		}

		/**
		 * Turns the cache of loaded sounds on or off (State::kCacheEnabled). Off also empties it.
		 */
		void SetCacheEnabled(bool a_enabled)
		{
			using func_t = decltype(&BSAudioManager::SetCacheEnabled);
			static REL::Relocation<func_t> func{ REL::VariantID(1069235, 2267165, 0x1B4FA50) };  // VR: tested
			return func(this, a_enabled);
		}

		/**
		 * Empties the cache of loaded sounds. 1.10.984 and later have this only as a part of SetCacheEnabled, which does it here.
		 */
		void ClearCache()
		{
			const bool enabled = stateFlags.any(State::kCacheEnabled);
			SetCacheEnabled(false);
			if (enabled) {
				SetCacheEnabled(true);
			}
		}

		/**
		 * Stops the audio thread until ResumeAudioThread, and waits for it to stop.
		 */
		void SuspendAudioThread()
		{
			using func_t = decltype(&BSAudioManager::SuspendAudioThread);
			static REL::Relocation<func_t> func{ REL::RelocationID(1366970, 2267100) };  // VR: tested
			return func(this);
		}

		/**
		 * Lets the audio thread run again.
		 */
		void ResumeAudioThread()
		{
			using func_t = decltype(&BSAudioManager::ResumeAudioThread);
			static REL::Relocation<func_t> func{ REL::RelocationID(1274072, 2267101) };  // VR: tested
			return func(this);
		}

		/**
		 * Whether the manager and its platform have been made. False early in the game's start.
		 */
		[[nodiscard]] static bool QInitialized()
		{
			using func_t = decltype(&BSAudioManager::QInitialized);
			static REL::Relocation<func_t> func{ REL::VariantID(1556964, 2267095, 0x1B4C410) };  // VR: checked
			return func();
		}

		/**
		 * Gives a handle of a new sound that plays a_leader's file in step with it, as a radio does for each further receiver.
		 * Place it with the handle's setters; it starts and stops with the leader.
		 */
		void GetSyncedPlaybackSoundHandle(BSSoundHandle& a_handle, const BSSoundHandle& a_leader, std::uint32_t a_usageFlags)
		{
			using func_t = decltype(&BSAudioManager::GetSyncedPlaybackSoundHandle);
			static REL::Relocation<func_t> func{ REL::RelocationID(420817, 2267107) };  // VR: checked
			return func(this, a_handle, a_leader, a_usageFlags);
		}

		/**
		 * Loads the file a sound descriptor would play, by its editor ID, into the cache. Nothing while the cache is off (SetCacheEnabled) or
		 * the I/O streamer on (BSSystemFileStreamer::Streamer::Enable): the game itself runs with both so.
		 */
		void Precache(const char* a_soundName, float a_distance, std::uint32_t a_usageFlags)
		{
			using func_t = decltype(&BSAudioManager::Precache);
			static REL::Relocation<func_t> func{ REL::RelocationID(616909, 2267168) };  // VR: checked
			return func(this, a_soundName, a_distance, a_usageFlags);
		}

		/**
		 * Precache for a descriptor. One with several files caches the one it picks now. Nothing in the game's own state, as Precache.
		 */
		void PrecacheDescriptor(const BSISoundDescriptor& a_descriptor, float a_distance, std::uint32_t a_usageFlags, BSISoundDescriptor::ExtraResolutionData* a_data = nullptr)
		{
			using func_t = decltype(&BSAudioManager::PrecacheDescriptor);
			static REL::Relocation<func_t> func{ REL::RelocationID(696686, 2267169) };  // VR: checked
			return func(this, a_descriptor, a_distance, a_usageFlags, a_data);
		}

		/**
		 * Fades out and ends every sound that follows a_object (SetObjectToFollow) over a_seconds. The game passes flags 0. Takes effect on the audio thread.
		 */
		void StopMovingSounds(const NiAVObject* a_object, float a_seconds, std::uint32_t a_usageFlags)
		{
			using func_t = decltype(&BSAudioManager::StopMovingSounds);
			static REL::Relocation<func_t> func{ REL::RelocationID(139764, 2267154) };  // VR: checked
			return func(this, a_object, a_seconds, a_usageFlags);
		}

		/**
		 * Makes the sounds that follow a_old follow a_new, for an object whose 3D is replaced. Takes effect on the audio thread.
		 */
		void FollowedObjectSwap(const NiAVObject* a_old, const NiAVObject* a_new)
		{
			using func_t = decltype(&BSAudioManager::FollowedObjectSwap);
			static REL::Relocation<func_t> func{ REL::RelocationID(35557, 2267146) };  // VR: checked
			return func(this, a_old, a_new);
		}

		/**
		 * Sounds that follow a_object are heard at a_position instead, in the world, until ClearLocationOverride. The player's
		 * sounds use it, and the game sets it again each frame. Takes effect on the audio thread.
		 */
		void SetLocationOverride(const NiAVObject* a_object, const NiPoint3A& a_position)
		{
			using func_t = decltype(&BSAudioManager::SetLocationOverride);
			static REL::Relocation<func_t> func{ REL::RelocationID(1482307, 2267113) };  // VR: checked
			return func(this, a_object, a_position);
		}

		/**
		 * Ends SetLocationOverride for a_object. Takes effect on the audio thread.
		 */
		void ClearLocationOverride(const NiAVObject* a_object)
		{
			using func_t = decltype(&BSAudioManager::ClearLocationOverride);
			static REL::Relocation<func_t> func{ REL::RelocationID(72501, 2267114) };  // VR: checked
			return func(this, a_object);
		}

		/**
		 * Sounds that follow a_object play through a_model instead of their own output model. A second call for the same object
		 * replaces the model. Takes the map's lock.
		 */
		void RegisterObjectOutputOverride(const NiAVObject* a_object, const BSISoundOutputModel* a_model)
		{
			using func_t = decltype(&BSAudioManager::RegisterObjectOutputOverride);
			static REL::Relocation<func_t> func{ REL::RelocationID(645941, 2267109) };  // VR: checked
			return func(this, a_object, a_model);
		}

		/**
		 * Ends RegisterObjectOutputOverride for a_object. Call it before the object goes: the map holds its address.
		 */
		void UnRegisterObjectOutputOverride(const NiAVObject* a_object)
		{
			using func_t = decltype(&BSAudioManager::UnRegisterObjectOutputOverride);
			static REL::Relocation<func_t> func{ REL::RelocationID(898014, 2267110) };  // VR: checked
			return func(this, a_object);
		}

		/**
		 * Plays every sound of an output model at a_frequency (1 the plain speed) instead of its category's. V.A.T.S. slows the
		 * player's own sounds with it. Takes effect on the audio thread.
		 */
		void SetOPMFrequencyOverride(const BSISoundOutputModel* a_model, float a_frequency)
		{
			using func_t = decltype(&BSAudioManager::SetOPMFrequencyOverride);
			static REL::Relocation<func_t> func{ REL::RelocationID(445168, 2267111) };  // VR: checked
			return func(this, a_model, a_frequency);
		}

		/**
		 * Reads what SetOPMFrequencyOverride set; false, a_frequency untouched, for a model without one. For the audio thread, whose
		 * map it reads without a lock.
		 */
		[[nodiscard]] bool GetOPMFrequencyOverride(const BSISoundOutputModel* a_model, float& a_frequency)
		{
			using func_t = decltype(&BSAudioManager::GetOPMFrequencyOverride);
			static REL::Relocation<func_t> func{ REL::RelocationID(165846, 2267112) };  // VR: checked
			return func(this, a_model, a_frequency);
		}

		/**
		 * The direction the listener faces.
		 */
		[[nodiscard]] const NiPoint3& GetListenerFront()
		{
			using func_t = decltype(&BSAudioManager::GetListenerFront);
			static REL::Relocation<func_t> func{ REL::RelocationID(1269604, 2267158) };  // VR: checked
			return func(this);
		}

		// members
		std::int32_t                                              messageListIndex;            // 000
		std::int32_t                                              messageProcessingListIndex;  // 004
		SoundMessageList*                                         messages[2];                 // 008
		SoundMessageStack*                                        freeMessages;                // 018
		SoundMessageStack*                                        garbageMessages;             // 020
		BSTHashMap<std::uint32_t, BSGameSound*>                   soundMap;                    // 028
		BSTHashMap<std::uint32_t, BSSoundInfo*>                   soundStateMap;               // 058
		BSTHashMap<std::uint32_t, NiPointer<NiAVObject>>          movingRefrMap;               // 088
		BSTHashMap<const NiAVObject*, const BSISoundOutputModel*> outputOverrideMap;           // 0B8
		BSTHashMap<const BSISoundOutputModel*, float>             opmFrequencyOverrideMap;     // 0E8
		BSTHashMap<std::uint32_t, BSMultisound*>                  multisoundMap;               // 118
		BSTHashMap<const NiAVObject*, NiPoint3>                   locationOverrideMap;         // 148
		SyncedPlaybackManager                                     syncManager;                 // 178
		void*                                                     cachedSoundList;             // 190 - BSTList<BSGameSound*>
		std::uint32_t                                             currentCacheSize;            // 198
		std::uint32_t                                             audioThreadID;               // 19C
		BSAudioManagerThread*                                     updateThread;                // 1A0
		std::uint32_t                                             audioThreadSleepTime;        // 1A8
		std::uint32_t                                             audioHWThread;               // 1AC
		BSAudioInit                                               initSettings;                // 1B0
		std::uint32_t                                             audioCacheSize;              // 200
		std::uint32_t                                             maxAudioCacheSize;           // 204
		std::uint32_t                                             maxSizeForCachedSound;       // 208
		REX::EnumSet<State, std::uint32_t>                        stateFlags;                  // 20C
		float                                                     masterVolume;                // 210
		std::uint8_t                                              asyncPriorityThreshold;      // 214
		float                                                     invSpeedInUnitsPerMS;        // 218
		BSAudioCallbacks                                          audioCallbacks;              // 220
	};
	static_assert(sizeof(BSAudioManager) == 0x238);
}
