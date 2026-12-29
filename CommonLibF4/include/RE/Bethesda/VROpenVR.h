#pragma once

#include "RE/NetImmerse/NiMatrix3.h"
#include "RE/NetImmerse/NiPoint.h"
#include "RE/NetImmerse/NiTransform.h"

#ifdef ENABLE_FALLOUT_VR
// The game's handles into OpenVR and its tracked-device poses. Fallout 4 VR only, no IDs: read off Fallout4VR.exe
// 1.2.72, which links openvr_api with IVRSystem_019 and IVRCompositor_022. The interfaces are typed void* here: include
// openvr.h and cast to use them.
namespace RE::VROpenVR
{
	/**
	 * openvr.h's COpenVRContext, the cache of interfaces its inline VR_Init clears (VR 0x1BAB910) and each accessor
	 * fills on first use with VR_GetGenericInterface: system (0x1BABD00), compositor (0x1BAB7A0), overlay
	 * (0xB3ADA0), render models (0xC6AED0) and settings (0x1BAC200) read the places named here.
	 */
	struct OpenVRContext
	{
	public:
		// members
		void* vrSystem;           // 00 - IVRSystem_019
		void* vrChaperone;        // 08
		void* vrChaperoneSetup;   // 10
		void* vrCompositor;       // 18 - IVRCompositor_022
		void* vrOverlay;          // 20 - IVROverlay_018
		void* vrResources;        // 28
		void* vrRenderModels;     // 30 - IVRRenderModels_005
		void* vrExtendedDisplay;  // 38
		void* vrSettings;         // 40 - IVRSettings_002
		void* vrApplications;     // 48
		void* vrTrackedCamera;    // 50
		void* vrScreenshots;      // 58
		void* vrDriverManager;    // 60
	};
	static_assert(sizeof(OpenVRContext) == 0x68);

	/**
	 * A tracked device's pose in game units, as HmdMatrixToNiTransform writes it: an NiTransform's rotation and
	 * translation, and a byte where an NiTransform keeps the low byte of its scale.
	 */
	struct TrackedDeviceTransform
	{
	public:
		// members
		NiMatrix3 rotate;     // 00
		NiPoint3  translate;  // 30
		bool      unk3C;      // 3C - 1 once written
	};
	static_assert(sizeof(TrackedDeviceTransform) == 0x40);

	// The interfaces' cache; null off VR. A member stays null until the game first asks for that interface.
	[[nodiscard]] inline OpenVRContext* GetContext()
	{
		return reinterpret_cast<OpenVRContext*>(REL::VariantOffset(0, 0, 0x5ACBBF0).address());  // VR: checked
	}

	/**
	 * The IVRSystem the game keeps for itself, null off VR or before the headset is up. The game reads it before its
	 * own context: GetControllerRoleForTrackedDeviceIndex (slot 19) and GetRecommendedRenderTargetSize (slot 0) through it.
	 */
	[[nodiscard]] inline void* GetVRSystem()
	{
		const auto address = REL::VariantOffset(0, 0, 0x5BBEAB0).address();  // VR: checked
		return address ? *reinterpret_cast<void**>(address) : nullptr;       // NOLINT(performance-no-int-to-ptr)
	}

	/**
	 * The poses the game asked the compositor for this frame (WaitGetPoses, VR 0x1BAB3C0), by tracked device index (64):
	 * a_render true gives the render poses, false the game poses. An entry is written only while its pose is valid.
	 */
	[[nodiscard]] inline const TrackedDeviceTransform* GetTrackedDeviceTransforms(bool a_render)
	{
		const auto address = REL::VariantOffset(0, 0, a_render ? 0x5BBCAB0 : 0x5BBDAB0).address();  // VR: checked
		return reinterpret_cast<const TrackedDeviceTransform*>(address);                            // NOLINT(performance-no-int-to-ptr)
	}

	/**
	 * Converts an OpenVR HmdMatrix34_t (the first member of a TrackedDevicePose_t) to game units and axes. Writes
	 * 0x3D bytes: given an NiTransform, it leaves scale's low byte 1.
	 */
	inline void HmdMatrixToNiTransform(TrackedDeviceTransform& a_out, const void* a_hmdMatrix34)
	{
		using func_t = void (*)(TrackedDeviceTransform*, const void*);
		static REL::Relocation<func_t> func{ REL::VariantID(0, 0, 0x1BAB210) };  // VR: tested
		func(&a_out, a_hmdMatrix34);
	}

	/**
	 * Which hand an OpenVR tracked device index is, by its controller role: 0 the left hand, 1 the right hand, 3 anything
	 * else or with no IVRSystem. Input events carry the device index; the player keeps the wands' answers.
	 */
	[[nodiscard]] inline std::uint32_t GetHandForTrackedDevice(std::uint32_t a_deviceIndex)
	{
		using func_t = std::uint32_t (*)(std::uint32_t);
		static REL::Relocation<func_t> func{ REL::VariantID(0, 0, 0x1BA6ED0) };  // VR: tested
		return func(a_deviceIndex);
	}

	/**
	 * Queues a vibration on a hand's controller (0 left, 1 right) for a_seconds. Each frame the game plays the strongest
	 * queued strength (clamped to 0..1, times 3999 us of pulse) and counts each pulse down; zero or less is ignored.
	 */
	inline void QueueHapticPulse(std::uint32_t a_hand, float a_strength, float a_seconds)
	{
		using func_t = void (*)(std::uint32_t, float, float);
		static REL::Relocation<func_t> func{ REL::VariantID(0, 0, 0x1BA9BF0) };  // VR: tested
		func(a_hand, a_strength, a_seconds);
	}

	/**
	 * Queues a shaped vibration on a hand's controller: a_shape 1, 2 or 3 varies the strength over each period of
	 * a_periodMs (0: the whole length), any other value keeps it constant. The game ends it after a_seconds.
	 */
	inline void QueueHapticPattern(std::uint32_t a_hand, float a_strength, float a_seconds, std::uint32_t a_shape, std::uint32_t a_periodMs)
	{
		using func_t = void (*)(std::uint32_t, float, float, std::uint32_t, std::uint32_t);
		static REL::Relocation<func_t> func{ REL::VariantID(0, 0, 0x1BA9D20) };  // VR: tested
		func(a_hand, a_strength, a_seconds, a_shape, a_periodMs);
	}

	/**
	 * Hands one eye's half of a_texture, an ID3D11Texture2D, to the compositor (an IVRCompositor_022): the left half for eye 0, the
	 * right one for any other. The name is ours.
	 */
	inline void SubmitEye(void* a_compositor, std::int32_t a_eye, void* a_texture)
	{
		using func_t = decltype(&SubmitEye);
		static REL::Relocation<func_t> func{ REL::VariantID(0, 0, 0x1BAC170) };  // VR: checked
		return func(a_compositor, a_eye, a_texture);
	}

	/**
	 * Hands both halves of a_texture, an ID3D11Texture2D with the eyes side by side, to the headset, when the compositor takes a
	 * picture. Renderer::End calls it with render target 4. The name is ours.
	 */
	inline void SubmitBothEyes(void* a_texture)
	{
		using func_t = decltype(&SubmitBothEyes);
		static REL::Relocation<func_t> func{ REL::VariantID(0, 0, 0x1BABE90) };  // VR: checked
		return func(a_texture);
	}
}
#endif
