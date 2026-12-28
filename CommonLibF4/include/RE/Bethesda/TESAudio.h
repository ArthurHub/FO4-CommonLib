#pragma once

#include "RE/Bethesda/BSAudioManager.h"
#include "RE/Bethesda/BSSoundHandle.h"
#include "RE/Bethesda/BSTArray.h"
#include "RE/Bethesda/BSTEvent.h"
#include "RE/Bethesda/BSTSingleton.h"
#include "RE/Bethesda/BSTSmartPointer.h"
#include "RE/Bethesda/TESForms.h"

namespace RE
{
	class BGSSoundDescriptorForm;

	class BGSAcousticSpace;
	class BGSReverbParameters;
	class BGSScene;
	class BGSSoundCategorySnapshot;
	class BGSSoundKeywordMapping;
	class TESTopic;

	class NiAVObject;
	class TESObjectREFR;
	class TESSound;

	struct TESLoadGameEvent;

	class BGSAudio
	{
	public:
		// The sound descriptor with this editor ID, or the descriptor of the TESSound with it. Null for any other name.
		[[nodiscard]] static BGSSoundDescriptorForm* GetSoundDescriptor(const char* a_editorID)
		{
			using func_t = decltype(&BGSAudio::GetSoundDescriptor);
			static REL::Relocation<func_t> func{ REL::RelocationID(1305215, 2214758) };  // VR: tested
			return func(a_editorID);
		}

		// Null until the game's data is loaded, as GetPlayerVoiceSoundCategory is.
		[[nodiscard]] static const BGSSoundOutput* GetUIOutputModel()
		{
			using func_t = decltype(&BGSAudio::GetUIOutputModel);
			static REL::Relocation<func_t> func{ REL::RelocationID(1381590, 2214800) };  // VR: tested
			return func();
		}

		[[nodiscard]] static BGSSoundCategory* GetPlayerVoiceSoundCategory()
		{
			using func_t = decltype(&BGSAudio::GetPlayerVoiceSoundCategory);
			static REL::Relocation<func_t> func{ REL::RelocationID(811707, 2214775) };  // VR: checked
			return func();
		}

		/**
		 * The sound category of PipboyRadio, from the default objects; null until the game's data is loaded.
		 */
		[[nodiscard]] static BGSSoundCategory* GetPipboyRadioSoundCategory()
		{
			using func_t = decltype(&BGSAudio::GetPipboyRadioSoundCategory);
			static REL::Relocation<func_t> func{ REL::RelocationID(638988, 2214773) };  // VR: tested
			return func();
		}

		/**
		 * The sound category of WorldRadio, from the default objects; null until the game's data is loaded.
		 */
		[[nodiscard]] static BGSSoundCategory* GetWorldRadioSoundCategory()
		{
			using func_t = decltype(&BGSAudio::GetWorldRadioSoundCategory);
			static REL::Relocation<func_t> func{ REL::RelocationID(1516545, 2214774) };  // VR: tested
			return func();
		}

		/**
		 * The sound category of DialogVoice, from the default objects; null until the game's data is loaded.
		 */
		[[nodiscard]] static BGSSoundCategory* GetDialogVoiceSoundCategory()
		{
			using func_t = decltype(&BGSAudio::GetDialogVoiceSoundCategory);
			static REL::Relocation<func_t> func{ REL::RelocationID(106860, 2214776) };  // VR: tested
			return func();
		}

		/**
		 * The sound category of NonDialogVoice, from the default objects; null until the game's data is loaded.
		 */
		[[nodiscard]] static BGSSoundCategory* GetNonDialogVoiceSoundCategory()
		{
			using func_t = decltype(&BGSAudio::GetNonDialogVoiceSoundCategory);
			static REL::Relocation<func_t> func{ REL::RelocationID(1422801, 2214777) };  // VR: tested
			return func();
		}

		/**
		 * The sound category of FadeFXDuringDialogue, from the default objects; null until the game's data is loaded.
		 */
		[[nodiscard]] static BGSSoundCategory* GetFadeFXDuringDialogueSoundCategory()
		{
			using func_t = decltype(&BGSAudio::GetFadeFXDuringDialogueSoundCategory);
			static REL::Relocation<func_t> func{ REL::RelocationID(1157085, 2214778) };  // VR: tested
			return func();
		}

		/**
		 * The sound category of Master, from the default objects; null until the game's data is loaded.
		 */
		[[nodiscard]] static BGSSoundCategory* GetMasterSoundCategory()
		{
			using func_t = decltype(&BGSAudio::GetMasterSoundCategory);
			static REL::Relocation<func_t> func{ REL::RelocationID(891095, 2214779) };  // VR: tested
			return func();
		}

		/**
		 * The sound category of Holotape, from the default objects; null until the game's data is loaded.
		 */
		[[nodiscard]] static BGSSoundCategory* GetHolotapeSoundCategory()
		{
			using func_t = decltype(&BGSAudio::GetHolotapeSoundCategory);
			static REL::Relocation<func_t> func{ REL::RelocationID(625215, 2214780) };  // VR: tested
			return func();
		}

		/**
		 * The sound category of PauseDuringLoadingMenu, from the default objects; null until the game's data is loaded.
		 */
		[[nodiscard]] static BGSSoundCategory* GetPauseDuringLoadingMenuCategory()
		{
			using func_t = decltype(&BGSAudio::GetPauseDuringLoadingMenuCategory);
			static REL::Relocation<func_t> func{ REL::RelocationID(1502933, 2214781) };  // VR: tested
			return func();
		}

		/**
		 * The sound category of Music, from the default objects; null until the game's data is loaded.
		 */
		[[nodiscard]] static BGSSoundCategory* GetMusicCategory()
		{
			using func_t = decltype(&BGSAudio::GetMusicCategory);
			static REL::Relocation<func_t> func{ REL::RelocationID(1236688, 2214782) };  // VR: tested
			return func();
		}

		/**
		 * The sound category of MainMenu, from the default objects; null until the game's data is loaded.
		 */
		[[nodiscard]] static BGSSoundCategory* GetMainMenuSoundCategory()
		{
			using func_t = decltype(&BGSAudio::GetMainMenuSoundCategory);
			static REL::Relocation<func_t> func{ REL::RelocationID(970412, 2214783) };  // VR: tested
			return func();
		}

		/**
		 * The sound category of Weather, from the default objects; null until the game's data is loaded.
		 */
		[[nodiscard]] static BGSSoundCategory* GetWeatherSoundCategory()
		{
			using func_t = decltype(&BGSAudio::GetWeatherSoundCategory);
			static REL::Relocation<func_t> func{ REL::RelocationID(265845, 2214784) };  // VR: tested
			return func();
		}

		// Plays a sound once. It follows a_objectToFollow, or stays at a_position when that is null; with neither, it is nowhere.
		static void PlaySoundDescriptor(BGSSoundDescriptorForm* a_descriptor, std::uint32_t a_usageFlags, const NiPoint3* a_position, NiAVObject* a_objectToFollow)
		{
			using func_t = decltype(&BGSAudio::PlaySoundDescriptor);
			static REL::Relocation<func_t> func{ REL::RelocationID(1239759, 2214755) };  // VR: tested
			return func(a_descriptor, a_usageFlags, a_position, a_objectToFollow);
		}

		/**
		 * PlaySoundDescriptor with the caller's handle, to stop the sound with later. Only VR has it as a function of its own,
		 * so it is made of the same calls here.
		 */
		static bool PlaySoundDescriptorWithHandle(BSSoundHandle& a_handle, BGSSoundDescriptorForm* a_descriptor, std::uint32_t a_usageFlags, const NiPoint3* a_position, NiAVObject* a_objectToFollow)
		{
			auto* manager = BSAudioManager::GetSingleton();
			if (!a_descriptor || !manager) {
				return false;
			}
			const float distance = a_position ? manager->GetListenerDistance(*a_position) : 0.0f;
			if (!manager->GetSoundHandle(a_handle, a_descriptor, distance, a_usageFlags | 0x10)) {
				return false;
			}
			if (a_objectToFollow) {
				a_handle.SetObjectToFollow(a_objectToFollow);
			} else if (a_position) {
				a_handle.SetPosition(*a_position);
			}
			return a_handle.Play();
		}

		// Plays a sound once on a reference: it follows the reference's 3D.
		static void PlaySoundOnReference(BGSSoundDescriptorForm& a_descriptor, TESObjectREFR& a_ref)
		{
			using func_t = decltype(&BGSAudio::PlaySoundOnReference);
			static REL::Relocation<func_t> func{ REL::RelocationID(995815, 2198421) };  // VR: tested
			return func(a_descriptor, a_ref);
		}

		// Plays a sound once where a reference is, if it is heard from there. It doesn't follow the reference.
		static void PlaySoundAtReference(TESObjectREFR* a_ref, BGSSoundDescriptorForm* a_descriptor)
		{
			using func_t = decltype(&BGSAudio::PlaySoundAtReference);
			static REL::Relocation<func_t> func{ REL::VariantID(394098, 2201185, 0x3F8BB0) };  // VR: tested
			return func(a_ref, a_descriptor);
		}

		/**
		* The battle music default object.
		*/
		[[nodiscard]] static BGSMusicType* QBattleMusic()
		{
			using func_t = decltype(&BGSAudio::QBattleMusic);
			static REL::Relocation<func_t> func{ REL::RelocationID(172779, 2214787) };  // VR: tested
			return func();
		}

		/**
		* The death music default object.
		*/
		[[nodiscard]] static BGSMusicType* QDeathMusic()
		{
			using func_t = decltype(&BGSAudio::QDeathMusic);
			static REL::Relocation<func_t> func{ REL::RelocationID(1489111, 2214788) };  // VR: tested
			return func();
		}

		/**
		* The dungeon cleared music default object.
		*/
		[[nodiscard]] static BGSMusicType* QDungeonClearedMusic()
		{
			using func_t = decltype(&BGSAudio::QDungeonClearedMusic);
			static REL::Relocation<func_t> func{ REL::RelocationID(438275, 2214786) };  // VR: tested
			return func();
		}

		/**
		 * Plays an impact sound with the caller's handle: on a_objectToFollow, or at a_position when that is null. False, nothing
		 * played, when the listener is too far from a_position to hear it. a_highPriority gives it the highest priority.
		 */
		static bool PlayOneShot(BSSoundHandle& a_handle, BGSSoundDescriptorForm* a_descriptor, const NiPoint3& a_position, NiAVObject* a_objectToFollow, bool a_highPriority)
		{
			using func_t = decltype(&BGSAudio::PlayOneShot);
			static REL::Relocation<func_t> func{ REL::RelocationID(376497, 2228531) };  // VR: verified
			return func(a_handle, a_descriptor, a_position, a_objectToFollow, a_highPriority);
		}
	};

	// The sound a creature makes while it is awake, kept in its reference's ExtraCreatureAwakeSound.
	class BGSAwakeSoundData
	{
	public:
		enum class State : std::uint32_t
		{
			kPlaying = 0,
			kPaused = 1,
			kStopped = 2
		};

		// members
		BSSoundHandle sound;        // 00
		std::uint32_t soundFormID;  // 08
		float         volume;       // 0C
		State         state;        // 10
	};
	static_assert(sizeof(BGSAwakeSoundData) == 0x14);

	namespace TESAudio
	{
		enum class CategoryDuckingType : std::int32_t
		{
			kHolotapeProgram = 0,
			kHolotapeScene = 1,
			kDialogueMenu = 2,
			kSemiDialogue = 3,
			kDialogueCamera = 4,
			kInterestingNonDialogue = 5,
			kHighlightNearby = 6
		};

		// A sound marker that plays again every so often, by its TESSound's repeatData.
		class alignas(0x08) RepeaterData :
			public BSIntrusiveRefCounted  // 00
		{
		public:
			// members
			BSSoundHandle   currSound;  // 04
			const TESSound* soundBase;  // 10
			float           countdown;  // 18
		};
		static_assert(sizeof(RepeaterData) == 0x20);

		// The music types scripts added. Each is removed when a save loads.
		class __declspec(novtable) ScriptedMusicState :
			public BSTEventSink<TESLoadGameEvent>,      // 00
			public BSTSingletonSDM<ScriptedMusicState>  // 08
		{
		public:
			static constexpr auto RTTI{ RTTI::TESAudio__ScriptedMusicState };
			static constexpr auto VTABLE{ VTABLE::TESAudio__ScriptedMusicState };

			[[nodiscard]] static ScriptedMusicState* GetSingleton()
			{
				static REL::Relocation<ScriptedMusicState**> singleton{ REL::RelocationID(1216761, 2691985, 1216761, 4799278) };  // VR: tested
				return *singleton;
			}

			void Remove(BGSMusicType* a_music)
			{
				using func_t = decltype(&ScriptedMusicState::Remove);
				static REL::Relocation<func_t> func{ REL::VariantID(544747, 2226976, 0xCD63E0) };  // VR: tested
				return func(this, a_music);
			}

			// members
			BSTSmallArray<BGSMusicType*, 2> currentTypes;  // 10
		};
		static_assert(sizeof(ScriptedMusicState) == 0x30);

		// How a sound category's volume moves while a category snapshot fades in.
		struct SnapTransitionData
		{
		public:
			// members
			float transitionQuantum;  // 0 - per tick
			float desiredMult;        // 4
		};
		static_assert(sizeof(SnapTransitionData) == 0x8);

		struct SnapshotEntry
		{
		public:
			// members
			const BGSSoundCategorySnapshot* snapForm;        // 00
			float                           transitionSecs;  // 08
		};
		static_assert(sizeof(SnapshotEntry) == 0x10);

		/**
		 * Whether a sound at a_position, null for a_ref's own, can be heard: each axis within the descriptor's reach of the listener
		 * and a_ref's cell attached. Always true for the player and for a loop.
		 */
		[[nodiscard]] inline bool SoundDistanceTest(BGSSoundDescriptorForm& a_descriptor, TESObjectREFR& a_ref, const NiPoint3* a_position)
		{
			using func_t = decltype(&SoundDistanceTest);
			static REL::Relocation<func_t> func{ REL::RelocationID(770802, 2226934) };  // VR: tested
			return func(a_descriptor, a_ref, a_position);
		}

		/**
		 * Starts or ends one reason to turn the other categories down, as speech and a dialogue menu do. Reasons don't count: one
		 * remove ends it. The game adds and removes kHolotapeScene by itself twice a second.
		 */
		inline void AddRemoveCategoryDucking(CategoryDuckingType a_type, bool a_add)
		{
			using func_t = decltype(&AddRemoveCategoryDucking);
			static REL::Relocation<func_t> func{ REL::RelocationID(1455887, 2227000) };  // VR: verified
			return func(a_type, a_add);
		}

		/**
		 * Moves the categories to a snapshot's volumes over a_seconds, no less than a setting's time. The snapshot with the highest
		 * priority of those pushed is the one in effect.
		 */
		inline void PushCategorySnapshot(const BGSSoundCategorySnapshot* a_snapshot, float a_seconds)
		{
			using func_t = decltype(&PushCategorySnapshot);
			static REL::Relocation<func_t> func{ REL::RelocationID(1417110, 2226950) };  // VR: tested
			return func(a_snapshot, a_seconds);
		}

		/**
		 * Takes every push of a_snapshot back; the next one, or the data's default snapshot, fades in.
		 */
		inline void RemoveCategorySnapshot(const BGSSoundCategorySnapshot* a_snapshot)
		{
			using func_t = decltype(&RemoveCategorySnapshot);
			static REL::Relocation<func_t> func{ REL::RelocationID(526131, 2226951) };  // VR: tested
			return func(a_snapshot);
		}

		/**
		 * Uses a_reverb whatever the player's acoustic space is, until ClearReverbOverride; being under water does it. Nothing for
		 * null.
		 */
		inline void SetReverbOverride(BGSReverbParameters* a_reverb)
		{
			using func_t = decltype(&SetReverbOverride);
			static REL::Relocation<func_t> func{ REL::RelocationID(1206534, 2226944) };  // VR: tested
			return func(a_reverb);
		}

		/**
		 * Goes back to the reverb of the player's acoustic space.
		 */
		inline void ClearReverbOverride()
		{
			using func_t = decltype(&ClearReverbOverride);
			static REL::Relocation<func_t> func{ REL::RelocationID(408198, 2226945) };  // VR: tested
			return func();
		}

		/**
		 * The reverb class of the reverb in effect, which picks a gunshot's tail.
		 */
		[[nodiscard]] inline std::uint32_t QCurrentReverbClass()
		{
			using func_t = decltype(&QCurrentReverbClass);
			static REL::Relocation<func_t> func{ REL::RelocationID(487728, 2226946) };  // VR: tested
			return func();
		}

		/**
		 * Whether the acoustic space the player is in counts as outdoors.
		 */
		[[nodiscard]] inline bool QCurrentSpaceIsExterior()
		{
			using func_t = decltype(&QCurrentSpaceIsExterior);
			static REL::Relocation<func_t> func{ REL::RelocationID(874484, 2226941) };  // VR: checked
			return func();
		}

		/**
		 * Keeps the acoustic space as it is (true) while the player's collision is taken apart and put back. Not counted: false
		 * always unlocks.
		 */
		inline void LockAcousticSpace(bool a_lock)
		{
			using func_t = decltype(&LockAcousticSpace);
			static REL::Relocation<func_t> func{ REL::RelocationID(1008936, 2226937) };  // VR: checked
			return func(a_lock);
		}

		/**
		 * Plays a shot's sound and its reverb tail on a_object, fading out what the two handles held. In slow time under the
		 * mapping's threshold its V.A.T.S. sound plays, without a tail.
		 */
		inline void PlayWeaponFireSounds(BGSSoundKeywordMapping& a_mapping, NiAVObject& a_object, BSSoundHandle& a_attack, BSSoundHandle& a_tail)
		{
			using func_t = decltype(&PlayWeaponFireSounds);
			static REL::Relocation<func_t> func{ REL::RelocationID(1085537, 2226949) };  // VR: tested
			return func(a_mapping, a_object, a_attack, a_tail);
		}

		/**
		 * Moves a spoken line's sound to the voice category of its speaker (the player, someone in dialogue, anyone else) and
		 * starts the ducking that goes with it. The game calls it for each voice it plays.
		 */
		inline void CategorizeVoice(TESObjectREFR& a_speaker, BSSoundHandle& a_voice, BGSScene* a_scene, TESTopic* a_topic, const BGSSoundOutput* a_output)
		{
			using func_t = decltype(&CategorizeVoice);
			static REL::Relocation<func_t> func{ REL::RelocationID(1122067, 2226929) };  // VR: checked
			return func(a_speaker, a_voice, a_scene, a_topic, a_output);
		}

		/**
		 * Pauses or resumes the master category and what is under it, as losing the window's focus does. Counted: a pause needs its
		 * own unpause.
		 */
		inline void PauseUnpauseAllAudio(bool a_pause, std::uint32_t a_milliseconds)
		{
			using func_t = decltype(&PauseUnpauseAllAudio);
			static REL::Relocation<func_t> func{ REL::RelocationID(585985, 2226971) };  // VR: tested
			return func(a_pause, a_milliseconds);
		}

		/**
		 * Whether anything holds the radio's category paused.
		 */
		[[nodiscard]] inline bool QRadioCategoryPaused()
		{
			using func_t = decltype(&QRadioCategoryPaused);
			static REL::Relocation<func_t> func{ REL::RelocationID(1290526, 2226970) };  // VR: checked
			return func();
		}

		/**
		 * Sets the master category's speed, and the player's own sounds', to V.A.T.S.' slow time times a setting. The game calls it
		 * each frame; hook it to change how slow time sounds.
		 */
		inline void UpdateTimeSensitiveAudio()
		{
			using func_t = decltype(&UpdateTimeSensitiveAudio);
			static REL::Relocation<func_t> func{ REL::RelocationID(455408, 2226932) };  // VR: tested
			return func();
		}

		/**
		 * The sound of an activation that does nothing. The name is FO4-CommonLib's; the game sets it once, from a default object.
		 */
		inline void SetNoActivationSound(BGSSoundDescriptorForm* a_sound)
		{
			using func_t = decltype(&SetNoActivationSound);
			static REL::Relocation<func_t> func{ REL::VariantID(906805, 2226961, 0xCD5BD0) };  // VR: checked
			return func(a_sound);
		}

		/**
		 * How many open menus pause the game's sounds.
		 */
		[[nodiscard]] inline std::uint32_t& GetMenuPauseCount()
		{
			static REL::Relocation<std::uint32_t*> data{ REL::VariantID(64940, 2697566, 0x5ACD700, 4804941) };  // VR: checked
			return *data;
		}

		/**
		 * How many open loading menus pause sounds. 1.10.984 and later don't have it (address 0 there).
		 */
		[[nodiscard]] inline std::uint32_t& GetLoadingMenuPauseCount()
		{
			static REL::Relocation<std::uint32_t*> data{ REL::VariantID(965675, 0, 0x5ACD704) };  // VR: checked
			return *data;
		}

		/**
		 * How many open menus pause the radio (QRadioCategoryPaused).
		 */
		[[nodiscard]] inline std::uint32_t& GetRadioPauseCount()
		{
			static REL::Relocation<std::uint32_t*> data{ REL::VariantID(284247, 2697567, 0x5ACD708, 4804942) };  // VR: checked
			return *data;
		}

		/**
		 * The milliseconds the sounds take to fade as a menu pauses them.
		 */
		[[nodiscard]] inline std::uint16_t& GetMenuPauseFadeOutTime()
		{
			static REL::Relocation<std::uint16_t*> data{ REL::VariantID(1185185, 2697569, 0x5ACD70C, 4804944) };  // VR: checked
			return *data;
		}

		/**
		 * The milliseconds the sounds take to come back.
		 */
		[[nodiscard]] inline std::uint16_t& GetMenuPauseFadeInTime()
		{
			static REL::Relocation<std::uint16_t*> data{ REL::VariantID(503671, 2697570, 0x5ACD710, 4804945) };  // VR: checked
			return *data;
		}

		/**
		 * While it is above 0, UpdateRegionSounds does nothing.
		 */
		[[nodiscard]] inline std::int32_t& GetRegionSoundBlockCount()
		{
			static REL::Relocation<std::int32_t*> data{ REL::VariantID(653397, 2697557, 0x5ACD780, 4804932) };  // VR: checked
			return *data;
		}

		/**
		 * The sound categories that pause while a menu that pauses the game's sounds is open (GetRadioPauseCount counts
		 * the menus).
		 */
		[[nodiscard]] inline BSTSet<BGSSoundCategory*>& GetMenuPausedCategories()
		{
			// the game's code points 8 bytes into it
			static REL::Relocation<std::uintptr_t> data{ REL::VariantID(1183074, 2663854, 0x37BFE10), -0x8 };  // VR: checked
			return *reinterpret_cast<BSTSet<BGSSoundCategory*>*>(data.address());
		}
	}

	namespace TESAudio::DuckingMgmt
	{
		/**
		 * A setting made for one sound category, with the name it is found by in the INI file.
		 */
		class __declspec(novtable) InstancedIni
		{
		public:
			static constexpr auto RTTI{ RTTI::TESAudio__DuckingMgmt__InstancedIni };
			static constexpr auto VTABLE{ VTABLE::TESAudio__DuckingMgmt__InstancedIni };

			// add
			virtual void Unk_00() = 0;  // 00

			// members
			SettingT<INISettingCollection> setting;     // 08
			std::uint16_t                  unk20;       // 20
			char                           name[0x40];  // 22 - what the setting's name points to
		};
		static_assert(sizeof(InstancedIni) == 0x68);

		/**
		 * An InstancedIni for an attenuation. It adds no fields.
		 */
		class __declspec(novtable) AttenInstancedIni :
			public TESAudio::DuckingMgmt::InstancedIni  // 00
		{
		public:
			static constexpr auto RTTI{ RTTI::TESAudio__DuckingMgmt__AttenInstancedIni };
			static constexpr auto VTABLE{ VTABLE::TESAudio__DuckingMgmt__AttenInstancedIni };
		};
		static_assert(sizeof(AttenInstancedIni) == 0x68);
	}
}
