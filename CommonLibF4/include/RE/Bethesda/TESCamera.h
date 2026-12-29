#pragma once

#include "RE/Bethesda/BSFixedString.h"
#include "RE/Bethesda/BSInputEventReceiver.h"
#include "RE/Bethesda/BSPointerHandle.h"
#include "RE/Bethesda/BSSoundHandle.h"
#include "RE/Bethesda/BSTArray.h"
#include "RE/Bethesda/BSTEvent.h"
#include "RE/Bethesda/BSTList.h"
#include "RE/Bethesda/BSTPoint.h"
#include "RE/Bethesda/BSTSingleton.h"
#include "RE/Bethesda/BSTSmartPointer.h"
#include "RE/Havok/hkRefPtr.h"
#include "RE/NetImmerse/NiMatrix3.h"
#include "RE/NetImmerse/NiPoint.h"
#include "RE/NetImmerse/NiQuaternion.h"
#include "RE/NetImmerse/NiSmartPointer.h"

namespace RE
{
	class NiMatrix3;
	class NiQuaternion;

	class BGSCameraShotContext;
	class DialogueResponse;

	class ImageSpaceModifierInstanceForm;
	class BGSCameraShot;
	class BGSCameraPath;
	class Actor;
	class BGSLoadFormBuffer;
	class BGSScene;
	class BGSSaveFormBuffer;
	class hknpBSWorld;
	struct hknpBody;
	class hknpShape;
	class NiAVObject;
	class NiNode;
	class OtherEventEnabledEvent;
	class TESCamera;
	class TESCameraState;
	class TESObjectCELL;
	class TESObjectREFR;
	class UserEventEnabledEvent;
	struct IdleInputEvent;

	struct CameraStates
	{
		enum CameraState : std::uint32_t
		{
			kFirstPerson,
			kAutoVanity,
			kVATS,
			kFree,
			kIronSights,
			kPCTransition,
			kTween,
			kAnimated,
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
			kVR,  // VrCameraState, the state the game plays in
#endif
			k3rdPerson,  // 8, VR 9
			kFurniture,
			kMount,
			kBleedout,
			kDialogue,

			kTotal  // 13, VR 14
		};
	};
	using CameraState = CameraStates::CameraState;

	class __declspec(novtable) TESCameraState :
		public BSIntrusiveRefCounted,  // 10
		public BSInputEventUser        // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::TESCameraState };
		static constexpr auto VTABLE{ VTABLE::TESCameraState };

		virtual ~TESCameraState();  // 00

		// add
		virtual void Begin() { return; }                                                         // 09
		virtual void End() { return; }                                                           // 0A
		virtual void Update(BSTSmartPointer<TESCameraState>& a_nextState);                       // 0B
		virtual void GetRotation(NiQuaternion& a_rotation) const;                                // 0C
		virtual void GetTranslation(NiPoint3& a_translation) const;                              // 0D
		virtual void SaveGame([[maybe_unused]] BGSSaveFormBuffer* a_saveGameBuffer) { return; }  // 0E
		virtual void LoadGame([[maybe_unused]] BGSLoadFormBuffer* a_loadGameBuffer) { return; }  // 0F
		virtual void Revert([[maybe_unused]] BGSLoadFormBuffer* a_loadGameBuffer) { return; }    // 10

		// members
		TESCamera*                               camera;  // 18
		REX::EnumSet<CameraState, std::uint32_t> id;      // 20
		bool                                     active;  // 24 - 1.10.984 and later: between Begin and End. Not set before, nor on VR
	};
	static_assert(sizeof(TESCameraState) == 0x28);

#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
	/**
	 * VR only: the camera state the game plays in, PlayerCamera::cameraStates[kVR]. It adds no members and no virtual
	 * functions (PlayerCamera's constructor, VR 0x12CB43A, allocates 0x28). No IDs.
	 */
	class __declspec(novtable) VrCameraState :
		public TESCameraState  // 00
	{
	public:
		static constexpr auto STATE{ CameraStates::kVR };
	};
	static_assert(sizeof(VrCameraState) == 0x28);
#endif

	/**
	 * The first person camera state, PlayerCamera::cameraStates[kFirstPerson]. It adds no virtual functions; 0x88 on
	 * every runtime (PlayerCamera's constructor: 1.10.163 610027, VR 0x12CAC90), with the defaults noted.
	 */
	class __declspec(novtable) FirstPersonState :
		public TESCameraState  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::FirstPersonState };
		static constexpr auto VTABLE{ VTABLE::FirstPersonState };
		static constexpr auto STATE{ CameraStates::kFirstPerson };

		/**
		 * How far the drawn weapon's zoom data moves the first person model, by how much the player aims; zero with no weapon
		 * drawn.
		 */
		void GetGeometryOffset(NiPoint3& a_offset)
		{
			using func_t = decltype(&FirstPersonState::GetGeometryOffset);
			static REL::Relocation<func_t> func{ REL::RelocationID(1344794, 2248270) };  // VR: tested
			return func(this, a_offset);
		}

		/**
		 * The speed (500), the length of lastFrameSpringVelocity, up to which the first person camera's movement is damped. Above
		 * it dampeningWeight falls.
		 */
		[[nodiscard]] static float& GetMaxDampedSpeed()
		{
			static REL::Relocation<float*> data{ REL::VariantID(61995, 2664490, 0x3840524) };  // VR: tested
			return *data;
		}

		// members
		NiPoint3    lastPosition;              // 28 - FLT_MAX each when made
		NiPoint3    lastFrameSpringVelocity;   // 34
		NiPoint3    dampingOffset;             // 40
		NiAVObject* firstPersonCameraObject;   // 50
		NiNode*     firstPersonPOVControl;     // 58
		float       sittingRotation;           // 60
		float       sittingPitch;              // 64
		float       currentPitchOffsetMult;    // 68 - 1.0
		float       previousPitchOffsetMult;   // 6C - 1.0
		float       currentPitchOffset;        // 70
		float       targetPitchOffset;         // 74
		float       ironSightsAnim;            // 78
		float       dampeningWeight;           // 7C - 1.0
		bool        cameraOverride;            // 80
		bool        cameraPitchOverride;       // 81
		bool        isOffsettingPitch;         // 82 - true
		bool        togglePOVPressRegistered;  // 83
		bool        previouslyInIronSights;    // 84
	};
	static_assert(sizeof(FirstPersonState) == 0x88);

	class __declspec(novtable) FreeCameraState :
		public TESCameraState
	{
	public:
		static constexpr auto RTTI{ RTTI::FreeCameraState };
		static constexpr auto VTABLE{ VTABLE::FreeCameraState };
		static constexpr auto STATE{ CameraStates::kFree };

		NiPoint3         translation;
		BSTPoint2<float> rotation;
		BSTPoint2<float> upDown;
		BSTPoint2<float> leftThumbstick;
		BSTPoint2<float> rightThumbstick;
		std::int16_t     worldZDirection;
		bool             runInput;
		bool             lockToZPlane;
	};
	static_assert(sizeof(FreeCameraState) == 0x58);

	class __declspec(novtable) ThirdPersonState :
		public TESCameraState  // 000
	{
	public:
		static constexpr auto RTTI{ RTTI::ThirdPersonState };
		static constexpr auto VTABLE{ VTABLE::ThirdPersonState };
		static constexpr auto STATE{ CameraStates::k3rdPerson };

		// add
		virtual void ProcessWeaponDrawnChange(bool a_drawn);                           // 11
		virtual bool GetFreeRotationMode() const;                                      // 12
		virtual void SetFreeRotationMode(bool a_cameraEnable, bool a_modifyRotation);  // 13
		virtual void UpdateRotation();                                                 // 14
		virtual void HandleLookInput(const NiPoint2& a_input);                         // 15

		/**
		 * Moves the camera in when something is between it and the player.
		 */
		void HandleCameraCollision(NiAVObject* a_ignored)
		{
			using func_t = decltype(&ThirdPersonState::HandleCameraCollision);
			static REL::Relocation<func_t> func{ REL::RelocationID(1324230, 2248477) };  // VR: checked
			return func(this, a_ignored);
		}

		// members
		NiQuaternion          rotation;                      // 028
		NiQuaternion          animationRotation;             // 038
		NiPoint3              translation;                   // 048
		NiPoint3              preCollisionTranslation;       // 054
		NiPoint3              targetShoulderOffset;          // 060
		NiPoint3              currentShoulderOffset;         // 06C
		NiPoint3              animationTranslation;          // 078
		NiPoint3              lastTranslation;               // 084
		NiPoint3              rootOffset;                    // 090
		NiPoint3              sideOffsetCollisionBlend;      // 09C
		NiPoint3              nearestHit;                    // 0A8
		NiPoint3              nearestHitDir;                 // 0B4
		NiPoint2              freeRotation;                  // 0C0
		BSFixedString         animatedBoneName;              // 0C8
		NiAVObject*           thirdPersonCameraObj;          // 0D0
		NiNode*               thirdPersonFOVControl;         // 0D8
		NiPointer<NiAVObject> animatedBone;                  // 0E0
		float                 targetZoomOffset;              // 0E8
		float                 currentZoomOffset;             // 0EC
		float                 targetYaw;                     // 0F0
		float                 currentYaw;                    // 0F4
		float                 cameraHeightAdjust;            // 0F8
		float                 savedZoomOffset;               // 0FC
		float                 pitchZoomOffset;               // 100
		float                 zoomChange;                    // 104
		NiPoint2              startTogglePOVFreeRot;         // 108
		float                 collisionRecoveryFactor;       // 110
		float                 savedCollisionPercent;         // 114
		float                 animationBlend;                // 118
		float                 animationBlendDirection;       // 11C
		float                 searchDistanceBlend;           // 120
		float                 searchLastCameraYaw;           // 124
		bool                  freeRotationEnabled;           // 128
		bool                  zoomingInto1st;                // 129
		bool                  show3rdPersonModel;            // 12A
		bool                  preserveRotation;              // 12B
		bool                  animatorMode;                  // 12C
		bool                  applyOffsets;                  // 12D
		bool                  togglePOVPressRegistered;      // 12E
		bool                  wasUsingScreenSpaceLastFrame;  // 12F
		bool                  ironSights;                    // 130
	};
	static_assert(sizeof(ThirdPersonState) == 0x138);

	// The camera of a conversation: a third person camera that frames the scene's speaker and target. Its constructor
	// (1.10.163 1282866, VR 0x829820) zeroes all but the defaults noted; the meaning of its unk members isn't known.
	class __declspec(novtable) DialogueCameraState :
		public ThirdPersonState  // 000
	{
	public:
		static constexpr auto RTTI{ RTTI::DialogueCameraState };
		static constexpr auto VTABLE{ VTABLE::DialogueCameraState };
		static constexpr auto STATE{ CameraStates::kDialogue };

		/**
		 * Reads a_scene's last speaker and last target (BGSScene::GetLastSpeaker, GetLastTarget) and frames them.
		 */
		void UpdateActorsAndAction(BGSScene* a_scene)
		{
			using func_t = decltype(&DialogueCameraState::UpdateActorsAndAction);
			static REL::Relocation<func_t> func{ REL::RelocationID(24497, 2214898) };  // VR: tested
			return func(this, a_scene);
		}

		/**
		 * What the dialogue's camera shots share: the camera, the actors and the shot. Its class isn't mapped.
		 */
		[[nodiscard]] static BGSCameraShotContext*& GetShotContext()
		{
			static REL::Relocation<BGSCameraShotContext**> data{ REL::VariantID(1982, 2661785, 0x3712AE0) };  // VR: checked
			return *data;
		}

		/**
		 * The response the camera was last chosen for.
		 */
		[[nodiscard]] static DialogueResponse*& GetCurrentResponse()
		{
			static REL::Relocation<DialogueResponse**> data{ REL::VariantID(268134, 2693715, 0x5AB9E30, 4801007) };  // VR: checked
			return *data;
		}

		/**
		 * The seconds left in which a new line doesn't change the camera, counted down each frame.
		 */
		[[nodiscard]] static float& GetShortLineTime()
		{
			static REL::Relocation<float*> data{ REL::VariantID(430957, 2693698, 0x5AB9D6C, 4800990) };  // VR: checked
			return *data;
		}

		/**
		 * The timer of the player's delayed response, -1 when none runs.
		 */
		[[nodiscard]] static float& GetPlayerResponseDelay()
		{
			static REL::Relocation<float*> data{ REL::VariantID(546747, 2663480, 0x37759FC) };  // VR: checked
			return *data;
		}

		// members
		float                           cameraTimer;     // 138
		float                           cameraMinTimer;  // 13C
		BSSimpleList<BGSCameraShot*>*   cameraList;      // 140 - cameraPath's shots
		BGSCameraShot*                  cameraShot;      // 148
		BGSCameraShot*                  lastCameras[4];  // 150
		ImageSpaceModifierInstanceForm* imageSpaceMod;   // 170
		NiPointer<Actor>                dialoguePlayer;  // 178
		NiPointer<TESObjectREFR>        dialogueTarget;  // 180
		// RENAMED: speaker and target were unk170[3] and [4]; unk198 is unk170[5] to [12].
		NiPointer<TESObjectREFR> speaker;                       // 188 - the scene's last speaker (UpdateActorsAndAction)
		NiPointer<TESObjectREFR> target;                        // 190 - the one it speaks to
		NiPointer<TESObjectREFR> dialoguePrimary;               // 198
		NiPointer<TESObjectREFR> dialogueEventCameraRef;        // 1A0
		NiPointer<TESObjectREFR> dialogueEventCameraTargetRef;  // 1A8
		NiPointer<NiNode>        dialogueMidLookAt;             // 1B0
		NiPointer<NiNode>        dialogueMidGround;             // 1B8
		float                    playbackTimer;                 // 1C0
		float                    nextSceneTimer;                // 1C4
		BGSCameraPath*           cameraPath;                    // 1C8
		std::int32_t             dialogueCameraAction;          // 1D0
		std::int32_t             dialogueNewCameraAction;       // 1D4
		float                    dialoguePathMaxTime;           // 1D8 - BGSCameraPathManager::GetCameraPathToPlay clears it
		BGSCameraPath*           forceCameraPath;               // 1E0
		std::uint32_t            unk1E8;                        // 1E8
		std::uint32_t            shootActionsAvailable;         // 1EC
		std::uint32_t            shootActionsPlayed;            // 1F0
		NiPoint3                 cameraRotation;                // 1F4 - this and the next two: the same three settings' values when made
		NiPoint3                 cameraTranslation;             // 200
		NiPoint3                 cameraStartingPosition;        // 20C
		bool                     playerControlsReenabled;       // 218
		bool                     playerOpening;                 // 219 - a setting's value
		bool                     changeSpeakerAndListener;      // 21A
		bool                     enteredFromFirstPerson;        // 21B
		bool                     unk21C;                        // 21C - true when made
		bool                     playingEventCamera;            // 21D
	};
	static_assert(offsetof(DialogueCameraState, speaker) == 0x188);
	static_assert(sizeof(DialogueCameraState) == 0x220);

	class __declspec(novtable) TESCamera
	{
	public:
		static constexpr auto RTTI{ RTTI::TESCamera };
		static constexpr auto VTABLE{ VTABLE::TESCamera };

		virtual ~TESCamera();  // 00

		// add
		virtual void SetCameraRoot(NiNode* a_cameraRoot);                 // 01
		virtual void SetEnabled(bool a_enabled) { enabled = a_enabled; }  // 02
		virtual void Update();                                            // 03

		// Sets a_root to cameraRoot; false when there is none.
		bool GetCameraRoot(NiPointer<NiNode>& a_root)
		{
			using func_t = decltype(&TESCamera::GetCameraRoot);
			static REL::Relocation<func_t> func{ REL::RelocationID(261092, 2214738) };  // VR: tested
			return func(this, a_root);
		}

		// members
		BSTPoint2<float>                rotationInput;     // 08
		BSTPoint3<float>                translationInput;  // 10
		float                           zoomInput;         // 1C
		NiPointer<NiNode>               cameraRoot;        // 20
		BSTSmartPointer<TESCameraState> currentState;      // 28
		bool                            enabled;           // 30
	};
	static_assert(sizeof(TESCamera) == 0x38);

	class __declspec(novtable) PlayerCamera :
		public TESCamera,                             // 000
		public BSInputEventReceiver,                  // 038
		public BSTEventSink<IdleInputEvent>,          // 048
		public BSTEventSink<UserEventEnabledEvent>,   // 050
		public BSTEventSink<OtherEventEnabledEvent>,  // 058
		public BSTSingletonSDM<PlayerCamera>          // 060
	{
	public:
		static constexpr auto RTTI{ RTTI::PlayerCamera };
		static constexpr auto VTABLE{ VTABLE::PlayerCamera };

		[[nodiscard]] static PlayerCamera* GetSingleton()
		{
			static REL::Relocation<PlayerCamera**> singleton{ REL::RelocationID(1171980, 2688801, 1171980, 4796065) };  // VR: tested
			return *singleton;
		}

		[[nodiscard]] BSTSmartPointer<TESCameraState> GetState(CameraState a_state) const
		{
			return cameraStates[a_state];
		}

		template <class T>
		[[nodiscard]] BSTSmartPointer<T> GetState() const  //
			requires(std::derived_from<T, TESCameraState>)
		{
			return BSTSmartPointer{ static_cast<T*>(cameraStates[T::STATE].get()) };
		}

		TESCameraState* PopState()
		{
			using func_t = decltype(&PlayerCamera::PopState);
			static REL::Relocation<func_t> func{ REL::RelocationID(120998, 2248424) };
			return func(this);
		}

		TESCameraState* PushState(CameraState a_state)
		{
			using func_t = decltype(&PlayerCamera::PushState);
			static REL::Relocation<func_t> func{ REL::RelocationID(746523, 2248422) };
			return func(this, a_state);
		}

		void ToggleFreeCameraMode(bool a_freezeTime)
		{
			using func_t = decltype(&PlayerCamera::ToggleFreeCameraMode);
			static REL::Relocation<func_t> func{ REL::RelocationID(224913, 2248368) };
			return func(this, a_freezeTime);
		}

		/**
		 * Whether the console's tfxc (ToggleFXCam) has the FX camera on. The console's tfc refuses to toggle the free
		 * camera while it is. The name is FO4-CommonLib's: the engine has only the global k_FXCamIsActive.
		 */
		[[nodiscard]] static bool IsFXCameraActive()
		{
			static REL::Relocation<bool*> active{ REL::RelocationID(511737, 2691986, 511737, 4799279) };  // VR: tested
			return *active;
		}

		void SetState(TESCameraState* a_newstate) const
		{
			using func_t = decltype(&PlayerCamera::SetState);
			static REL::Relocation<func_t> func{ REL::RelocationID(858847, 2214742) };
			return func(this, a_newstate);
		}

		void StartFurnitureMode(TESObjectREFR* a_furniture)
		{
			using func_t = decltype(&PlayerCamera::StartFurnitureMode);
			static REL::Relocation<func_t> func{ REL::RelocationID(10202, 2248373) };
			return func(this, a_furniture);
		}

		void StartPipboyMode(bool a_forcePipboyModeCamera)
		{
			using func_t = decltype(&PlayerCamera::StartPipboyMode);
			static REL::Relocation<func_t> func{ REL::RelocationID(998069, 2248358) };
			return func(this, a_forcePipboyModeCamera);
		}

		void StopPipboyMode()
		{
			using func_t = decltype(&PlayerCamera::StopPipboyMode);
			static REL::Relocation<func_t> func{ REL::RelocationID(811954, 2248359) };
			return func(this);
		}

		bool QCameraEquals(CameraState a_state)
		{
			using func_t = decltype(&PlayerCamera::QCameraEquals);
			static REL::Relocation<func_t> func{ REL::RelocationID(839543, 2248421) };
			return func(this, a_state);
		}

		[[nodiscard]] BSTSmartPointer<TESCameraState> GetCameraCurrentState() const { return currentState; }

		// Where the camera is, or was when it was last asked for in this frame. False without a camera target.
		bool GetCameraPosition(NiPoint3& a_position, bool a_addPlayerPos) const
		{
			using func_t = decltype(&PlayerCamera::GetCameraPosition);
			static REL::Relocation<func_t> func{ REL::RelocationID(1574794, 2248334) };  // VR: tested
			return func(this, a_position, a_addPlayerPos);
		}

		// f4sevr-port: reverse lookup of a TESCameraState* pointer to its enum index.
		// Inlined from f4sevr SDK GameCamera.cpp:6 (just iterates cameraStates[]).
		// Returns -1 if the pointer isn't one of the registered states.
		[[nodiscard]] std::int32_t GetCameraStateId(const TESCameraState* a_state) const noexcept
		{
			for (std::int32_t i = 0; i < CameraStates::kTotal; ++i) {
				if (cameraStates[i].get() == a_state) {
					return i;
				}
			}
			return -1;
		}

		// The first-person FOV setting while the first-person state is current, else the world FOV setting.
		[[nodiscard]] float GetDefaultFOV() const
		{
			using func_t = decltype(&PlayerCamera::GetDefaultFOV);
			static REL::Relocation<func_t> func{ REL::RelocationID(1287375, 2248397) };  // VR: tested
			return func(this);
		}

		/**
		* worldFOV, plus fovAdjustCurrent while adjustFOV is set and, unless the engine's check (og 373249) says so,
		* fovAnimatorAdjust as well.
		*/
		[[nodiscard]] float GetAdjustedWorldFOV()
		{
			using func_t = decltype(&PlayerCamera::GetAdjustedWorldFOV);
			static REL::Relocation<func_t> func{ REL::RelocationID(1021253, 2248398) };  // VR: tested
			return func(this);
		}

		// CHANGED: static, as the engine's function takes no camera. Gives a_ref's collision a_group again (queued),
		// keeping its layer.
		static void RestoreReferenceCollisionGroup(TESObjectREFR& a_ref, std::uint32_t a_group)
		{
			using func_t = decltype(&PlayerCamera::RestoreReferenceCollisionGroup);
			static REL::Relocation<func_t> func{ REL::RelocationID(946472, 2248416) };  // VR: tested
			return func(a_ref, a_group);
		}

		void SetCameraOverride(bool a_override)
		{
			using func_t = decltype(&PlayerCamera::SetCameraOverride);
			static REL::Relocation<func_t> func{ REL::RelocationID(1418633, 2248407) };  // VR: verified
			return func(this, a_override);
		}

		// Sets cameraTarget to a_actor's handle; null changes nothing.
		void SetCameraTarget(Actor* a_actor)
		{
			using func_t = decltype(&PlayerCamera::SetCameraTarget);
			static REL::Relocation<func_t> func{ REL::RelocationID(569026, 2248403) };  // VR: tested
			return func(this, a_actor);
		}

		// Sets fovAdjustTarget; with a_seconds above 0 the rate fovAdjustPerSec that reaches it then, else fovAdjustCurrent at once.
		void SetFOVAdjust(float a_target, float a_seconds)
		{
			using func_t = decltype(&PlayerCamera::SetFOVAdjust);
			static REL::Relocation<func_t> func{ REL::VariantID(1100956, 2248401, 0x12CEA80) };  // VR: tested
			return func(this, a_target, a_seconds);
		}

		// CHANGED: static, as the engine's function takes no camera. Moves a_ref's collision into the camera caster's
		// collision group (queued) and returns the group it had, 0xFFFFFFFF when it has no 3D.
		static std::uint32_t SetReferenceCollisionGroupToCamera(TESObjectREFR& a_ref)
		{
			using func_t = decltype(&PlayerCamera::SetReferenceCollisionGroupToCamera);
			static REL::Relocation<func_t> func{ REL::RelocationID(601180, 2248415) };  // VR: tested
			return func(a_ref);
		}

		/**
		 * Leaves the vanity state for the one PopState gives. In VR PopState gives none while the headset runs, and SetState does
		 * nothing without one: the camera stays in the state.
		 */
		void StopAutoVanityMode()
		{
			using func_t = decltype(&PlayerCamera::StopAutoVanityMode);
			static REL::Relocation<func_t> func{ REL::RelocationID(760254, 2248418) };  // VR: checked
			return func(this);
		}

		/**
		 * Whether the player can activate things from the current camera state: first person (and, on VR, the VR
		 * state), third person while not mounted, and the mount's camera.
		 */
		[[nodiscard]] bool CanActivateObjects() const
		{
			using func_t = decltype(&PlayerCamera::CanActivateObjects);
			static REL::Relocation<func_t> func{ REL::VariantID(1180376, 2248404, 0x12CEB30) };  // VR: tested
			return func(this);
		}

		/**
		 * Whether the player character may turn with the camera in the current camera state.
		 */
		[[nodiscard]] bool AllowCharacterRotation()
		{
			using func_t = decltype(&PlayerCamera::AllowCharacterRotation);
			static REL::Relocation<func_t> func{ REL::RelocationID(535441, 2248414) };  // VR: checked
			return func(this);
		}

		/**
		 * The first person FOV with the FOV adjustment added while adjustFOV is set:
		 * firstPersonFOV + fovAnimatorAdjust + fovAdjustCurrent.
		 */
		[[nodiscard]] float GetAdjusted1stPersonFOV() const
		{
			using func_t = decltype(&PlayerCamera::GetAdjusted1stPersonFOV);
			static REL::Relocation<func_t> func{ REL::RelocationID(50495, 2248399) };  // VR: tested
			return func(this);
		}

		/**
		 * The third person camera's eye height: its camera node's local z times the player's scale
		 * (TESObjectREFR::GetScale), or 120 without the node.
		 */
		[[nodiscard]] float Get3rdPersonCameraEyeHeight() const
		{
			using func_t = decltype(&PlayerCamera::Get3rdPersonCameraEyeHeight);
			static REL::Relocation<func_t> func{ REL::RelocationID(749356, 2248337) };  // VR: tested
			return func(this);
		}

		/**
		 * The camera's physics body in physicsWorld (cameraBodyID's), read under the world's lock; null without one.
		 */
		[[nodiscard]] hknpBody* GetBody() const
		{
			using func_t = decltype(&PlayerCamera::GetBody);
			static REL::Relocation<func_t> func{ REL::VariantID(412716, 2248394, 0x12CE210) };  // VR: tested
			return func(this);
		}

		/**
		 * Passes a_drawn to the third person camera state's ProcessWeaponDrawnChange, or to the mount's camera
		 * state's while the player rides.
		 */
		void ProcessWeaponDrawnChange(bool a_drawn)
		{
			using func_t = decltype(&PlayerCamera::ProcessWeaponDrawnChange);
			static REL::Relocation<func_t> func{ REL::VariantID(368524, 2248406, 0x12CECF0) };  // VR: tested
			return func(this, a_drawn);
		}

		/**
		 * When savedCollidedActor resolves: fades that actor back in (Actor::FadeIn) if savedFadeOutCloseActors is
		 * set, clears the handle and sets curPlayerVisible to 1.
		 */
		void RestoreCollidedActorFade()
		{
			using func_t = decltype(&PlayerCamera::RestoreCollidedActorFade);
			static REL::Relocation<func_t> func{ REL::RelocationID(527688, 2248410) };  // VR: tested
			return func(this);
		}

		/**
		 * Makes the first person state current (SetState) when the player is the camera target (a mount as target goes
		 * back to the player), the state isn't current, the POV may change and the dialogue camera doesn't keep it.
		 * VR returns at once while the game's IVRSystem pointer is set, as it is in VR play.
		 */
		void Set1stPerson()
		{
			using func_t = decltype(&PlayerCamera::Set1stPerson);
			static REL::Relocation<func_t> func{ REL::VariantID(469078, 2248339, 0x12CC060) };  // VR: tested
			return func(this);
		}

		/**
		 * Sets the first person state's pitch override flag (FirstPersonState +0x81).
		 */
		void Set1stPersonCameraPitchOverride(bool a_override)
		{
			using func_t = decltype(&PlayerCamera::Set1stPersonCameraPitchOverride);
			static REL::Relocation<func_t> func{ REL::RelocationID(447852, 2248408) };  // VR: tested
			return func(this, a_override);
		}

		/**
		 * Sets zeroOutPitch; setting it also restarts the pitch's return to zero from the camera target's looking
		 * angle (timeInPitchZero 0, originalPitchToZero).
		 */
		void SetZeroOutPitch(bool a_zeroOut)
		{
			using func_t = decltype(&PlayerCamera::SetZeroOutPitch);
			static REL::Relocation<func_t> func{ REL::VariantID(1325381, 2248409, 0x12CEDC0) };  // VR: tested
			return func(this, a_zeroOut);
		}

		/**
		 * Pushes the auto vanity state (PushState) unless it is current or the POV can't change. VR's PushState does
		 * nothing while the game's IVRSystem pointer is set, as it is in VR play. For a player on a mount it also stores the
		 * mount's handle in the camera (+0x64).
		 */
		void StartAutoVanityMode()
		{
			using func_t = decltype(&PlayerCamera::StartAutoVanityMode);
			static REL::Relocation<func_t> func{ REL::RelocationID(853233, 2248417) };  // VR: verified
			return func(this);
		}

		/**
		 * Starts the dialogue camera while the player is the camera target: pushes the dialogue state (PushState;
		 * 1.10.163 inlines it). Its opening is played unless a_isResume is set. VR's PushState
		 * does nothing while the game's IVRSystem pointer is set, as it is in VR play.
		 */
		void StartDialogueMode(bool a_isResume)
		{
			using func_t = decltype(&PlayerCamera::StartDialogueMode);
			static REL::Relocation<func_t> func{ REL::VariantID(424877, 2248366, 0x12CCAA0) };  // VR: tested
			return func(this, a_isResume);
		}

		/**
		 * Sets heading from the camera target and the current state.
		 */
		void UpdateCameraHeading()
		{
			using func_t = decltype(&PlayerCamera::UpdateCameraHeading);
			static REL::Relocation<func_t> func{ REL::RelocationID(1360289, 2248338) };  // VR: tested
			return func(this);
		}

		void UpdateTargetLooking()
		{
			using func_t = decltype(&PlayerCamera::UpdateTargetLooking);
			static REL::Relocation<func_t> func{ REL::RelocationID(1087085, 2248405) };  // VR: tested
			return func(this);
		}

		/**
		 * Writes the camera to a save (PlayerCharacter::SaveGame calls it): its own fields and state stack, then each
		 * camera state's TESCameraState::SaveGame.
		 */
		void SaveGame(BGSSaveFormBuffer* a_buffer)
		{
			using func_t = decltype(&PlayerCamera::SaveGame);
			static REL::Relocation<func_t> func{ REL::VariantID(168565, 2248411, 0x12CEEF0) };  // VR: checked
			return func(this, a_buffer);
		}

		/**
		 * Reads what SaveGame wrote: the camera's fields, each camera state's TESCameraState::LoadGame, then the
		 * current state (SetState). In VR the two fields of view are the settings' instead of the save's
		 * (fDefaultWorldFOV:Display, fDefault1stPersonFOV:Display).
		 */
		void LoadGame(BGSLoadFormBuffer* a_buffer)
		{
			using func_t = decltype(&PlayerCamera::LoadGame);
			static REL::Relocation<func_t> func{ REL::VariantID(617926, 2248412, 0x12CF4E0) };  // VR: checked
			return func(this, a_buffer);
		}

		/**
		 * Puts the camera back before a save loads: each camera state's TESCameraState::Revert, then the default
		 * state (SetState).
		 */
		void Revert(BGSLoadFormBuffer* a_buffer)
		{
			using func_t = decltype(&PlayerCamera::Revert);
			static REL::Relocation<func_t> func{ REL::VariantID(44384, 2248413, 0x12CF910) };  // VR: checked
			return func(this, a_buffer);
		}

		/**
		 * When the player changes cells: moves the camera's physics body (cameraBodyID) from physicsWorld into
		 * a_newCell's world, then places it (UpdateCameraRigidBodyPos). Nothing for a null a_newCell or the same world;
		 * a_oldCell isn't read.
		 */
		void MovePhysicsBodyToWorld(TESObjectCELL* a_oldCell, TESObjectCELL* a_newCell)
		{
			using func_t = decltype(&PlayerCamera::MovePhysicsBodyToWorld);
			static REL::Relocation<func_t> func{ REL::VariantID(758667, 2248395, 0x12CE290) };  // VR: checked
			return func(this, a_oldCell, a_newCell);
		}

		/**
		 * Moves the camera's physics body to the place of the actor the camera follows (cameraTarget) and stops it, under
		 * physicsWorld's lock; nothing without a body.
		 * PlayerCharacter::PositionPlayer calls it.
		 */
		void UpdateCameraRigidBodyPos()
		{
			using func_t = decltype(&PlayerCamera::UpdateCameraRigidBodyPos);
			static REL::Relocation<func_t> func{ REL::RelocationID(516861, 2248396) };  // VR: checked
			return func(this);
		}

		/**
		 * Switches to the first person state, or to the dialogue camera while that one can run. Nothing while the camera follows somebody
		 * else than the player or his mount, and on FO4VR while the headset runs (VROpenVR::GetVRSystem).
		 */
		void Force1stPerson()
		{
			using func_t = decltype(&PlayerCamera::Force1stPerson);
			static REL::Relocation<func_t> func{ REL::RelocationID(110083, 2248340) };  // VR: checked
			return func(this);
		}

		/**
		 * Switches to the third person state, or to the dialogue camera while that one can run. On FO4VR it does nothing while the headset
		 * runs (VROpenVR::GetVRSystem).
		 */
		void Force3rdPerson()
		{
			using func_t = decltype(&PlayerCamera::Force3rdPerson);
			static REL::Relocation<func_t> func{ REL::RelocationID(162201, 2248348) };  // VR: checked
			return func(this);
		}

		/**
		 * Where the first person state has the camera, whichever state is current; (0, 0, 0) without that state.
		 */
		void Get1stPersonCameraPosition(NiPoint3& a_position)
		{
			using func_t = decltype(&PlayerCamera::Get1stPersonCameraPosition);
			static REL::Relocation<func_t> func{ REL::RelocationID(1374115, 2248335) };  // VR: tested
			return func(this, a_position);
		}

		/**
		 * Switches to the bleedout camera, unless it is current.
		 */
		void StartBleedoutMode()
		{
			using func_t = decltype(&PlayerCamera::StartBleedoutMode);
			static REL::Relocation<func_t> func{ REL::RelocationID(512200, 2248380) };  // VR: checked
			return func(this);
		}

		/**
		 * Goes from the bleedout camera back to the state before it, at once or with a transition. Nothing in another state.
		 */
		void StopBleedoutMode(bool a_instant)
		{
			using func_t = decltype(&PlayerCamera::StopBleedoutMode);
			static REL::Relocation<func_t> func{ REL::RelocationID(857699, 2248381) };  // VR: checked
			return func(this, a_instant);
		}

		/**
		 * Fades out the actor the camera at a_position is too near to; a_actor is the one faded, in and out.
		 */
		void CollideAndFadeOutActor(const NiPoint3& a_position, Actor*& a_actor, bool a_fadeOutCloseActors)
		{
			using func_t = decltype(&PlayerCamera::CollideAndFadeOutActor);
			static REL::Relocation<func_t> func{ REL::RelocationID(202079, 2248393) };  // VR: checked
			return func(this, a_position, a_actor, a_fadeOutCloseActors);
		}

		/**
		 * Goes to third person for a while and remembers the state left: PopState gives it, for SetState to put back. Nothing in VR,
		 * which has no third person.
		 */
		void StartTempForced3rdPerson()
		{
			using func_t = decltype(&PlayerCamera::StartTempForced3rdPerson);
			static REL::Relocation<func_t> func{ REL::RelocationID(441577, 2248345) };  // VR: tested
			return func(this);
		}

		/**
		 * Whether the camera is in its furniture state, or goes back to it later.
		 */
		[[nodiscard]] bool IsInFurnitureMode() const
		{
			using func_t = decltype(&PlayerCamera::IsInFurnitureMode);
			static REL::Relocation<func_t> func{ REL::VariantID(808905, 2248372, 0x12CCE20) };  // VR: tested
			return func(this);
		}

		/**
		 * Goes to the iron sights' camera state, which is what aiming in first person does. The name is FO4-CommonLib's.
		 */
		void StartIronSightsMode()
		{
			using func_t = decltype(&PlayerCamera::StartIronSightsMode);
			static REL::Relocation<func_t> func{ REL::VariantID(290338, 2248370, 0x12CCD50) };  // VR: checked
			return func(this);
		}

		/**
		 * Leaves the iron sights' camera state for the one before it. The name is FO4-CommonLib's.
		 */
		void StopIronSightsMode()
		{
			using func_t = decltype(&PlayerCamera::StopIronSightsMode);
			static REL::Relocation<func_t> func{ REL::VariantID(636194, 2248371, 0x12CCDE0) };  // VR: checked
			return func(this);
		}

		/**
		 * The strength of the camera's shake, 0 when it is still (ShakeCamera).
		 */
		[[nodiscard]] static float& GetShakeStrength()
		{
			static REL::Relocation<float*> data{ REL::VariantID(18401, 2693612, 0x5AB95D0, 4800904) };  // VR: checked
			return *data;
		}

		/**
		 * The seconds the camera's shake has left.
		 */
		[[nodiscard]] static float& GetShakeTime()
		{
			static REL::Relocation<float*> data{ REL::VariantID(919530, 2693613, 0x5AB95D4, 4800905) };  // VR: checked
			return *data;
		}

		/**
		 * The camera's step of a frame: the state it is in, the view and what follows from it. Nothing while it is off
		 * or without a target.
		 */
		void UpdateCamera()
		{
			using func_t = decltype(&PlayerCamera::UpdateCamera);
			static REL::Relocation<func_t> func{ REL::VariantID(779851, 2248327, 0x12CB4E0) };  // VR: checked
			return func(this);
		}

		/**
		 * A camera's rotation with the shake of the moment on it. FO4VR doesn't shake its camera: it returns the
		 * rotation as it is. 1.10.984's code is far from the older one.
		 */
		[[nodiscard]] NiQuaternion ApplyCameraShake(const NiQuaternion& a_rotation)
		{
			using func_t = decltype(&PlayerCamera::ApplyCameraShake);
			static REL::Relocation<func_t> func{ REL::RelocationID(1227829, 2248391) };  // VR: checked
			return func(this, a_rotation);
		}

		// members
		ActorHandle                                                          cameraTarget;                        // 064
		BSTSmallArray<BSTSmartPointer<TESCameraState>, CameraStates::kTotal> tempReturnStates;                    // 068
		BSTSmartPointer<TESCameraState>                                      cameraStates[CameraStates::kTotal];  // 0E0, VR 0E8
		hknpBodyId                                                           cameraBodyID;                        // 148, VR 158
		hkRefPtr<hknpShape>                                                  cameraShape;                         // 150, VR 160
		hkRefPtr<hknpBSWorld>                                                physicsWorld;                        // 158, VR 168
		ActorHandle                                                          savedCollidedActor;                  // 160, VR 170
		ObjectRefHandle                                                      collisionIgnoredReference;           // 164, VR 174
		float                                                                worldFOV;                            // 168, VR 178
		float                                                                firstPersonFOV;                      // 16C, VR 17C
		float                                                                fovAdjustCurrent;                    // 170, VR 180
		float                                                                fovAdjustTarget;                     // 174, VR 184
		float                                                                fovAdjustPerSec;                     // 178, VR 188
		float                                                                fovAnimatorAdjust;                   // 17C, VR 18C
		float                                                                collisionDistPercent;                // 180, VR 190
		float                                                                curPlayerVisible;                    // 184, VR 194
		NiPoint3                                                             bufferedCameraPos;                   // 188, VR 198
		float                                                                heading;                             // 194, VR 1A4
		float                                                                timeInPitchZero;                     // 198, VR 1A8
		float                                                                originalPitchToZero;                 // 19C, VR 1AC
		std::uint32_t                                                        furnitureCollisionGroup;             // 1A0, VR 1B0
		bool                                                                 allowAutoVanityMode;                 // 1A4, VR 1B4
		bool                                                                 bowZoomedIn;                         // 1A5, VR 1B5
		bool                                                                 freeRotationReady;                   // 1A6, VR 1B6
		bool                                                                 cameraPosBuffered;                   // 1A7, VR 1B7
		bool                                                                 zeroOutPitch;                        // 1A8, VR 1B8
		bool                                                                 adjustFOV;                           // 1A9, VR 1B9
		bool                                                                 trailerCameraMode;                   // 1AA, VR 1BA
		bool                                                                 pipboyMode;                          // 1AB, VR 1BB
		bool                                                                 savedFadeOutCloseActors;             // 1AC, VR 1BC
	};
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
	static_assert(offsetof(PlayerCamera, cameraStates) == 0xE8);
	static_assert(offsetof(PlayerCamera, cameraBodyID) == 0x158);
	static_assert(offsetof(PlayerCamera, furnitureCollisionGroup) == 0x1B0);
	static_assert(sizeof(PlayerCamera) == 0x1C0);
#else
	static_assert(offsetof(PlayerCamera, cameraStates) == 0xE0);
	static_assert(offsetof(PlayerCamera, cameraBodyID) == 0x148);
	static_assert(sizeof(PlayerCamera) == 0x1B0);
#endif

	/**
	 * A ThirdPersonState of the engine's.
	 */
	class __declspec(novtable) BleedoutCameraState :
		public ThirdPersonState  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BleedoutCameraState };
		static constexpr auto VTABLE{ VTABLE::BleedoutCameraState };

		// members
		std::uint64_t         pad138;             // 138
		NiMatrix3             rotationMatrix;     // 140
		float                 zoom;               // 170
		float                 pitch;              // 174
		float                 yaw;                // 178 - from the actor's own heading, with useCurrentHeading
		float                 randomHeading;      // 17C - picked when the state begins
		NiPointer<NiAVObject> lookAtBodyPart;     // 180 - the body part the camera looks at
		BSSoundHandle         activeSound;        // 188
		bool                  useCurrentHeading;  // 190 - false: randomHeading
		std::uint8_t          pad191[0xF];        // 191
	};
	static_assert(sizeof(BleedoutCameraState) == 0x1A0);

	/**
	 * A ThirdPersonState of the engine's.
	 */
	class __declspec(novtable) FurnitureCameraState :
		public ThirdPersonState  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::FurnitureCameraState };
		static constexpr auto VTABLE{ VTABLE::FurnitureCameraState };

		// members
		float    originalSittingHeading;    // 138
		NiPoint3 focusTranslate;            // 13C - set for a workbench
		float    zoom;                      // 148
		float    pitch;                     // 14C
		float    yaw;                       // 150
		bool     ignoreFurnitureEnterStop;  // 154
		bool     useCurrentHeading;         // 155 - at a workbench
		bool     previousAllowAutoVanity;   // 156 - put back when the state ends
	};
	static_assert(sizeof(FurnitureCameraState) == 0x158);

	/**
	 * A ThirdPersonState of the engine's.
	 */
	class __declspec(novtable) HorseCameraState :
		public ThirdPersonState  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::HorseCameraState };
		static constexpr auto VTABLE{ VTABLE::HorseCameraState };

		// members
		ActorHandle mount;             // 138
		float       lastHorseHeading;  // 13C
		bool        atMaxHorseAngle;   // 140
	};
	static_assert(sizeof(HorseCameraState) == 0x148);

	/**
	 * A TESCameraState of the engine's.
	 */
	class __declspec(novtable) AutoVanityState :
		public TESCameraState  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::AutoVanityState };
		static constexpr auto VTABLE{ VTABLE::AutoVanityState };

		// members
		float autoVanityRotation;  // 28 - radians, turned at each update
	};
	static_assert(sizeof(AutoVanityState) == 0x30);

	/**
	 * A TESCameraState of the engine's.
	 */
	class __declspec(novtable) IronSightsState :
		public TESCameraState  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::IronSightsState };
		static constexpr auto VTABLE{ VTABLE::IronSightsState };

		// members
		NiAVObject* cameraObject;  // 28 - GetRotation gives its world rotation
	};
	static_assert(sizeof(IronSightsState) == 0x30);

	/**
	 * A TESCameraState of the engine's.
	 */
	class __declspec(novtable) PlayerCameraTransitionState :
		public TESCameraState  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::PlayerCameraTransitionState };
		static constexpr auto VTABLE{ VTABLE::PlayerCameraTransitionState };

		// members
		std::uint64_t                   startTime;         // 28
		std::uint32_t                   duration;          // 30
		BSTSmartPointer<TESCameraState> startState;        // 38
		BSTSmartPointer<TESCameraState> endState;          // 40
		std::uint32_t                   interpolation;     // 48 - how the way between the two is timed
		bool                            updateStartState;  // 4C
		bool                            updateEndState;    // 4D
	};
	static_assert(sizeof(PlayerCameraTransitionState) == 0x50);

	/**
	 * A TESCameraState of the engine's.
	 */
	class __declspec(novtable) TweenMenuCameraState :
		public TESCameraState  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::TweenMenuCameraState };
		static constexpr auto VTABLE{ VTABLE::TweenMenuCameraState };

		// members
		NiQuaternion initialRotation;       // 28
		float        initialFOV;            // 38
		NiPoint2     currentAddedRotation;  // 3C
		NiPoint2     targetAddedRotation;   // 44
		float        currentAddedFOV;       // 4C
		float        targetAddedFOV;        // 50
		bool         endingState;           // 54
	};
	static_assert(sizeof(TweenMenuCameraState) == 0x58);

	/**
	 * A TESCameraState of the engine's.
	 */
	class __declspec(novtable) VATSCameraState :
		public TESCameraState  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::VATSCameraState };
		static constexpr auto VTABLE{ VTABLE::VATSCameraState };

		// members
		void*       collisionRig;                  // 28 - a CameraCollisionRig
		NiPoint3    vatsRotation;                  // 30
		NiPoint3    vatsTranslation;               // 3C
		NiAVObject* previousCameraLocationObject;  // 48
		float       collisionAdjustment[4];        // 50 - a spring's state
	};
	static_assert(sizeof(VATSCameraState) == 0x60);

	class CameraCaster
	{
	public:
		/**
		 * Casts a sphere from a_start to a_end, as the third person camera does to stay out of walls. On a hit a_end moves to
		 * where the sphere stops, and a_actor is the actor it hit, if any.
		 */
		[[nodiscard]] static bool Pick(bhkWorld* a_world, const NiPoint3& a_start, NiPoint3& a_end, Actor*& a_actor, float a_radius)
		{
			using func_t = decltype(&CameraCaster::Pick);
			static REL::Relocation<func_t> func{ REL::RelocationID(295466, 2214659) };  // VR: tested
			return func(a_world, a_start, a_end, a_actor, a_radius);
		}
	};
	static_assert(std::is_empty_v<CameraCaster>);

	/**
	 * Shakes the player's camera, less the farther a_source is. VR's function is empty: nothing shakes there.
	 */
	inline void ShakeCamera(float a_strength, const NiPoint3& a_source, float a_duration, float a_distanceMult)
	{
		using func_t = decltype(&ShakeCamera);
		static REL::Relocation<func_t> func{ REL::RelocationID(758209, 2214730) };  // VR: checked
		return func(a_strength, a_source, a_duration, a_distanceMult);
	}

	/**
	 * The camera shake of this frame: its strength, 0 without one, and the turn its animation has made in a_time.
	 * It counts the shake's time down, so the camera's own update is the one to call it.
	 */
	[[nodiscard]] inline float GetCameraShake(float a_time, NiMatrix3& a_rotation)
	{
		using func_t = decltype(&GetCameraShake);
		static REL::Relocation<func_t> func{ REL::VariantID(1355420, 2214731, 0x81E400) };  // VR: checked
		return func(a_time, a_rotation);
	}
}
