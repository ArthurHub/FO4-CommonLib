#pragma once

#include "RE/Bethesda/BGSSaveLoad.h"
#include "RE/Bethesda/BSPointerHandle.h"
#include "RE/Bethesda/BSTEvent.h"
#include "RE/Bethesda/BSTMessageQueue.h"
#include "RE/Bethesda/BSTTuple.h"
#include "RE/NetImmerse/NiPoint.h"

namespace RE
{
	class NiAVObject;

	class BSPackedTask;
	class NiCamera;
	class NiNode;
	class SceneGraph;
	class TESPageCache;

	struct PositionPlayerEvent;

	class BSPackedTaskQueue
	{
	public:
		// members
		BSTCommonScrapHeapMessageQueue<BSPackedTask> queue;  // 00
		void (*UnpackFunc_t)(const BSPackedTask&);           // 28
	};
	static_assert(sizeof(BSPackedTaskQueue) == 0x30);

	// One step of the game's texture streaming. Main::UpdateTextures runs them in turn until one answers true.
	class __declspec(novtable) TextureUpdateStage
	{
	public:
		static constexpr auto RTTI{ RTTI::TextureUpdateStage };
		static constexpr auto VTABLE{ VTABLE::TextureUpdateStage };

		// add
		virtual bool Update() = 0;  // 00

		/**
		 * Starts the next round of the texture streaming: keeps where the player is (GetCenter) and turns the mark that says which
		 * textures this round has seen.
		 */
		static void StartOver()
		{
			using func_t = decltype(&TextureUpdateStage::StartOver);
			static REL::Relocation<func_t> func{ REL::RelocationID(812159, 2229526) };  // VR: checked
			return func();
		}

		/**
		 * The place this round measures textures' distance from: the player's, taken by StartOver.
		 */
		[[nodiscard]] static NiPoint3& GetCenter()
		{
			static REL::Relocation<NiPoint3*> data{ REL::RelocationID(1091111, 2698360) };  // VR: tested
			return *data;
		}

		/**
		 * How far from GetCenter, in game units, a texture loses its first mip and its second.
		 */
		[[nodiscard]] static std::span<float, 2> GetDegradeDistances()
		{
			static REL::Relocation<float(*)[2]> data{ REL::RelocationID(306844, 2698341) };  // VR: checked
			return *data;
		}

		/**
		 * The round the stages are in, which StartOver flips. A texture was looked at in this round when bit 5 of NiTexture's flags
		 * is the same.
		 */
		[[nodiscard]] static bool& GetRound()
		{
			static REL::Relocation<bool*> data{ REL::RelocationID(1196154, 2698347) };  // VR: tested
			return *data;
		}

		/**
		 * True while Main::UpdateTexturesAndWait runs.
		 */
		[[nodiscard]] static bool& GetUpdatingAndWaiting()
		{
			static REL::Relocation<bool*> data{ REL::RelocationID(745903, 2698345) };  // VR: tested
			return *data;
		}
	};
	static_assert(sizeof(TextureUpdateStage) == 0x8);

	class __declspec(novtable) TextureUpdateStart :
		public TextureUpdateStage  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::TextureUpdateStart };
		static constexpr auto VTABLE{ VTABLE::TextureUpdateStart };

		// override (TextureUpdateStage)
		virtual bool Update() override;  // 00
	};
	static_assert(sizeof(TextureUpdateStart) == 0x8);

	class __declspec(novtable) TextureUpdateDone :
		public TextureUpdateStage  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::TextureUpdateDone };
		static constexpr auto VTABLE{ VTABLE::TextureUpdateDone };

		// override (TextureUpdateStage)
		virtual bool Update() override;  // 00
	};
	static_assert(sizeof(TextureUpdateDone) == 0x8);

	namespace MainStatus
	{
		/**
		 * Sent on the main thread (kDataLoaded: on the data loading thread as well) as the game passes a stage.
		 */
		struct StageEvent
		{
		public:
			enum class Stage : std::uint32_t
			{
				kSystemsReady = 0,  // in Main::StartUp, before the plugins load
				kFormsLoaded = 1,   // the plugins' records are read, before their InitItem
				kDataLoaded = 2,    // the data is ready; also at the end of a game reset
				kShutdown = 3
			};

			// members
			Stage stage;  // 0
		};
		static_assert(sizeof(StageEvent) == 0x4);

		/**
		 * Adds a sink to the stage events.
		 */
		inline void RegisterForStageEvents(BSTEventSink<StageEvent>* a_sink)
		{
			using func_t = decltype(&RegisterForStageEvents);
			static REL::Relocation<func_t> func{ REL::RelocationID(624645, 2228981) };  // VR: tested
			return func(a_sink);
		}

		inline void UnregisterForStageEvents(BSTEventSink<StageEvent>* a_sink)
		{
			using func_t = decltype(&UnregisterForStageEvents);
			static REL::Relocation<func_t> func{ REL::RelocationID(358289, 2228982) };  // VR: tested
			return func(a_sink);
		}
	}

	class Main :
		public BSTEventSink<PositionPlayerEvent>
	{
	public:
		virtual ~Main();  // 00

		[[nodiscard]] static Main* GetSingleton()
		{
			static REL::Relocation<Main**> singleton{ REL::RelocationID(756304, 2698043) };
			return *singleton;
		}

		// override
		virtual BSEventNotifyControl ProcessEvent(const PositionPlayerEvent& a_event, BSTEventSource<PositionPlayerEvent>* a_source) override;  // 01

		[[nodiscard]] static NiCamera* WorldRootCamera()
		{
			using func_t = decltype(&Main::WorldRootCamera);
			static REL::Relocation<func_t> func{ REL::RelocationID(384264, 2228956) };
			return func();
		}

		/**
		 * The node the sky's 3D is under.
		 */
		[[nodiscard]] static NiNode* GetSkyRoot()
		{
			static REL::Relocation<NiNode**> node{ REL::RelocationID(1227780, 2698068) };  // VR: tested
			return *node;
		}

		/**
		 * The node the weather's 3D, the rain and the snow, is under.
		 */
		[[nodiscard]] static NiNode* GetWeatherRoot()
		{
			static REL::Relocation<NiNode**> node{ REL::RelocationID(1447023, 2698069) };  // VR: tested
			return *node;
		}

		// The root of everything drawn in the world, whose camera is WorldRootCamera.
		[[nodiscard]] static SceneGraph* GetWorldRootNode()
		{
			static REL::Relocation<SceneGraph**> node{ REL::RelocationID(569647, 2698065) };  // VR: checked
			return *node;
		}

		[[nodiscard]] static NiNode* GetLandLODRoot()
		{
			static REL::Relocation<NiNode**> node{ REL::RelocationID(1208715, 2698035) };  // VR: checked
			return *node;
		}

		[[nodiscard]] static NiNode* GetObjectLODRoot()
		{
			static REL::Relocation<NiNode**> node{ REL::RelocationID(1115209, 2698036) };  // VR: checked
			return *node;
		}

		// Gives the world's camera a field of view in degrees; PlayerCamera sets it again when its own changes. Nothing while
		// VATS's mode is kPlayback. this isn't read.
		void SetCameraFOV(float a_fov)
		{
			using func_t = decltype(&Main::SetCameraFOV);
			static REL::Relocation<func_t> func{ REL::VariantID(1348813, 2228973, 0xD88F40) };  // VR: verified
			return func(this, a_fov);
		}

		// Draws the frame: the world, then the menus. The main loop calls it; a hook target, not for other threads.
		void DrawWorld_And_UI(bool a_background)
		{
			using func_t = decltype(&Main::DrawWorld_And_UI);
			static REL::Relocation<func_t> func{ REL::RelocationID(408683, 2228969) };  // VR: checked
			return func(this, a_background);
		}

		/**
		 * The game window's procedure (Main::hwnd's WNDPROC). A mod that subclasses the window passes it what it does not
		 * take; it returns the message's LRESULT.
		 */
		static std::intptr_t WindowProc(REX::W32::HWND a_window, std::uint32_t a_message, std::uintptr_t a_wParam, std::intptr_t a_lParam)
		{
			using func_t = decltype(&Main::WindowProc);
			static REL::Relocation<func_t> func{ REL::VariantID(719782, 2228990, 0xD8BCA0) };  // VR: tested
			return func(a_window, a_message, a_wParam, a_lParam);
		}

		/**
		 * The engine's start-up, which WinMain runs once before the main loop (it takes no `this`). On false WinMain quits.
		 */
		static bool StartUp()
		{
			using func_t = decltype(&Main::StartUp);
			static REL::Relocation<func_t> func{ REL::RelocationID(665510, 2228907) };  // VR: checked
			return func();
		}

		/**
		 * The main loop's frame step, once a frame on the main thread; the HUD markers' camera copy is called from it.
		 */
		void Swap()
		{
			using func_t = decltype(&Main::Swap);
			static REL::Relocation<func_t> func{ REL::RelocationID(1075087, 2228913) };  // VR: checked
			return func(this);
		}

		// The ID of the game's Windows message loop (the main loop): mods hook it to run once a frame on the main thread.
		static constexpr REL::RelocationID RunWindowsMessageLoopID{ 847266, 2228915 };  // VR: checked

		[[nodiscard]] static bool QGameSystemsShouldUpdate()
		{
			static REL::Relocation<bool*> singleton{ REL::RelocationID(779552, 2698031) };
			return *singleton;
		}

		[[nodiscard]] static bool QGameDataLoaded()
		{
			static REL::Relocation<bool*> singleton{ REL::RelocationID(1004331, 2698032) };
			return *singleton;
		}

		/**
		 * The once per session set-up before the first new game or load: every way into a game calls it, and it does nothing
		 * after the first. A hook target: the data is loaded and no world is yet.
		 */
		static void DoBeforeNewOrLoad()
		{
			using func_t = decltype(&Main::DoBeforeNewOrLoad);
			static REL::Relocation<func_t> func{ REL::RelocationID(17, 2228951) };  // VR: tested
			return func();
		}

		/**
		 * Handles the window's waiting messages. Main thread: long loops there call it so that the window answers.
		 */
		static void ProcessWindowsMessages()
		{
			using func_t = decltype(&Main::ProcessWindowsMessages);
			static REL::Relocation<func_t> func{ REL::RelocationID(287661, 2228916) };  // VR: tested
			return func();
		}

		/**
		 * Whether the data loading thread is done, so that a save can load; it closes the thread the first time.
		 */
		[[nodiscard]] static bool GetCanLoad()
		{
			using func_t = decltype(&Main::GetCanLoad);
			static REL::Relocation<func_t> func{ REL::VariantID(1130242, 2228953, 0xD871D0) };  // VR: tested
			return func();
		}

		/**
		 * The engine's teardown, which WinMain runs once the main loop is left. A hook target.
		 */
		static void Shutdown()
		{
			using func_t = decltype(&Main::Shutdown);
			static REL::Relocation<func_t> func{ REL::RelocationID(234348, 2228909) };  // VR: checked
			return func();
		}

		/**
		 * Has the texture streamer load the full textures of all shapes under a_object at once; with a_wait it returns when they are
		 * there.
		 */
		static void ForceUpgradeTextures(NiAVObject* a_object, bool a_undo, bool a_wait)
		{
			using func_t = decltype(&Main::ForceUpgradeTextures);
			static REL::Relocation<func_t> func{ REL::RelocationID(1417022, 2229490) };  // VR: checked
			return func(a_object, a_undo, a_wait);
		}

		/**
		 * One whole round of UpdateTextures that ends when what it asked for is loaded: after a load, and after the player was moved to
		 * another place. Main thread.
		 */
		static void UpdateTexturesAndWait()
		{
			using func_t = decltype(&Main::UpdateTexturesAndWait);
			static REL::Relocation<func_t> func{ REL::VariantID(567356, 2229488, 0xDBA630) };  // VR: checked
			return func();
		}

		/**
		 * Waits until the job lists the main thread has handed over are done. The name is ours.
		 */
		static void WaitForJobs()
		{
			using func_t = decltype(&Main::WaitForJobs);
			static REL::Relocation<func_t> func{ REL::VariantID(790315, 2227538, 0xD04460) };  // VR: checked
			return func();
		}

		/**
		 * The interface's job of a frame: gives it the input and its messages and moves the menus on. The name is
		 * ours.
		 */
		static void UpdateUI()
		{
			using func_t = decltype(&Main::UpdateUI);
			static REL::Relocation<func_t> func{ REL::VariantID(1453703, 2227547, 0xD08150) };  // VR: checked
			return func();
		}

		/**
		 * The job that finds what the player aims at and what the player can activate. The name is ours.
		 */
		static void UpdatePlayerPick()
		{
			using func_t = decltype(&Main::UpdatePlayerPick);
			static REL::Relocation<func_t> func{ REL::VariantID(787300, 2227564, 0xD04AF0) };  // VR: checked
			return func();
		}

		/**
		 * Makes TES, the loaded world, once at the start of the game. The first argument, Main, isn't read.
		 */
		static void InitTES(void* a_unused, NiNode* a_objectRoot)
		{
			using func_t = decltype(&Main::InitTES);
			static REL::Relocation<func_t> func{ REL::RelocationID(708657, 2228911) };  // VR: checked
			return func(a_unused, a_objectRoot);
		}

		/**
		 * Runs the jobs that cull the rooms and portals of the player's cell, while the frame is idle.
		 */
		static void OnIdle_MultiBoundCulling()
		{
			using func_t = decltype(&Main::OnIdle_MultiBoundCulling);
			static REL::Relocation<func_t> func{ REL::RelocationID(1013897, 2228923) };  // VR: checked
			return func();
		}

		/**
		 * Moves the grass and the leaves the actors walk through, while the frame is idle.
		 */
		void OnIdle_UpdateVegetationCollisions()
		{
			using func_t = decltype(&Main::OnIdle_UpdateVegetationCollisions);
			static REL::Relocation<func_t> func{ REL::VariantID(876338, 2228934, 0xD85410) };  // VR: checked
			return func(this);
		}

		/**
		 * The part of the frame before the draw: the sky, the cameras, the first person, the lists of what is drawn.
		 * Main::Swap passes 0.
		 */
		void DrawWorld_PreRender(std::int32_t a_destination)
		{
			using func_t = decltype(&Main::DrawWorld_PreRender);
			static REL::Relocation<func_t> func{ REL::VariantID(378257, 2228974, 0xD88F90) };  // VR: checked
			return func(this, a_destination);
		}

		/**
		 * Moves the camera along a recorded path while the settings of [CameraPath] ask for it: a developer's tool.
		 */
		static void RunCameraPath()
		{
			using func_t = decltype(&Main::RunCameraPath);
			static REL::Relocation<func_t> func{ REL::VariantID(635170, 2228936, 0xD85960) };  // VR: checked
			return func();
		}

		/**
		 * Draws the frozen world behind a menu that stops the game: the first frame is kept, blurred, and shown again
		 * until the menu closes. False when no menu asks for it.
		 */
		[[nodiscard]] bool DrawGamePause()
		{
			using func_t = decltype(&Main::DrawGamePause);
			static REL::Relocation<func_t> func{ REL::VariantID(572620, 2228977, 0xD89DA0) };  // VR: checked
			return func(this);
		}

		// members
		BSTArray<BSTTuple<float, BSPointerHandle<Actor>>> sortedVisibleHighActors;      // 08
		std::uint32_t                                     localMapRenderDelay;          // 20
		bool                                              quitGame;                     // 24
		bool                                              resetGame;                    // 25
		bool                                              fullReset;                    // 26
		bool                                              gameActive;                   // 27
		bool                                              onIdle;                       // 28
		bool                                              reloadContent;                // 29
		bool                                              freezeTime;                   // 2A
		bool                                              freezeNextFrame;              // 2B
		REX::W32::HWND                                    hwnd;                         // 30
		void*                                             instance;                     // 38
		std::uint32_t                                     threadID;                     // 40
		ScrapHeap                                         packedTaskHeap;               // 48
		BSPackedTaskQueue                                 taskQueue;                    // D8
		ScrapHeap                                         secondaryPackedTaskHeap;      // 108
		BSPackedTaskQueue                                 secondaryTaskQueue;           // 198
		TESPageCache*                                     pageCache;                    // 1C8
		bool                                              inMenuMode;                   // 1D0
		bool                                              inDialog;                     // 1D1
		bool                                              renderingMenuBG;              // 1D2
		bool                                              signOutPending;               // 1D3
		BSSaveDataSystemUtilityImage                      saveDataBackgroundImages[3];  // 1D8
		BSSaveDataSystemUtilityImage                      saveDataIconImages[3];        // 220
	};
	static_assert(sizeof(Main) == 0x268);
}
