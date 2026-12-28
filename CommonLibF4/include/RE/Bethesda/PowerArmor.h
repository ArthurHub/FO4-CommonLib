#pragma once

#include "RE/Bethesda/BSTEvent.h"
#include "RE/Bethesda/Events.h"
#include "RE/Bethesda/HUDModes.h"
#include "RE/NetImmerse/NiMatrix3.h"
#include "RE/NetImmerse/NiPoint.h"

namespace RE
{
	class TESObjectREFR;
	class Actor;

	class BGSSoundCategorySnapshot;
	class BGSSoundDescriptorForm;
	class TESCombatStyle;
	class TESFurniture;
	class TESObjectARMO;
	class TESObjectLIGH;
	class TESObjectWEAP;
	class TESRace;

	namespace ExitPowerArmor
	{
		struct Event;
	}

	namespace ExitTerminalInPowerArmor
	{
		struct Event;
	}

	namespace PreloadPowerArmor
	{
		struct Event;
	}

	namespace PowerArmor
	{
		[[nodiscard]] inline bool ActorInPowerArmor(const Actor& a_actor)
		{
			using func_t = decltype(&ActorInPowerArmor);
			static REL::Relocation<func_t> func{ REL::RelocationID(1176757, 2219437) };
			return func(a_actor);
		}

		// Puts the actor into the power armor frame a_furniture, as entering it does.
		inline bool SwitchToPowerArmor(Actor& a_actor, TESObjectREFR* a_furniture, bool a_fromFurnitureEnter)
		{
			using func_t = decltype(&SwitchToPowerArmor);
			static REL::Relocation<func_t> func{ REL::RelocationID(1187476, 2219442) };  // VR: checked
			return func(a_actor, a_furniture, a_fromFurnitureEnter);
		}

		/**
		 * The frame's side of leaving a loaded power armor frame: moves the armor back into it. a_processType is the actor's
		 * process level (4: the actor's own); above 1 it also runs the actor's side. It leaves ExtraPowerArmor to the caller,
		 * so alone it doesn't take a high-process actor (the player) out: the player's exit is SwitchFromPowerArmorStart.
		 */
		inline void SwitchFromPowerArmorFurnitureLoaded(Actor& a_actor, std::uint32_t a_processType)
		{
			using func_t = decltype(&SwitchFromPowerArmorFurnitureLoaded);
			static REL::Relocation<func_t> func{ REL::RelocationID(1150710, 2219448) };  // VR: checked
			return func(a_actor, a_processType);
		}

		[[nodiscard]] inline bool PlayerInPowerArmor()
		{
			auto PlayerCharacter = PlayerCharacter::GetSingleton();
			return PlayerCharacter ? ActorInPowerArmor(*PlayerCharacter) : false;
		}

		[[nodiscard]] inline BGSKeyword* GetArmorKeyword()
		{
			using func_t = decltype(&GetArmorKeyword);
			static REL::Relocation<func_t> func{ REL::RelocationID(961172, 2194743) };
			return func();
		}

		[[nodiscard]] inline BGSKeyword* GetBatteryKeyword()
		{
			using func_t = decltype(&GetBatteryKeyword);
			static REL::Relocation<func_t> func{ REL::RelocationID(1493537, 2194740) };
			return func();
		}

		[[nodiscard]] inline TESAmmo* GetDefaultBatteryObject()
		{
			using func_t = decltype(&GetDefaultBatteryObject);
			static REL::Relocation<func_t> func{ REL::RelocationID(1279247, 2194761) };
			return func();
		}

		// The power armor default objects below: each returns its form, null when the slot is empty or holds another type.

		[[nodiscard]] inline BGSKeyword* GetLinkedFurnitureKeyword()
		{
			using func_t = decltype(&GetLinkedFurnitureKeyword);
			static REL::Relocation<func_t> func{ REL::RelocationID(615862, 2194739) };  // VR: tested
			return func();
		}

		[[nodiscard]] inline BGSKeyword* GetFurnitureKeyword()
		{
			using func_t = decltype(&GetFurnitureKeyword);
			static REL::Relocation<func_t> func{ REL::RelocationID(788741, 2194741) };  // VR: tested
			return func();
		}

		[[nodiscard]] inline BGSKeyword* GetPipboyLightOverrideKeyword()
		{
			using func_t = decltype(&GetPipboyLightOverrideKeyword);
			static REL::Relocation<func_t> func{ REL::VariantID(83808, 2194742, 0x1F0480) };  // VR: tested
			return func();
		}

		[[nodiscard]] inline BGSKeyword* GetFrameKeyword()
		{
			using func_t = decltype(&GetFrameKeyword);
			static REL::Relocation<func_t> func{ REL::RelocationID(256520, 2194744) };  // VR: tested
			return func();
		}

		[[nodiscard]] inline BGSKeyword* GetPreventCoreStealingKeyword()
		{
			using func_t = decltype(&GetPreventCoreStealingKeyword);
			static REL::Relocation<func_t> func{ REL::RelocationID(1133888, 2194745) };  // VR: tested
			return func();
		}

		[[nodiscard]] inline BGSKeyword* GetPreventArmorDamageKeyword()
		{
			using func_t = decltype(&GetPreventArmorDamageKeyword);
			static REL::Relocation<func_t> func{ REL::VariantID(429019, 2194746, 0x1F0500) };  // VR: tested
			return func();
		}

		[[nodiscard]] inline BGSKeyword* GetPreventExitTriggerKeyword()
		{
			using func_t = decltype(&GetPreventExitTriggerKeyword);
			static REL::Relocation<func_t> func{ REL::RelocationID(1306647, 2194747) };  // VR: tested
			return func();
		}

		[[nodiscard]] inline BGSSoundDescriptorForm* GetBatteryCriticalSound()
		{
			using func_t = decltype(&GetBatteryCriticalSound);
			static REL::Relocation<func_t> func{ REL::VariantID(947454, 2194748, 0x1F05C0) };  // VR: verified
			return func();
		}

		[[nodiscard]] inline BGSSoundDescriptorForm* GetBatteryRechargeSound()
		{
			using func_t = decltype(&GetBatteryRechargeSound);
			static REL::Relocation<func_t> func{ REL::VariantID(242724, 2194749, 0x1F05E0) };  // VR: tested
			return func();
		}

		[[nodiscard]] inline BGSSoundDescriptorForm* GetBatteryDrainSound()
		{
			using func_t = decltype(&GetBatteryDrainSound);
			static REL::Relocation<func_t> func{ REL::VariantID(1120106, 2194750, 0x1F0600) };  // VR: tested
			return func();
		}

		[[nodiscard]] inline BGSSoundDescriptorForm* GetBatteryMaximumSound()
		{
			using func_t = decltype(&GetBatteryMaximumSound);
			static REL::Relocation<func_t> func{ REL::VariantID(415250, 2194751, 0x1F0620) };  // VR: tested
			return func();
		}

		[[nodiscard]] inline BGSSoundDescriptorForm* GetBatteryDepletedSound()
		{
			using func_t = decltype(&GetBatteryDepletedSound);
			static REL::Relocation<func_t> func{ REL::VariantID(1292945, 2194752, 0x1F0640) };  // VR: tested
			return func();
		}

		[[nodiscard]] inline BGSSoundDescriptorForm* GetInteriorHumSound()
		{
			using func_t = decltype(&GetInteriorHumSound);
			static REL::Relocation<func_t> func{ REL::RelocationID(588444, 2194753) };  // VR: tested
			return func();
		}

		[[nodiscard]] inline BGSSoundDescriptorForm* GetBatteryAutoLoadSound()
		{
			using func_t = decltype(&GetBatteryAutoLoadSound);
			static REL::Relocation<func_t> func{ REL::VariantID(1465873, 2194754, 0x1F0680) };  // VR: tested
			return func();
		}

		[[nodiscard]] inline TESRace* GetPowerArmorRace()
		{
			using func_t = decltype(&GetPowerArmorRace);
			static REL::Relocation<func_t> func{ REL::RelocationID(761167, 2194755) };  // VR: tested
			return func();
		}

		[[nodiscard]] inline TESObjectLIGH* GetPipboyLightOverride()
		{
			using func_t = decltype(&GetPipboyLightOverride);
			static REL::Relocation<func_t> func{ REL::VariantID(56135, 2194756, 0x1F06C0) };  // VR: tested
			return func();
		}

		[[nodiscard]] inline TESObjectARMO* GetDefaultFrame()
		{
			using func_t = decltype(&GetDefaultFrame);
			static REL::Relocation<func_t> func{ REL::RelocationID(933667, 2194757) };  // VR: tested
			return func();
		}

		[[nodiscard]] inline TESFurniture* GetDefaultFrameFurniture()
		{
			using func_t = decltype(&GetDefaultFrameFurniture);
			static REL::Relocation<func_t> func{ REL::RelocationID(229072, 2194758) };  // VR: tested
			return func();
		}

		[[nodiscard]] inline ActorValueInfo* GetBatteryDamageRateValue()
		{
			using func_t = decltype(&GetBatteryDamageRateValue);
			static REL::Relocation<func_t> func{ REL::RelocationID(1106443, 2194759) };  // VR: tested
			return func();
		}

		[[nodiscard]] inline TESCombatStyle* GetCombatStyle()
		{
			using func_t = decltype(&GetCombatStyle);
			static REL::Relocation<func_t> func{ REL::RelocationID(401531, 2194760) };  // VR: tested
			return func();
		}

		[[nodiscard]] inline BGSSoundCategorySnapshot* GetInteriorSoundCategorySnapshot()
		{
			using func_t = decltype(&GetInteriorSoundCategorySnapshot);
			static REL::Relocation<func_t> func{ REL::RelocationID(574593, 2194762) };  // VR: tested
			return func();
		}

		[[nodiscard]] inline BGSPerk* GetFusionCoreLaunchPerk()
		{
			using func_t = decltype(&GetFusionCoreLaunchPerk);
			static REL::Relocation<func_t> func{ REL::VariantID(1452084, 2194763, 0x1F07A0) };  // VR: tested
			return func();
		}

		[[nodiscard]] inline TESObjectWEAP* GetFusionCoreLaunchWeapon()
		{
			using func_t = decltype(&GetFusionCoreLaunchWeapon);
			static REL::Relocation<func_t> func{ REL::RelocationID(747478, 2194764) };  // VR: tested
			return func();
		}

		[[nodiscard]] inline bool IsPowerArmorBattery(const TESBoundObject* a_itemData)
		{
			using func_t = decltype(&IsPowerArmorBattery);
			static REL::Relocation<func_t> func{ REL::RelocationID(1012910, 2219422) };
			return func(a_itemData);
		}

		inline void SyncFurnitureVisualsToInventory(TESObjectREFR* a_furniture, bool a_force3DUpdate, BGSInventoryItem* a_tempItemToAdd, bool a_hideCore)
		{
			using func_t = decltype(&SyncFurnitureVisualsToInventory);
			static REL::Relocation<func_t> func{ REL::RelocationID(1078979, 2219453) };
			return func(a_furniture, a_force3DUpdate, a_tempItemToAdd, a_hideCore);
		}

		inline REL::Relocation<SettingT<GameSettingCollection>*> fNewBatteryCapacity{ REL::RelocationID(1134204, 1134204) };

		/**
		 * The first fusion core in the inventory of a frame or its wearer, null without one.
		 */
		[[nodiscard]] inline TESBoundObject* GetBatteryObject(TESObjectREFR& a_ref)
		{
			using func_t = decltype(&GetBatteryObject);
			static REL::Relocation<func_t> func{ REL::RelocationID(559520, 2219462) };  // VR: verified
			return func(a_ref);
		}

		/**
		 * Sets the health of the fusion core of a frame or its wearer; 1 is full. The engine writes to the first
		 * ammunition in the inventory, the core's or another's.
		 */
		inline void ApplyDamageToBatteryItem(TESObjectREFR& a_ref, float a_health)
		{
			using func_t = decltype(&ApplyDamageToBatteryItem);
			static REL::Relocation<func_t> func{ REL::RelocationID(1043966, 2219473) };  // VR: tested
			return func(a_ref, a_health);
		}

		/**
		 * Marks the actor as entering the frame. Unless a_skipPreload, it also loads the armor's 3D ahead and has the camera
		 * ignore the frame.
		 */
		inline void InitiatePowerArmorEnter(Actor& a_actor, TESObjectREFR& a_furniture, bool a_skipPreload)
		{
			using func_t = decltype(&InitiatePowerArmorEnter);
			static REL::Relocation<func_t> func{ REL::RelocationID(1467328, 2219441) };  // VR: tested
			return func(a_actor, a_furniture, a_skipPreload);
		}

		/**
		 * The step of leaving power armor that moves the worn armor, its core and its state from the actor into the frame.
		 * a_processType is the actor's process level (4: the actor's own). Hook it to act on that; it isn't an exit by itself.
		 */
		inline void DoActorToFurnitureSwap(Actor& a_actor, TESObjectREFR& a_furniture, std::uint32_t a_processType)
		{
			using func_t = decltype(&DoActorToFurnitureSwap);
			static REL::Relocation<func_t> func{ REL::RelocationID(1050084, 2219466) };  // VR: checked
			return func(a_actor, a_furniture, a_processType);
		}

		/**
		 * Has an actor in power armor get out of it: its frame is placed in the world, with its owner and links, and the exit's
		 * animation starts. VR takes the player out through a function of its own, without the animation.
		 */
		inline void SwitchFromPowerArmorStart(Actor& a_actor)
		{
			using func_t = decltype(&SwitchFromPowerArmorStart);
			static REL::Relocation<func_t> func{ REL::RelocationID(550299, 2219450) };  // VR: checked
			return func(a_actor);
		}

		/**
		 * The frame armor (the item with the frame keyword) that a_actor wears its power armor on: the one in its inventory while
		 * in power armor, else, and always with a_byRace, the one made for its race; the default frame without either.
		 */
		[[nodiscard]] inline TESObjectARMO* GetPowerArmorArmorObject(Actor& a_actor, bool a_byRace)
		{
			using func_t = decltype(&GetPowerArmorArmorObject);
			static REL::Relocation<func_t> func{ REL::RelocationID(121828, 2219424) };  // VR: tested
			return func(a_actor, a_byRace);
		}

		/**
		 * Brings a frame's visible pieces in line with its inventory after a menu moved a_object to or off it; a plain AddItem or
		 * RemoveItem leaves them as they were. With a_fromContainer false an armor piece is also fitted to the frame's slots.
		 */
		inline void HandleItemTransfer(TESObjectREFR& a_frame, TESBoundObject& a_object, bool a_fromContainer, BSTSmartPointer<ExtraDataList> a_extra)
		{
			using func_t = decltype(&HandleItemTransfer);
			static REL::Relocation<func_t> func{ REL::RelocationID(1525458, 2219433) };  // VR: checked
			return func(a_frame, a_object, a_fromContainer, a_extra);
		}

		/**
		 * Puts the mod that shows a fusion core on the power armor frame the actor wears, or takes it off.
		 */
		inline void AddRemoveBatteryMod(Actor& a_actor, bool a_add)
		{
			using func_t = decltype(&AddRemoveBatteryMod);
			static REL::Relocation<func_t> func{ REL::RelocationID(314618, 2219447) };  // VR: tested
			return func(a_actor, a_add);
		}

		/**
		 * Puts the frame and the pieces the actor carries for his power armor on again, as after a change of their mods.
		 */
		inline void ReEquipArmor(Actor& a_actor)
		{
			using func_t = decltype(&ReEquipArmor);
			static REL::Relocation<func_t> func{ REL::RelocationID(239561, 2219428) };  // VR: tested
			return func(a_actor);
		}

		/**
		 * Gives an actor a save has in power armor its race and its 3D again, and listens for what hits the armor. A load calls it.
		 */
		inline void RestoreAfterLoad(Actor& a_actor)
		{
			using func_t = decltype(&RestoreAfterLoad);
			static REL::Relocation<func_t> func{ REL::VariantID(530371, 2219456, 0x9C2A90) };  // VR: checked
			return func(a_actor);
		}

		/**
		 * Puts the parts a power armor frame holds on its 3D, as that is loaded. Works for a reference with
		 * ExtraPowerArmor data only.
		 */
		inline void HandleFurniture3DLoad(TESObjectREFR& a_ref)
		{
			using func_t = decltype(&HandleFurniture3DLoad);
			static REL::Relocation<func_t> func{ REL::RelocationID(201688, 2219452) };  // VR: checked
			return func(a_ref);
		}

		/**
		 * Puts an actor that has left its power armor back into its own skeleton, once its 3D is loaded. a_process is
		 * the process level it goes on in.
		 */
		inline void SwitchFromPowerArmorActorLoaded(Actor& a_actor, std::uint32_t a_process)
		{
			using func_t = decltype(&SwitchFromPowerArmorActorLoaded);
			static REL::Relocation<func_t> func{ REL::RelocationID(764308, 2219449) };  // VR: checked
			return func(a_actor, a_process);
		}
	}

	class __declspec(novtable) PowerArmorGeometry :
		public SimpleAnimationGraphManagerHolder,       // 00
		public BSTEventSink<PreloadPowerArmor::Event>,  // 18
		public BSTEventSink<ExitPowerArmor::Event>,     // 20
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
		public BSTEventSink<ExitTerminalInPowerArmor::Event>,  // VR 28
#endif
		public BSIntrusiveRefCounted,               // 28, VR 30
		public BSTSingletonSDM<PowerArmorGeometry>  // 2C, VR 34
	{
	public:
		static constexpr auto RTTI{ RTTI::PowerArmorGeometry };
		static constexpr auto VTABLE{ VTABLE::PowerArmorGeometry };

		virtual ~PowerArmorGeometry();  // 00

		// override
		virtual void                 BackgroundTaskFinishedLoading() override;                                                                            // 01
		virtual BSEventNotifyControl ProcessEvent(const PreloadPowerArmor::Event& a_event, BSTEventSource<PreloadPowerArmor::Event>* a_source) override;  // 02
		virtual BSEventNotifyControl ProcessEvent(const ExitPowerArmor::Event& a_event, BSTEventSource<ExitPowerArmor::Event>* a_source) override;        // 03
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
		virtual BSEventNotifyControl ProcessEvent(const ExitTerminalInPowerArmor::Event& a_event, BSTEventSource<ExitTerminalInPowerArmor::Event>* a_source) override;  // 04
#endif

		[[nodiscard]] static PowerArmorGeometry* GetSingleton()
		{
			static REL::Relocation<PowerArmorGeometry**> singleton{ REL::RelocationID(1365745, 2694441, 1365745, 4801732) };
			return *singleton;
		}

		void HidePipboyPAGeometry()
		{
			using func_t = decltype(&PowerArmorGeometry::HidePipboyPAGeometry);
			static REL::Relocation<func_t> func{ REL::RelocationID(976332, 2248877) };
			return func(this);
		}

		void ShowPipboyPAGeometry()
		{
			using func_t = decltype(&PowerArmorGeometry::ShowPipboyPAGeometry);
			static REL::Relocation<func_t> func{ REL::VariantID(19066, 2248876, 0x12FD820) };  // VR: checked (VR's own version: the image-space trigger moved into a helper)
			return func(this);
		}

		/**
		 * Updates the gauges of the power armor's HUD.
		 */
		void UpdatePowerArmorHUD()
		{
			using func_t = decltype(&PowerArmorGeometry::UpdatePowerArmorHUD);
			static REL::Relocation<func_t> func{ REL::RelocationID(1511766, 2248874) };  // VR: checked
			return func(this);
		}

		// members
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
		// moves the overlay as the head turns; the offsets in the comments are PowerArmorGeometry's
		struct OverlayMotion
		{
		public:
			// members
			NiMatrix3     unk00;    // 110
			NiMatrix3     unk30;    // 140
			NiPoint3      unk60;    // 170
			NiPoint3      unk6C;    // 17C
			NiPoint3      unk78;    // 188
			NiPoint3      unk84;    // 194
			float         unk90;    // 1A0
			std::uint32_t unk94;    // 1A4
			float         heading;  // 1A8 - radians; the compass's dials turn by it
		};
		static_assert(sizeof(OverlayMotion) == 0xA0);

		bool                                           pipboyScreenShown;          // VR 035 - pipboyPAGlass and projectedPipboyScreen are attached
		BSTValueEventSink<PipboyLightEvent>            pipboySpotLightEvent;       // VR 038
		BSTValueEventSink<PlayerAmmoCountEvent>        nextAmmoCount;              // VR 050
		BSTValueEventSink<PlayerWeaponReloadEvent>     playerReloaded;             // VR 070
		BSTValueEventSink<CurrentRadsDisplayMagnitude> radsCount;                  // VR 088
		BSTValueEventSink<CurrentRadsPercentOfLethal>  radsPercentOfLethal;        // VR 0A8
		BSTValueEventSink<CurrentRadiationSourceCount> radiationSourceCount;       // VR 0C8
		TESImageSpaceModifier*                         paPipboyEffect;             // VR 0E8
		NiPointer<NiNode>                              helmetRoot;                 // VR 0F0 - "PowerArmorHelmetRoot", paDashDials' parent
		NiPointer<NiNode>                              paDashDials;                // VR 0F8 - the helmet's overlay
		NiPointer<NiNode>                              pipboyPAGlass;              // VR 100
		NiPointer<NiNode>                              projectedPipboyScreen;      // VR 108
		OverlayMotion                                  overlayMotion;              // VR 110
		NiPointer<NiNode>                              compassDials;               // VR 1B0
		NiMatrix3                                      compassDialsRotation;       // VR 1C0 - compassDials' own, before any turn
		bool                                           compassDialsRotationSaved;  // VR 1F0
		BSTArray<void*>                                queued3D;                   // VR 1F8
		HUDModes                                       validHUDModes;              // VR 210
		bool                                           prevShouldBeVisible;        // VR 230
		bool                                           queueInit;                  // VR 231
		bool                                           unk232;                     // VR 232
		bool                                           unk233;                     // VR 233
		bool                                           initialized;                // VR 234
#else
		BSTValueEventSink<PipboyLightEvent>            pipboySpotLightEvent;        // 030
		BSTValueEventSink<PlayerAmmoCountEvent>        nextAmmoCount;               // 048
		BSTValueEventSink<PlayerWeaponReloadEvent>     playerReloaded;              // 068
		BSTValueEventSink<CurrentRadsDisplayMagnitude> radsCount;                   // 080
		BSTValueEventSink<CurrentRadsPercentOfLethal>  radsPercentOfLethal;         // 0A0
		BSTValueEventSink<CurrentRadiationSourceCount> radiationSourceCount;        // 0C0
		TESImageSpaceModifier*                         paPipboyEffect;              // 0E0
		NiPointer<NiNode>                              paDashDials;                 // 0E8
		NiPointer<NiNode>                              pipboyPAGlass;               // 0F0
		NiAVObject*                                    paDashLightSpot;             // 0F8
		NiAVObject*                                    paDashLightScope;            // 100
		NiAVObject*                                    paDashLightAux;              // 108
		NiAVObject*                                    paDash;                      // 110
		NiAVObject*                                    plane;                       // 118
		NiAVObject*                                    compass;                     // 120
		BSTArray<void*>                                queued3D;                    // 128
		HUDModes                                       validHUDModes;               // 140
		float                                          radiationSmoother;           // 160
		NiPointer<NiNode>                              dbHUDRain;                   // 168
		bool                                           hudRain;                     // 170
		bool                                           prevShouldBeVisible;         // 171
		bool                                           powerArmorEmergencyLightOn;  // 172
		bool                                           queueInit;                   // 173
		bool                                           prevIsFirstPerson;           // 174
		bool                                           ammoDirty;                   // 175
		bool                                           initialized;                 // 176
#endif
	};
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
	static_assert(offsetof(PowerArmorGeometry, pipboyScreenShown) == 0x35);
	static_assert(offsetof(PowerArmorGeometry, pipboyPAGlass) == 0x100);
	static_assert(offsetof(PowerArmorGeometry, compassDials) == 0x1B0);
	static_assert(offsetof(PowerArmorGeometry, initialized) == 0x234);
	static_assert(sizeof(PowerArmorGeometry) == 0x240);
#else
	static_assert(sizeof(PowerArmorGeometry) == 0x178);
#endif

	namespace PowerArmor
	{
		/**
		 * A class of the engine's. Its fields are not mapped.
		 */
		class __declspec(novtable) EventHandler :
			public BSTEventSink<TESHitEvent>,           // 00
			public BSTEventSink<TESTriggerEnterEvent>,  // 08
			public BSTEventSink<TESTriggerLeaveEvent>   // 10
		{
		public:
			static constexpr auto RTTI{ RTTI::PowerArmor__EventHandler };
			static constexpr auto VTABLE{ VTABLE::PowerArmor__EventHandler };

			// override (BSTEventSink<TESHitEvent>)
			~EventHandler() override;                                                                                       // 00
			BSEventNotifyControl ProcessEvent(const TESHitEvent& a_event, BSTEventSource<TESHitEvent>* a_source) override;  // 01

			// members
			std::uint8_t unk18[0x10];  // 18
		};
		static_assert(sizeof(EventHandler) == 0x28);
	}
}
