#pragma once

namespace RE
{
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
		static REL::Relocation<func_t> func{ REL::RelocationID(60126, 2188686) };  // VR: broken (inlined on VR; the menuOpen read above stands in)
		return func();
	}
}
