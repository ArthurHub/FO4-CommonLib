#pragma once

#include "RE/Bethesda/BSTEvent.h"
#include "RE/Bethesda/Events.h"
#include "RE/Bethesda/HUDModes.h"
#include "RE/NetImmerse/NiMatrix3.h"
#include "RE/NetImmerse/NiPoint.h"

namespace RE
{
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
		inline bool SwitchToPowerArmor(Actor& a_actor, TESObjectREFR* a_furniture, bool a_unk)
		{
			using func_t = decltype(&SwitchToPowerArmor);
			static REL::Relocation<func_t> func{ REL::RelocationID(1187476, 2219442) };  // VR: tested
			return func(a_actor, a_furniture, a_unk);
		}

		/**
		 * The frame's side of leaving a loaded power armor frame: moves the armor back into it. a_processType is the actor's
		 * process level (4: the actor's own); above 1 it also runs the actor's side. It leaves ExtraPowerArmor to the caller,
		 * so alone it doesn't take a high-process actor (the player) out: the player's exit is SwitchFromPowerArmorStart.
		 */
		inline void SwitchFromPowerArmorFurnitureLoaded(Actor& a_actor, std::uint32_t a_processType)
		{
			using func_t = decltype(&SwitchFromPowerArmorFurnitureLoaded);
			static REL::Relocation<func_t> func{ REL::RelocationID(1150710, 2219448) };  // VR: tested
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
			static REL::Relocation<func_t> func{ REL::VariantID(19066, 2248876, 0x12FD820) };  // VR: tested (VR's own version: the image-space trigger moved into a helper)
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
}
