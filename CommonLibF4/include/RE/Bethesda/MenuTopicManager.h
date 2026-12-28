#pragma once

namespace RE
{
	class TESTopicInfo;

	class BGSScene;
	class TESObjectREFR;

	class __declspec(novtable) MenuTopicManager :
		public BSTEventSink<MenuOpenCloseEvent>,   // 00
		public BSTEventSink<PositionPlayerEvent>,  // 08
		public BSTSingletonSDM<MenuTopicManager>   // 10
	{
	public:
		static constexpr auto RTTI{ RTTI::MenuTopicManager };
		static constexpr auto VTABLE{ VTABLE::MenuTopicManager };

		[[nodiscard]] static MenuTopicManager* GetSingleton()
		{
			static REL::Relocation<MenuTopicManager**> singleton{ REL::RelocationID(1391114, 2688800, 1391114, 4796064) };
			return *singleton;
		}

		/**
		 * Whether the dialogue menu is open with a_handle's reference as the one who speaks.
		 */
		[[nodiscard]] bool IsCurrentSpeaker(const BSPointerHandle<TESObjectREFR>& a_handle) const noexcept { return menuOpen && speaker == a_handle; }

		/**
		 * Resets the conversation's state: lets go of inputLayer, clears menuOpen and shutMenu and resets the timers. It
		 * doesn't close the dialogue menu.
		 */
		void ClearData()
		{
			using func_t = decltype(&MenuTopicManager::ClearData);
			static REL::Relocation<func_t> func{ REL::RelocationID(337600, 2227138) };  // VR: tested
			return func(this);
		}

		/**
		 * Ends the conversation of the dialogue menu: does nothing unless the menu is open, or when the player plays in a
		 * scene other than a non-null a_scene. a_speaker, or else the speaker, is the actor whose talk stops.
		 */
		void SpeakerShutMenu(TESObjectREFR* a_speaker, BGSScene* a_scene, bool a_shutMenu)
		{
			using func_t = decltype(&MenuTopicManager::SpeakerShutMenu);
			static REL::Relocation<func_t> func{ REL::RelocationID(674395, 2227155) };  // VR: tested
			return func(this, a_speaker, a_scene, a_shutMenu);
		}

		/**
		 * The dialogue's step for its speaker: the camera facing them and the choices shown, once a frame while it runs.
		 */
		void UpdateSpeaker()
		{
			using func_t = decltype(&MenuTopicManager::UpdateSpeaker);
			static REL::Relocation<func_t> func{ REL::RelocationID(386558, 2227151) };  // VR: checked
			return func(this);
		}

		/**
		 * Makes a_speaker the one the dialogue menu's conversation is with. Nothing for a reference without 3D.
		 */
		void SetSpeaker(TESObjectREFR* a_speaker)
		{
			using func_t = decltype(&MenuTopicManager::SetSpeaker);
			static REL::Relocation<func_t> func{ REL::RelocationID(888070, 2227152) };  // VR: tested
			return func(this, a_speaker);
		}

		/**
		 * Starts the dialogue menu's conversation with a_speaker: the reference becomes speaker, the menu opens and the player lowers
		 * his weapon. False when it doesn't start, as while a crafting menu is open.
		 */
		bool Initialize(TESObjectREFR* a_speaker, bool a_cameraReady, TESTopicInfo* a_info, bool a_unk4)
		{
			using func_t = decltype(&MenuTopicManager::Initialize);
			static REL::Relocation<func_t> func{ REL::RelocationID(323804, 2227139) };  // VR: checked
			return func(this, a_speaker, a_cameraReady, a_info, a_unk4);
		}

		// members
		BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> speaker;                       // 14
		BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> lastSpeaker;                   // 18
		BSTSmartPointer<BSInputEnableLayer>                           inputLayer;                    // 20
		float                                                         reLookTimer;                   // 28
		float                                                         notInMenuTimer;                // 2C
		float                                                         restartMenuOnFocus;            // 30
		float                                                         menuStart;                     // 34
		float                                                         buttonShowTimer;               // 38
		NiPoint3                                                      centerPoint;                   // 3C
		uint32_t                                                      numRefsInScene;                // 48
		bool                                                          menuOpen;                      // 4C
		bool                                                          shutMenu;                      // 4D
		bool                                                          canSkip;                       // 4E
		bool                                                          shuttingDown;                  // 4F
		bool                                                          menuSlow;                      // 50
		bool                                                          doneFOV;                       // 51
		bool                                                          leaveMenuOpen;                 // 52
		bool                                                          showHelpButton;                // 53
		bool                                                          needEnterDialogueAction;       // 54
		bool                                                          allowInput;                    // 55
		bool                                                          thirdPartyCameraReady;         // 56
		bool                                                          speechChallengeAlwaysSucceed;  // 57
		bool                                                          speechChallengeAlwaysFail;     // 58
		bool                                                          overSceneActor;                // 59
		bool                                                          forceCameraRotationStart;      // 5A
	};
	static_assert(sizeof(MenuTopicManager) == 0x60);

	/**
	 * Whether the player talks to someone: the dialogue menu is open or, on flat, the camera is in its dialogue state.
	 * VR has no function of its own: its callers read MenuTopicManager::menuOpen, which is all VR asks.
	 */
	[[nodiscard]] inline bool IsPlayerInDialogue()
	{
		if (REL::Module::IsVR()) {
			const auto manager = MenuTopicManager::GetSingleton();
			return manager && manager->menuOpen;
		}
		using func_t = decltype(&IsPlayerInDialogue);
		static REL::Relocation<func_t> func{ REL::RelocationID(60126, 2188686) };  // VR: broken (inlined on VR as the menuOpen read alone; the read above stands in)
		return func();
	}
}
