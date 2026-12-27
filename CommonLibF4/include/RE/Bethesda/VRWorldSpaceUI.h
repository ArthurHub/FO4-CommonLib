#pragma once

#include "RE/Bethesda/Events.h"
#include "RE/Bethesda/IMenu.h"

#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
// The world-space interface of Fallout 4 VR: the WS*Model singletons that place a menu's surface in the world, and the
// WS* menus drawn on them. Fallout 4 VR only (not in a build for several runtimes, as WSUIModel), no IDs: each model's constructor (Fallout4VR.exe 1.2.72, run by the
// game's startup 0xD87EF0 on a static object) stores its singleton; each menu registers under its class name, and its
// constructor takes the custom renderer name from its model (WSUIModel::customRendererName) and sets depthPriority 5.
namespace RE
{
	class BSShaderAccumulator;
	class NiCamera;

	class WSBookMenuModel :
		public WSUIModel,                        // 00
		public BSTSingletonSDM<WSBookMenuModel>  // 30
	{
	public:
		[[nodiscard]] static WSBookMenuModel* GetSingleton()
		{
			static REL::Relocation<WSBookMenuModel**> singleton{ REL::VariantOffset(0, 0, 0x5ACC020) };  // VR: tested
			return *singleton;
		}

		// members
		std::uint64_t unk38;  // 38
	};

	class WSButtonBarModel :
		public WSUIModel,                         // 00
		public BSTSingletonSDM<WSButtonBarModel>  // 30
	{
	public:
		[[nodiscard]] static WSButtonBarModel* GetSingleton()
		{
			static REL::Relocation<WSButtonBarModel**> singleton{ REL::VariantOffset(0, 0, 0x5AC9120) };  // VR: tested
			return *singleton;
		}
	};

	class WSCompassModel :
		public WSUIModel,                       // 00
		public BSTSingletonSDM<WSCompassModel>  // 30
	{
	public:
		[[nodiscard]] static WSCompassModel* GetSingleton()
		{
			static REL::Relocation<WSCompassModel**> singleton{ REL::VariantOffset(0, 0, 0x5ACBDC8) };  // VR: tested
			return *singleton;
		}
	};

	class WSContainerModel :
		public WSUIModel,                         // 00
		public BSTSingletonSDM<WSContainerModel>  // 30
	{
	public:
		[[nodiscard]] static WSContainerModel* GetSingleton()
		{
			static REL::Relocation<WSContainerModel**> singleton{ REL::VariantOffset(0, 0, 0x5AC8EB8) };  // VR: tested
			return *singleton;
		}

		// members
		std::uint32_t unk34;  // 34
	};

	class WSCrosshairsModel :
		public WSUIModel,                          // 00
		public BSTSingletonSDM<WSCrosshairsModel>  // 30
	{
	public:
		[[nodiscard]] static WSCrosshairsModel* GetSingleton()
		{
			static REL::Relocation<WSCrosshairsModel**> singleton{ REL::VariantOffset(0, 0, 0x5ACBDE0) };  // VR: tested
			return *singleton;
		}
	};

	class WSDialogueInputModel :
		public WSUIModel,                             // 00
		public BSTSingletonSDM<WSDialogueInputModel>  // 30
	{
	public:
		[[nodiscard]] static WSDialogueInputModel* GetSingleton()
		{
			static REL::Relocation<WSDialogueInputModel**> singleton{ REL::VariantOffset(0, 0, 0x5ACBCA0) };  // VR: tested
			return *singleton;
		}
	};

	class WSEnemyHealthModel :
		public WSUIModel,                           // 00
		public BSTSingletonSDM<WSEnemyHealthModel>  // 30
	{
	public:
		[[nodiscard]] static WSEnemyHealthModel* GetSingleton()
		{
			static REL::Relocation<WSEnemyHealthModel**> singleton{ REL::VariantOffset(0, 0, 0x5ACBDF8) };  // VR: tested
			return *singleton;
		}

		// members
		std::uint64_t unk38;        // 38
		std::byte     unk40[0x20];  // 40
		bool          unk60;        // 60
		std::uint64_t unk68[2];     // 68
		std::uint64_t unk78;        // 78
	};

	class WSExamineMenuModel :
		public WSUIModel,                           // 00
		public BSTSingletonSDM<WSExamineMenuModel>  // 30
	{
	public:
		[[nodiscard]] static WSExamineMenuModel* GetSingleton()
		{
			static REL::Relocation<WSExamineMenuModel**> singleton{ REL::VariantOffset(0, 0, 0x5AC72D0) };  // VR: tested
			return *singleton;
		}

		// members
		std::uint32_t unk34;  // 34
	};

	class WSFavoritesModel :
		public WSUIModel,                         // 00
		public BSTSingletonSDM<WSFavoritesModel>  // 30
	{
	public:
		[[nodiscard]] static WSFavoritesModel* GetSingleton()
		{
			static REL::Relocation<WSFavoritesModel**> singleton{ REL::VariantOffset(0, 0, 0x5ACC0F0) };  // VR: tested
			return *singleton;
		}
	};

	class WSHMDHUDInfoModel :
		public WSUIModel,                          // 00
		public BSTSingletonSDM<WSHMDHUDInfoModel>  // 30
	{
	public:
		[[nodiscard]] static WSHMDHUDInfoModel* GetSingleton()
		{
			static REL::Relocation<WSHMDHUDInfoModel**> singleton{ REL::VariantOffset(0, 0, 0x5ACBE60) };  // VR: tested
			return *singleton;
		}
	};

	class WSHMDHUDStatusModel :
		public WSUIModel,                            // 00
		public BSTSingletonSDM<WSHMDHUDStatusModel>  // 30
	{
	public:
		[[nodiscard]] static WSHMDHUDStatusModel* GetSingleton()
		{
			static REL::Relocation<WSHMDHUDStatusModel**> singleton{ REL::VariantOffset(0, 0, 0x5ACBE50) };  // VR: tested
			return *singleton;
		}
	};

	class WSHMDHUDStatusSeatedModel :
		public WSUIModel,                                  // 00
		public BSTSingletonSDM<WSHMDHUDStatusSeatedModel>  // 30
	{
	public:
		[[nodiscard]] static WSHMDHUDStatusSeatedModel* GetSingleton()
		{
			static REL::Relocation<WSHMDHUDStatusSeatedModel**> singleton{ REL::VariantOffset(0, 0, 0x5ACBE58) };  // VR: tested
			return *singleton;
		}
	};

	class WSInteractRolloverPrimaryModel :
		public WSUIModel,                                       // 00
		public BSTSingletonSDM<WSInteractRolloverPrimaryModel>  // 30
	{
	public:
		[[nodiscard]] static WSInteractRolloverPrimaryModel* GetSingleton()
		{
			static REL::Relocation<WSInteractRolloverPrimaryModel**> singleton{ REL::VariantOffset(0, 0, 0x5ACBE78) };  // VR: tested
			return *singleton;
		}
	};

	class WSInteractRolloverSeatedModel :
		public WSUIModel,                                      // 00
		public BSTSingletonSDM<WSInteractRolloverSeatedModel>  // 30
	{
	public:
		[[nodiscard]] static WSInteractRolloverSeatedModel* GetSingleton()
		{
			static REL::Relocation<WSInteractRolloverSeatedModel**> singleton{ REL::VariantOffset(0, 0, 0x5ACBE90) };  // VR: tested
			return *singleton;
		}
	};

	class WSInteractRolloverSecondaryModel :
		public WSUIModel,                                         // 00
		public BSTSingletonSDM<WSInteractRolloverSecondaryModel>  // 30
	{
	public:
		[[nodiscard]] static WSInteractRolloverSecondaryModel* GetSingleton()
		{
			static REL::Relocation<WSInteractRolloverSecondaryModel**> singleton{ REL::VariantOffset(0, 0, 0x5ACBEA8) };  // VR: tested
			return *singleton;
		}
	};

	class WSLevelUpMenuModel :
		public WSUIModel,                           // 00
		public BSTSingletonSDM<WSLevelUpMenuModel>  // 30
	{
	public:
		[[nodiscard]] static WSLevelUpMenuModel* GetSingleton()
		{
			static REL::Relocation<WSLevelUpMenuModel**> singleton{ REL::VariantOffset(0, 0, 0x5ACBCB0) };  // VR: tested
			return *singleton;
		}
	};

	class WSLoadingMenuModel :
		public WSUIModel,                           // 00
		public BSTSingletonSDM<WSLoadingMenuModel>  // 30
	{
	public:
		[[nodiscard]] static WSLoadingMenuModel* GetSingleton()
		{
			static REL::Relocation<WSLoadingMenuModel**> singleton{ REL::VariantOffset(0, 0, 0x5ACC140) };  // VR: tested
			return *singleton;
		}
	};

	class WSLockpickingModel :
		public WSUIModel,                           // 00
		public BSTSingletonSDM<WSLockpickingModel>  // 30
	{
	public:
		[[nodiscard]] static WSLockpickingModel* GetSingleton()
		{
			static REL::Relocation<WSLockpickingModel**> singleton{ REL::VariantOffset(0, 0, 0x5ACBC88) };  // VR: tested
			return *singleton;
		}
	};

	class WSLooksModel :
		public WSUIModel,                     // 00
		public BSTSingletonSDM<WSLooksModel>  // 30
	{
	public:
		[[nodiscard]] static WSLooksModel* GetSingleton()
		{
			static REL::Relocation<WSLooksModel**> singleton{ REL::VariantOffset(0, 0, 0x5AC9718) };  // VR: tested
			return *singleton;
		}
	};

	class WSLootModel :
		public WSUIModel,                    // 00
		public BSTSingletonSDM<WSLootModel>  // 30
	{
	public:
		[[nodiscard]] static WSLootModel* GetSingleton()
		{
			static REL::Relocation<WSLootModel**> singleton{ REL::VariantOffset(0, 0, 0x5ACBC98) };  // VR: tested
			return *singleton;
		}
	};

	class WSMainMenuModel :
		public WSUIModel,                        // 00
		public BSTSingletonSDM<WSMainMenuModel>  // 30
	{
	public:
		[[nodiscard]] static WSMainMenuModel* GetSingleton()
		{
			static REL::Relocation<WSMainMenuModel**> singleton{ REL::VariantOffset(0, 0, 0x5ACA400) };  // VR: tested
			return *singleton;
		}
	};

	class WSMessageBoxModel :
		public WSUIModel,                          // 00
		public BSTSingletonSDM<WSMessageBoxModel>  // 30
	{
	public:
		[[nodiscard]] static WSMessageBoxModel* GetSingleton()
		{
			static REL::Relocation<WSMessageBoxModel**> singleton{ REL::VariantOffset(0, 0, 0x5ACBC90) };  // VR: tested
			return *singleton;
		}
	};

	class WSMoviePlayerModel :
		public WSUIModel,                           // 00
		public BSTSingletonSDM<WSMoviePlayerModel>  // 30
	{
	public:
		[[nodiscard]] static WSMoviePlayerModel* GetSingleton()
		{
			static REL::Relocation<WSMoviePlayerModel**> singleton{ REL::VariantOffset(0, 0, 0x5ACA410) };  // VR: tested
			return *singleton;
		}
	};

	class WSMultiActivateMenuModel :
		public WSUIModel,                                 // 00
		public BSTSingletonSDM<WSMultiActivateMenuModel>  // 30
	{
	public:
		[[nodiscard]] static WSMultiActivateMenuModel* GetSingleton()
		{
			static REL::Relocation<WSMultiActivateMenuModel**> singleton{ REL::VariantOffset(0, 0, 0x5ACBCA8) };  // VR: tested
			return *singleton;
		}
	};

	class WSPauseMenuModel :
		public WSUIModel,                         // 00
		public BSTSingletonSDM<WSPauseMenuModel>  // 30
	{
	public:
		[[nodiscard]] static WSPauseMenuModel* GetSingleton()
		{
			static REL::Relocation<WSPauseMenuModel**> singleton{ REL::VariantOffset(0, 0, 0x5AC9AE0) };  // VR: tested
			return *singleton;
		}
	};

	class WSPrimaryTouchpadInputModel :
		public WSUIModel,                                    // 00
		public BSTSingletonSDM<WSPrimaryTouchpadInputModel>  // 30
	{
	public:
		[[nodiscard]] static WSPrimaryTouchpadInputModel* GetSingleton()
		{
			static REL::Relocation<WSPrimaryTouchpadInputModel**> singleton{ REL::VariantOffset(0, 0, 0x5ACBCB8) };  // VR: tested
			return *singleton;
		}
	};

	class WSPrimaryWandHUDModel :
		public WSUIModel,                              // 00
		public BSTSingletonSDM<WSPrimaryWandHUDModel>  // 30
	{
	public:
		[[nodiscard]] static WSPrimaryWandHUDModel* GetSingleton()
		{
			static REL::Relocation<WSPrimaryWandHUDModel**> singleton{ REL::VariantOffset(0, 0, 0x5ACBC80) };  // VR: tested
			return *singleton;
		}
	};

	class WSSPECIALModel :
		public WSUIModel,                       // 00
		public BSTSingletonSDM<WSSPECIALModel>  // 30
	{
	public:
		[[nodiscard]] static WSSPECIALModel* GetSingleton()
		{
			static REL::Relocation<WSSPECIALModel**> singleton{ REL::VariantOffset(0, 0, 0x5ACA8B0) };  // VR: tested
			return *singleton;
		}
	};

	class WSScopeModel :
		public WSUIModel,                     // 00
		public BSTSingletonSDM<WSScopeModel>  // 30
	{
	public:
		[[nodiscard]] static WSScopeModel* GetSingleton()
		{
			static REL::Relocation<WSScopeModel**> singleton{ REL::VariantOffset(0, 0, 0x5ACBF58) };  // VR: tested
			return *singleton;
		}

		/**
		* Picks the scope housing for a zoom data overlay (BGSZoomData::Overlay, 0 to 0x10): culls the current models
		* (+38, +50, +68), then makes the rectangle overlay's (0x10: +48, +60, +70) or the round ones' (+40, +58)
		* current. The equip path calls it for a scoped weapon. The name is ours.
		*/
		void ConfigureHousing(std::uint32_t a_overlay)
		{
			using func_t = decltype(&WSScopeModel::ConfigureHousing);
			static REL::Relocation<func_t> func{ REL::VariantID(0, 0, 0xC8DC60) };  // VR: tested
			return func(this, a_overlay);
		}

		/**
		* Shows or culls the current lens layers (+50, +68); the scope state change calls it when the player looks
		* through or away. The name is ours.
		*/
		void SetScopeVisibility(bool a_visible)
		{
			using func_t = decltype(&WSScopeModel::SetScopeVisibility);
			static REL::Relocation<func_t> func{ REL::VariantID(0, 0, 0xC8E340) };  // VR: tested
			return func(this, a_visible);
		}

		/**
		 * The lens of the scope that is looked through, or null: the effect shader draws the scope's picture on this
		 * geometry. Null on flat.
		 */
		[[nodiscard]] static NiPointer<BSGeometry>& GetLensVR()
		{
			static REL::Relocation<NiPointer<BSGeometry>*> data{ REL::VariantID(0, 0, 0x689B440) };  // VR: checked
			return *data;
		}

		/**
		 * The constructor: loads the scope's model and sets the singleton.
		 */
		[[nodiscard]] WSScopeModel* ctor()
		{
			using func_t = decltype(&WSScopeModel::ctor);
			static REL::Relocation<func_t> func{ REL::VariantID(0, 0, 0xC8DA70) };  // VR: checked
			return func(this);
		}

		// members
		std::uint64_t unk38[10];  // 38
	};

	class WSSecondaryTouchpadInputModel :
		public WSUIModel,                                      // 00
		public BSTSingletonSDM<WSSecondaryTouchpadInputModel>  // 30
	{
	public:
		[[nodiscard]] static WSSecondaryTouchpadInputModel* GetSingleton()
		{
			static REL::Relocation<WSSecondaryTouchpadInputModel**> singleton{ REL::VariantOffset(0, 0, 0x5ACB3D0) };  // VR: tested
			return *singleton;
		}

		// members
		float unk34;  // 34
	};

	class WSSleepWaitModel :
		public WSUIModel,                         // 00
		public BSTSingletonSDM<WSSleepWaitModel>  // 30
	{
	public:
		[[nodiscard]] static WSSleepWaitModel* GetSingleton()
		{
			static REL::Relocation<WSSleepWaitModel**> singleton{ REL::VariantOffset(0, 0, 0x5ACC370) };  // VR: tested
			return *singleton;
		}
	};

	class WSVATSModel :
		public WSUIModel,                    // 00
		public BSTSingletonSDM<WSVATSModel>  // 30
	{
	public:
		[[nodiscard]] static WSVATSModel* GetSingleton()
		{
			static REL::Relocation<WSVATSModel**> singleton{ REL::VariantOffset(0, 0, 0x5ACADD0) };  // VR: tested
			return *singleton;
		}

		// members
		std::uint64_t unk38;        // 38
		std::byte     unk40[0x20];  // 40
		bool          unk60;        // 60
		std::uint64_t unk68[2];     // 68
		std::uint64_t unk78;        // 78
	};

	class WSWorkbenchModel :
		public WSUIModel,                         // 00
		public BSTSingletonSDM<WSWorkbenchModel>  // 30
	{
	public:
		[[nodiscard]] static WSWorkbenchModel* GetSingleton()
		{
			static REL::Relocation<WSWorkbenchModel**> singleton{ REL::VariantOffset(0, 0, 0x5AC93B0) };  // VR: tested
			return *singleton;
		}

		// members
		std::uint32_t unk34;  // 34
	};

	class WSWorkshopModel :
		public WSUIModel,                        // 00
		public BSTSingletonSDM<WSWorkshopModel>  // 30
	{
	public:
		[[nodiscard]] static WSWorkshopModel* GetSingleton()
		{
			static REL::Relocation<WSWorkshopModel**> singleton{ REL::VariantOffset(0, 0, 0x5ACAF40) };  // VR: tested
			return *singleton;
		}

		// members
		std::uint32_t unk38;  // 38
		std::uint32_t unk3C;  // 3C
	};

	class WSWorkshopPrimaryModel :
		public WSUIModel,                               // 00
		public BSTSingletonSDM<WSWorkshopPrimaryModel>  // 30
	{
	public:
		[[nodiscard]] static WSWorkshopPrimaryModel* GetSingleton()
		{
			static REL::Relocation<WSWorkshopPrimaryModel**> singleton{ REL::VariantOffset(0, 0, 0x5ACBC70) };  // VR: tested
			return *singleton;
		}
	};

	class WSWorkshop_CaravanModel :
		public WSUIModel,                                // 00
		public BSTSingletonSDM<WSWorkshop_CaravanModel>  // 30
	{
	public:
		[[nodiscard]] static WSWorkshop_CaravanModel* GetSingleton()
		{
			static REL::Relocation<WSWorkshop_CaravanModel**> singleton{ REL::VariantOffset(0, 0, 0x5ACBC78) };  // VR: tested
			return *singleton;
		}
	};

	/**
	 * VR only: a menu shown on a model in the world. It takes its custom renderer name from WSCompassModel. Its movie is world_Compass.
	 */
	class WSCompass :
		public GameMenuBase,               // 00
		public BSTEventSink<HUDModeEvent>  // E0
	{
	public:
		static constexpr auto MENU_NAME{ "WSCompass"sv };

		// members
		std::uint64_t unkE8;  // E8
	};
	static_assert(sizeof(WSCompass) == 0xF0);

	/**
	 * VR only: a menu shown on a model in the world. It takes its custom renderer name from WSCrosshairsModel. Its movie is world_crosshair.
	 */
	class WSCrosshairs :
		public GameMenuBase,               // 00
		public BSTEventSink<HUDModeEvent>  // E0
	{
	public:
		static constexpr auto MENU_NAME{ "WSCrosshairs"sv };

		// members
		std::uint64_t unkE8;  // E8
	};
	static_assert(sizeof(WSCrosshairs) == 0xF0);

	/**
	 * VR only: a menu shown on a model in the world. It takes its custom renderer name from WSEnemyHealthModel. Its movie is world_Enemy.
	 */
	class WSEnemyHealth :
		public GameMenuBase,               // 00
		public BSTEventSink<HUDModeEvent>  // E0
	{
	public:
		static constexpr auto MENU_NAME{ "WSEnemyHealth"sv };

		// members
		std::uint64_t unkE8;  // E8
	};
	static_assert(sizeof(WSEnemyHealth) == 0xF0);

	/**
	 * VR only: a menu shown on a model in the world. It takes its custom renderer name from WSInteractRolloverPrimaryModel. Its movie is world_Rollover.
	 */
	class WSInteractRolloverPrimary :
		public GameMenuBase,               // 00
		public BSTEventSink<HUDModeEvent>  // E0
	{
	public:
		static constexpr auto MENU_NAME{ "WSInteractRolloverPrimary"sv };

		// members
		std::uint64_t unkE8;  // E8
	};
	static_assert(sizeof(WSInteractRolloverPrimary) == 0xF0);

	/**
	 * VR only: a menu shown on a model in the world. It takes its custom renderer name from WSInteractRolloverSecondaryModel. Its movie is world_Rollover.
	 */
	class WSInteractRolloverSecondary :
		public GameMenuBase,               // 00
		public BSTEventSink<HUDModeEvent>  // E0
	{
	public:
		static constexpr auto MENU_NAME{ "WSInteractRolloverSecondary"sv };

		// members
		std::uint64_t unkE8;  // E8
	};
	static_assert(sizeof(WSInteractRolloverSecondary) == 0xF0);

	/**
	 * VR only: a menu shown on a model in the world. It takes its custom renderer name from WSInteractRolloverSeatedModel. Its movie is world_Rollover.
	 */
	class WSInteractRolloverSeated :
		public GameMenuBase,               // 00
		public BSTEventSink<HUDModeEvent>  // E0
	{
	public:
		static constexpr auto MENU_NAME{ "WSInteractRolloverSeated"sv };

		// members
		std::uint64_t unkE8;  // E8
	};
	static_assert(sizeof(WSInteractRolloverSeated) == 0xF0);

	/**
	 * VR only: a menu shown on a model in the world. It takes its custom renderer name from WSLootModel. Its movie is world_Loot.
	 */
	class WSLootMenu :
		public GameMenuBase,               // 00
		public BSTEventSink<HUDModeEvent>  // E0
	{
	public:
		static constexpr auto MENU_NAME{ "WSLootMenu"sv };

		// members
		std::uint64_t unkE8;  // E8
	};
	static_assert(sizeof(WSLootMenu) == 0xF0);

	/**
	 * VR only: a menu shown on a model in the world.
	 */
	class WSPowerArmorOverlay :
		public GameMenuBase,               // 00
		public BSTEventSink<HUDModeEvent>  // E0
	{
	public:
		static constexpr auto MENU_NAME{ "WSPowerArmorOverlay"sv };

		// members
		std::uint64_t unkE8;  // E8
	};
	static_assert(sizeof(WSPowerArmorOverlay) == 0xF0);

	/**
	 * VR only: a menu shown on a model in the world. Its movie is world_radialGeneric.
	 */
	class WSPrimaryTouchpadInput :
		public GameMenuBase,               // 00
		public BSTEventSink<HUDModeEvent>  // E0
	{
	public:
		static constexpr auto MENU_NAME{ "WSPrimaryTouchpadInput"sv };

		// members
		std::byte unkE8[0x38];  // E8
	};
	static_assert(sizeof(WSPrimaryTouchpadInput) == 0x120);

	/**
	 * VR only: a menu shown on a model in the world. It takes its custom renderer name from WSScopeModel.
	 */
	class WSScope :
		public GameMenuBase,               // 00
		public BSTEventSink<HUDModeEvent>  // E0
	{
	public:
		static constexpr auto MENU_NAME{ "WSScope"sv };
	};
	static_assert(sizeof(WSScope) == 0xE8);

	/**
	 * VR only: a menu shown on a model in the world. Its movie is world_RadialGeneric.
	 */
	class WSSecondaryTouchpadInput :
		public GameMenuBase,               // 00
		public BSTEventSink<HUDModeEvent>  // E0
	{
	public:
		static constexpr auto MENU_NAME{ "WSSecondaryTouchpadInput"sv };

		// members
		std::byte unkE8[0x18];  // E8
	};
	static_assert(sizeof(WSSecondaryTouchpadInput) == 0x100);

	/**
	 * VR only: a menu shown on a model in the world. It takes its custom renderer name from WSWorkshopPrimaryModel.
	 */
	class WSWorkshopPrimary :
		public GameMenuBase,               // 00
		public BSTEventSink<HUDModeEvent>  // E0
	{
	public:
		static constexpr auto MENU_NAME{ "WSWorkshopPrimary"sv };

		// members
		std::byte unkE8[0x48];  // E8
	};
	static_assert(sizeof(WSWorkshopPrimary) == 0x130);

	/**
	 * VR only: the base of the HUD panels on the wrist and in front of the headset.
	 */
	class WSHUDMenu :
		public GameMenuBase,               // 00
		public BSTEventSink<HUDModeEvent>  // E0
	{
	public:
		// members
		std::byte unkE8[0x110];  // E8 - a small array of owned objects: 32 in place, the count at 1F0
	};
	static_assert(sizeof(WSHUDMenu) == 0x1F8);

	/**
	 * VR only: a HUD panel. It takes its custom renderer name from WSHMDHUDInfoModel. Its movie is world_HMD_info.
	 */
	class WSHMDHUDInfo :
		public WSHUDMenu  // 00
	{
	public:
		static constexpr auto MENU_NAME{ "WSHMDHUDInfo"sv };
	};
	static_assert(sizeof(WSHMDHUDInfo) == 0x1F8);

	/**
	 * VR only: a HUD panel. It takes its custom renderer name from WSHMDHUDStatusModel. Its movie is world_HMD_status.
	 */
	class WSHMDHUDStatus :
		public WSHUDMenu  // 00
	{
	public:
		static constexpr auto MENU_NAME{ "WSHMDHUDStatus"sv };
	};
	static_assert(sizeof(WSHMDHUDStatus) == 0x1F8);

	/**
	 * VR only: a HUD panel. It takes its custom renderer name from WSHMDHUDStatusSeatedModel. Its movie is world_HMD_status_Seated.
	 */
	class WSHMDHUDStatusSeated :
		public WSHUDMenu  // 00
	{
	public:
		static constexpr auto MENU_NAME{ "WSHMDHUDStatusSeated"sv };
	};
	static_assert(sizeof(WSHMDHUDStatusSeated) == 0x1F8);

	/**
	 * VR only: a HUD panel. It takes its custom renderer name from WSPrimaryWandHUDModel. Its movie is world_primaryWand.
	 */
	class WSPrimaryWandHUD :
		public WSHUDMenu  // 00
	{
	public:
		static constexpr auto MENU_NAME{ "WSPrimaryWandHUD"sv };

		// members
		std::uint64_t unk1F8;  // 1F8
	};
	static_assert(sizeof(WSPrimaryWandHUD) == 0x200);

	/**
	 * Draws the interface that stands in the world: its scene, its lights and its camera. FO4VR only; the name is
	 * ours.
	 */
	class VRWorldSpaceUI
	{
	public:
		/**
		 * Fills the deferred targets with the interface's scene and lights it. Render calls it.
		 */
		void DrawScene()
		{
			using func_t = decltype(&VRWorldSpaceUI::DrawScene);
			static REL::Relocation<func_t> func{ REL::VariantID(0, 0, 0xC87320) };  // VR: checked
			return func(this);
		}

		/**
		 * Draws the interface over the frame, with a camera of 130 degrees. Main::Swap does it once a frame.
		 */
		void Render()
		{
			using func_t = decltype(&VRWorldSpaceUI::Render);
			static REL::Relocation<func_t> func{ REL::VariantID(0, 0, 0xC875F0) };  // VR: checked
			return func(this);
		}

		/**
		 * The one object. Null before the game has started.
		 */
		[[nodiscard]] static VRWorldSpaceUI* GetSingleton()
		{
			static REL::Relocation<VRWorldSpaceUI**> singleton{ REL::VariantID(0, 0, 0x5ACA408) };  // VR: checked
			return *singleton;
		}

		// members
		std::uint64_t        unk000[3];              // 000
		BSShaderAccumulator* accumulator;            // 018
		std::uint64_t        unk020[2];              // 020
		NiCamera*            camera;                 // 030
		std::uint64_t        unk038[2];              // 038
		std::uint8_t         cullingProcess[0x1A0];  // 048 - a BSCullingProcess
		float                unk1E8[3];              // 1E8
		bool                 unk1F4[2];              // 1F4
		bool                 unk1F6;                 // 1F6
		BSTArray<void*>      unk1F8;                 // 1F8
	};
	static_assert(sizeof(VRWorldSpaceUI) == 0x210);
}
#endif
