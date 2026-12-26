#pragma once

#include "RE/NetImmerse/NiMatrix3.h"

#ifdef ENABLE_FALLOUT_VR
namespace RE
{
	// The VR world (room) state; other VR mods call it vrDataStruct. The game turns the player by rotating this
	// room, not the actor, whose heading follows the HMD. Fallout 4 VR only, no IDs: read off the turn handler (VR
	// 0x140FCF5E0) of Fallout4VR.exe 1.2.72. Its layout past the room rotation is not mapped.
	class VRWorldData
	{
	public:
		[[nodiscard]] static VRWorldData* GetSingleton()
		{
			static REL::Relocation<VRWorldData**> singleton{ REL::VariantOffset(0, 0, 0x59429C0) };  // VR: tested
			return singleton.address() ? *singleton : nullptr;
		}

		// The room rotation, a SIMD-padded 3x3 at +0x210.
		[[nodiscard]] NiMatrix3& GetRoomRotation() noexcept
		{
			return *reinterpret_cast<NiMatrix3*>(reinterpret_cast<std::uintptr_t>(this) + 0x210);
		}

		/**
		 * The headset's rotation in the world: its tracked rotation turned by the room's (the tracked one alone while the
		 * byte at +271 is set). HMDNode's local rotation and the first person camera state are this, and
		 * NiCamera::UpdateWorldData sets the two eyes apart along it.
		 */
		[[nodiscard]] NiMatrix3 GetHmdRotation() const
		{
			using func_t = decltype(&VRWorldData::GetHmdRotation);
			static REL::Relocation<func_t> func{ REL::VariantID(0, 0, 0x1BA7C60) };  // VR: checked
			return func(this);
		}

		// The yaw the game turns the player with, in radians: the engine's own NiMatrix3::ToEulerAnglesZXY of the
		// room rotation, the decomposition its smooth turn pairs with SetYaw, so get, add, set keeps the sign
		// convention. (The snap path uses another decomposition, VR 0x141C0FED0, with a different convention.)
		[[nodiscard]] float GetYaw()
		{
			using func_t = bool (*)(const NiMatrix3*, float*, float*, float*);
			static REL::Relocation<func_t> func{ REL::RelocationID(606387, 2269824) };  // VR: tested
			float                          yaw = 0.0f;
			float                          b = 0.0f;
			float                          c = 0.0f;
			func(&GetRoomRotation(), &yaw, &b, &c);
			return yaw;
		}

		// Rebuilds the room rotation from one yaw in radians and writes it back: what the engine's smooth turn and
		// its instant snap both call to move the player.
		void SetYaw(float a_yaw)
		{
			using func_t = void (*)(VRWorldData*, const float*);
			static REL::Relocation<func_t> func{ REL::VariantOffset(0, 0, 0x1BA7780) };  // VR: tested
			func(this, &a_yaw);
		}

		/**
		 * The kind of motion controllers, from the tracking system that reported the last controller to connect:
		 * 1 Oculus, 2 Windows Mixed Reality ("holographic"), 0 Lighthouse (Vive, Index) and anything else.
		 */
		[[nodiscard]] std::uint32_t GetControllerKind() const noexcept
		{
			return *reinterpret_cast<const std::uint32_t*>(reinterpret_cast<std::uintptr_t>(this) + 0x260);
		}

		/**
		 * Turns the headset's tracked position into the room's frame (less the room's origin, by its rotation and the
		 * world scale) and keeps it. The main thread calls it twice a frame, after the poses are read: from Main::OnIdle
		 * and from a second per-frame VR update at 0xD8D5B0.
		 */
		void UpdateHmdOffset()
		{
			using func_t = void (*)(VRWorldData*);
			static REL::Relocation<func_t> func{ REL::VariantID(0, 0, 0x1BA7A80) };  // VR: tested
			func(this);
		}
	};
}
#endif
