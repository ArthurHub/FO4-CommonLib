#pragma once

#include "RE/Bethesda/BSInputEventSingleUser.h"
#include "RE/Bethesda/BSTEvent.h"
#include "RE/Bethesda/BSTSingleton.h"

#ifdef ENABLE_FALLOUT_VR
// The wands' controllers and their settings manager. Fallout 4 VR only, no IDs: read off Fallout4VR.exe 1.2.72's
// constructors (VRWandController 0xC62A40, the two wands 0xC63B80 / 0xC64A60, VRWandSettingsManager 0xC60E40), which
// the game's startup (0xD87EF0, 0xD80B20) runs on static objects. The singletons are null off VR (the cross build).
namespace RE
{
	struct VRDeviceConnectionChanged;
	struct VRModelSkinSettingsChanged;
	struct VROverlayChanged;

	/**
	 * Turns a wand's touchpad position events into actions: it overrides OnVrWandTouchpadPositionEvent and
	 * ShouldHandleEvent. Each wand controller holds one.
	 */
	class VRTouchpadActionProcessor :
		public BSInputEventSingleUser  // 00
	{
	public:
		// override (BSInputEventReceiver)
		void PerformInputProcessing(const InputEvent* a_queueHead) override;  // 00

		// members
		std::uint64_t unk20;  // 20 - 9 from the constructor
		bool          unk28;  // 28
		std::uint32_t unk2C;  // 2C
	};
	static_assert(sizeof(VRTouchpadActionProcessor) == 0x30);

	/**
	 * A wand's controller. The base constructor fills twelve entries of per-button state (unk10) with zero points
	 * and a color.
	 */
	class VRWandController
	{
	public:
		virtual ~VRWandController();  // 00

		// members
		void*                     unk08;                    // 08 - one of two globals (0x5ACBC60 / 0x5ACBC68), by bLeftHandedMode:VR
		std::byte                 unk10[0x318];             // 010
		VRTouchpadActionProcessor touchpadActionProcessor;  // 328
		std::uint32_t             unk358;                   // 358 - 0 or 1, picked with unk08
		std::byte                 unk35C[0xC];              // 35C
	};
	static_assert(offsetof(VRWandController, touchpadActionProcessor) == 0x328);
	static_assert(sizeof(VRWandController) == 0x368);

	/**
	 * The primary wand's controller; other mods call its singleton the VR UI (ROCK).
	 */
	class VRPrimaryWandController :
		public VRWandController,                         // 000
		public BSTSingletonSDM<VRPrimaryWandController>  // 368
	{
	public:
		[[nodiscard]] static VRPrimaryWandController* GetSingleton()
		{
			static REL::Relocation<VRPrimaryWandController**> singleton{ REL::VariantOffset(0, 0, 0x5AC8EB0) };  // VR: tested
			return singleton.address() ? *singleton : nullptr;
		}

		/**
		 * Gives the wand back what it did before a menu or a grenade took it: the mode at +378, or the one of a menu
		 * that is open. FO4VR only; the name is ours.
		 */
		void RestoreMode()
		{
			using func_t = decltype(&VRPrimaryWandController::RestoreMode);
			static REL::Relocation<func_t> func{ REL::VariantID(0, 0, 0xC64930) };  // VR: checked
			return func(this);
		}

		// members
		std::uint32_t unk36C;  // 36C
		std::uint32_t unk370;  // 370
		std::uint32_t unk374;  // 374
		std::uint32_t unk378;  // 378 - 3 from the constructor
		std::uint32_t unk37C;  // 37C - 0x10 from the constructor
		std::uint32_t unk380;  // 380
	};
	static_assert(sizeof(VRPrimaryWandController) == 0x388);

	/**
	 * The secondary wand's controller.
	 */
	class VRSecondaryWandController :
		public VRWandController,                           // 000
		public BSTSingletonSDM<VRSecondaryWandController>  // 368
	{
	public:
		[[nodiscard]] static VRSecondaryWandController* GetSingleton()
		{
			static REL::Relocation<VRSecondaryWandController**> singleton{ REL::VariantOffset(0, 0, 0x5AC72B8) };  // VR: tested
			return singleton.address() ? *singleton : nullptr;
		}

		// members
		std::uint32_t unk36C;  // 36C
		std::uint32_t unk370;  // 370
		std::uint32_t unk374;  // 374
		std::uint32_t unk378;  // 378 - 0x10 from the constructor
		std::uint32_t unk37C;  // 37C
	};
	static_assert(sizeof(VRSecondaryWandController) == 0x380);

	/**
	 * Listens to VRWorldData's three device events (its sources at 08, 60 and B8) for the wands' models. Its members
	 * past the singleton aren't mapped.
	 */
	class VRWandSettingsManager :
		public BSTEventSink<VRDeviceConnectionChanged>,   // 00
		public BSTEventSink<VROverlayChanged>,            // 08
		public BSTEventSink<VRModelSkinSettingsChanged>,  // 10
		public BSTSingletonSDM<VRWandSettingsManager>     // 18
	{
	public:
		[[nodiscard]] static VRWandSettingsManager* GetSingleton()
		{
			static REL::Relocation<VRWandSettingsManager**> singleton{ REL::VariantOffset(0, 0, 0x5ACBC58) };  // VR: tested
			return singleton.address() ? *singleton : nullptr;
		}
	};
}
#endif
