#pragma once

#if defined(ENABLE_FALLOUT_F4) || defined(ENABLE_FALLOUT_NG)
// Places in flat Fallout 4 that mods redirect, each with what the unpatched game has there, so a mod can check it
// before writing and leave the game alone when the bytes differ (another runtime, or another mod already there).
// The flat counterpart of VRHookSites: a site is a function's ID and an offset into it per runtime. Nothing on VR.
namespace RE::FlatHookSites
{
	// A `call rel32` (E8, 5 bytes) at an offset into a function, which a mod redirects with write_call<5>, and the
	// function it calls.
	struct CallSite
	{
	public:
		[[nodiscard]] std::uintptr_t address() const
		{
			if (REL::Module::IsVR()) {
				return 0;
			}
			const auto start = function.address();
			return start ? start + offset.offset() : 0;
		}

		[[nodiscard]] std::uintptr_t callee() const { return REL::Module::IsVR() ? 0 : target.address(); }

		// Whether the site is still a call to the callee: false on VR, or once something redirected it.
		[[nodiscard]] bool Verify() const
		{
			const auto at = address();
			if (!at || !callee()) {
				return false;
			}
			const auto   bytes = reinterpret_cast<const std::uint8_t*>(at);  // NOLINT(performance-no-int-to-ptr)
			std::int32_t rel = 0;
			std::memcpy(&rel, bytes + 1, sizeof(rel));
			return bytes[0] == 0xE8 && at + 5 + rel == callee();
		}

		// members
		REL::RelocationID  function;  // the function the call is in
		REL::VariantOffset offset;    // the call instruction's offset into it
		REL::RelocationID  target;    // the function it calls
	};

	// Bytes at an offset into a function, which a mod overwrites, and what the unpatched game has there.
	struct PatchSite
	{
	public:
		[[nodiscard]] std::uintptr_t address() const
		{
			if (REL::Module::IsVR()) {
				return 0;
			}
			const auto start = function.address();
			return start ? start + offset.offset() : 0;
		}

		// Whether the bytes are still the game's own: false on VR, or once something patched them.
		[[nodiscard]] bool Verify() const
		{
			const auto at = address();
			return at && std::memcmp(reinterpret_cast<const void*>(at), expected.data(), expected.size()) == 0;  // NOLINT(performance-no-int-to-ptr)
		}

		// Where the int3 bytes a hot patch writes its long jump in start: `paddingBack` before the site. 0 where the
		// site has none, and on VR.
		[[nodiscard]] std::uintptr_t PaddingAddress() const
		{
			const auto at = address();
			const auto back = paddingBack.offset();
			return at && padding != 0 && back != 0 ? at - back : 0;
		}

		// Whether the `padding` bytes at PaddingAddress() are int3 (CC), where a hot patch writes its long jump and the
		// site's first 2 bytes jump back to it: false where the site has none, on VR, or once something wrote there.
		[[nodiscard]] bool HasPadding() const
		{
			const auto at = PaddingAddress();
			if (!at) {
				return false;
			}
			const auto bytes = reinterpret_cast<const std::uint8_t*>(at);  // NOLINT(performance-no-int-to-ptr)
			for (std::size_t i = 0; i < padding; ++i) {
				if (bytes[i] != 0xCC) {
					return false;
				}
			}
			return true;
		}

		// members
		REL::RelocationID             function;  // the function the bytes are in
		REL::VariantOffset            offset;    // their offset into it
		std::span<const std::uint8_t> expected;
		std::size_t                   padding{ 0 };   // the int3 bytes a hot patch needs before the site, none by default
		REL::VariantOffset            paddingBack{};  // how far before the site they start, in a short jump's reach (126)
	};

	namespace detail
	{
		inline constexpr std::uint8_t HANDLE_ENTRY_POINT_START[]{ 0x48, 0x8B, 0xC4, 0x48, 0x89, 0x50, 0x10, 0x4C, 0x89, 0x40, 0x18, 0x4C, 0x89, 0x48, 0x20 };
		inline constexpr std::uint8_t APPEND_NAVMESH_LOOP_END[]{ 0x41, 0xBC, 0xFF, 0xFF, 0x00, 0x00 };
	}

	// Main loop.

	// Main::OnIdle's call of BGSDynamicPersistenceManager::DemoteQueuedActors, behind the same game-data-loaded gate as
	// VR's MainUpdateFrameTick: once a frame on the main thread, in menus and while paused, before the frame is drawn.
	// FO4-CommonFramework's frame tick on flat.
	inline constexpr CallSite MainUpdateFrameTick{
		REL::RelocationID(633524, 2228917),  // Main::OnIdle
		REL::VariantOffset(0x210, 0x492, 0),
		REL::RelocationID(727554, 2193821)  // BGSDynamicPersistenceManager::DemoteQueuedActors
	};

	// Patch sites.

	// The start of BGSEntryPoint::HandleEntryPoint, its first 4 instructions (mov rax, rsp, then rdx, r8 and r9 stored
	// to the shadow space), the same on 1.10.163, 1.10.984 and 1.11.240 as on VR: none is rip-relative, so a detour's
	// thunk runs them as copied and a 5-byte branch fits over them. The 5 int3 bytes a hot patch needs are right before
	// it on 1.10.163 (16 there). 1.10.984 and 1.11.240 have 1 there, after the previous function's ret, and 9 at the
	// start minus 0x69, filler between two earlier functions: outside every .pdata range, and no branch or address in
	// the exe lands in it. Cheats and Tools FO4 detours it.
	inline constexpr PatchSite HandleEntryPointStart{
		REL::RelocationID(714336, 2206243),  // BGSEntryPoint::HandleEntryPoint
		REL::VariantOffset(0, 0, 0),
		detail::HANDLE_ENTRY_POINT_START,
		5,
		REL::VariantOffset(5, 0x69, 0)
	};

	// The `mov r12d, 0FFFFh` (6 bytes) before the loop of DynamicNavmesh::BuildThread::AppendNavmeshToNavmesh whose
	// 16-bit triangle index runs up to the navmesh's 32-bit triangle count, endless past 0xFFFF triangles: the place
	// FRIK patches on VR (VRHookSites::AppendNavmeshLoopEnd).
	inline constexpr PatchSite AppendNavmeshLoopEnd{
		REL::RelocationID(1512556, 2301453),  // DynamicNavmesh::BuildThread::AppendNavmeshToNavmesh
		REL::VariantOffset(0x384, 0x3A0, 0),
		detail::APPEND_NAVMESH_LOOP_END
	};
}
#endif
