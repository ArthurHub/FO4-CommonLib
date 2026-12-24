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
			static REL::Relocation<func_t> func{ REL::RelocationID(811707, 2214775) };  // VR: tested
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
			static REL::Relocation<func_t> func{ REL::RelocationID(172779, 2214787) };  // VR: checked
			return func();
		}

		/**
		* The death music default object.
		*/
		[[nodiscard]] static BGSMusicType* QDeathMusic()
		{
			using func_t = decltype(&BGSAudio::QDeathMusic);
			static REL::Relocation<func_t> func{ REL::RelocationID(1489111, 2214788) };  // VR: checked
			return func();
		}

		/**
		* The dungeon cleared music default object.
		*/
		[[nodiscard]] static BGSMusicType* QDungeonClearedMusic()
		{
			using func_t = decltype(&BGSAudio::QDungeonClearedMusic);
			static REL::Relocation<func_t> func{ REL::RelocationID(438275, 2214786) };  // VR: checked
			return func();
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
	}
}
