#pragma once

// Places in the game that mods redirect or patch, the same instruction on every runtime that has it, each with what
// the unpatched game has there, so a mod can check it before writing and leave the game alone when the bytes differ
// (another mod already there). One declaration per site, for every runtime: its function and the offset into it, then
// the function a call site calls or the bytes a patch site holds. A runtime without the site has no ID for its
// function, and the site's address is 0 there (the sites only VR has are 0 on flat). The 1.11.x offsets and bytes are
// 1.11.240's. VRHookSites and FlatHookSites have other names for some of these sites, for code written with them.
namespace RE::HookSites
{
	// A `call rel32` (E8, 5 bytes) at an offset into a function, which a mod redirects with write_call<5>, and the
	// function it calls.
	struct CallSite
	{
	public:
		constexpr CallSite() noexcept = default;

		constexpr CallSite(REL::VariantID a_function, REL::VariantOffset a_offset, REL::VariantID a_target) noexcept :
			function(a_function), offset(a_offset), target(a_target)
		{}

		/**
		 * A site only VR has, by the offsets of the call and of the function it calls in the exe.
		 */
		constexpr CallSite(std::size_t a_vrSite, std::size_t a_vrTarget) noexcept :
			function(0, 0, a_vrSite), target(0, 0, a_vrTarget)
		{}

		/**
		 * A site only flat has.
		 */
		constexpr CallSite(REL::RelocationID a_function, REL::VariantOffset a_offset, REL::RelocationID a_target) noexcept :
			function(a_function), offset(a_offset), target(a_target)
		{}

		[[nodiscard]] std::uintptr_t address() const
		{
			const auto start = function.address();
			return start ? start + offset.offset() : 0;
		}

		[[nodiscard]] std::uintptr_t callee() const { return target.address(); }

		// Whether the site is still a call to the callee: false where the runtime has no site, or once something
		// redirected it.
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
		REL::VariantID     function;  // the function the call is in
		REL::VariantOffset offset;    // the call instruction's offset into it
		REL::VariantID     target;    // the function it calls
	};

	// Bytes at an offset into a function that a mod overwrites (a jump to its own code, NOPs, an operand), with what the
	// unpatched game has there on each runtime, so a mod checks them before it writes and leaves the game alone when
	// they differ: another mod got there first, or the game is another build. The offset is that of the first byte the
	// mod writes, also inside an instruction; size() is how many bytes it may write there.
	struct PatchSite
	{
	public:
		constexpr PatchSite() noexcept = default;

		constexpr PatchSite(REL::VariantID a_function, REL::VariantOffset a_offset, REL::VariantBytes a_expected,
			std::size_t a_padding = 0, REL::VariantOffset a_paddingBack = {}) noexcept :
			function(a_function),
			offset(a_offset), expected(a_expected), padding(a_padding), paddingBack(a_paddingBack)
		{}

		/**
		 * A site only VR has, by its offset in the exe. Its padding, if any, is right before it.
		 */
		constexpr PatchSite(std::size_t a_vrSite, std::span<const std::uint8_t> a_expected, std::size_t a_padding = 0) :
			function(0, 0, a_vrSite), expected(a_expected), padding(a_padding), paddingBack(0, 0, a_padding)
		{}

		/**
		 * A site only flat has, with the same bytes in each version.
		 */
		constexpr PatchSite(REL::RelocationID a_function, REL::VariantOffset a_offset, std::span<const std::uint8_t> a_expected,
			std::size_t a_padding = 0, REL::VariantOffset a_paddingBack = {}) :
			function(a_function),
			offset(a_offset), expected(a_expected), padding(a_padding), paddingBack(a_paddingBack)
		{}

		[[nodiscard]] std::uintptr_t address() const
		{
			const auto start = function.address();
			return start ? start + offset.offset() : 0;
		}

		[[nodiscard]] std::size_t size() const noexcept { return expected.size(); }

		// Whether the bytes are still the game's own: false where the runtime has no site, or once something patched
		// them.
		[[nodiscard]] bool Verify() const { return expected.Matches(address()); }

		// Where the int3 bytes a hot patch writes its long jump in start: `paddingBack` before the site. 0 where the
		// site has none.
		[[nodiscard]] std::uintptr_t PaddingAddress() const
		{
			const auto at = address();
			const auto back = paddingBack.offset();
			return at && padding != 0 && back != 0 ? at - back : 0;
		}

		// Whether the `padding` bytes at PaddingAddress() are int3 (CC), where a hot patch writes its long jump and the
		// site's first 2 bytes jump back to it: false where the site has none, or once something wrote there.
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
		REL::VariantID     function;       // the function the bytes are in
		REL::VariantOffset offset;         // the first byte's offset into it
		REL::VariantBytes  expected;       // what the unpatched game has there
		std::size_t        padding{ 0 };   // the int3 bytes a hot patch needs before the site, none by default
		REL::VariantOffset paddingBack{};  // how far before the site they start, in a short jump's reach (126)
	};

	// Main loop.

	// Main::Run's call of Main::Run_WindowsMessageLoop. Print Scene Graph and Virtual Holsters hook it.
	inline constexpr CallSite MainRunMessageLoop{
		REL::VariantID(1125396, 2718225, 0xD81860, 4484191),  // Main::Run, VR: tested
		REL::VariantOffset(0x1E, 0x4E, 0x1E, 0x2E),
		REL::VariantID(847266, 2228915, 0xD83AC0)  // Main::Run_WindowsMessageLoop, VR: tested
	};
	// Main::OnIdle's call of BSResourceReloadManager::Update. Virtual Reloads hooks it.
	inline constexpr CallSite OnIdleResourceReload{
		REL::VariantID(633524, 2228917, 0xD83DE0),  // Main::OnIdle, VR: tested
		REL::VariantOffset(0x76, 0x158, 0x59),
		REL::VariantID(997618, 2725251, 0x28B3320)  // BSResourceReloadManager::Update, VR: tested
	};
	// Main::OnIdle's call of BGSDynamicPersistenceManager::DemoteQueuedActors, behind the game-data-loaded gate: once a
	// frame on the main thread, in menus and while paused, before the frame is drawn. FO4-CommonFramework's frame tick on
	// flat; on VR it hooks the call right before this one (MainUpdateFrameTick).
	inline constexpr CallSite OnIdleDemoteQueuedActors{
		REL::VariantID(633524, 2228917, 0xD83DE0),  // Main::OnIdle, VR: checked
		REL::VariantOffset(0x210, 0x492, 0x28A),
		REL::VariantID(727554, 2193821, 0x194350)  // BGSDynamicPersistenceManager::DemoteQueuedActors, VR: checked
	};
	// Main::OnIdle_UpdateTimer's call of bhkWorld::SetDeltaTime. Heisenberg and ROCK hook it.
	inline constexpr CallSite UpdateTimerSetDeltaTime{
		REL::VariantID(1252654, 2228926, 0xD84B40),  // Main::OnIdle_UpdateTimer, VR: tested
		REL::VariantOffset(0x90, 0x92, 0x90),
		REL::VariantID(12890, 2277709, 0x1DF7120)  // bhkWorld::SetDeltaTime, VR: tested
	};
	// Main::DrawWorld_And_UI's call that clears the accumulator pass list, after the Pip-Boy local map: once a frame,
	// after every mod's update. True Scopes hooks it.
	inline constexpr CallSite DrawWorldAccumulatorClear{
		REL::VariantID(408683, 2228969, 0xD87A80),  // Main::DrawWorld_And_UI, VR: tested
		REL::VariantOffset(0x196, 0x1B6, 0x224),
		REL::VariantID(1569210, 2318323, 0x284ED30)  // OG 1569210, VR: tested
	};

	// Hits, damage and melee.

	// TaskQueueInterface::TaskUnpackFunc's call of Actor::DoHitMe. SCISSORS hooks it.
	inline constexpr CallSite TaskUnpackDoHitMe{
		REL::VariantID(1546751, 2229323, 0xDB0E00),  // TaskQueueInterface::TaskUnpackFunc, VR: tested
		REL::VariantOffset(0x921, 0x8F7, 0x96D),
		REL::VariantID(881215, 2231148, 0xE526D0)  // Actor::DoHitMe, VR: tested
	};
	// The per-part dismember step's call of BGSDismembermentManager::QueueDismemberment. SCISSORS hooks it. Not found on
	// 1.10.984 and 1.11.x yet (address 0 there).
	inline constexpr CallSite DismemberQueue{
		REL::VariantID(1138100, 0, 0xE1AA80),  // OG 1138100, VR: tested
		REL::VariantOffset(0x7E7, 0x0, 0x7E7),
		REL::VariantID(102565, 0, 0x293EB0)  // BGSDismembermentManager::QueueDismemberment, VR: tested
	};
	// The physics-contact damage visitor's call of its HitData builder (OG 633947). SCISSORS hooks it.
	inline constexpr CallSite ContactHitDataBuild{
		REL::VariantID(632384, 2230727, 0xE37500),  // ProcessDamageImpactsVisitor::operator, VR: tested
		REL::VariantOffset(0x17F, 0x182, 0x25A),
		REL::VariantID(633947, 2236850, 0x1043740)  // OG 633947, VR: tested
	};
	// Actor::DoHitMe's call of Actor::DoDamage. SCISSORS hooks it.
	inline constexpr CallSite DoHitMeDoDamage{
		REL::VariantID(881215, 2231148, 0xE526D0),  // Actor::DoHitMe, VR: tested
		REL::VariantOffset(0x2C0, 0x52D, 0x2C3),
		REL::VariantID(1539010, 2229735, 0xDCA920)  // Actor::DoDamage, VR: tested
	};
	// Actor::DoHitMe's call of Actor::ModActorValue. SCISSORS hooks it.
	inline constexpr CallSite DoHitMeLimbDamage1{
		REL::VariantID(881215, 2231148, 0xE526D0),  // Actor::DoHitMe, VR: tested
		REL::VariantOffset(0x7ED, 0xA69, 0x7EB),
		REL::VariantID(1227917, 2230987, 0xE481E0)  // Actor::ModActorValue, VR: tested
	};
	// Actor::DoHitMe's call of Actor::ModActorValue. SCISSORS hooks it.
	inline constexpr CallSite DoHitMeLimbDamage2{
		REL::VariantID(881215, 2231148, 0xE526D0),  // Actor::DoHitMe, VR: tested
		REL::VariantOffset(0xAF8, 0xD76, 0xAF1),
		REL::VariantID(1227917, 2230987, 0xE481E0)  // Actor::ModActorValue, VR: tested
	};
	// Actor::DoHitMe's call of Actor::Stagger. SCISSORS hooks it.
	inline constexpr CallSite DoHitMeStagger{
		REL::VariantID(881215, 2231148, 0xE526D0),  // Actor::DoHitMe, VR: tested
		REL::VariantOffset(0xF1C, 0x1195, 0xF11),
		REL::VariantID(1140790, 2230135, 0xDF7730)  // Actor::Stagger, VR: tested
	};
	// Actor::DoHitMe's call of Actor::DismemberLimbs. SCISSORS hooks it.
	inline constexpr CallSite DoHitMeDismember1{
		REL::VariantID(881215, 2231148, 0xE526D0),  // Actor::DoHitMe, VR: tested
		REL::VariantOffset(0x1148, 0x13CA, 0x113B),
		REL::VariantID(348276, 2230058, 0xDEE700)  // Actor::DismemberLimbs, VR: tested
	};
	// Actor::DoHitMe's call of Actor::DismemberLimbs. SCISSORS hooks it.
	inline constexpr CallSite DoHitMeDismember2{
		REL::VariantID(881215, 2231148, 0xE526D0),  // Actor::DoHitMe, VR: tested
		REL::VariantOffset(0x1210, 0x148E, 0x1201),
		REL::VariantID(348276, 2230058, 0xDEE700)  // Actor::DismemberLimbs, VR: tested
	};
	// Actor::DoHitMe's call of Actor::DismemberLimbs. SCISSORS hooks it.
	inline constexpr CallSite DoHitMeDismember3{
		REL::VariantID(881215, 2231148, 0xE526D0),  // Actor::DoHitMe, VR: tested
		REL::VariantOffset(0x1269, 0x1510, 0x1259),
		REL::VariantID(348276, 2230058, 0xDEE700)  // Actor::DismemberLimbs, VR: tested
	};
	// Actor::DoHitMe's call of Actor::Stagger. SCISSORS hooks it.
	inline constexpr CallSite DoHitMeLimbCritical{
		REL::VariantID(881215, 2231148, 0xE526D0),  // Actor::DoHitMe, VR: tested
		REL::VariantOffset(0x12C0, 0x156F, 0x12B0),
		REL::VariantID(1140790, 2230135, 0xDF7730)  // Actor::Stagger, VR: tested
	};
	// Actor::DoHitMe's call of Actor::GetCharController. SCISSORS hooks it.
	inline constexpr CallSite DoHitMeCharController{
		REL::VariantID(881215, 2231148, 0xE526D0),  // Actor::DoHitMe, VR: tested
		REL::VariantOffset(0x158B, 0x184E, 0x1592),
		REL::VariantID(396460, 2229651, 0xDC42E0)  // Actor::GetCharController, VR: tested
	};
	// Actor::DoHitMe's call of the blood and hit-effect handler (OG 1007554), reached with damage > 0 and no bash.
	// SCISSORS hooks it.
	inline constexpr CallSite DoHitMeBloodHandler{
		REL::VariantID(881215, 2231148, 0xE526D0),  // Actor::DoHitMe, VR: tested
		REL::VariantOffset(0x1CAB, 0x2050, 0x1CA6),
		REL::VariantID(1007554, 2230117, 0xDF56F0)  // OG 1007554, VR: tested
	};
	// A native melee hit's call of Actor::CombatHit. SCISSORS hooks it.
	inline constexpr CallSite MeleeCombatHit1{
		REL::VariantID(216550, 2231149, 0xE547D0),  // OG 216550, VR: tested
		REL::VariantOffset(0x3AD, 0x497, 0x3C1),
		REL::VariantID(401356, 2231181, 0xE57EB0)  // Actor::CombatHit, VR: tested
	};
	// Actor::DoWeaponKillForce's call of CombatFormulas::GetDeathForce. SCISSORS hooks it.
	inline constexpr CallSite WeaponKillDeathForce{
		REL::VariantID(1481263, 2231184, 0xE59AE0),  // Actor::DoWeaponKillForce, VR: tested
		REL::VariantOffset(0x24B, 0x1F7, 0x24B),
		REL::VariantID(708559, 2209023, 0x64EBE0)  // CombatFormulas::GetDeathForce, VR: tested
	};
	// A native melee hit's call of Actor::CombatHit. SCISSORS hooks it. Not found on 1.10.984 and 1.11.x yet (address 0
	// there).
	inline constexpr CallSite MeleeCombatHit2{
		REL::VariantID(1274872, 0, 0xE5F6B0),  // OG 1274872, VR: tested
		REL::VariantOffset(0xCE, 0x0, 0xCE),
		REL::VariantID(401356, 0, 0xE57EB0)  // Actor::CombatHit, VR: tested
	};
	// A native melee hit's call of Actor::CombatHit. SCISSORS hooks it. Not found on 1.10.984 and 1.11.x yet (address 0
	// there).
	inline constexpr CallSite MeleeCombatHit5{
		REL::VariantID(1469205, 0, 0xE60EF0),  // OG 1469205, VR: tested
		REL::VariantOffset(0xAE, 0x0, 0xAE),
		REL::VariantID(401356, 0, 0xE57EB0)  // Actor::CombatHit, VR: tested
	};
	// HitData::InitializeHitData's call of HitData::SetTargetedLimb. SCISSORS hooks it.
	inline constexpr CallSite MeleeHitDataTargetedLimb{
		REL::VariantID(1330650, 2236845, 0x1042950),  // HitData::InitializeHitData, VR: tested
		REL::VariantOffset(0x667, 0x677, 0x667),
		REL::VariantID(1035766, 2236863, 0x1044FF0)  // HitData::SetTargetedLimb, VR: tested
	};
	// Projectile::ProcessImpacts's call of Projectile::ApplyImpactForce. SCISSORS hooks it.
	inline constexpr CallSite ProjectileImpactForce{
		REL::VariantID(1011918, 2236980, 0x1050CE0),  // Projectile::ProcessImpacts, VR: tested
		REL::VariantOffset(0xB3C, 0xB72, 0xB3C),
		REL::VariantID(962090, 2237074, 0x105A780)  // Projectile::ApplyImpactForce, VR: tested
	};
	// A projectile melee hit's call of Actor::CombatHit. SCISSORS hooks it.
	inline constexpr CallSite MeleeCombatHit3{
		REL::VariantID(1049139, 2237053, 0x1057640),  // OG 1049139, VR: tested
		REL::VariantOffset(0x8A, 0x8A, 0x8A),
		REL::VariantID(401356, 2231181, 0xE57EB0)  // Actor::CombatHit, VR: tested
	};
	// bhkCharProxyController::processConstraintsCallback's call of bhkCharacterController::IsHurtfulBody. SCISSORS hooks
	// it.
	inline constexpr CallSite CharProxyHurtfulBody{
		REL::VariantID(1192093, 2278536, 0x1E4B7E0),  // bhkCharProxyController::processConstraintsCallback, VR: tested
		REL::VariantOffset(0xA83, 0xA6A, 0xA83),
		REL::VariantID(731633, 2278228, 0x1E240C0)  // bhkCharacterController::IsHurtfulBody, VR: tested
	};
	// bhkCharRigidBodyController::PostCollide's call of bhkCharacterController::IsHurtfulBody. SCISSORS hooks it.
	inline constexpr CallSite CharRigidBodyHurtfulBody{
		REL::VariantID(94918, 2278692, 0x1E54B20),  // bhkCharRigidBodyController::PostCollide, VR: tested
		REL::VariantOffset(0x213, 0x26A, 0x213),
		REL::VariantID(731633, 2278228, 0x1E240C0)  // bhkCharacterController::IsHurtfulBody, VR: tested
	};

	// Ragdoll and animation graphs.

	// A call of the add-ragdoll graph visitor (BSAnimationGraphManager::ForEachAnimationGraph, OG 258136). SCISSORS hooks
	// it. Not found on 1.10.984 and 1.11.x yet (address 0 there).
	inline constexpr CallSite RagdollAddCall3{
		REL::VariantID(71677, 0, 0xDB4DA0),  // OG 71677, VR: tested
		REL::VariantOffset(0x29, 0x0, 0x29),
		REL::VariantID(258136, 0, 0xDB4CC0)  // BSAnimationGraphManager::ForEachAnimationGraph, VR: tested
	};
	// IAnimationGraphManagerHolder::ForEachAnimationGraph's call of BSAnimationGraphManager::ForEachAnimationGraph.
	// SCISSORS hooks it. Not found on 1.10.984 and 1.11.x yet (address 0 there).
	inline constexpr CallSite RagdollSetWorldCall5{
		REL::VariantID(496511, 0, 0xDB4ED0),  // IAnimationGraphManagerHolder::ForEachAnimationGraph, VR: tested
		REL::VariantOffset(0x29, 0x0, 0x29),
		REL::VariantID(683498, 0, 0xDB4DF0)  // BSAnimationGraphManager::ForEachAnimationGraph, VR: tested
	};
	// Actor::RagdollInstant's call of BSAnimationGraphManager::ForEachAnimationGraph. SCISSORS hooks it.
	inline constexpr CallSite RagdollAddCall5{
		REL::VariantID(313796, 2229574, 0xDC0930),  // Actor::RagdollInstant, VR: tested
		REL::VariantOffset(0x159, 0xF6, 0x159),
		REL::VariantID(258136, 2230583, 0xDB4CC0)  // BSAnimationGraphManager::ForEachAnimationGraph, VR: tested
	};
	// A call of the add-ragdoll graph visitor (OG 258136). SCISSORS hooks it.
	inline constexpr CallSite RagdollAddCall6{
		REL::VariantID(1338178, 2229704, 0xDC68E0),  // OG 1338178, VR: tested
		REL::VariantOffset(0xC9E, 0xCB2, 0xC9E),
		REL::VariantID(258136, 2230583, 0xDB4CC0)  // BSAnimationGraphManager::ForEachAnimationGraph, VR: tested
	};
	// A call of the set-physics-world graph visitor (OG 683498). SCISSORS hooks it.
	inline constexpr CallSite RagdollSetWorldCall6{
		REL::VariantID(1252936, 2229705, 0xDC7710),  // OG 1252936, VR: tested
		REL::VariantOffset(0x3F3, 0x2E4, 0x3F3),
		REL::VariantID(683498, 2230588, 0xDB4DF0)  // BSAnimationGraphManager::ForEachAnimationGraph, VR: tested
	};
	// The actor movement update's call of the animation-driven route (OG 39187). SCISSORS hooks it.
	inline constexpr CallSite ActorMoveRouteEarly{
		REL::VariantID(1479787, 2229759, 0xDCD970),  // OG 1479787, VR: tested
		REL::VariantOffset(0x63, 0x65, 0x63),
		REL::VariantID(39187, 2229765, 0xDCE360)  // Actor::GetTransformFromGraph, VR: tested
	};
	// Actor::InitiateCommandModeTravelPackage's call of AIProcess::StopCurrentIdle. Companions Voice Commands hooks it.
	inline constexpr CallSite CommandTravelStopIdle{
		REL::VariantID(8493, 2229825, 0xDD2D90),  // Actor::InitiateCommandModeTravelPackage, VR: tested
		REL::VariantOffset(0x10B, 0x10D, 0x10B),
		REL::VariantID(434460, 2231705, 0xE89B90)  // AIProcess::StopCurrentIdle, VR: tested
	};
	// Actor::Move's call of BSAnimationGraphManager::ForEachAnimationGraph. SCISSORS hooks it. Not found on 1.10.984 and
	// 1.11.x yet (address 0 there).
	inline constexpr CallSite ActorMoveRagdollQuery{
		REL::VariantID(737625, 0, 0xDDD900),  // Actor::Move, VR: tested
		REL::VariantOffset(0x3B8, 0x0, 0x3B8),
		REL::VariantID(453608, 0, 0xE25CA0)  // BSAnimationGraphManager::ForEachAnimationGraph, VR: tested
	};
	// Actor::FinishLoadGame's call of the add-ragdoll graph visitor (OG 258136). SCISSORS hooks it.
	inline constexpr CallSite RagdollAddCall4{
		REL::VariantID(955509, 2230072, 0xDF12E0),  // OG 955509, VR: tested
		REL::VariantOffset(0x574, 0x5CE, 0x594),
		REL::VariantID(258136, 2230583, 0xDB4CC0)  // BSAnimationGraphManager::ForEachAnimationGraph, VR: tested
	};
	// Actor::KillImpl's call of the set-physics-world graph visitor (OG 683498). SCISSORS hooks it. Not found on 1.10.984
	// and 1.11.x yet (address 0 there).
	inline constexpr CallSite RagdollSetWorldCall7{
		REL::VariantID(319011, 0, 0xE034A0),  // OG 319011, VR: tested
		REL::VariantOffset(0x15A8, 0x0, 0x15A8),
		REL::VariantID(683498, 0, 0xDB4DF0)  // BSAnimationGraphManager::ForEachAnimationGraph, VR: tested
	};
	// Actor::KillImpl's call of the add-ragdoll graph visitor (OG 258136). SCISSORS hooks it.
	inline constexpr CallSite RagdollAddCall7{
		REL::VariantID(319011, 2230339, 0xE034A0),  // OG 319011, VR: tested
		REL::VariantOffset(0x16B6, 0x1AEA, 0x16B6),
		REL::VariantID(258136, 2230583, 0xDB4CC0)  // BSAnimationGraphManager::ForEachAnimationGraph, VR: tested
	};
	// A call of the set-physics-world graph visitor (OG 683498). SCISSORS hooks it.
	inline constexpr CallSite RagdollSetWorldCall8{
		REL::VariantID(1015464, 2230536, 0xE14FF0),  // OG 1015464, VR: tested
		REL::VariantOffset(0x3D, 0x2A, 0x3D),
		REL::VariantID(683498, 2230588, 0xDB4DF0)  // BSAnimationGraphManager::ForEachAnimationGraph, VR: tested
	};
	// A graph variable cache getter's call of OG 644629 (an actor's middle-high process, +0x260). ROCK hooks it.
	inline constexpr CallSite GraphVariableCache1{
		REL::VariantID(469526, 2230539, 0xE15170),  // OG 469526, VR: tested
		REL::VariantOffset(0x1C, 0x1C, 0x1C),
		REL::VariantID(644629, 2232318, 0xEC5590)  // OG 644629, VR: tested
	};
	// A graph variable cache getter's call of OG 644629. ROCK hooks it.
	inline constexpr CallSite GraphVariableCache2{
		REL::VariantID(1520268, 2230540, 0xE151D0),  // OG 1520268, VR: tested
		REL::VariantOffset(0x1C, 0x1C, 0x1C),
		REL::VariantID(644629, 2232318, 0xEC5590)  // OG 644629, VR: tested
	};
	// A graph variable cache getter's call of OG 644629. ROCK hooks it.
	inline constexpr CallSite GraphVariableCache3{
		REL::VariantID(987808, 2230541, 0xE15230),  // OG 987808, VR: tested
		REL::VariantOffset(0x1C, 0x1C, 0x1C),
		REL::VariantID(644629, 2232318, 0xEC5590)  // OG 644629, VR: tested
	};
	// A graph variable cache getter's call of OG 644629. ROCK hooks it.
	inline constexpr CallSite GraphVariableCache4{
		REL::VariantID(455758, 2230542, 0xE15290),  // OG 455758, VR: tested
		REL::VariantOffset(0x1B, 0x1B, 0x1B),
		REL::VariantID(644629, 2232318, 0xEC5590)  // OG 644629, VR: tested
	};
	// A graph variable cache getter's call of OG 644629. ROCK hooks it.
	inline constexpr CallSite GraphVariableCache5{
		REL::VariantID(1506613, 2230543, 0xE152F0),  // OG 1506613, VR: tested
		REL::VariantOffset(0x1B, 0x1B, 0x1B),
		REL::VariantID(644629, 2232318, 0xEC5590)  // OG 644629, VR: tested
	};
	// A graph variable cache getter's call of OG 644629. ROCK hooks it.
	inline constexpr CallSite GraphVariableCache6{
		REL::VariantID(974083, 2230544, 0xE15350),  // OG 974083, VR: tested
		REL::VariantOffset(0x1B, 0x1B, 0x1B),
		REL::VariantID(644629, 2232318, 0xEC5590)  // OG 644629, VR: tested
	};
	// ActorMediator::ProcessEvent's re-dispatch of the action (OG 502376). SCISSORS hooks it.
	inline constexpr CallSite ActorMediatorRedispatch{
		REL::VariantID(315879, 2231430, 0xE752E0),  // OG 315879, VR: tested
		REL::VariantOffset(0x36, 0x36, 0x36),
		REL::VariantID(502376, 2231428, 0xE75200)  // ActorMediator::DoAction, VR: tested
	};
	// A call of the set-physics-world graph visitor (OG 683498). SCISSORS hooks it.
	inline constexpr CallSite RagdollSetWorldCall4{
		REL::VariantID(308185, 2232383, 0xEC7F70),  // OG 308185, VR: tested
		REL::VariantOffset(0x10F, 0xC7, 0x10F),
		REL::VariantID(683498, 2230588, 0xDB4DF0)  // BSAnimationGraphManager::ForEachAnimationGraph, VR: tested
	};
	// A call of the add-ragdoll graph visitor (OG 258136). SCISSORS hooks it.
	inline constexpr CallSite RagdollAddCall2{
		REL::VariantID(308185, 2232383, 0xEC7F70),  // OG 308185, VR: tested
		REL::VariantOffset(0x1D3, 0x14D, 0x1D3),
		REL::VariantID(258136, 2230583, 0xDB4CC0)  // BSAnimationGraphManager::ForEachAnimationGraph, VR: tested
	};
	// AIProcess::SetSitSleepState's call that resets the ragdoll drivers (OG 629195). SCISSORS hooks it. Not found on
	// 1.10.984 and 1.11.x yet (address 0 there).
	inline constexpr CallSite RagdollResetCall1{
		REL::VariantID(1459515, 0, 0xEC8D80),  // AIProcess::SetSitSleepState, VR: tested
		REL::VariantOffset(0x6B4, 0x0, 0x6BD),
		REL::VariantID(629195, 0, 0xEDECE0)  // OG 629195, VR: tested
	};
	// AIProcess::SetSitSleepState's call of BSAnimationGraphManager::ForEachAnimationGraph. SCISSORS hooks it.
	inline constexpr CallSite RagdollSetWorldCall1{
		REL::VariantID(1459515, 2232394, 0xEC8D80),  // AIProcess::SetSitSleepState, VR: tested
		REL::VariantOffset(0x6FD, 0x852, 0x706),
		REL::VariantID(683498, 2230588, 0xDB4DF0)  // BSAnimationGraphManager::ForEachAnimationGraph, VR: tested
	};
	// AIProcess::SetupCharacterControllerForSitSleep's call of BSAnimationGraphManager::ForEachAnimationGraph. SCISSORS
	// hooks it.
	inline constexpr CallSite RagdollSetWorldCall2{
		REL::VariantID(369692, 2232541, 0xECEDD0),  // AIProcess::SetupCharacterControllerForSitSleep, VR: tested
		REL::VariantOffset(0x10E, 0x137, 0x10E),
		REL::VariantID(683498, 2230588, 0xDB4DF0)  // BSAnimationGraphManager::ForEachAnimationGraph, VR: tested
	};
	// A call of the set-physics-world graph visitor (OG 683498). SCISSORS hooks it.
	inline constexpr CallSite RagdollSetWorldCall3{
		REL::VariantID(803087, 2232584, 0xED7E20),  // OG 803087, VR: tested
		REL::VariantOffset(0x2CD, 0x257, 0x2CD),
		REL::VariantID(683498, 2230588, 0xDB4DF0)  // BSAnimationGraphManager::ForEachAnimationGraph, VR: tested
	};
	// A call of the add-ragdoll graph visitor (OG 258136). SCISSORS hooks it.
	inline constexpr CallSite RagdollAddCall1{
		REL::VariantID(803087, 2232584, 0xED7E20),  // OG 803087, VR: tested
		REL::VariantOffset(0x35B, 0x279, 0x35B),
		REL::VariantID(258136, 2230583, 0xDB4CC0)  // BSAnimationGraphManager::ForEachAnimationGraph, VR: tested
	};
	// A call that resets the ragdoll drivers (OG 629195). SCISSORS hooks it. Not found on 1.10.984 and 1.11.x yet (address
	// 0 there).
	inline constexpr CallSite RagdollResetCall2{
		REL::VariantID(442212, 0, 0xEDEDC0),  // OG 442212, VR: tested
		REL::VariantOffset(0x29, 0x0, 0x29),
		REL::VariantID(629195, 0, 0xEDECE0)  // OG 629195, VR: tested
	};
	// A call that resets the ragdoll drivers (OG 629195). SCISSORS hooks it. Not found on 1.10.984 and 1.11.x yet (address
	// 0 there).
	inline constexpr CallSite RagdollResetCall3{
		REL::VariantID(289657, 0, 0xFF1A90),  // OG 289657, VR: tested
		REL::VariantOffset(0x128, 0x0, 0x128),
		REL::VariantID(629195, 0, 0xEDECE0)  // OG 629195, VR: tested
	};
	// A call of the set-physics-world graph visitor (OG 683498). SCISSORS hooks it. Not found on 1.10.984 and 1.11.x yet
	// (address 0 there).
	inline constexpr CallSite RagdollSetWorldCall9{
		REL::VariantID(660111, 0, 0xFF2040),  // OG 660111, VR: tested
		REL::VariantOffset(0x11D, 0x0, 0x11D),
		REL::VariantID(683498, 0, 0xDB4DF0)  // BSAnimationGraphManager::ForEachAnimationGraph, VR: tested
	};
	// A call of the set-physics-world graph visitor (OG 683498). SCISSORS hooks it. Not found on 1.10.984 and 1.11.x yet
	// (address 0 there).
	inline constexpr CallSite RagdollSetWorldCall10{
		REL::VariantID(264237, 0, 0x1486570),  // OG 264237, VR: tested
		REL::VariantOffset(0x96, 0x0, 0x96),
		REL::VariantID(683498, 0, 0xDB4DF0)  // BSAnimationGraphManager::ForEachAnimationGraph, VR: tested
	};
	// A call of the add-ragdoll graph visitor (OG 258136). SCISSORS hooks it. Not found on 1.10.984 and 1.11.x yet
	// (address 0 there).
	inline constexpr CallSite RagdollAddCall8{
		REL::VariantID(264237, 0, 0x1486570),  // OG 264237, VR: tested
		REL::VariantOffset(0xD5, 0x0, 0xD5),
		REL::VariantID(258136, 0, 0xDB4CC0)  // BSAnimationGraphManager::ForEachAnimationGraph, VR: tested
	};
	// BShkbAnimationGraph::BeforeWholePhysicsUpdate's call of hkbRagdollDriver::driveToPose. SCISSORS hooks it.
	inline constexpr CallSite RagdollDriveToPose{
		REL::VariantID(1348502, 2256836, 0x16A3EE0),  // BShkbAnimationGraph::BeforeWholePhysicsUpdate, VR: tested
		REL::VariantOffset(0x12F, 0x144, 0x12F),
		REL::VariantID(993992, 2258034, 0x177E7C0)  // hkbRagdollDriver::driveToPose, VR: tested
	};
	// BShkbAnimationGraph::AfterWholePhysicsUpdate's call of hkbRagdollDriver::postPhysics. SCISSORS hooks it.
	inline constexpr CallSite RagdollPostPhysics{
		REL::VariantID(1414229, 2256837, 0x16A40B0),  // BShkbAnimationGraph::AfterWholePhysicsUpdate, VR: tested
		REL::VariantOffset(0x1EA, 0x1DC, 0x1EA),
		REL::VariantID(560275, 2258035, 0x177FCE0)  // hkbRagdollDriver::postPhysics, VR: tested
	};
	// BShkbAnimationGraph::InterpPose's call of `anonymous_namespace'::DoFootIK. SCISSORS hooks it.
	inline constexpr CallSite FootIKCall1{
		REL::VariantID(1273937, 2256850, 0x16A5360),  // BShkbAnimationGraph::InterpPose, VR: tested
		REL::VariantOffset(0x385, 0x3B1, 0x385),
		REL::VariantID(565284, 2257045, 0x16B0060)  // `anonymous_namespace'::DoFootIK, VR: tested
	};
	// BShkbAnimationGraph::InterpPose's call of `anonymous_namespace'::DoFootIK. SCISSORS hooks it.
	inline constexpr CallSite FootIKCall2{
		REL::VariantID(1273937, 2256850, 0x16A5360),  // BShkbAnimationGraph::InterpPose, VR: tested
		REL::VariantOffset(0x5FE, 0x63A, 0x5FE),
		REL::VariantID(565284, 2257045, 0x16B0060)  // `anonymous_namespace'::DoFootIK, VR: tested
	};
	// BShkbAnimationGraph::UseContextEventQueue's call of hkbEventQueue::enqueueAll. ROCK hooks it.
	inline constexpr CallSite GraphEventQueueCopy1{
		REL::VariantID(777324, 2256852, 0x16A5F40),  // BShkbAnimationGraph::UseContextEventQueue, VR: tested
		REL::VariantOffset(0xBB, 0xB2, 0xBB),
		REL::VariantID(1164362, 2260721, 0x190DC60)  // hkbEventQueue::enqueueAll, VR: tested
	};
	// BShkbAnimationGraph::UseContextEventQueue's call of hkbEventQueue::enqueueAll. ROCK hooks it.
	inline constexpr CallSite GraphEventQueueCopy2{
		REL::VariantID(777324, 2256852, 0x16A5F40),  // BShkbAnimationGraph::UseContextEventQueue, VR: tested
		REL::VariantOffset(0x118, 0x116, 0x118),
		REL::VariantID(1164362, 2260721, 0x190DC60)  // hkbEventQueue::enqueueAll, VR: tested
	};
	// hkbRagdollDriver::mapHighResPoseLocalToLowResPoseLocal's call of hkaSkeletonMapper::mapPose. SCISSORS hooks it.
	inline constexpr CallSite RagdollMapPoseToLowRes{
		REL::VariantID(1116532, 2258042, 0x17801B0),  // hkbRagdollDriver::mapHighResPoseLocalToLowResPoseLocal, VR: tested
		REL::VariantOffset(0x102, 0x102, 0x102),
		REL::VariantID(1271646, 2260576, 0x18F7350)  // hkaSkeletonMapper::mapPose, VR: tested
	};
	// hkbLodUtils::mapRagdollPoseUsingPartialLocalPose's call of hkaSkeletonMapper::mapPose. SCISSORS hooks it.
	inline constexpr CallSite RagdollMapPoseToAnimation1{
		REL::VariantID(4969, 2261019, 0x1928D10),  // hkbLodUtils::mapRagdollPoseUsingPartialLocalPose, VR: tested
		REL::VariantOffset(0xB1, 0xB4, 0xB1),
		REL::VariantID(1271646, 2260576, 0x18F7350)  // hkaSkeletonMapper::mapPose, VR: tested
	};
	// hkbLodUtils::mapRagdollPoseUsingPartialLocalPose's call of hkaSkeletonMapper::mapPose. SCISSORS hooks it.
	inline constexpr CallSite RagdollMapPoseToAnimation2{
		REL::VariantID(4969, 2261019, 0x1928D10),  // hkbLodUtils::mapRagdollPoseUsingPartialLocalPose, VR: tested
		REL::VariantOffset(0x144, 0x147, 0x144),
		REL::VariantID(1271646, 2260576, 0x18F7350)  // hkaSkeletonMapper::mapPose, VR: tested
	};
	// The character controller's world update's call of bhkNPCollisionObjectBase::SetSceneGraphTransformAndNotify (OG
	// 1001621): body to scene node. SCISSORS hooks it.
	inline constexpr CallSite CharControllerNodeFromBody{
		REL::VariantID(1235979, 2277967, 0x1E09890),  // bhkCharacterController::VR_UpdateWorldDataOffset, VR: tested
		REL::VariantOffset(0x2C6, 0x2C0, 0x2C6),
		REL::VariantID(1001621, 2277905, 0x1E06B00)  // OG 1001621, VR: tested
	};

	// Equipping and weapons.

	// BipedAnim::AttachBipedWeapon's call of BipedAnim::LoadAndAttachAddOn. ROCK hooks it.
	inline constexpr CallSite AttachBipedWeaponLoadAddOn{
		REL::VariantID(788361, 2194353, 0x1C8150),  // BipedAnim::AttachBipedWeapon, VR: tested
		REL::VariantOffset(0x1CA, 0x2D0, 0x1CA),
		REL::VariantID(243985, 2194371, 0x1C9F70)  // BipedAnim::LoadAndAttachAddOn, VR: tested
	};
	// BipedAnim::LoadAndAttachAddOn's call that connects the loaded add-on model (OG callee 291335). ROCK hooks it.
	inline constexpr CallSite LoadAndAttachAddOnConnect{
		REL::VariantID(243985, 2194371, 0x1C9F70),  // BipedAnim::LoadAndAttachAddOn, VR: tested
		REL::VariantOffset(0x2EB, 0x2DA, 0x3B3),
		REL::VariantID(291335, 2194392, 0x1CCEC0)  // OG 291335, VR: tested
	};
	// The add-on attach step's call of OG 596138, the last of ROCK's second-weapon model checks. ROCK hooks it.
	inline constexpr CallSite AddOnAttachCollision{
		REL::VariantID(1370428, 2194378, 0x1CA8C0),  // OG 1370428, VR: tested
		REL::VariantOffset(0x461, 0x45F, 0x470),
		REL::VariantID(596138, 2277727, 0x1DF97C0)  // OG 596138, VR: tested
	};
	// The drop factory's call of TESDataHandler::CreateReferenceAtLocation. ROCK hooks it.
	inline constexpr CallSite DropCreateReference{
		REL::VariantID(1044135, 2200922, 0x3E2850),  // OG 1044135, VR: tested
		REL::VariantOffset(0x271, 0x254, 0x271),
		REL::VariantID(500304, 2192301, 0x11BD80)  // TESDataHandler::CreateReferenceAtLocation, VR: tested
	};
	// TESObjectREFR::RemoveItem's call of the drop factory (DropCreateReference's function) that puts the removed item
	// into the world. Mentats' Drop Many Items Fix hooks it on 1.10.163.
	inline constexpr CallSite RemoveItemDropIntoWorld{
		REL::VariantID(943233, 2200919, 0x3E1A90),  // TESObjectREFR::RemoveItem, VR: tested
		REL::VariantOffset(0x3BB, 0x541, 0x42A),
		REL::VariantID(1044135, 2200922, 0x3E2850)  // OG 1044135, VR: tested
	};
	// BSTempEffectDebris::InitHavok's call of bhkWorld::AddObjectsAndMoveController. ROCK hooks it.
	inline constexpr CallSite DebrisInitHavokAttach{
		REL::VariantID(1459473, 2212061, 0x71D9B0),  // BSTempEffectDebris::InitHavok, VR: tested
		REL::VariantOffset(0x142, 0x134, 0x142),
		REL::VariantID(398592, 2277720, 0x1DF9250)  // bhkWorld::AddObjectsAndMoveController, VR: tested
	};
	// AttackBlockHandler::DoRightAttack's call of PlayerControls::DoAction. ROCK hooks it.
	inline constexpr CallSite RightAttackDoAction{
		REL::VariantID(1085820, 2234874, 0xFC7BA0),  // AttackBlockHandler::DoRightAttack, VR: tested
		REL::VariantOffset(0x44, 0x44, 0x44),
		REL::VariantID(818081, 2234796, 0xFC07E0)  // PlayerControls::DoAction, VR: tested
	};
	// PipboyManager::InitPipboy's call of AIProcess::SetWeaponBonesCulled, which hides the weapon for the Pip-Boy. ROCK
	// compares a return address with the call's (address() + 5).
	inline constexpr CallSite InitPipboyHideWeapon{
		REL::VariantID(1477369, 2225479, 0xC34780),  // PipboyManager::InitPipboy, VR: tested
		REL::VariantOffset(0xA1, 0xA7, 0xA1),
		REL::VariantID(397172, 2232535, 0xECEB90)  // AIProcess::SetWeaponBonesCulled, VR: tested
	};
	// WeaponHandlerHelper::WeaponSheatheHandler's call of AIProcess::SetWeaponBonesCulled, which hides the weapon put
	// away. ROCK compares a return address with the call's (address() + 5).
	inline constexpr CallSite SheatheHideWeapon{
		REL::VariantID(1085650, 2229546, 0xDBE6D0),  // WeaponHandlerHelper::WeaponSheatheHandler, VR: tested
		REL::VariantOffset(0x3A, 0x38, 0x3B),
		REL::VariantID(397172, 2232535, 0xECEB90)  // AIProcess::SetWeaponBonesCulled, VR: tested
	};
	// Actor::HandleItemEquip's call of AIProcess::SetWeaponBonesCulled, which hides the weapon on equipping. ROCK
	// compares a return address with the call's (address() + 5).
	inline constexpr CallSite HandleItemEquipHideWeapon{
		REL::VariantID(164912, 2229781, 0xDCF5E0),  // Actor::HandleItemEquip, VR: tested
		REL::VariantOffset(0x84, 0x84, 0x84),
		REL::VariantID(397172, 2232535, 0xECEB90)  // AIProcess::SetWeaponBonesCulled, VR: tested
	};

	// Pip-Boy, menus and Scaleform.

	// DropItemCommand::DoExecute's call of PipboyInventoryMenu::DropItem (the deferred drop). Heisenberg hooks it.
	inline constexpr CallSite PipboyDropItemDeferred{
		REL::VariantID(932935, 2219732, 0x9F7580),  // OG 932935, VR: tested
		REL::VariantOffset(0x14, 0x14, 0x14),
		REL::VariantID(311743, 2224163, 0xB9B9E0)  // PipboyInventoryMenu::DropItem, VR: tested
	};
	// The Pip-Boy inventory's call of PipboyInventoryMenu::DropItem. Heisenberg hooks it.
	inline constexpr CallSite PipboyDropItem{
		REL::VariantID(37891, 2224148, 0xB9AC50),  // OG 37891, VR: tested
		REL::VariantOffset(0x22F, 0x216, 0x22F),
		REL::VariantID(311743, 2224163, 0xB9B9E0)  // PipboyInventoryMenu::DropItem, VR: tested
	};
	// PipboyInventoryMenu::DoSelectItem's call of PipboyInventoryMenu::UseItem. ROCK hooks it.
	inline constexpr CallSite PipboySelectItemUseItem{
		REL::VariantID(941663, 2224167, 0xB9CE40),  // PipboyInventoryMenu::DoSelectItem, VR: tested
		REL::VariantOffset(0x17A, 0x17A, 0x17A),
		REL::VariantID(591762, 2224162, 0xB9B890)  // PipboyInventoryMenu::UseItem, VR: tested
	};
	// ScopeMenu's setup's call of GameMenuBase::SetUpButtonBar (the hold-breath hint). True Scopes hooks it.
	inline constexpr CallSite ScopeMenuSetUpButtonBar{
		REL::VariantID(465019, 2224469, 0xBC7BA0),  // OG 465019, VR: tested
		REL::VariantOffset(0x135, 0x195, 0x17A, 0x1E1),
		REL::VariantID(531584, 2223197, 0xB54040)  // GameMenuBase::SetUpButtonBar, VR: tested
	};
	// ScopeMenu::ProcessMessage's call of ImageSpaceModifierInstanceForm::Trigger (the scope blackout). True Scopes hooks
	// it.
	inline constexpr CallSite ScopeMenuBlackoutImodB{
		REL::VariantID(1287784, 2224471, 0xBC7F00),  // OG 1287784, VR: tested
		REL::VariantOffset(0x1CC, 0x1D0, 0x1CC, 0x1E1),
		REL::VariantID(179769, 2199906, 0x37CF50)  // ImageSpaceModifierInstanceForm::Trigger, VR: tested
	};
	// ScopeMenu's show callback's call of ImageSpaceModifierInstanceForm::Trigger (the scope blackout). 1.10.984 and later have
	// the callback inlined in the change of the scope menu's state. True Scopes hooks it.
	inline constexpr CallSite ScopeMenuBlackoutImodA{
		REL::VariantID(1125701, 2224485, 0xBC84E0),  // OG 1125701, VR: tested
		REL::VariantOffset(0xAE, 0x264, 0x9B),
		REL::VariantID(179769, 2199906, 0x37CF50)  // ImageSpaceModifierInstanceForm::Trigger, VR: tested
	};
	// PipboyInventoryData::GetMergeableStackEntry's call of PipboyInventoryData::IsUIMergeableStack. ROCK hooks it. Not
	// found on 1.10.984 and 1.11.x yet (address 0 there).
	inline constexpr CallSite PipboySameRowMergeable{
		REL::VariantID(919604, 0, 0xC23850),  // PipboyInventoryData::GetMergeableStackEntry, VR: tested
		REL::VariantOffset(0x14A, 0x0, 0x14A),
		REL::VariantID(812831, 0, 0xC239E0)  // PipboyInventoryData::IsUIMergeableStack, VR: tested
	};
	// The input handler's call of the VATS / V.A.N.S. decision (OG 1313739). ROCK hooks it.
	inline constexpr CallSite VATSDecision{
		REL::VariantID(927099, 2249425, 0x1326760),  // OG 927099, VR: tested
		REL::VariantOffset(0x1BB, 0x15B, 0x230),
		REL::VariantID(1313739, 2224716, 0xBEB280)  // OG 1313739, VR: tested
	};
	// MenuOpenHandler's call of PauseMenu::TogglePauseMenu: the pause button. A hook here leaves the handler's VATS, workshop and
	// console alone, and the menu's other openers.
	inline constexpr CallSite PauseButtonToggle{
		REL::VariantID(927099, 2249425, 0x1326760),  // MenuOpenHandler::OnButtonEvent, VR: tested
		REL::VariantOffset(0x33C, 0x2DE, 0x4DB, 0x2E5),
		REL::VariantID(466621, 2223963, 0xB8A7A0)  // PauseMenu::TogglePauseMenu, VR: checked
	};
	// MenuOpenHandler's call of Console::ToggleOpenConsole: the console's key.
	inline constexpr CallSite ConsoleKeyToggle{
		REL::VariantID(927099, 2249425, 0x1326760),  // MenuOpenHandler::OnButtonEvent, VR: tested
		REL::VariantOffset(0x25C, 0x1FC, 0x2C9),
		REL::VariantID(1484235, 2248542, 0x12DCD00)  // Console::ToggleOpenConsole, VR: checked
	};
	// The call of Workshop::StartNearbyWorkshop by the button that is held near a workshop: the point of view's on flat
	// (TogglePOVHandler), the pause button on VR (MenuOpenHandler).
	inline constexpr CallSite WorkshopButtonStart{
		REL::VariantID(1263350, 2234890, 0x1326760),  // the handler's OnButtonEvent, VR: checked
		REL::VariantOffset(0x1B4, 0x1B4, 0x5D4),
		REL::VariantID(937340, 2194880, 0x1FDE20)  // Workshop::StartNearbyWorkshop, VR: checked
	};
	// The other call of Workshop::StartNearbyWorkshop a button leads to on flat, which holding the point of view's near a workshop
	// reaches first: that of the prompt the HUD shows there. FO4VR has none.
	inline constexpr CallSite WorkshopPromptStart{
		REL::VariantID(290345, 2225098, 0),  // nsWorkshopMenu::WorkshopMenuPromptRequest::OnPromptPressed, VR: broken (VR has none)
		REL::VariantOffset(0x34, 0x34, 0x0),
		REL::VariantID(937340, 2194880, 0x1FDE20)  // Workshop::StartNearbyWorkshop, VR: checked
	};
	// ReadyWeaponHandler's call of PlayerControls::DoAction for a reload. The handler draws and holsters by a virtual, so a hook here
	// stops the reload alone. VR's handler has the flat game's copy of the call too, at 0x5B4, which the wands never reach.
	inline constexpr CallSite ReloadButtonAction{
		REL::VariantID(1411297, 2234886, 0xFC9220),  // ReadyWeaponHandler::OnButtonEvent, VR: tested
		REL::VariantOffset(0x2D4, 0x35A, 0x28E),
		REL::VariantID(818081, 2234796, 0xFC07E0)  // PlayerControls::DoAction, VR: tested
	};
	// The GFx movie's key dispatch (OG 372723). ROCK hooks it.
	inline constexpr CallSite GFxKeyDispatch{
		REL::VariantID(1198450, 2287217, 0x218FAB0),  // OG 1198450, VR: tested
		REL::VariantOffset(0xC4, 0xB7, 0xC4),
		REL::VariantID(372723, 2287218, 0x218FD80)  // Scaleform::GFx::MovieImpl::ProcessKeyboard, VR: tested
	};
	// An input-ring allocation (Scaleform::GFx::InputEventsQueue::AddEmptyQueueEntry). ROCK hooks it. Not found on
	// 1.10.984 and 1.11.x yet (address 0 there).
	inline constexpr CallSite GFxInputRingAllocate2{
		REL::VariantID(945067, 0, 0x2294DA0),  // OG 945067, VR: tested
		REL::VariantOffset(0x18, 0x0, 0x18),
		REL::VariantID(412909, 0, 0x2294E00)  // Scaleform::GFx::InputEventsQueue::AddEmptyQueueEntry, VR: tested
	};
	// An input-ring allocation (InputEventsQueue::AddEmptyQueueEntry). ROCK hooks it. Not found on 1.10.984 and 1.11.x yet
	// (address 0 there).
	inline constexpr CallSite GFxInputRingAllocate3{
		REL::VariantID(319797, 0, 0x2294E70),  // OG 319797, VR: tested
		REL::VariantOffset(0x18, 0x0, 0x18),
		REL::VariantID(412909, 0, 0x2294E00)  // Scaleform::GFx::InputEventsQueue::AddEmptyQueueEntry, VR: tested
	};
	// An input-ring allocation (InputEventsQueue::AddEmptyQueueEntry). ROCK hooks it. Not found on 1.10.984 and 1.11.x yet
	// (address 0 there).
	inline constexpr CallSite GFxInputRingAllocate4{
		REL::VariantID(931316, 0, 0x2294EC0),  // OG 931316, VR: tested
		REL::VariantOffset(0x18, 0x0, 0x18),
		REL::VariantID(412909, 0, 0x2294E00)  // Scaleform::GFx::InputEventsQueue::AddEmptyQueueEntry, VR: tested
	};
	// The key event's input-ring allocation (InputEventsQueue::AddEmptyQueueEntry). ROCK hooks it. Not found on 1.10.984
	// and 1.11.x yet (address 0 there).
	inline constexpr CallSite GFxInputRingAllocateKey{
		REL::VariantID(133305, 0, 0x2294F50),  // OG 133305, VR: tested
		REL::VariantOffset(0x18, 0x0, 0x18),
		REL::VariantID(412909, 0, 0x2294E00)  // Scaleform::GFx::InputEventsQueue::AddEmptyQueueEntry, VR: tested
	};
	// An input-ring allocation (InputEventsQueue::AddEmptyQueueEntry). ROCK hooks it. Not found on 1.10.984 and 1.11.x yet
	// (address 0 there).
	inline constexpr CallSite GFxInputRingAllocate1{
		REL::VariantID(1183654, 0, 0x2294FB0),  // OG 1183654, VR: tested
		REL::VariantOffset(0x3F, 0x0, 0x3F),
		REL::VariantID(412909, 0, 0x2294E00)  // Scaleform::GFx::InputEventsQueue::AddEmptyQueueEntry, VR: tested
	};
	// An input-ring allocation (InputEventsQueue::AddEmptyQueueEntry). ROCK hooks it. Not found on 1.10.984 and 1.11.x yet
	// (address 0 there).
	inline constexpr CallSite GFxInputRingAllocate5{
		REL::VariantID(119525, 0, 0x2295070),  // OG 119525, VR: tested
		REL::VariantOffset(0x3F, 0x0, 0x3F),
		REL::VariantID(412909, 0, 0x2294E00)  // Scaleform::GFx::InputEventsQueue::AddEmptyQueueEntry, VR: tested
	};
	// An input-ring allocation (InputEventsQueue::AddEmptyQueueEntry). ROCK hooks it. Not found on 1.10.984 and 1.11.x yet
	// (address 0 there).
	inline constexpr CallSite GFxInputRingAllocate6{
		REL::VariantID(464798, 0, 0x22950F0),  // OG 464798, VR: tested
		REL::VariantOffset(0x18, 0x0, 0x18),
		REL::VariantID(412909, 0, 0x2294E00)  // Scaleform::GFx::InputEventsQueue::AddEmptyQueueEntry, VR: tested
	};

	// World, references and decals.

	// TESDataHandler::CreateReferenceAtLocation's call of TESObjectREFR::SetLocationOnReference. ROCK hooks it.
	inline constexpr CallSite CreateReferenceSetLocation{
		REL::VariantID(500304, 2192301, 0x11BD80),  // TESDataHandler::CreateReferenceAtLocation, VR: tested
		REL::VariantOffset(0x4BD, 0x71C, 0x4BD),
		REL::VariantID(1101832, 2201138, 0x3F4370)  // TESObjectREFR::SetLocationOnReference, VR: tested
	};
	// BGSDecalManager::AddDecal's call of BSVisit::TraverseScenegraphAVObjects. SCISSORS hooks it.
	inline constexpr CallSite AddDecalSkinnedWalk{
		REL::VariantID(550968, 2193648, 0x186D60),  // BGSDecalManager::AddDecal, VR: tested
		REL::VariantOffset(0x118, 0x11F, 0x118),
		REL::VariantID(122910, 2193686, 0x18BE70)  // BSVisit::TraverseScenegraphAVObjects, VR: tested
	};
	// BGSDecalManager::InitializeNonSkinnedDecal's call of MemoryManager::Allocate. SCISSORS hooks it. Not found on
	// 1.10.984 and 1.11.x yet (address 0 there).
	inline constexpr CallSite NonSkinnedDecalAllocate{
		REL::VariantID(1228078, 0, 0x186F80),  // BGSDecalManager::InitializeNonSkinnedDecal, VR: tested
		REL::VariantOffset(0xA87, 0x0, 0xA87),
		REL::VariantID(652767, 0, 0x1B91950)  // MemoryManager::Allocate, VR: tested
	};
	// Workshop::Update's call of the red (invalid placement) state function; Place in Red NOPs it. Place in Red hooks it.
	inline constexpr CallSite WorkshopUpdateRedState{
		REL::VariantID(679561, 2194908, 0x1FEC10),  // Workshop::Update, VR: tested
		REL::VariantOffset(0x349E, 0x3715, 0x3660),
		REL::VariantID(1565251, 2195650, 0x20BE90)  // OG 1565251, VR: tested
	};
	// Workshop::CreateNewReference's call of ImageSpaceEffectVatsTarget::SetOverrideColor. Place in Red hooks it.
	inline constexpr CallSite WorkshopNewReferenceOverrideColor{
		REL::VariantID(1042671, 2195118, 0x216AB0),  // Workshop::CreateNewReference, VR: tested
		REL::VariantOffset(0x479, 0x676, 0x450),
		REL::VariantID(403512, 2317986, 0x282D660)  // ImageSpaceEffectVatsTarget::SetOverrideColor, VR: tested
	};
	// BSTempEffectGeometryDecal::BSTempEffectGeometryDecal's call of BSRandom::FloatTwoPi. SCISSORS hooks it.
	inline constexpr CallSite GeometryDecalRandomRotation{
		REL::VariantID(907593, 2212074, 0x71EA10),  // BSTempEffectGeometryDecal::BSTempEffectGeometryDecal, VR: tested
		REL::VariantOffset(0xB8, 0xA9, 0xB8),
		REL::VariantID(1544113, 2267957, 0x1B95900)  // BSRandom::FloatTwoPi, VR: tested
	};

	// Rendering.

	// The inventory 3D renderer's per-renderer render call (OG callee 1189309). Inventory 3D Fix hooks it.
	inline constexpr CallSite Inventory3DRendererRender{
		REL::VariantID(1030129, 2222565, 0xB02C20),  // OG 1030129, VR: tested
		REL::VariantOffset(0x92, 0x145, 0xD7),
		REL::VariantID(1189309, 2222566, 0xB02E30)  // OG 1189309, VR: tested
	};
	// The inventory 3D scene step's call of BSShaderUtil::AccumulateScene. Inventory 3D Fix hooks it.
	inline constexpr CallSite Inventory3DAccumulateScene{
		REL::VariantID(917134, 2222570, 0xB03D60),  // OG 917134, VR: tested
		REL::VariantOffset(0x3A8, 0x3D3, 0x335),
		REL::VariantID(1551978, 2317574, 0x27FF370)  // BSShaderUtil::AccumulateScene, VR: tested
	};
	// The deferred resolve's decal group 5 draw (non-skinned; OG 163409). True Scopes hooks it.
	inline constexpr CallSite ResolveDecalGroup5{
		REL::VariantID(73644, 2317577, 0x27FF8B0),  // OG 73644, VR: tested
		REL::VariantOffset(0x115, 0x120, 0x104),
		REL::VariantID(163409, 2317871, 0x281D220)  // OG 163409, VR: tested
	};
	// The deferred resolve's decal group 6 draw (skinned; OG 761249). True Scopes hooks it.
	inline constexpr CallSite ResolveDecalGroup6{
		REL::VariantID(73644, 2317577, 0x27FF8B0),  // OG 73644, VR: tested
		REL::VariantOffset(0x159, 0x1CE, 0x177),
		REL::VariantID(761249, 2317872, 0x281D380)  // OG 761249, VR: tested
	};
	// The deferred resolve's light-accumulation bind of slot 1 (BSGraphics::RenderTargetManager::SetCurrentRenderTarget).
	// True Scopes hooks it.
	inline constexpr CallSite ResolveAccumBind1{
		REL::VariantID(73644, 2317577, 0x27FF8B0),  // OG 73644, VR: checked
		REL::VariantOffset(0x538, 0x5B1, 0x54A),
		REL::VariantID(1502425, 2277188, 0x1DB9DD0)  // BSGraphics::RenderTargetManager::SetCurrentRenderTarget, VR: checked
	};
	// An immediate draw's call of the pass geometry draw (OG 1152191). SCISSORS hooks it.
	inline constexpr CallSite PassDraw4{
		REL::VariantID(717552, 2318307, 0x2845820),  // OG 717552, VR: tested
		REL::VariantOffset(0x26, 0x26, 0x34),
		REL::VariantID(1152191, 2318696, 0x28909C0)  // OG 1152191, VR: tested
	};
	// A pass draw (OG 1152191). SCISSORS hooks it.
	inline constexpr CallSite PassDraw1{
		REL::VariantID(534855, 2318706, 0x2891AF0),  // OG 534855, VR: checked
		REL::VariantOffset(0x75, 0x75, 0x87),
		REL::VariantID(1152191, 2318696, 0x28909C0)  // OG 1152191, VR: checked
	};
	// A pass draw (OG 1152191). SCISSORS hooks it.
	inline constexpr CallSite PassDraw2{
		REL::VariantID(255005, 2318708, 0x2891BB0),  // OG 255005, VR: tested
		REL::VariantOffset(0x37, 0x37, 0x48),
		REL::VariantID(1152191, 2318696, 0x28909C0)  // OG 1152191, VR: tested
	};
	// A pass draw (OG 1152191). SCISSORS hooks it.
	inline constexpr CallSite PassDraw3{
		REL::VariantID(614337, 2318707, 0x2891C20),  // OG 614337, VR: tested
		REL::VariantOffset(0x66, 0x66, 0x66),
		REL::VariantID(1152191, 2318696, 0x28909C0)  // OG 1152191, VR: tested
	};

	// Sites only VR has (its own functions, a VR-only callee, or a call flat's twin of the function doesn't make
	// there): 0 on flat.

	// Main loop, VR only.

	// Main::OnIdle's call of VRWorldData::UpdateHmdOffset (0x1BA7A80). Better Scopes and Comfort Swim hook it.
	inline constexpr CallSite OnIdleVRUpdate{
		REL::VariantID(0, 0, 0xD83DE0),  // Main::OnIdle, VR: tested
		REL::VariantOffset(0, 0, 0xDC),
		REL::VariantID(0, 0, 0x1BA7A80)  // 0x1BA7A80, VR: tested
	};
	// Main::OnIdle's call that runs the scope eye gate (0xEF19F0), right after the arm update. True Scopes hooks it.
	inline constexpr CallSite OnIdleScopeEyeGate{
		REL::VariantID(0, 0, 0xD83DE0),  // Main::OnIdle, VR: checked
		REL::VariantOffset(0, 0, 0x15C),
		REL::VariantID(0, 0, 0xEF19F0)  // 0xEF19F0, VR: checked
	};

	// Hits, damage and melee, VR only.

	// A VR melee hit's call of Actor::CombatHit. SCISSORS hooks it.
	inline constexpr CallSite MeleeCombatHit4{
		REL::VariantID(0, 0, 0xE56B10),  // 0xE56B10, VR: checked
		REL::VariantOffset(0, 0, 0x2FA),
		REL::VariantID(0, 0, 0xE57EB0)  // Actor::CombatHit, VR: checked
	};
	// The VR melee impact callback's first call of Actor::GetCurrentWeapon. ROCK hooks it.
	inline constexpr CallSite SecondaryMeleeWeapon1{
		REL::VariantID(0, 0, 0xEFF000),  // 0xEFF000, VR: checked
		REL::VariantOffset(0, 0, 0x43),
		REL::VariantID(0, 0, 0xE50DA0)  // Actor::GetCurrentWeapon, VR: checked
	};
	// The VR melee impact callback's second call of Actor::GetCurrentWeapon. ROCK hooks it.
	inline constexpr CallSite SecondaryMeleeWeapon2{
		REL::VariantID(0, 0, 0xEFF000),  // 0xEFF000, VR: checked
		REL::VariantOffset(0, 0, 0x63),
		REL::VariantID(0, 0, 0xE50DA0)  // Actor::GetCurrentWeapon, VR: checked
	};
	// The VR melee impact callback's call of the object impact (0xE56FA0). ROCK hooks it.
	inline constexpr CallSite SecondaryMeleeObjectImpact{
		REL::VariantID(0, 0, 0xEFF000),  // 0xEFF000, VR: checked
		REL::VariantOffset(0, 0, 0x8E2),
		REL::VariantID(0, 0, 0xE56FA0)  // 0xE56FA0, VR: checked
	};
	// The VR melee impact callback's call of the actor hit (0xE56B10). ROCK hooks it.
	inline constexpr CallSite SecondaryMeleeActorHit{
		REL::VariantID(0, 0, 0xEFF000),  // 0xEFF000, VR: checked
		REL::VariantOffset(0, 0, 0x8F3),
		REL::VariantID(0, 0, 0xE56B10)  // 0xE56B10, VR: checked
	};

	// Equipping and weapons, VR only.

	// Actor::EquipObject's call of VR's equip preparation (0xEF8E60), which delays the trigger after an equip. ROCK hooks
	// it.
	inline constexpr CallSite EquipObjectPrepare{
		REL::VariantID(0, 0, 0xE0F920),  // Actor::EquipObject, VR: checked
		REL::VariantOffset(0, 0, 0xE74),
		REL::VariantID(0, 0, 0xEF8E60)  // 0xEF8E60, VR: checked
	};
	// The player's recoil step's call of Actor::GetAimModel. ROCK hooks it.
	inline constexpr CallSite SecondaryAimModel1{
		REL::VariantID(0, 0, 0xEF96B0),  // callee, VR: checked
		REL::VariantOffset(0, 0, 0x2C),
		REL::VariantID(0, 0, 0xE526A0)  // Actor::GetAimModel, VR: checked
	};
	// A call of Actor::GetAimModel in the player's aim update. ROCK hooks it.
	inline constexpr CallSite SecondaryAimModel2{
		REL::VariantID(0, 0, 0xEFD0B0),  // 0xEFD0B0, VR: checked
		REL::VariantOffset(0, 0, 0x20),
		REL::VariantID(0, 0, 0xE526A0)  // Actor::GetAimModel, VR: checked
	};
	// A call of Actor::GetAimModel in the player's aim update. ROCK hooks it.
	inline constexpr CallSite SecondaryAimModel3{
		REL::VariantID(0, 0, 0xEFD1C0),  // 0xEFD1C0, VR: checked
		REL::VariantOffset(0, 0, 0x27),
		REL::VariantID(0, 0, 0xE526A0)  // Actor::GetAimModel, VR: checked
	};

	// Pip-Boy, menus and Scaleform, VR only.

	// The Pip-Boy's hand input's first call of BSUIScaleformData::SendUIScaleformEvent. ROCK hooks it.
	inline constexpr CallSite PipboyHandSendEvent1{
		REL::VariantID(0, 0, 0xBA2550),  // 0xBA2550, VR: checked
		REL::VariantOffset(0, 0, 0x8FF),
		REL::VariantID(0, 0, 0x20D9BF0)  // BSUIScaleformData::SendUIScaleformEvent, VR: checked
	};
	// The Pip-Boy's hand input's second call of BSUIScaleformData::SendUIScaleformEvent. ROCK hooks it.
	inline constexpr CallSite PipboyHandSendEvent2{
		REL::VariantID(0, 0, 0xBA2550),  // 0xBA2550, VR: checked
		REL::VariantOffset(0, 0, 0x93C),
		REL::VariantID(0, 0, 0x20D9BF0)  // BSUIScaleformData::SendUIScaleformEvent, VR: checked
	};
	// The Pip-Boy light handler's call of VR's flashlight-hold query (0xFC1C40). ROCK hooks it.
	inline constexpr CallSite PipboyLightHoldQuery{
		REL::VariantID(0, 0, 0x1326D90),  // 0x1326D90, VR: checked
		REL::VariantOffset(0, 0, 0x2ED),
		REL::VariantID(0, 0, 0xFC1C40)  // 0xFC1C40, VR: checked
	};
	// A quick-loot panel update's call of BSSpinLock::Lock. ROCK hooks it to give the panel to the left wand. VR only.
	inline constexpr CallSite QuickLootPanelLock{
		REL::VariantID(0, 0, 0xA92290),  // 0xA92290, VR: checked
		REL::VariantOffset(0, 0, 0x187),
		REL::VariantID(0, 0, 0x24E10)  // BSSpinLock::Lock, VR: checked
	};

	// World, references and decals, VR only.

	// BGSDistantTreeBlock::UpdateTreeVisibility's call of VR's loaded-mod count. FalloutVRESL hooks it.
	inline constexpr CallSite DistantTreeVisibilityFileForTempID{
		REL::VariantID(0, 0, 0x79EF50),  // BGSDistantTreeBlock::UpdateTreeVisibility, VR: checked
		REL::VariantOffset(0, 0, 0xBA),
		REL::VariantID(0, 0, 0x11E8D0)  // 0x11E8D0, VR: checked
	};
	// The pre-culled objects' AddObjectByID worker's call of Get3DForID (0x27E0980). Buffout 4 hooks it.
	inline constexpr CallSite PreCulledGet3DForID{
		REL::VariantID(0, 0, 0x27E05F0),  // 0x27E05F0, VR: checked
		REL::VariantOffset(0, 0, 0x85),
		REL::VariantID(0, 0, 0x27E0980)  // 0x27E0980, VR: checked
	};

	// Rendering, VR only.

	// The eye gate's call that feeds its per-frame scope proximity verdict (True Scopes' pose gate; ROCK's native scopes).
	// ROCK and True Scopes hook it.
	inline constexpr CallSite ScopeEyeGateVerdict{
		REL::VariantID(0, 0, 0xEF7B00),  // 0xEF7B00, VR: checked
		REL::VariantOffset(0, 0, 0xA1F),
		REL::VariantID(0, 0, 0xEFAA60)  // 0xEFAA60, VR: checked
	};
	// The eye gate's call of ImageSpaceModifierInstanceForm::Trigger: the aim controller's approach fade. True Scopes
	// hooks it.
	inline constexpr CallSite ScopeApproachFade{
		REL::VariantID(0, 0, 0xEF7B00),  // 0xEF7B00, VR: checked
		REL::VariantOffset(0, 0, 0xB1C),
		REL::VariantID(0, 0, 0x37CF50)  // ImageSpaceModifierInstanceForm::Trigger, VR: checked
	};
	// The scope state update's read of the renderer's scoped flag (0x1D947B0). True Scopes hooks it.
	inline constexpr CallSite ScopeStateRead{
		REL::VariantID(0, 0, 0xEFAA60),  // 0xEFAA60, VR: checked
		REL::VariantOffset(0, 0, 0x57),
		REL::VariantID(0, 0, 0x1D947B0)  // 0x1D947B0, VR: checked
	};
	// The scope state update's write of the renderer's scoped flag (0x1D947A0), its only caller. True Scopes hooks it.
	inline constexpr CallSite ScopeArmWrite{
		REL::VariantID(0, 0, 0xEFAA60),  // 0xEFAA60, VR: checked
		REL::VariantOffset(0, 0, 0x6E),
		REL::VariantID(0, 0, 0x1D947A0)  // 0x1D947A0, VR: checked
	};
	// The renderer's frame end: the full submit of the stereo texture (0x1BABE90). RPS UI Framework hooks it.
	inline constexpr CallSite SubmitStereoTextureFull{
		REL::VariantID(0, 0, 0x1D8DAB0),  // BSGraphics::Renderer::End, VR: checked
		REL::VariantOffset(0, 0, 0x72),
		REL::VariantID(0, 0, 0x1BABE90)  // 0x1BABE90, VR: checked
	};
	// The second submit of the stereo texture (0x1BABE90); the full one and this run both or neither. RPS UI Framework
	// hooks it.
	inline constexpr CallSite SubmitStereoTextureSpecial{
		REL::VariantID(0, 0, 0x1D8DBF0),  // 0x1D8DBF0, VR: checked
		REL::VariantOffset(0, 0, 0x35),
		REL::VariantID(0, 0, 0x1BABE90)  // 0x1BABE90, VR: checked
	};
	// A record draw (0x1DA51E0) in the geometry record pass (0x1D97AA0). SCISSORS hooks it.
	inline constexpr CallSite RecordDraw1{
		REL::VariantID(0, 0, 0x1D97AA0),  // 0x1D97AA0, VR: checked
		REL::VariantOffset(0, 0, 0xE5C),
		REL::VariantID(0, 0, 0x1DA51E0)  // 0x1DA51E0, VR: checked
	};
	// A record draw (0x1DA4C40) in the geometry record pass. SCISSORS hooks it.
	inline constexpr CallSite RecordDraw2{
		REL::VariantID(0, 0, 0x1D97AA0),  // 0x1D97AA0, VR: checked
		REL::VariantOffset(0, 0, 0xE73),
		REL::VariantID(0, 0, 0x1DA4C40)  // 0x1DA4C40, VR: checked
	};
	// A record draw (0x1DA51E0) in the geometry record pass. SCISSORS hooks it.
	inline constexpr CallSite RecordDraw3{
		REL::VariantID(0, 0, 0x1D97AA0),  // 0x1D97AA0, VR: checked
		REL::VariantOffset(0, 0, 0xE91),
		REL::VariantID(0, 0, 0x1DA51E0)  // 0x1DA51E0, VR: checked
	};
	// A record draw (0x1DA4FA0) in the geometry record pass. SCISSORS hooks it.
	inline constexpr CallSite RecordDraw4{
		REL::VariantID(0, 0, 0x1D97AA0),  // 0x1D97AA0, VR: checked
		REL::VariantOffset(0, 0, 0xEA8),
		REL::VariantID(0, 0, 0x1DA4FA0)  // 0x1DA4FA0, VR: checked
	};
	// BSShaderUtil::RenderScene's forward render pass (0x281CC90). Inventory 3D Fix hooks it.
	inline constexpr CallSite RenderSceneForwardPass{
		REL::VariantID(0, 0, 0x27FF820),  // BSShaderUtil::RenderScene, VR: tested
		REL::VariantOffset(0, 0, 0x56),
		REL::VariantID(0, 0, 0x281CC90)  // 0x281CC90, VR: tested
	};
	// The deferred resolve's light-accumulation bind of slot 0 (BSGraphics::RenderTargetManager::SetCurrentRenderTarget).
	// True Scopes hooks it.
	inline constexpr CallSite ResolveAccumBind0{
		REL::VariantID(0, 0, 0x27FF8B0),  // 0x27FF8B0, VR: checked
		REL::VariantOffset(0, 0, 0x51B),
		REL::VariantID(0, 0, 0x1DB9DD0)  // BSGraphics::RenderTargetManager::SetCurrentRenderTarget, VR: checked
	};
	// BSShaderUtil::SetCameraFOV's call that sets up each eye's projection. Better Scopes and VRCP FovUtil hook it.
	inline constexpr CallSite SetCameraFOVEyeProjection{
		REL::VariantID(0, 0, 0x2804A90),  // BSShaderUtil::SetCameraFOV, VR: checked
		REL::VariantOffset(0, 0, 0x196),
		REL::VariantID(0, 0, 0x1C2BF60)  // 0x1C2BF60, VR: checked
	};
	// An immediate draw's call of the pass geometry draw (0x28909C0). SCISSORS hooks it.
	inline constexpr CallSite PassDraw5{
		REL::VariantID(0, 0, 0x284AFE0),  // 0x284AFE0, VR: checked
		REL::VariantOffset(0, 0, 0x33B),
		REL::VariantID(0, 0, 0x28909C0)  // 0x28909C0, VR: checked
	};
	// A cached group replay (0x28AA8D0). SCISSORS hooks it.
	inline constexpr CallSite ReplayGroup1{
		REL::VariantID(0, 0, 0x28AAB20),  // 0x28AAB20, VR: checked
		REL::VariantOffset(0, 0, 0x41),
		REL::VariantID(0, 0, 0x28AA8D0)  // 0x28AA8D0, VR: checked
	};
	// A cached group replay (0x28AA8D0). SCISSORS hooks it.
	inline constexpr CallSite ReplayGroup2{
		REL::VariantID(0, 0, 0x28AABA0),  // 0x28AABA0, VR: checked
		REL::VariantOffset(0, 0, 0x27),
		REL::VariantID(0, 0, 0x28AA8D0)  // 0x28AA8D0, VR: checked
	};
	// A cached group replay (0x28AA8D0). SCISSORS hooks it.
	inline constexpr CallSite ReplayGroup3{
		REL::VariantID(0, 0, 0x28AABE0),  // 0x28AABE0, VR: checked
		REL::VariantOffset(0, 0, 0x2C),
		REL::VariantID(0, 0, 0x28AA8D0)  // 0x28AA8D0, VR: checked
	};
	// The effect shader's per-geometry setup call (0x2813560). FRIK hooks it.
	inline constexpr CallSite EffectShaderSetup{
		REL::VariantID(0, 0, 0x28D31F0),  // 0x28D31F0, VR: tested
		REL::VariantOffset(0, 0, 0x4A),
		REL::VariantID(0, 0, 0x2813560)  // 0x2813560, VR: tested
	};

	// Patch sites.

	// Load order and files.

	// The master-file test's jump in the cell lookup by file offset (je). Cell Offset Generator NOPs it so plugins that
	// are not masters keep their cell offsets. 1.10.984 and 1.11.x have a 6-byte jump.
	inline constexpr PatchSite CellFindInFileFastMasterGate{
		REL::VariantID(577761, 2200375, 0x3A3CC0),  // OG 577761, VR: tested
		REL::VariantOffset(0x1F, 0x23, 0x1F),
		REL::VariantBytes("74 72", "0F 84 B7 00 00 00", "74 72")
	};
	// The master-file test's jump before TESObjectCELL's file offset is read (je). Cell Offset Generator NOPs it.
	inline constexpr PatchSite CellLoadFileOffsetMasterGate{
		REL::VariantID(701354, 2202844, 0x479E90),  // OG 701354, VR: tested
		REL::VariantOffset(0x5E, 0x5E, 0x5E),
		REL::VariantBytes("74 15", "74 15", "74 15")
	};
	// The master-file test's jump before the world's minimum cell coordinates are read (je rel32). Cell Offset
	// Generator NOPs it.
	inline constexpr PatchSite CellLoadOffsetMinMasterGate{
		REL::VariantID(701354, 2202844, 0x479E90),  // OG 701354, VR: tested
		REL::VariantOffset(0x1B6, 0x1A4, 0x1B6),
		REL::VariantBytes("0F 84 81 07 00 00", "0F 84 A6 00 00 00", "0F 84 81 07 00 00")
	};
	// The master-file test's jump before the world's maximum cell coordinates are read (je rel32). Cell Offset
	// Generator NOPs it.
	inline constexpr PatchSite CellLoadOffsetMaxMasterGate{
		REL::VariantID(701354, 2202844, 0x479E90),  // OG 701354, VR: tested
		REL::VariantOffset(0x2D4, 0x351, 0x2D4),
		REL::VariantBytes("0F 84 63 06 00 00", "0F 84 F9 FE FF FF", "0F 84 63 06 00 00")
	};
	// The master-file test's jump in the partial load, maximum coordinates (je rel32). Cell Offset Generator NOPs it.
	// 1.10.984 and 1.11.x have a 2-byte jump.
	inline constexpr PatchSite CellLoadPartialMaxMasterGate{
		REL::VariantID(1015763, 2202845, 0x47A8C0),  // OG 1015763, VR: tested
		REL::VariantOffset(0xBF, 0xAB, 0xBF),
		REL::VariantBytes("0F 84 85 00 00 00", "74 79", "0F 84 85 00 00 00")
	};
	// The master-file test's jump in the partial load, minimum coordinates (je). Cell Offset Generator NOPs it.
	inline constexpr PatchSite CellLoadPartialMinMasterGate{
		REL::VariantID(1015763, 2202845, 0x47A8C0),  // OG 1015763, VR: tested
		REL::VariantOffset(0x134, 0x10E, 0x134),
		REL::VariantBytes("74 14", "74 16", "74 14")
	};
	// TESWorldSpace::FindCellInFile's master-file test jump (je). Cell Offset Generator NOPs it.
	inline constexpr PatchSite WorldSpaceFindCellMasterGate{
		REL::VariantID(1012650, 2202847, 0x47B030),  // TESWorldSpace::FindCellInFile, VR: tested
		REL::VariantOffset(0x26, 0x26, 0x26),
		REL::VariantBytes("74 63", "74 63", "74 63")
	};
	// The master-file test's jump in the world's fast cell lookup (je). Cell Offset Generator NOPs it.
	inline constexpr PatchSite WorldSpaceFindInFileFastMasterGate{
		REL::VariantID(1116717, 2202851, 0x47B610),  // OG 1116717, VR: tested
		REL::VariantOffset(0x2C, 0x2C, 0x2C),
		REL::VariantBytes("74 48", "74 48", "74 48")
	};
	// BSSystemFile::DoOpen's CreateFile flags for a plain read (mov esi, FILE_FLAG_SEQUENTIAL_SCAN). Disk Cache Enable
	// writes FILE_FLAG_RANDOM_ACCESS. 1.10.984 and 1.11.x have `mov edi, 0x8000000`.
	inline constexpr PatchSite SystemFileOpenFlagsRead{
		REL::VariantID(165043, 2268775, 0x1BC6F80),  // BSSystemFile::DoOpen, VR: tested
		REL::VariantOffset(0x80, 0x84, 0x80),
		REL::VariantBytes("BE 00 00 00 08", "BF 00 00 00 08", "BE 00 00 00 08")
	};
	// BSSystemFile::DoOpen's CreateFile flags for an overlapped read (mov esi, OVERLAPPED | NO_BUFFERING |
	// SEQUENTIAL_SCAN). Disk Cache Enable drops NO_BUFFERING so Windows caches the archives. 1.10.984 and 1.11.x have
	// `mov edi, 0x68000000`.
	inline constexpr PatchSite SystemFileOpenFlagsOverlapped{
		REL::VariantID(165043, 2268775, 0x1BC6F80),  // BSSystemFile::DoOpen, VR: tested
		REL::VariantOffset(0x89, 0x8D, 0x89),
		REL::VariantBytes("BE 00 00 00 68", "BF 00 00 00 68", "BE 00 00 00 68")
	};
	// BSSystemFile::DoOpen's CreateFile flags for an unbuffered read (mov eax, NO_BUFFERING | SEQUENTIAL_SCAN). Disk
	// Cache Enable drops NO_BUFFERING.
	inline constexpr PatchSite SystemFileOpenFlagsUnbuffered{
		REL::VariantID(165043, 2268775, 0x1BC6F80),  // BSSystemFile::DoOpen, VR: tested
		REL::VariantOffset(0x94, 0x98, 0x94),
		REL::VariantBytes("B8 00 00 00 28", "B8 00 00 00 28", "B8 00 00 00 28")
	};

	// Main loop and timing.

	// The loading screen loop's exit test and jump back (cmp dword ptr [rsi+68h], 2; je, 10 bytes). Faster Loadscreens
	// NOPs them. 1.10.163 has `cmp dword ptr [rdi + 0x68], 2; je`. 1.10.984 and 1.11.x have the
	// loop inline in ServingThread::ThreadProc, on r14.
	inline constexpr PatchSite LoadingScreenLoopExit{
		REL::VariantID(132841, 2227631, 0xD072C0),  // JobListManager::ServingThread::DisplayLoadingScreen, VR: tested
		REL::VariantOffset(0x19D, 0x223, 0x2B3),
		REL::VariantBytes("83 7F 68 02 0F 84 A9 FE FF FF", "41 83 7E 68 02 0F 84 A7 FE FF FF", "83 7E 68 02 0F 84 F3 FD FF FF")
	};
	// BSReadWriteLock::LockForRead's first instruction after the fast path (mov ecx, 1). Buffout 4's WorkBench Swap fix
	// jumps to code that also masks the lock word; FRIK writes the same patch when the bytes are still the game's.
	inline constexpr PatchSite LockForReadSpin{
		REL::VariantID(1573164, 2267897, 0x1B932B0),  // BSReadWriteLock::LockForRead, VR: tested
		REL::VariantOffset(0x48, 0x48, 0x48),
		REL::VariantBytes("B9 01 00 00 00", "B9 01 00 00 00", "B9 01 00 00 00")
	};
	// The displacement of BSTimer::Update's read of the frame-rate clamp (movss xmm2, [rcx+8]: the 08). Faster
	// Loadscreens points it at a field that is 0.
	inline constexpr PatchSite TimerFrameClampRead{
		REL::VariantID(462873, 2267969, 0x1B96250),  // BSTimer::Update, VR: tested
		REL::VariantOffset(0x18, 0x18, 0x18, 0x1A),
		REL::VariantBytes("08", "08", "08")
	};
	// The low byte of BSTimer::Update's minimum frame time (mov edx, 8: the 08). Faster Loadscreens writes 0. 1.11.x
	// has `mov r10d, 8`.
	inline constexpr PatchSite TimerMinFrameTime{
		REL::VariantID(462873, 2267969, 0x1B96250),  // BSTimer::Update, VR: tested
		REL::VariantOffset(0x6B, 0x5F, 0x6B, 0x61),
		REL::VariantBytes("08", "08", "08")
	};

	// Biped, equipping and weapons.

	// BipedAnim::RunBiped3DDetach after its null test, its first 5 instructions (push rbx ... movzx r14d, r8b). ROCK
	// puts a 14-byte absolute jump there. Not found on 1.10.984 and 1.11.x yet (address 0 there).
	inline constexpr PatchSite Biped3DDetachBody{
		REL::VariantID(589483, 0, 0x1C5E90),  // BipedAnim::RunBiped3DDetach, VR: tested
		REL::VariantOffset(0x9, 0, 0x9),
		REL::VariantBytes("53 57 41 56 48 83 EC 30 48 8B FA 45 0F B6 F0", "", "53 57 41 56 48 83 EC 30 48 8B FA 45 0F B6 F0")
	};
	// TaskQueueInterface::QueueBiped3DDetach after its null test, its first 3 instructions (rbx, rbp and rsi saved).
	// ROCK puts a 14-byte absolute jump there.
	inline constexpr PatchSite QueueBiped3DDetachBody{
		REL::VariantID(1076851, 2229191, 0xDA94A0),  // TaskQueueInterface::QueueBiped3DDetach, VR: tested
		REL::VariantOffset(0x9, 0x9, 0x9),
		REL::VariantBytes(
			"48 89 5C 24 08 48 89 6C 24 10 48 89 74 24 18",
			"48 89 5C 24 08 48 89 6C 24 10 48 89 74 24 18",
			"48 89 5C 24 08 48 89 6C 24 10 48 89 74 24 18")
	};
	// Actor::InitiateCommandModeTravelPackage's virtual call that sends the weapon-ready animation event (call
	// [r8+48h]). Companions Voice Commands NOPs it. 1.10.984 and 1.11.x have `call qword ptr [rax + 0x48]`.
	inline constexpr PatchSite CommandTravelAnimEvent{
		REL::VariantID(8493, 2229825, 0xDD2D90),  // Actor::InitiateCommandModeTravelPackage, VR: tested
		REL::VariantOffset(0x154, 0x156, 0x154),
		REL::VariantBytes("41 FF 50 48", "FF 50 48", "41 FF 50 48")
	};

	// Melee, scopes and the wands.

	// The has-scope bit taken from the weapon flags for the scope menu (shr eax, 15h; and al, 1). ROCK jumps to code
	// that adds its own scope test. Not found on 1.10.984 and 1.11.x yet (address 0 there).
	inline constexpr PatchSite ScopeMenuHasScope{
		REL::VariantID(655233, 0, 0xF30020),  // OG 655233, VR: tested
		REL::VariantOffset(0xD1, 0, 0xAA),
		REL::VariantBytes("C1 E8 15 24 01", "", "C1 E8 15 24 01")
	};

	// The body and the first person view.

	// The first person body test on a new game (jne). FRIK turns it into je. Not found on 1.10.984 and 1.11.x yet
	// (address 0 there).
	inline constexpr PatchSite NewGameBodyTest{
		REL::VariantID(569151, 0, 0xF087A0),  // OG 569151, VR: tested
		REL::VariantOffset(0x3E9, 0, 0x5BB),
		REL::VariantBytes("75", "", "75")
	};
	// PlayerCharacter::DoShow1stPerson's argument for showing the third person body (movzx edx, r14b). FRIK writes xor
	// edx, edx. Not found on 1.10.984 and 1.11.x yet (address 0 there).
	inline constexpr PatchSite Show1stPersonArgument{
		REL::VariantID(601228, 0, 0xF299D0),  // PlayerCharacter::DoShow1stPerson, VR: tested
		REL::VariantOffset(0xF8, 0, 0xF8),
		REL::VariantBytes("41 0F B6 D6", "", "41 0F B6 D6")
	};

	// Actor movement and actions.

	// The early movement route's virtual call that moves the actor (call [rax+568h]). SCISSORS writes a 6-byte call to
	// its own move.
	inline constexpr PatchSite ActorMoveEarlyCall{
		REL::VariantID(1479787, 2229759, 0xDCD970),  // OG 1479787, VR: tested
		REL::VariantOffset(0x624, 0x732, 0x624),
		REL::VariantBytes("FF 90 68 05 00 00", "FF 90 68 05 00 00", "FF 90 68 05 00 00")
	};
	// The late movement route's virtual call that moves the actor (call [rax+568h]). SCISSORS writes a 6-byte call that
	// defers the move.
	inline constexpr PatchSite ActorMoveLateCall{
		REL::VariantID(633183, 2230473, 0xE0E5F0),  // OG 633183, VR: tested
		REL::VariantOffset(0x930, 0x918, 0x930),
		REL::VariantBytes("FF 90 68 05 00 00", "FF 90 68 05 00 00", "FF 90 68 05 00 00")
	};
	// TESActionData::DoIt's tail jump to the action processor (jmp rel32). SCISSORS jumps to its own filter of a
	// steered actor's attacks.
	inline constexpr PatchSite PerformActionTailJump{
		REL::VariantID(390914, 2234273, 0xF9BEF0),  // TESActionData::DoIt, VR: tested
		REL::VariantOffset(0xA, 0xA, 0xA),
		REL::VariantBytes("E9 21 27 F0 FF", "E9 B1 95 F2 FF", "E9 01 93 ED FF", "E9 41 95 F2 FF")
	};

	// Workshop.

	// The immediate of VatsEffectControl::Enable's flag store (mov byte ptr [rip+...], 1: the 01). Place in Red writes
	// 0 to turn the object outlines off.
	inline constexpr PatchSite VatsOutlineFlag{
		REL::VariantID(499745, 2194803, 0x1F5C70),  // VatsEffectControl::Enable, VR: tested
		REL::VariantOffset(0x16, 0x16, 0x16),
		REL::VariantBytes("01", "01", "01")
	};
	// VatsEffectControl::Enable's jump that follows it (jbe). Place in Red writes jmp.
	inline constexpr PatchSite VatsOutlineJump{
		REL::VariantID(499745, 2194803, 0x1F5C70),  // VatsEffectControl::Enable, VR: tested
		REL::VariantOffset(0x1D, 0x1D, 0x1D),
		REL::VariantBytes("76", "76", "76")
	};
	// The condition of Workshop::Update's store of the placement's validity (setne: the 95). Place in Red writes sets.
	// Not found on 1.10.984 and 1.11.x yet (address 0 there).
	inline constexpr PatchSite WorkshopPlacementValidSet{
		REL::VariantID(679561, 0, 0x1FEC10),  // Workshop::Update, VR: tested
		REL::VariantOffset(0x215D, 0, 0x230F),
		REL::VariantBytes("95", "", "95")
	};
	// The immediate of Workshop::Update's red-placement argument (mov dl, 1: the 01). Place in Red writes 0.
	inline constexpr PatchSite WorkshopPlacementRedArgument{
		REL::VariantID(679561, 2194908, 0x1FEC10),  // Workshop::Update, VR: tested
		REL::VariantOffset(0x2227, 0x2473, 0x23D9),
		REL::VariantBytes("01", "01", "01")
	};
	// Workshop::Update's read of the placement validity byte (movzx eax, byte ptr [rip+...]). Place in Red writes xor
	// eax, eax. Not found on 1.10.984 and 1.11.x yet (address 0 there).
	inline constexpr PatchSite WorkshopValidityRead1{
		REL::VariantID(679561, 0, 0x1FEC10),  // Workshop::Update, VR: tested
		REL::VariantOffset(0x3212, 0, 0x33A2),
		REL::VariantBytes("0F B6 05 F0 CE 6E 05", "", "0F B6 05 2E F5 73 05")
	};
	// The jump on that validity (jne rel32). Place in Red writes a short jmp past the result store. Not found on
	// 1.10.984 and 1.11.x yet (address 0 there).
	inline constexpr PatchSite WorkshopValidityJump{
		REL::VariantID(679561, 0, 0x1FEC10),  // Workshop::Update, VR: tested
		REL::VariantOffset(0x3222, 0, 0x33B2),
		REL::VariantBytes("0F 85 D2 00 00 00", "", "0F 85 CB 00 00 00")
	};
	// The immediate of the validity result (mov al, 1: the 01). Place in Red writes 0.
	inline constexpr PatchSite WorkshopValidResult{
		REL::VariantID(679561, 2194908, 0x1FEC10),  // Workshop::Update, VR: tested
		REL::VariantOffset(0x3233, 0x34E8, 0x33C3),
		REL::VariantBytes("01", "01", "01")
	};
	// The immediate of Workshop::Update's red flag store (mov byte ptr [rip+...], 1: the 01). Place in Red writes 0.
	inline constexpr PatchSite WorkshopRedFlag{
		REL::VariantID(679561, 2194908, 0x1FEC10),  // Workshop::Update, VR: tested
		REL::VariantOffset(0x3319, 0x35DE, 0x34A1),
		REL::VariantBytes("01", "01", "01")
	};
	// The immediate of the highlight color argument that follows (mov cl, 2: the 02). Place in Red writes 1.
	inline constexpr PatchSite WorkshopRedColor{
		REL::VariantID(679561, 2194908, 0x1FEC10),  // Workshop::Update, VR: tested
		REL::VariantOffset(0x331F, 0x35E4, 0x34A7),
		REL::VariantBytes("02", "02", "02")
	};
	// Workshop::Update's store of the validity byte (mov byte ptr [rip+...], al). Place in Red NOPs it.
	inline constexpr PatchSite WorkshopValidityStore{
		REL::VariantID(679561, 2194908, 0x1FEC10),  // Workshop::Update, VR: tested
		REL::VariantOffset(0x3529, 0x3795, 0x36EA),
		REL::VariantBytes("88 05 DB CB 6E 05", "88 05 8E 72 B4 02", "88 05 E8 F1 73 05", "88 05 A7 50 D7 02")
	};
	// A second read of the placement validity byte (movzx eax, byte ptr [rip+...]). Place in Red writes mov al, 1. Not
	// found on 1.10.984 and 1.11.x yet (address 0 there).
	inline constexpr PatchSite WorkshopValidityRead2{
		REL::VariantID(679561, 0, 0x1FEC10),  // Workshop::Update, VR: tested
		REL::VariantOffset(0x3645, 0, 0x3838),
		REL::VariantBytes("0F B6 05 C2 CA 6E 05", "", "0F B6 05 A2 F0 73 05")
	};
	// Workshop::WorkshopCanSelectRef's read of the reference's flags (mov ebx, [rax+14h]). Place in Red NOPs it to
	// allow the yellow override.
	inline constexpr PatchSite WorkshopCanSelectFlags{
		REL::VariantID(1229851, 2194958, 0x204300),  // Workshop::WorkshopCanSelectRef, VR: tested
		REL::VariantOffset(0x23, 0x23, 0x23),
		REL::VariantBytes("8B 58 14", "8B 58 14", "8B 58 14")
	};
	// Workshop::ExtraData::RemoveConnection's test jump (je). Place in Red writes jmp.
	inline constexpr PatchSite WorkshopRemoveConnectionTest{
		REL::VariantID(800489, 2194999, 0x206D50),  // Workshop::ExtraData::RemoveConnection, VR: tested
		REL::VariantOffset(0xDB, 0x1CF, 0xDB),
		REL::VariantBytes("74", "74", "74")
	};
	// Workshop::IsSplineValid's length test jump (jbe). Place in Red writes jmp so any wire length is valid.
	inline constexpr PatchSite WorkshopSplineLengthTest{
		REL::VariantID(238047, 2195059, 0x20B810),  // Workshop::IsSplineValid, VR: tested
		REL::VariantOffset(0x13C, 0x137, 0x13C),
		REL::VariantBytes("76", "76", "76")
	};
	// A placement test jump (je). Place in Red writes a jmp to a later instruction. Not found on 1.10.984 and 1.11.x
	// yet (address 0 there).
	inline constexpr PatchSite WorkshopPlacementTest{
		REL::VariantID(978467, 0, 0x2185E0),  // OG 978467, VR: tested
		REL::VariantOffset(0x7AC, 0, 0x7AC),
		REL::VariantBytes("74 2E", "", "74 2E")
	};
	// The workshop timer's test jump (je rel32). Place in Red writes a jmp to the epilogue. Not found on 1.10.984 and
	// 1.11.x yet (address 0 there).
	inline constexpr PatchSite WorkshopTimerTest{
		REL::VariantID(525394, 0, 0x226DD0),  // OG 525394, VR: tested
		REL::VariantOffset(0xA, 0, 0xA),
		REL::VariantBytes("0F 84 E5 00 00 00", "", "0F 84 E5 00 00 00")
	};
	// The condition of the ground snap test's jump (jbe rel32: the 86). Place in Red writes jne to turn ground snapping
	// off.
	inline constexpr PatchSite WorkshopGroundSnapJump{
		REL::VariantID(184868, 2195738, 0x263090),  // OG 184868, VR: tested
		REL::VariantOffset(0xDE, 0xDE, 0xDE),
		REL::VariantBytes("86", "86", "86")
	};
	// The immediate of ImageSpaceEffectVatsTarget::SetOverrideColor's flag store (mov byte ptr [rip+...], 1: the 01).
	// Place in Red writes 0. Not found on 1.10.984 and 1.11.x yet (address 0 there).
	inline constexpr PatchSite VatsTargetOverrideColorFlag{
		REL::VariantID(403512, 0, 0x282D660),  // ImageSpaceEffectVatsTarget::SetOverrideColor, VR: tested
		REL::VariantOffset(0x6E, 0, 0x6E),
		REL::VariantBytes("01", "", "01")
	};

	// Rendering and shadows.

	// The shadow cascade pointer's null test and jump (test r14, r14; je rel32). VR Shadow Boost jumps to code that
	// also range-checks it. 1.10.984 and 1.11.x have `test rsi, rsi; je`.
	inline constexpr PatchSite ShadowCascadePointerTest{
		REL::VariantID(757582, 2316434, 0x27A48B0),  // OG 757582, VR: tested
		REL::VariantOffset(0x122, 0x11E, 0x12A),
		REL::VariantBytes("4D 85 F6 0F 84 A3 00 00 00", "48 85 F6 0F 84 A0 00 00 00", "4D 85 F6 0F 84 8A 00 00 00")
	};
	// The low byte of the shadow shader's texture array size (mov edx, 2: the 02). VR Shadow Boost writes 4. Not found
	// on 1.10.984 and 1.11.x yet (address 0 there).
	inline constexpr PatchSite ShadowShaderArraySize{
		REL::VariantID(362866, 0, 0x27C33D0),  // OG 362866, VR: tested
		REL::VariantOffset(0x3C, 0, 0x3C),
		REL::VariantBytes("02", "", "02")
	};
	// The low byte of the shadow shader's stored cascade count (mov dword ptr [rbx+1D8h], 2: the 02). VR Shadow Boost
	// writes 4. Not found on 1.10.984 and 1.11.x yet (address 0 there).
	inline constexpr PatchSite ShadowShaderCascadeCount{
		REL::VariantID(362866, 0, 0x27C33D0),  // OG 362866, VR: tested
		REL::VariantOffset(0x108, 0, 0x108),
		REL::VariantBytes("02", "", "02")
	};
	// A read of the shadow cascade count (mov ebp, [rip+...]). VR Shadow Boost writes mov ebp, 4.
	inline constexpr PatchSite ShadowCascadeCountRead1{
		REL::VariantID(1274530, 2317452, 0x27E8F50),  // OG 1274530, VR: tested
		REL::VariantOffset(0x33D, 0x335, 0x34A),
		REL::VariantBytes("8B 2D B5 B0 0B 01", "8B 2D CD B4 CC 00", "8B 2D 78 B5 13 01", "8B 2D CD FE DD 00")
	};
	// A pass's tail jump to the geometry draw (jmp rel32). SCISSORS jumps to code that paints hair and items after the
	// draw.
	inline constexpr PatchSite PassDrawTailJump1{
		REL::VariantID(717552, 2318307, 0x2845820),  // OG 717552, VR: tested
		REL::VariantOffset(0x4F, 0x4F, 0x6A),
		REL::VariantBytes("E9 2C D6 02 00", "E9 EC AC 02 00", "E9 31 B1 04 00")
	};
	// The tiled lighting setup's tile size test jump (je). Tiled Lighting NOPs it.
	inline constexpr PatchSite TiledLightingDimensionGate{
		REL::VariantID(186923, 2318543, 0x2889A80),  // OG 186923, VR: tested
		REL::VariantOffset(0x4F, 0x25, 0x4F),
		REL::VariantBytes("74 2B", "74 2B", "74 2B")
	};
	// The tiled lighting setup's structured buffer test jump (je rel32). Tiled Lighting NOPs it.
	inline constexpr PatchSite TiledLightingBufferGate{
		REL::VariantID(186923, 2318543, 0x2889A80),  // OG 186923, VR: tested
		REL::VariantOffset(0xE2, 0xB8, 0xE2),
		REL::VariantBytes("0F 84 FA 00 00 00", "0F 84 FA 00 00 00", "0F 84 FA 00 00 00")
	};

	// Load order and files, VR only.

	// TESDataHandler::ClearData's store of the loaded-file count (mov [r14+0FC0h], edi). FalloutVRESL NOPs it so its
	// own file count survives.
	inline constexpr PatchSite ClearDataLoadedFileCount{
		REL::VariantID(0, 0, 0x11EDE0),  // TESDataHandler::ClearData, VR: checked
		REL::VariantOffset(0, 0, 0x996),
		REL::VariantBytes("", "", "41 89 BE C0 0F 00 00")
	};
	// The loop that adds the loaded plugins to the data handler's file list (63 bytes, to +0x9F4). FalloutVRESL fills
	// it with its own call and a jump past it; Daytripper 4's small file loader keeps its first 0x22 bytes and branches
	// from there to its own call, which comes back at the site's end.
	inline constexpr PatchSite AddFileLoop{
		REL::VariantID(0, 0, 0x123490),  // 0x123490, VR: checked
		REL::VariantOffset(0, 0, 0x9B5),
		REL::VariantBytes(
			"",
			"",
			"44 8B 86 C0 0F 00 00 41 8B CE 45 85 C0 74 13 8B C1 4C 39 AC C6 C8 0F 00 "
			"00 74 24 FF C1 41 3B C8 72 ED 4E 89 AC C6 C8 0F 00 00 0F B6 96 C0 0F 00 "
			"00 49 8B CD E8 22 33 01 00 FF 86 C0 0F 00 00")
	};

	// Biped, equipping and weapons, VR only.

	// A test in BipedAnim::LoadAndAttachAddOn's second weapon model setup (test al, al; je; cmp r12d, 20h). ROCK jumps
	// from there to its own choice of model.
	inline constexpr PatchSite AddOnSecondWeaponTest1{
		REL::VariantID(0, 0, 0x1C9F70),  // BipedAnim::LoadAndAttachAddOn, VR: checked
		REL::VariantOffset(0, 0, 0x22D),
		REL::VariantBytes("", "", "84 C0 74 1E 41 83 FC 20")
	};
	// The second test in BipedAnim::LoadAndAttachAddOn's second weapon model setup (test al, al; je; cmp r12d, 20h).
	// ROCK jumps from there to its own choice of model.
	inline constexpr PatchSite AddOnSecondWeaponTest2{
		REL::VariantID(0, 0, 0x1C9F70),  // BipedAnim::LoadAndAttachAddOn, VR: checked
		REL::VariantOffset(0, 0, 0x307),
		REL::VariantBytes("", "", "84 C0 74 0A 41 83 FC 20")
	};
	// The third test in BipedAnim::LoadAndAttachAddOn's second weapon model setup (test al, al; je; cmp r12d, 20h).
	// ROCK jumps from there to its own choice of model.
	inline constexpr PatchSite AddOnSecondWeaponTest3{
		REL::VariantID(0, 0, 0x1C9F70),  // BipedAnim::LoadAndAttachAddOn, VR: checked
		REL::VariantOffset(0, 0, 0x337),
		REL::VariantBytes("", "", "84 C0 74 16 41 83 FC 20")
	};

	// Melee, scopes and the wands, VR only.

	// The has-scope bit taken from the weapon flags in the player's weapon update (shr ebx, 15h; and bl, 1). ROCK jumps
	// to code that adds its own scope test.
	inline constexpr PatchSite ScopeGeometryHasScope{
		REL::VariantID(0, 0, 0xEF7B00),  // 0xEF7B00, VR: checked
		REL::VariantOffset(0, 0, 0x88E),
		REL::VariantBytes("", "", "C1 EB 15 80 E3 01")
	};
	// The player weapon update's test of the scope decision (test bl, bl). ROCK writes test al, al.
	inline constexpr PatchSite ScopeConeFadeTest{
		REL::VariantID(0, 0, 0xEF7B00),  // 0xEF7B00, VR: checked
		REL::VariantOffset(0, 0, 0xA28),
		REL::VariantBytes("", "", "84 DB")
	};
	// The melee velocity check's load of the primary wand node (mov rax, [rip+...]). ROCK calls its own wand choice
	// there.
	inline constexpr PatchSite MeleeVelocityWandLoad{
		REL::VariantID(0, 0, 0xEFE880),  // 0xEFE880, VR: checked
		REL::VariantOffset(0, 0, 0x4E3),
		REL::VariantBytes("", "", "48 8B 05 46 A1 BC 04")
	};
	// The melee contact's load of the primary wand node for the gun bash speed (mov rax, [rip+...]). ROCK calls its own
	// wand choice there.
	inline constexpr PatchSite MeleeBashWandLoad{
		REL::VariantID(0, 0, 0xEFF000),  // 0xEFF000, VR: checked
		REL::VariantOffset(0, 0, 0x333),
		REL::VariantBytes("", "", "48 8B 05 76 9B BC 04")
	};
	// The melee contact's load of the primary wand node for the hit (mov r14, [rip+...]). ROCK calls its own wand
	// choice there.
	inline constexpr PatchSite MeleeHitWandLoad{
		REL::VariantID(0, 0, 0xEFF000),  // 0xEFF000, VR: checked
		REL::VariantOffset(0, 0, 0x50A),
		REL::VariantBytes("", "", "4C 8B 35 9F 99 BC 04")
	};
	// The melee contact's load of the primary wand node for the hit velocity (mov rax, [rip+...]). ROCK calls its own
	// wand choice there.
	inline constexpr PatchSite MeleeHitVelocityWandLoad{
		REL::VariantID(0, 0, 0xEFF000),  // 0xEFF000, VR: checked
		REL::VariantOffset(0, 0, 0x6F8),
		REL::VariantBytes("", "", "48 8B 05 B1 97 BC 04")
	};
	// ReadyWeaponHandler's grip result (sete dil). VR Controls Config writes xor edi, edi so the grip no longer draws
	// or sheathes the weapon.
	inline constexpr PatchSite ReadyWeaponGripCheck{
		REL::VariantID(0, 0, 0xFC9220),  // 0xFC9220, VR: checked
		REL::VariantOffset(0, 0, 0x81),
		REL::VariantBytes("", "", "40 0F 94 C7")
	};

	// Terminals, VR only.

	// A jump in BGSTerminal::Show's Pip-Boy display decision (je). Heisenberg writes jmp.
	inline constexpr PatchSite TerminalPipboyTest2{
		REL::VariantID(0, 0, 0x2EDE20),  // BGSTerminal::Show, VR: checked
		REL::VariantOffset(0, 0, 0x3E),
		REL::VariantBytes("", "", "74")
	};
	// A jump in the terminal's Pip-Boy display decision (jne). Heisenberg writes jmp so terminals show on the Pip-Boy.
	inline constexpr PatchSite TerminalPipboyTest1{
		REL::VariantID(0, 0, 0xC33C60),  // 0xC33C60, VR: checked
		REL::VariantOffset(0, 0, 0xA0),
		REL::VariantBytes("", "", "75")
	};

	// Workshop, VR only.

	// Workshop::Update's load of the object snap distance (movss xmm6, [rip+...]). Place in Red writes xorps xmm6, xmm6
	// to turn snapping off.
	inline constexpr PatchSite WorkshopSnapDistance{
		REL::VariantID(0, 0, 0x1FEC10),  // Workshop::Update, VR: tested
		REL::VariantOffset(0, 0, 0x1176),
		REL::VariantBytes("", "", "F3 0F 10 35 5A 33 50 03")
	};

	// Rendering and shadows, VR only.

	// A store in the geometry record pass (mov [rsp+60h], rbx). Buffout 4 jumps to code that skips a null glow map.
	inline constexpr PatchSite GeometryRecordStore{
		REL::VariantID(0, 0, 0x1D97AA0),  // 0x1D97AA0, VR: checked
		REL::VariantOffset(0, 0, 0x2E4),
		REL::VariantBytes("", "", "48 89 5C 24 60")
	};
	// A shadow cascade entry's store (mov [rax+r10+90h], rdx). VR Shadow Boost jumps to code that also clears the
	// entry.
	inline constexpr PatchSite ShadowCascadeEntryStore{
		REL::VariantID(0, 0, 0x27A51E0),  // 0x27A51E0, VR: checked
		REL::VariantOffset(0, 0, 0xC0),
		REL::VariantBytes("", "", "4A 89 94 10 90 00 00 00")
	};
	// ShadowSceneNode::UpdateLightList's jump past the tiled light dispatch on VR (jne). Tiled Lighting NOPs it.
	inline constexpr PatchSite UpdateLightListVRSkip{
		REL::VariantID(0, 0, 0x27EE2F0),  // ShadowSceneNode::UpdateLightList, VR: checked
		REL::VariantOffset(0, 0, 0x2DC),
		REL::VariantBytes("", "", "75 16")
	};
	// A shadow load through r10 (mov rbp, [r10+180h]). VR Shadow Boost jumps to code that checks r10 and rbp first.
	inline constexpr PatchSite ShadowNodeLoad{
		REL::VariantID(0, 0, 0x2813740),  // 0x2813740, VR: checked
		REL::VariantOffset(0, 0, 0x3F),
		REL::VariantBytes("", "", "49 8B AA 80 01 00 00")
	};
	// The right eye's far shadow dispatch test (je). VR Shadow Boost writes jmp.
	inline constexpr PatchSite ShadowStereoDispatchTest{
		REL::VariantID(0, 0, 0x281BD40),  // 0x281BD40, VR: checked
		REL::VariantOffset(0, 0, 0xDC),
		REL::VariantBytes("", "", "74")
	};
	// A second pass's tail jump to the geometry draw (jmp rel32). SCISSORS jumps to the same code.
	inline constexpr PatchSite PassDrawTailJump2{
		REL::VariantID(0, 0, 0x28458A0),  // 0x28458A0, VR: checked
		REL::VariantOffset(0, 0, 0x32),
		REL::VariantBytes("", "", "E9 E9 B0 04 00")
	};
	// The low byte of the initial shadow cascade mask (mov dword ptr [rip+...], 0Fh: the 0F). VR Shadow Boost rewrites
	// it.
	inline constexpr PatchSite ShadowCascadeMaskInitial{
		REL::VariantID(0, 0, 0x284E9E0),  // 0x284E9E0, VR: checked
		REL::VariantOffset(0, 0, 0x1B),
		REL::VariantBytes("", "", "0F")
	};
	// The low byte of the fallback shadow cascade mask (mov dword ptr [rip+...], 0Fh: the 0F). VR Shadow Boost rewrites
	// it.
	inline constexpr PatchSite ShadowCascadeMaskFallback{
		REL::VariantID(0, 0, 0x284E9E0),  // 0x284E9E0, VR: checked
		REL::VariantOffset(0, 0, 0x58),
		REL::VariantBytes("", "", "0F")
	};
	// The low byte of the cascade mask rotation's second entry (mov dword ptr [rsp+64h], 5: the 05). VR Shadow Boost
	// rewrites it.
	inline constexpr PatchSite ShadowCascadeMaskRotation1{
		REL::VariantID(0, 0, 0x284E9E0),  // 0x284E9E0, VR: checked
		REL::VariantOffset(0, 0, 0x6C),
		REL::VariantBytes("", "", "05")
	};
	// The low byte of the cascade mask rotation's fourth entry (mov dword ptr [rsp+6Ch], 9: the 09). VR Shadow Boost
	// rewrites it.
	inline constexpr PatchSite ShadowCascadeMaskRotation3{
		REL::VariantID(0, 0, 0x284E9E0),  // 0x284E9E0, VR: checked
		REL::VariantOffset(0, 0, 0x7F),
		REL::VariantBytes("", "", "09")
	};
	// A read of the shadow cascade count in the render setup (mov eax, [rip+...]). VR Shadow Boost writes mov eax, 4.
	inline constexpr PatchSite ShadowCascadeCountRead2{
		REL::VariantID(0, 0, 0x28A4A60),  // 0x28A4A60, VR: checked
		REL::VariantOffset(0, 0, 0xD40),
		REL::VariantBytes("", "", "8B 05 72 F0 07 01")
	};
	// The render target setup's jump past the VR tiled targets (je). Tiled Lighting NOPs it.
	inline constexpr PatchSite TiledLightingTargetGate1{
		REL::VariantID(0, 0, 0x28A4A60),  // 0x28A4A60, VR: checked
		REL::VariantOffset(0, 0, 0x1026),
		REL::VariantBytes("", "", "74 3A")
	};
	// The render target setup's jump past the tiled targets (je). Tiled Lighting NOPs it.
	inline constexpr PatchSite TiledLightingTargetGate2{
		REL::VariantID(0, 0, 0x28A4A60),  // 0x28A4A60, VR: checked
		REL::VariantOffset(0, 0, 0x116C),
		REL::VariantBytes("", "", "74 3A")
	};
	// A second read of the shadow cascade count in the render setup (mov eax, [rip+...]). VR Shadow Boost writes mov
	// eax, 4.
	inline constexpr PatchSite ShadowCascadeCountRead3{
		REL::VariantID(0, 0, 0x28A4A60),  // 0x28A4A60, VR: checked
		REL::VariantOffset(0, 0, 0x11DC),
		REL::VariantBytes("", "", "8B 05 D6 EB 07 01")
	};
	// The displacement of the right eye's shadow map read for activation (mov rcx, [r15+58h]: the 58). VR Shadow Boost
	// writes 50h, the left eye's.
	inline constexpr PatchSite ShadowMapActivateEye{
		REL::VariantID(0, 0, 0x290D640),  // 0x290D640, VR: checked
		REL::VariantOffset(0, 0, 0x390),
		REL::VariantBytes("", "", "58")
	};
	// The displacement of the right eye's shadow map read for the dispatch (mov rdx, [r15+58h]: the 58). VR Shadow
	// Boost writes 50h.
	inline constexpr PatchSite ShadowMapDispatchEye{
		REL::VariantID(0, 0, 0x290D640),  // 0x290D640, VR: checked
		REL::VariantOffset(0, 0, 0x399),
		REL::VariantBytes("", "", "58")
	};
	// The immediate of the setup's cascade count test (cmp dword ptr [rip+...], 2: the 02). VR Shadow Boost writes 4.
	inline constexpr PatchSite ShadowCascadeCountCompare{
		REL::VariantID(0, 0, 0x290DBD0),  // 0x290DBD0, VR: checked
		REL::VariantOffset(0, 0, 0x39),
		REL::VariantBytes("", "", "02")
	};

	// Daytripper4's free building: the workshop's IsGodMode calls, which it replaces with its own test.

	// Workshop::RequestRepairCallback's (slot 1) call of IsGodMode.
	inline constexpr CallSite WorkshopRepairIsGodMode{
		REL::VariantID(1436892, 2195500, 0x24D640),  // Workshop::RequestRepairCallback slot 1, VR: tested
		REL::VariantOffset(0x93, 0x10E, 0x93),
		REL::VariantID(1032309, 2232986, 0xF0DB10)  // PlayerCharacter::IsGodMode, VR: tested
	};
	// A workshop menu function's call of IsGodMode (OG 407686).
	inline constexpr CallSite WorkshopMenuIsGodMode{
		REL::VariantID(407686, 2225061, 0xC0B390),  // OG 407686, VR: tested
		REL::VariantOffset(0x86, 0x86, 0x86),
		REL::VariantID(1032309, 2232986, 0xF0DB10)  // PlayerCharacter::IsGodMode, VR: tested
	};
	// VR's copy of a workshop count's call of IsGodMode (0x21AF50; 1.10.163's twin, OG 1583310, calls OG 1583245 there).
	inline constexpr CallSite WorkshopCountIsGodMode{
		REL::VariantID(0, 0, 0x21AF50),  // 0x21AF50, VR: tested
		REL::VariantOffset(0, 0, 0x118),
		REL::VariantID(1032309, 2232986, 0xF0DB10)  // PlayerCharacter::IsGodMode, VR: tested
	};
	// A VR-only workshop menu function's call of IsGodMode (0xC0BAF0).
	inline constexpr CallSite WorkshopMenuIsGodModeVR{
		REL::VariantID(0, 0, 0xC0BAF0),  // 0xC0BAF0, VR: tested
		REL::VariantOffset(0, 0, 0x85),
		REL::VariantID(1032309, 2232986, 0xF0DB10)  // PlayerCharacter::IsGodMode, VR: tested
	};
	// VR's workshop menu node file lookup: shr edx, 18h; call TESDataHandler::GetCompiledFile, a form's file by the ID's
	// top byte. Daytripper4 replaces both with its light-file lookup; the flat games' twin (OG 787103) has one already.
	inline constexpr PatchSite WorkshopMenuNodeCompiledFile{
		REL::VariantID(0, 0, 0xC09FF0),  // 0xC09FF0, VR: tested
		REL::VariantOffset(0, 0, 0x1C),
		REL::VariantBytes("", "", "C1 EA 18 E8 4C 8A 51 FF")
	};

	// UI::ProcessMessages' call of the reset of its event queue (OG 967097). F4SE hooks it to run its UI tasks first.
	inline constexpr CallSite UIProcessEventQueue{
		REL::VariantID(239710, 2284754, 0x20CB000),  // UI::ProcessMessages, VR: tested
		REL::VariantOffset(0xE90, 0xFA5, 0xF00, 0xFAC),
		REL::VariantID(967097, 2287625, 0x219DC00)  // OG 967097, VR: tested
	};

	// Papyrus arrays.

	// The array add opcode's test of the grown size against Papyrus's 128-element limit (cmp ecx, 80h). LL_fourPlay
	// writes a larger limit into its immediate (its SetMinimalMaxArraySize).
	inline constexpr PatchSite PapyrusArrayAddLimit{
		REL::VariantID(1553607, 2315695, 0x2743EF0),  // BSScript::Internal::CodeTasklet::HandleArrayAddElements, VR: tested
		REL::VariantOffset(0x234, 0x26D, 0x234),
		REL::VariantBytes("81 F9 80 00 00 00", "81 F9 80 00 00 00", "81 F9 80 00 00 00")
	};
	// Archives.

	// BSResource::Archive2::Register's test of the archive's version (cmp dword [rsp+74h], 1; ja reject): 1.10.163 and VR
	// load version-1 BA2s only. Archive2 Backport writes 8 into its immediate. 1.10.984 and 1.11.x test against 8
	// themselves, so there is nothing to patch (address 0 there).
	inline constexpr PatchSite Archive2RegisterVersionGate{
		REL::VariantID(1566228, 0, 0x1BEEAD0),  // BSResource::Archive2::Register, VR: tested
		REL::VariantOffset(0x3DB, 0, 0x3DB),
		REL::VariantBytes("83 7C 24 74 01", "", "83 7C 24 74 01")
	};
	// The same test in BSResource::Archive2::IterateArchivePathStrings (cmp dword [rsp+34h], 1).
	inline constexpr PatchSite Archive2IterateVersionGate{
		REL::VariantID(624471, 0, 0x1BF0580),  // BSResource::Archive2::IterateArchivePathStrings, VR: tested
		REL::VariantOffset(0xB6, 0, 0xB6),
		REL::VariantBytes("83 7C 24 34 01", "", "83 7C 24 34 01")
	};

	// The array insert opcode's test of the size against Papyrus's 128-element limit (cmp eax, 80h). LL_fourPlay writes
	// a larger limit into its immediate.
	inline constexpr PatchSite PapyrusArrayInsertLimit{
		REL::VariantID(1311834, 2315696, 0x2744450),  // BSScript::Internal::CodeTasklet::HandleArrayInsertElement, VR: tested
		REL::VariantOffset(0x279, 0x2B5, 0x279),
		REL::VariantBytes("3D 80 00 00 00", "3D 80 00 00 00", "3D 80 00 00 00")
	};

	// Buffout 4's fixes and patches.

	// BGSSaveLoadManager::EndSaveGame's call of GameVM::EndSaveLoad. Buffout 4's BakaMaxPapyrusOps hooks it to restore
	// its Papyrus op budget after a save.
	inline constexpr CallSite SaveGameEndSaveLoad{
		REL::VariantID(1321787, 2228095, 0xD3B6A0),  // BGSSaveLoadManager::EndSaveGame, VR: tested
		REL::VariantOffset(0x5A, 0x30, 0x5A),
		REL::VariantID(17473, 2251329, 0x13F8610)  // GameVM::EndSaveLoad, VR: tested
	};

	// BGSSaveLoadManager::EndLoadGame's call of GameVM::EndSaveLoad. Buffout 4's BakaMaxPapyrusOps hooks it.
	inline constexpr CallSite LoadGameEndSaveLoad{
		REL::VariantID(1014572, 2228097, 0xD3BA40),  // BGSSaveLoadManager::EndLoadGame, VR: tested
		REL::VariantOffset(0x5CF, 0x69E, 0x5CF, 0x6A3),
		REL::VariantID(17473, 2251329, 0x13F8610)  // GameVM::EndSaveLoad, VR: tested
	};

	// GameVM::DumpPersistenceInformationToLog's call of GameVM::Freeze. Buffout 4's BakaMaxPapyrusOps hooks it.
	inline constexpr CallSite DumpPersistenceFreeze{
		REL::VariantID(1238017, 2251336, 0x13F8E20),  // GameVM::DumpPersistenceInformationToLog, VR: tested
		REL::VariantOffset(0x370, 0x370, 0x370),
		REL::VariantID(553153, 2251315, 0x13F7E40)  // GameVM::Freeze, VR: tested
	};

	// BSGraphics::CreateD3DAndSwapChain's patch place. Its virtual call that creates the swap chain (call qword ptr
	// [r10+40h]). Buffout 4's CreateD3DAndSwapChainFix redirects it.
	inline constexpr PatchSite CreateSwapChainCall{
		REL::VariantID(224250, 2277018, 0x1D9BC60, 4492363),  // BSGraphics::CreateD3DAndSwapChain, VR: tested
		REL::VariantOffset(0x114, 0x114, 0x11F, 0x10B),
		REL::VariantBytes("41 FF 52 40 45 32 F6", "41 FF 52 40 45 32 F6", "41 FF 52 40 45 32 F6")
	};

	// Actor::SetCommandState's call of PlayerCharacter::SayCommand. Buffout 4's FollowerStrayBulletFix hooks it.
	inline constexpr CallSite EnterCommandStateSayCommand{
		REL::VariantID(1512511, 2229916, 0xDDAF20),  // Actor::SetCommandState, VR: tested
		REL::VariantOffset(0x118, 0x11E, 0x118),
		REL::VariantID(354559, 2233152, 0xF24360)  // PlayerCharacter::SayCommand, VR: tested
	};

	// CombatController::SetTarget's call of CombatDialogueManager::StartDialogue. Buffout 4's FollowerStrayBulletFix
	// hooks it.
	inline constexpr CallSite CombatSetTargetStartDialogue{
		REL::VariantID(369646, 2216401, 0x891140),  // CombatController::SetTarget, VR: tested
		REL::VariantOffset(0x1B8, 0x257, 0x1B8),
		REL::VariantID(1512408, 2238049, 0x10A4A10)  // CombatDialogueManager::StartDialogue, VR: tested
	};

	// MovementPlannerAgentWarp::Init's call of Actor::CanWarpOnPathFailure. Buffout 4's MovementPlannerFix hooks it (a
	// null actor).
	inline constexpr CallSite WarpAgentInitCanWarp{
		REL::VariantID(1403049, 2234683, 0xFBA2C0),  // MovementPlannerAgentWarp::Init, VR: tested
		REL::VariantOffset(0x30, 0x30, 0x30),
		REL::VariantID(975724, 2229636, 0xDC3060)  // Actor::CanWarpOnPathFailure, VR: tested
	};

	// PackageLocation::AllocateLocation's call of ExtraDataList::GetPrimitive. Buffout 4's PackageAllocateLocationFix
	// hooks it (a null extra list).
	inline constexpr CallSite PackageLocationGetPrimitive{
		REL::VariantID(1248203, 2211931, 0x715350),  // PackageLocation::AllocateLocation, VR: tested
		REL::VariantOffset(0x141, 0x144, 0x141),
		REL::VariantID(1271508, 2190427, 0x94620)  // ExtraDataList::GetPrimitive, VR: tested
	};

	// BSGraphics::Utility::ApplySkinningToGeometry's patch place. Its mov r8d, 8 before the aligned bone copy. Buffout
	// 4's UnalignedLoadFix replaces it.
	inline constexpr PatchSite ApplySkinningBoneCount{
		REL::VariantID(44611, 2277131, 0x1DB2BE0),  // BSGraphics::Utility::ApplySkinningToGeometry, VR: tested
		REL::VariantOffset(0x172, 0x190, 0x179),
		REL::VariantBytes("41 B8 08 00 00 00", "41 B8 08 00 00 00", "41 B8 08 00 00 00")
	};

	// BSMTAManager::EndAccumulation's call of BSJobs::JobList::Submit. Buffout 4's BSMTAManagerPatch hooks it.
	inline constexpr CallSite MTAEndAccumulationSubmit{
		REL::VariantID(485563, 2318474, 0x2875600),  // BSMTAManager::EndAccumulation, VR: tested
		REL::VariantOffset(0x8E, 0x9F, 0x7E),
		REL::VariantID(970923, 2268878, 0x1BCFE60)  // BSJobs::JobList::Submit, VR: tested
	};

	// bhkWorld::InitSystem's call of bhkMemorySystem::bhkMemorySystem. Buffout 4's HavokMemorySystemPatch replaces the
	// memory system it builds.
	inline constexpr CallSite HavokInitMemorySystem{
		REL::VariantID(204659, 2277714, 0x1DF8570),  // bhkWorld::InitSystem, VR: tested
		REL::VariantOffset(0x68, 0x68, 0x68),
		REL::VariantID(1144148, 2278852, 0x1E5F0F0)  // bhkMemorySystem::bhkMemorySystem, VR: tested
	};

	// OG 405150 (Pip-Boy input handler destructor)'s patch place. The second instruction of the function (mov
	// [rsp+18h], rsi). 1.10.984 and later have it inlined in PipboyMenu's deleting destructor, whose edx says whether to free
	// the menu. Buffout 4's InputSwitchPatch detours it.
	inline constexpr PatchSite InputSwitchDtorEntry{
		REL::VariantID(405150, 2224215, 0xB9FC10),  // OG 405150 (Pip-Boy input handler destructor), VR: tested
		REL::VariantOffset(0xA, 0xA, 0xA),
		REL::VariantBytes("48 89 74 24 18", "48 89 74 24 18", "48 89 74 24 18")
	};

	// LevelUpMenu::ZoomGrid (OG 1349441)'s call of BSInputDeviceManager::QUsingGamepad. Buffout 4's InputSwitchPatch
	// redirects it.
	inline constexpr CallSite LevelUpZoomGridUsingGamepad{
		REL::VariantID(1349441, 2223308, 0xB5BAB0),  // LevelUpMenu::ZoomGrid (OG 1349441), VR: tested
		REL::VariantOffset(0x58, 0x58, 0x58),
		REL::VariantID(875683, 2268386, 0x1BB8250)  // BSInputDeviceManager::QUsingGamepad, VR: tested
	};

	// PlayerControls::ProcessLookInput's call of BSInputDeviceManager::QUsingGamepad. Buffout 4's InputSwitchPatch
	// redirects it.
	inline constexpr CallSite ProcessLookInputUsingGamepad{
		REL::VariantID(455462, 2234801, 0xFC1150),  // PlayerControls::ProcessLookInput, VR: tested
		REL::VariantOffset(0x43, 0x3C, 0x43),
		REL::VariantID(875683, 2268386, 0x1BB8250)  // BSInputDeviceManager::QUsingGamepad, VR: tested
	};

	// PlayerControlsUtils::ProcessLookControls (OG 53721)'s call of BSInputDeviceManager::QUsingGamepad. Buffout 4's
	// InputSwitchPatch redirects it.
	inline constexpr CallSite ProcessLookControlsUsingGamepad{
		REL::VariantID(53721, 2234829, 0xFC43E0),  // PlayerControlsUtils::ProcessLookControls (OG 53721), VR: tested
		REL::VariantOffset(0x56, 0x56, 0x56),
		REL::VariantID(875683, 2268386, 0x1BB8250)  // BSInputDeviceManager::QUsingGamepad, VR: tested
	};

	// MemoryManager::AutoScrapBuffer::AutoScrapBuffer(size, alignment)'s patch place. Its read of the thread's scrap
	// heap (mov reg, [rip+...]). Buffout 4's MemoryManagerPatch replaces the allocation there.
	inline constexpr PatchSite AutoScrapBufferSizedFreeTop{
		REL::VariantID(1305199, 2267866, 0x1B91640),  // MemoryManager::AutoScrapBuffer::AutoScrapBuffer(size, alignment), VR: tested
		REL::VariantOffset(0x1D, 0x1D, 0x1D),
		REL::VariantBytes("48 8B 05 7C AB 04 04", "48 8B 15 4C FD BA 01", "48 8B 05 7C 8B 02 04", "48 8B 15 CC 5A D4 01")
	};

	// BSD3DResourceCreator::CreateDeferredTextureCopyRequested's patch place. The argument setup of its
	// CreateTexture2D call (lea rdx, [rsp+38h]). Buffout 4's CreateTexture2DWarning hooks it.
	inline constexpr PatchSite CreateDeferredTextureCopyCall{
		REL::VariantID(367479, 2277445, 0x1DD4640),  // BSD3DResourceCreator::CreateDeferredTextureCopyRequested, VR: tested
		REL::VariantOffset(0xAA, 0xA7, 0xBF),
		REL::VariantBytes("48 8D 54 24 38", "48 8D 54 24 38", "48 8D 54 24 38")
	};

	// TESImageSpaceModifier::Load's call of OG 360105. Buffout 4's ImageSpaceAdapterWarning hooks it.
	inline constexpr CallSite ImageSpaceModifierLoadAdapter{
		REL::VariantID(231868, 2199987, 0x381310),  // TESImageSpaceModifier::Load, VR: tested
		REL::VariantOffset(0x57F, 0x573, 0x57F),
		REL::VariantID(360105, 2199996, 0x381EE0)  // OG 360105, VR: tested
	};

	// OG 934716 (a WorkshopMenuNode visitor)'s call of Workshop::WorkshopMenuNode::CheckForValidChildren. Buffout 4's
	// FasterWorkshopPatch redirects it.
	inline constexpr CallSite WorkshopMenuCheckForValidChildren{
		REL::VariantID(934716, 2195480, 0x2212B0),  // OG 934716 (a WorkshopMenuNode visitor), VR: tested
		REL::VariantOffset(0x51, 0x4F, 0x51),
		REL::VariantID(1496301, 2195021, 0x208380)  // Workshop::WorkshopMenuNode::CheckForValidChildren, VR: tested
	};

	// Buffout 4's sites with no place on 1.10.984 and 1.11.x.

	// Main::PerformGameReset's call of GameVM::EndSaveLoad. Buffout 4's BakaMaxPapyrusOps hooks it.
	inline constexpr CallSite GameResetEndSaveLoad{
		REL::VariantID(124452, 2228945, 0xD86670),  // Main::PerformGameReset, VR: tested
		REL::VariantOffset(0x32F, 0x30B, 0x347, 0x310),
		REL::VariantID(17473, 2251329, 0x13F8610)  // GameVM::EndSaveLoad, VR: tested
	};

	// GameVM::ReloadScripts's call of GameVM::EndSaveLoad. Buffout 4's BakaMaxPapyrusOps hooks it. 1.10.984 and
	// 1.11.x have the function inline (address 0 there): ReloadScriptsFreezeLock is their place.
	inline constexpr CallSite ReloadScriptsEndSaveLoad{
		REL::VariantID(371005, 0, 0x13F9450),  // GameVM::ReloadScripts, VR: tested
		REL::VariantOffset(0x478, 0x0, 0x478),
		REL::VariantID(17473, 0, 0x13F8610)  // GameVM::EndSaveLoad, VR: tested
	};

	// BSScript::Internal::CodeTasklet::Process's patch place. The op counter's step and its test against 100 ops a
	// slice (inc r14d; cmp r14d, 64h). Buffout 4's BakaMaxPapyrusOps replaces it with its own budget. 1.10.984 and 1.11.x
	// count in r12d and set r8d to 1570h between the two, which the loop's next pass reads.
	inline constexpr PatchSite CodeTaskletOpsLimit{
		REL::VariantID(614585, 2315660, 0x273D0D0),  // BSScript::Internal::CodeTasklet::Process, VR: tested
		REL::VariantOffset(0x4F0, 0xA64, 0x4F0),
		REL::VariantBytes("41 FF C6 41 83 FE 64", "41 FF C4 41 B8 70 15 00 00 41 83 FC 64", "41 FF C6 41 83 FE 64")
	};

	// FirstPersonState::CalculatePitchOffsetChaseValue's call of BSInputDeviceManager::QUsingGamepad. Buffout 4's
	// InputSwitchPatch redirects it. 1.10.984 and later have the function inlined in FirstPersonState::Update.
	inline constexpr CallSite PitchOffsetChaseUsingGamepad{
		REL::VariantID(1262531, 2248260, 0x12C68D0),  // FirstPersonState::CalculatePitchOffsetChaseValue or Update, VR: tested
		REL::VariantOffset(0x1F, 0x239, 0x1F),
		REL::VariantID(875683, 2268386, 0x1BB8250)  // BSInputDeviceManager::QUsingGamepad, VR: tested
	};

	// BSSmallBlockAllocatorUtil::UserPoolBase::UserPoolBase's call of BSSmallBlockAllocator::RegisterUserPool. Buffout
	// 4's SmallBlockAllocatorPatch hooks it. Not found on 1.10.984 and 1.11.x yet (address 0 there).
	inline constexpr CallSite UserPoolRegister{
		REL::VariantID(329149, 0, 0x1B9E760),  // BSSmallBlockAllocatorUtil::UserPoolBase::UserPoolBase, VR: tested
		REL::VariantOffset(0x48, 0x0, 0x48),
		REL::VariantID(658154, 0, 0x1B9F070)  // BSSmallBlockAllocator::RegisterUserPool, VR: tested
	};

	// BSD3DResourceCreator::ThreadProc's patch place. Its CreateTexture2D call (lea r9, [rbp+8]; call [rax+28h]).
	// Buffout 4's CreateTexture2DWarning hooks it; VR has no such call there (address 0). 1.10.984 and 1.11.x load
	// r9 earlier: the place is their mov rax, [rcx]; call [rax+28h].
	inline constexpr PatchSite D3DResourceThreadCreateTexture{
		REL::VariantID(678241, 2277437, 0),  // BSD3DResourceCreator::ThreadProc, VR: broken (VR has none)
		REL::VariantOffset(0x147, 0x218, 0x0),
		REL::VariantBytes("4C 8D 4D 08 FF 50 28", "48 8B 01 FF 50 28", "")
	};

	// BSD3DResourceCreator::CreateTextureRequested's patch place. Its CreateTexture2D call (lea r9, [rdi+8]; call
	// [rax+28h]). Buffout 4's CreateTexture2DWarning hooks it. 1.10.984 and later have
	// none (address 0): the function is inlined in ThreadProc, where the call is D3DResourceThreadCreateTexture's.
	inline constexpr PatchSite CreateTextureRequestedCall{
		REL::VariantID(1165600, 0, 0x1DD45A0),  // BSD3DResourceCreator::CreateTextureRequested, VR: tested
		REL::VariantOffset(0x4C, 0x0, 0x5F),
		REL::VariantBytes("4C 8D 4F 08 FF 50 28", "", "4C 8D 4F 08 FF 50 28")
	};

	// OG 934716 (a WorkshopMenuNode visitor)'s patch place. Its cmp rbx, rdi; je. Buffout 4's FasterWorkshopPatch
	// jumps from there. Not found on 1.10.984 and 1.11.x yet (address 0 there).
	inline constexpr PatchSite WorkshopMenuLeafNodeTest{
		REL::VariantID(934716, 0, 0x2212B0),  // OG 934716 (a WorkshopMenuNode visitor), VR: tested
		REL::VariantOffset(0x1EF, 0x0, 0x1EF),
		REL::VariantBytes("48 3B DF 74 1E", "", "48 3B DF 74 1E")
	};

	// Scripts, loads and frame time (engine fixes).

	// GameVM::DumpRunningStacksToLog's call of GameVM::Freeze(true): a replacement can leave the VM running while it dumps.
	// 1.10.163 and VR set the frozen flag inline there (address 0).
	inline constexpr CallSite DumpRunningStacksFreeze{
		REL::VariantID(0, 2251333, 0),  // GameVM::DumpRunningStacksToLog, VR: broken (VR has none)
		REL::VariantOffset(0x0, 0x119, 0x0),
		REL::VariantID(553153, 2251315, 0x13F7E40)  // GameVM::Freeze, VR: checked
	};

	// GameVM::HandleOverflows's call of GameVM::Freeze, before it dumps the stacks of an overloaded VM. 1.10.163 and VR set
	// the frozen flag inline there (address 0).
	inline constexpr CallSite HandleOverflowsFreeze{
		REL::VariantID(0, 2251364, 0),  // GameVM::HandleOverflows, VR: broken (VR has none)
		REL::VariantOffset(0x0, 0x382, 0x0),
		REL::VariantID(553153, 2251315, 0x13F7E40)  // GameVM::Freeze, VR: checked
	};

	// GameVM::ReloadScripts's lock of GameVM::freezeLock, right before it clears the frozen flag: where 1.10.984 and 1.11.x
	// have GameVM::EndSaveLoad inline (ReloadScriptsEndSaveLoad is the call on 1.10.163 and VR, address 0 here).
	inline constexpr CallSite ReloadScriptsFreezeLock{
		REL::VariantID(0, 2251339, 0),  // GameVM::ReloadScripts, VR: broken (VR has none)
		REL::VariantOffset(0x0, 0x797, 0x0),
		REL::VariantID(0, 2192245, 0)  // BSSpinLock::lock, VR: broken (VR has none)
	};

	// MissileProjectile::UpdateImpl's call of Projectile::Move, which steps a flying missile. It has only this one.
	inline constexpr CallSite MissileUpdateMove{
		REL::VariantID(1470408, 2236880, 0x1047DD0),  // MissileProjectile::UpdateImpl, VR: tested
		REL::VariantOffset(0x975, 0xCD9, 0x96E),
		REL::VariantID(627398, 2237050, 0x1056DA0)  // Projectile::Move, VR: tested
	};

	// WinMain's call of Main::Shutdown once the main loop is left: a mod that ends the process here skips the engine's
	// teardown.
	inline constexpr CallSite WinMainShutdown{
		REL::VariantID(668528, 2718225, 0xD7FF50, 4812562),  // WinMain, VR: checked
		REL::VariantOffset(0x20, 0x20B, 0x20, 0x20),
		REL::VariantID(234348, 2228909, 0xD81960)  // Main::Shutdown, VR: checked
	};

	// Main::StartUp's call of PluginsFile::SupportsBackup, before the plugin list is read and the data loads: an early
	// hook that runs on the main thread, once.
	inline constexpr CallSite StartUpSupportsBackup{
		REL::VariantID(665510, 2228907, 0xD80B20),  // Main::StartUp, VR: tested
		REL::VariantOffset(0x3BE, 0x4A7, 0x3F2, 0x538),
		REL::VariantID(735538, 2189115, 0x479B0)  // PluginsFile::SupportsBackup, VR: tested
	};

	// IOManager::LoadQueuedPriority's wait between two looks at its queues, in milliseconds (lea r13d, [r14+32h], r14 0:
	// 50). The byte at +3 is the count; a loading screen waits on this loop.
	inline constexpr PatchSite LoadQueuedPriorityWait{
		REL::VariantID(1310667, 2275043, 0x1D238A0),  // IOManager::LoadQueuedPriority, VR: tested
		REL::VariantOffset(0x14F, 0x153, 0x14F),
		REL::VariantBytes("45 8D 6E 32", "45 8D 6E 32", "45 8D 6E 32")
	};

	// GameVM::Update's read of the script budget setting (fUpdateBudgetMS:Papyrus, movss xmm6, [rip+...]) for a call
	// with no budget: where a mod loads its own.
	inline constexpr PatchSite VMUpdateBudgetRead{
		REL::VariantID(759508, 2251303, 0x13F6D60),  // GameVM::Update, VR: tested
		REL::VariantOffset(0x3C, 0x3C, 0x3C),
		REL::VariantBytes(
			"F3 0F 10 35 BC 2E 4A 02",
			"F3 0F 10 35 C4 64 C6 01",
			"F3 0F 10 35 DC 9F 45 02",
			"F3 0F 10 35 B4 1B E5 01")
	};

	// GameVM::DispatchRenderSafeCalls's read of the same setting (movss xmm6, [rip+...]) for a call with no budget.
	inline constexpr PatchSite RenderSafeCallsBudgetRead{
		REL::VariantID(1343068, 2251305, 0x13F6FF0),  // GameVM::DispatchRenderSafeCalls, VR: tested
		REL::VariantOffset(0xB4, 0xB4, 0xB4),
		REL::VariantBytes(
			"F3 0F 10 35 B4 2B 4A 02",
			"F3 0F 10 35 BC 61 C6 01",
			"F3 0F 10 35 D4 9C 45 02",
			"F3 0F 10 35 AC 18 E5 01")
	};

	// GameVM::DispatchPostRenderCalls's read of the same setting (movss xmm6, [rip+...]) for a call with no budget.
	inline constexpr PatchSite PostRenderCallsBudgetRead{
		REL::VariantID(890788, 2251306, 0x13F7100),  // GameVM::DispatchPostRenderCalls, VR: tested
		REL::VariantOffset(0xB4, 0xB4, 0xB4),
		REL::VariantBytes(
			"F3 0F 10 35 A4 2A 4A 02",
			"F3 0F 10 35 AC 60 C6 01",
			"F3 0F 10 35 C4 9B 45 02",
			"F3 0F 10 35 9C 17 E5 01")
	};

	// CreateHandle<TESObjectREFR> with no free reference handle left (mov dword [rdi or rbx], 0): it runs only then, and the
	// reference gets a null handle.
	inline constexpr PatchSite HandleTableFull{
		REL::VariantID(224532, 2188375, 0xA8A0),  // BSPointerHandleManagerInterface<TESObjectREFR>::CreateHandle, VR: tested
		REL::VariantOffset(0xA5, 0xA5, 0xA5),
		REL::VariantBytes("C7 07 00 00 00 00", "C7 03 00 00 00 00", "C7 07 00 00 00 00")
	};

	// CreateHandle<Actor> with no free reference handle left, as HandleTableFull.
	inline constexpr PatchSite HandleTableFullActor{
		REL::VariantID(1317100, 2188675, 0x231C0),  // BSPointerHandleManagerInterface<Actor>::CreateHandle, VR: tested
		REL::VariantOffset(0xA5, 0xC6, 0xA5),
		REL::VariantBytes("C7 07 00 00 00 00", "C7 03 00 00 00 00", "C7 07 00 00 00 00")
	};

	// bhkWorld::SetDeltaTime's upper clamp of the physics step (minss xmm, [...]): 1.10.163 and VR compare with a stack
	// value, 1.10.984 and 1.11.x with the constant 1/30.
	inline constexpr PatchSite HavokTimeStepClamp{
		REL::VariantID(12890, 2277709, 0x1DF7120),  // bhkWorld::SetDeltaTime, VR: tested
		REL::VariantOffset(0x145, 0x122, 0x145),
		REL::VariantBytes(
			"F3 0F 5D 54 24 20",
			"F3 0F 5D 25 36 05 B3 00",
			"F3 0F 5D 54 24 20",
			"F3 0F 5D 25 0E 8D C0 00")
	};

	// bhkWorld::SetDeltaTime's step count, the frame's time over the physics step cut to an integer (cvttss2si rcx, xmm3 or
	// xmm5).
	inline constexpr PatchSite HavokSubstepCount{
		REL::VariantID(12890, 2277709, 0x1DF7120),  // bhkWorld::SetDeltaTime, VR: tested
		REL::VariantOffset(0x196, 0x169, 0x196),
		REL::VariantBytes("F3 48 0F 2C CB", "F3 48 0F 2C CD", "F3 48 0F 2C CB")
	};

	// The first of bhkWorld::InitializeClothJobs's three reads of the physics time step (bhkWorld's clock, movss xmm9,
	// [rip+...]) for the cloth step: where a mod gives cloth the frame's real time.
	inline constexpr PatchSite ClothTimeStepRead1{
		REL::VariantID(1164603, 2277711, 0x1DF7ED0),  // bhkWorld::InitializeClothJobs, VR: tested
		REL::VariantOffset(0x9E, 0x115, 0x9E),
		REL::VariantBytes(
			"F3 44 0F 10 0D C5 33 7D 04",
			"F3 44 0F 10 0D FE 17 37 02",
			"F3 44 0F 10 0D FD BD 7A 04",
			"F3 44 0F 10 0D 2E 2C 51 02")
	};

	// The second of them.
	inline constexpr PatchSite ClothTimeStepRead2{
		REL::VariantID(1164603, 2277711, 0x1DF7ED0),  // bhkWorld::InitializeClothJobs, VR: tested
		REL::VariantOffset(0x147, 0x1B7, 0x147),
		REL::VariantBytes(
			"F3 44 0F 10 0D 1C 33 7D 04",
			"F3 44 0F 10 0D 5C 17 37 02",
			"F3 44 0F 10 0D 54 BD 7A 04",
			"F3 44 0F 10 0D 8C 2B 51 02")
	};

	// The third (movss xmm0, [rip+...]).
	inline constexpr PatchSite ClothTimeStepRead3{
		REL::VariantID(1164603, 2277711, 0x1DF7ED0),  // bhkWorld::InitializeClothJobs, VR: tested
		REL::VariantOffset(0x32B, 0x3BD, 0x32B),
		REL::VariantBytes(
			"F3 0F 10 05 39 31 7D 04",
			"F3 0F 10 05 57 15 37 02",
			"F3 0F 10 05 71 BB 7A 04",
			"F3 0F 10 05 87 29 51 02")
	};

	// The lockpicking menu's scale of a mouse move by the frame's real time (mulss xmm1, [realTimeDelta]), so the pick
	// turns less per move at a higher frame rate.
	inline constexpr PatchSite LockpickRotateTimeScale{
		REL::VariantID(676000, 2249260, 0x131BB20),  // LockpickingMenu's mouse move handler, VR: tested
		REL::VariantOffset(0x42, 0x42, 0x42),
		REL::VariantBytes(
			"F3 0F 59 0D 9A EC 8B 04",
			"F3 0F 59 0D 5A 9D 10 02",
			"F3 0F 59 0D EA 04 8A 04",
			"F3 0F 59 0D 6A 3F 33 02")
	};

	// Workshop placement's turn of the held object, degrees to radians (mulss xmm1 or xmm0, [pi/180]): the step isn't
	// scaled by the frame's time.
	inline constexpr PatchSite WorkshopRotateStep{
		REL::VariantID(1144472, 2195211, 0x227CD0),  // Workshop's object rotation, VR: tested
		REL::VariantOffset(0xA2, 0x94, 0xA2),
		REL::VariantBytes(
			"F3 0F 59 0D D2 37 4C 03",
			"F3 0F 59 05 F4 65 F2 01",
			"F3 0F 59 0D 6A B1 4D 03",
			"F3 0F 59 05 EC 45 0C 02")
	};

	// FirstPersonState's furniture view: the pitch input scaled by PlayerControlsData's speed (mulss xmm0, [rax+4Ch]; VR
	// [rax+58h]), added to the state's pitch without the frame's time.
	inline constexpr PatchSite ChaseRotationPitchStep{
		REL::VariantID(533372, 2248271, 0x12C63C0),  // FirstPersonState's furniture view update, VR: tested
		REL::VariantOffset(0xC0, 0xC0, 0xC0),
		REL::VariantBytes("F3 0F 59 40 4C", "F3 0F 59 40 4C", "F3 0F 59 40 58")
	};

	// Precipitation::ComputeProjection's call of NiCamera::SetViewFrustum: the view the rain's occlusion map is drawn
	// with, once a map.
	inline constexpr CallSite PrecipitationOcclusionFrustum{
		REL::VariantID(362730, 2208824, 0x635530),  // Precipitation::ComputeProjection, VR: tested
		REL::VariantOffset(0x54E, 0x55A, 0x546),
		REL::VariantID(24787, 2270334, 0x1C2BFA0)  // NiCamera::SetViewFrustum, VR: tested
	};

	// DrawWorld::Begin's call of State::UpdateTemporalData, which moves the TAA jitter: once a frame.
	inline constexpr CallSite TemporalJitterUpdate{
		REL::VariantID(502840, 2318286, 0x2841530),  // DrawWorld::Begin, VR: tested
		REL::VariantOffset(0x3C1, 0x38C, 0x49F),
		REL::VariantID(376068, 2277095, 0x1DAA1B0)  // BSGraphics::State::UpdateTemporalData, VR: tested
	};

	// DrawWorld::RenderUI's two runs of the image space effects: the first, TAA's among them, before the 3D interface is
	// drawn, the last after it. The place to draw between the world and the menus.
	inline constexpr CallSite EffectRangeBeforeInterface{
		REL::VariantID(587723, 2318322, 0x284E370),  // DrawWorld::RenderUI's code, VR: tested
		REL::VariantOffset(0x9F, 0x83, 0xD0),
		REL::VariantID(459505, 2316593, 0x27AFD70)  // ImageSpaceManager::RenderEffectRange, VR: tested
	};
	inline constexpr CallSite EffectRangeAfterInterface{
		REL::VariantID(587723, 2318322, 0x284E370),  // DrawWorld::RenderUI's code, VR: tested
		REL::VariantOffset(0xD3, 0xB7, 0x127),
		REL::VariantID(459505, 2316593, 0x27AFD70)  // ImageSpaceManager::RenderEffectRange, VR: tested
	};

	// The game's update, actors and packages.

	// JobListManager::ActorAndCellUpdates' call of ProcessLists::RunActorUpdates: once a frame with a time of 0 and false, so it
	// updates no actor itself. Before it only Main::StartOfFrameUpdate ran; after it the function queues the jobs that update the
	// actors, the combat groups and the cloth, so a hook here runs ahead of the frame's actor updates, on the thread that runs
	// the job list. The callee has other callers: only the calls of this site are the frame's. 1.10.984 and later have the function
	// inlined in the job.
	inline constexpr CallSite ActorUpdatesRunActorUpdates{
		REL::VariantID(556439, 2227611, 0xD05730),  // JobListManager::ActorAndCellUpdates or its caller, VR: tested
		REL::VariantOffset(0x17, 0x23, 0x17),
		REL::VariantID(578132, 2234075, 0xF896D0)  // ProcessLists::RunActorUpdates, VR: tested
	};

	// Main::OnIdle_UpdatePlayer's call of the player's scene graph update (it drives the ragdoll, updates the 3D and moves the
	// equipped nodes): after the player's magic update, before its equipment queue and the camera. Once a frame on the main
	// thread; not while the player sleeps.
	inline constexpr CallSite OnIdlePlayerSceneGraph{
		REL::VariantID(1318162, 2228929, 0xD84D30),  // Main::OnIdle_UpdatePlayer, VR: tested
		REL::VariantOffset(0xD5, 0xD6, 0xED),
		REL::VariantID(978934, 2233006, 0xF0FC60)  // the player's scene graph update, VR: tested
	};

	// ProcessLists::UpdateActorAnimScenegraph's call of Actor::UpdateQueuedScenegraph: an actor's 3D update that was put off, after
	// its equipment queue and with its physics commands deferred. A job for each high-process actor, on the job threads.
	// 1.10.984 and later have the function inlined in the job.
	inline constexpr CallSite ActorAnimSceneGraph{
		REL::VariantID(1249435, 2234150, 0xF8A7C0),  // ProcessLists::UpdateActorAnimScenegraph or its caller, VR: tested
		REL::VariantOffset(0xB6, 0x124, 0xB6),
		REL::VariantID(1256380, 2229778, 0xDCF2E0)  // Actor::UpdateQueuedScenegraph, VR: tested
	};

	// TESObjectREFR::SetSequencePosition's last call, NiAVObject::Update of the reference's 3D, once the sequence stands at the
	// wanted time.
	inline constexpr CallSite SequencePositionNodeUpdate{
		REL::VariantID(854236, 2200766, 0x3DAF20),  // TESObjectREFR::SetSequencePosition, VR: tested
		REL::VariantOffset(0x1D7, 0x1D7, 0x1D7),
		REL::VariantID(121052, 2270101, 0x1C22FB0)  // NiAVObject::Update, VR: tested
	};

	// Papyrus Actor.PlayIdle's (and PlayIdleWithTarget's) call of AIProcess::SetupSpecialIdle, with its arguments checked.
	inline constexpr CallSite PapyrusPlayIdleSetup{
		REL::VariantID(760592, 2252022, 0x140B090),  // GameScript's PlayIdle, VR: checked
		REL::VariantOffset(0x3C, 0x3C, 0x3C),
		REL::VariantID(1446774, 2231704, 0xE897E0)  // AIProcess::SetupSpecialIdle, VR: checked
	};

	// AIProcess::UpdateMissedPackages' call of ActorPackage::Clear on the process's package, after the packages an actor missed
	// while unloaded were caught up on and it was moved, before its current data is cleared.
	inline constexpr CallSite MissedPackagesClearPackage{
		REL::VariantID(415459, 2231535, 0xE7C570),  // AIProcess::UpdateMissedPackages, VR: checked
		REL::VariantOffset(0x77B, 0x76C, 0x77B),
		REL::VariantID(578998, 2231436, 0xE75A20)  // ActorPackage::Clear, VR: checked
	};

	// AIProcess::SetCurrentPackageFromSchedule's call of AIProcess::SetCurrentPackage with the package it picked, only when that
	// is another one than the actor has; AIProcess::SetupNewPackage follows.
	inline constexpr CallSite ScheduleSetCurrentPackage{
		REL::VariantID(1325339, 2231643, 0xE81930),  // AIProcess::SetCurrentPackageFromSchedule, VR: tested
		REL::VariantOffset(0x136, 0x13F, 0x12E),
		REL::VariantID(1478598, 2231581, 0xE7E8C0)  // AIProcess::SetCurrentPackage, VR: tested
	};

	// Actor::Resurrect's last call, BGSAnimationSystemUtils::InitializeActorInstant: the actor is alive with a new process by
	// then, and its 3D gets its graphs again.
	inline constexpr CallSite ResurrectInitializeActor{
		REL::VariantID(1399519, 2229722, 0xDC9630),  // Actor::Resurrect, VR: tested
		REL::VariantOffset(0x3AB, 0x3AF, 0x3AB),
		REL::VariantID(672857, 2236393, 0x1016D20)  // BGSAnimationSystemUtils::InitializeActorInstant, VR: tested
	};

	// Actor::AddCrimeTrackingFactionCrimeGold's call of Actor::CalculateCrimeGold: what the crime adds to the faction's bounty.
	inline constexpr CallSite CrimeGoldAmount{
		REL::VariantID(893081, 2230103, 0xDF4AC0),  // Actor::AddCrimeTrackingFactionCrimeGold, VR: tested
		REL::VariantOffset(0x280, 0x279, 0x280),
		REL::VariantID(147024, 2230104, 0xDF4E40)  // Actor::CalculateCrimeGold, VR: tested
	};

	// The same function's call of Crime::IsCrimeViolent, which has the gold counted as violent or not.
	inline constexpr CallSite CrimeGoldIsViolent{
		REL::VariantID(893081, 2230103, 0xDF4AC0),  // Actor::AddCrimeTrackingFactionCrimeGold, VR: tested
		REL::VariantOffset(0x28B, 0x284, 0x28B),
		REL::VariantID(1048076, 2234960, 0xFD3500)  // Crime::IsCrimeViolent, VR: tested
	};

	// The same function's call of TESFaction::SetPCAnEnemy.
	inline constexpr CallSite CrimeGoldSetPCAnEnemy{
		REL::VariantID(893081, 2230103, 0xDF4AC0),  // Actor::AddCrimeTrackingFactionCrimeGold, VR: tested
		REL::VariantOffset(0x2B5, 0x2AE, 0x2B5),
		REL::VariantID(665891, 2207181, 0x5900A0)  // TESFaction::SetPCAnEnemy, VR: tested
	};

	// PlayerCharacter::WakeUp's first call, ProcessLists::Update3DAfterResting: the time has passed, the actors aren't placed yet.
	inline constexpr CallSite WakeUpUpdateActors{
		REL::VariantID(1551767, 2232890, 0xF02730),  // PlayerCharacter::WakeUp, VR: tested
		REL::VariantOffset(0x21, 0x21, 0x21),
		REL::VariantID(436761, 2234010, 0xF82820)  // ProcessLists::Update3DAfterResting, VR: tested
	};

	// PlayerCharacter::WakeUp's send of the wait stop event, for a wait; a sleep sends its own event earlier in the function.
	inline constexpr CallSite WakeUpWaitStopEvent{
		REL::VariantID(1551767, 2232890, 0xF02730),  // PlayerCharacter::WakeUp, VR: checked
		REL::VariantOffset(0x11B, 0x11D, 0x11B),
		REL::VariantID(1372997, 2201749, 0x420490)  // TESObjectREFR_Events::SendWaitStopEvent, VR: checked
	};

	// TESLeveledList::CalculateCurrentForm's call of Actor::GetLevel on the player, whose level caps the wanted one when the
	// caller asks for it.
	inline constexpr CallSite LeveledFormPlayerLevel{
		REL::VariantID(1351137, 2193273, 0x164320),  // TESLeveledList::CalculateCurrentForm, VR: tested
		REL::VariantOffset(0x79, 0x8B, 0x79),
		REL::VariantID(661617, 2229734, 0xDCA900)  // Actor::GetLevel, VR: tested
	};

	// TESObjectREFR::FixDisplayedHeadParts' call that shows or hides the hair by the biped slots the worn items cover: the
	// node, the slot counted from 30 and whether to hide it. It runs as the 3D is made and on each equipment change.
	inline constexpr CallSite HeadPartsHideHair{
		REL::VariantID(789414, 2200988, 0x3E6FB0),  // TESObjectREFR::FixDisplayedHeadParts, VR: tested
		REL::VariantOffset(0x3A8, 0x2D3, 0x3A8),
		REL::VariantID(832800, 2207349, 0x599120)  // HeadPart::HideShowHair, VR: tested
	};

	// TESObjectREFR::FixDisplayedHeadParts' call that shows or hides the long hair by the biped slots the worn items cover.
	inline constexpr CallSite HeadPartsHideHairLong{
		REL::VariantID(789414, 2200988, 0x3E6FB0),  // TESObjectREFR::FixDisplayedHeadParts, VR: tested
		REL::VariantOffset(0x41E, 0x343, 0x41E),
		REL::VariantID(832800, 2207349, 0x599120)  // HeadPart::HideShowHair, VR: tested
	};

	// TESObjectREFR::FixDisplayedHeadParts' call that shows or hides the beard by the biped slots the worn items cover.
	inline constexpr CallSite HeadPartsHideBeard{
		REL::VariantID(789414, 2200988, 0x3E6FB0),  // TESObjectREFR::FixDisplayedHeadParts, VR: tested
		REL::VariantOffset(0x4EA, 0x403, 0x4EA),
		REL::VariantID(832800, 2207349, 0x599120)  // HeadPart::HideShowHair, VR: tested
	};

	// The same for the extra parts of the hair's head part.
	inline constexpr CallSite HeadPartsHideHairExtras{
		REL::VariantID(789414, 2200988, 0x3E6FB0),  // TESObjectREFR::FixDisplayedHeadParts, VR: tested
		REL::VariantOffset(0x3E8, 0x308, 0x3E8),
		REL::VariantID(1084981, 2207350, 0x599210)  // HeadPart::HideHeadPartFunctor::operator(), VR: tested
	};

	// The same for the extra parts of the long hair's head part.
	inline constexpr CallSite HeadPartsHideHairLongExtras{
		REL::VariantID(789414, 2200988, 0x3E6FB0),  // TESObjectREFR::FixDisplayedHeadParts, VR: tested
		REL::VariantOffset(0x45B, 0x378, 0x45B),
		REL::VariantID(1084981, 2207350, 0x599210)  // HeadPart::HideHeadPartFunctor::operator(), VR: tested
	};

	// The same for the extra parts of the beard's head part.
	inline constexpr CallSite HeadPartsHideBeardExtras{
		REL::VariantID(789414, 2200988, 0x3E6FB0),  // TESObjectREFR::FixDisplayedHeadParts, VR: tested
		REL::VariantOffset(0x528, 0x438, 0x528),
		REL::VariantID(1084981, 2207350, 0x599210)  // HeadPart::HideHeadPartFunctor::operator(), VR: tested
	};

	// AIProcess::SitOrSleep's furniture entry (PlayFurnitureAnimation), where it stores a part of the furniture's transform and
	// reads the marker's offset, [rdi]: the place to put another offset than the furniture's.
	inline constexpr PatchSite FurnitureAnimationMarker{
		REL::VariantID(458731, 2232660, 0xED9E70),  // PlayFurnitureAnimation, VR: checked
		REL::VariantOffset(0x1B6, 0x129, 0x1B6),
		REL::VariantBytes("F3 0F 11 45 98", "F3 0F 11 4D 34", "F3 0F 11 45 98")
	};

	// Actor::InitializeChairBedQuickPosition's read of the marker's offset ([r14]) as it places an actor on its furniture without
	// the animation.
	inline constexpr PatchSite ChairBedQuickMarker{
		REL::VariantID(916591, 2229727, 0xDCA0F0),  // Actor::InitializeChairBedQuickPosition, VR: checked
		REL::VariantOffset(0x147, 0x121, 0x146),
		REL::VariantBytes("F3 41 0F 10 06", "F3 41 0F 10 06", "F3 41 0F 10 06")
	};

	// Actor::Update's call of AIProcess::GetBreathTimer for an actor under water: the breath it has left, which costs health once
	// it is used up.
	inline constexpr CallSite ActorUpdateBreathTimer{
		REL::VariantID(534717, 2229751, 0xDCBA90),  // Actor::Update, VR: checked
		REL::VariantOffset(0xA0E, 0xAC2, 0xA41),
		REL::VariantID(1355138, 2231834, 0xE8F5A0)  // AIProcess::GetBreathTimer, VR: checked
	};

	// TESObjectREFR::CopyInventoryList's call that empties the target's list before the copy, when it is asked to.
	inline constexpr CallSite CopyInventoryListClear{
		REL::VariantID(58209, 2200955, 0x3E4E00),  // TESObjectREFR::CopyInventoryList, VR: checked
		REL::VariantOffset(0x71, 0x76, 0x71),
		REL::VariantID(1080446, 2194162, 0x1B3AC0)  // BGSInventoryList::Clear, VR: checked
	};

	// TESObjectREFR::RemoveAllItems' call that empties the inventory list when the items go nowhere (no other
	// container, and not the reason that drops them).
	inline constexpr CallSite RemoveAllItemsClear{
		REL::VariantID(685531, 2200985, 0x3E69D0),  // TESObjectREFR::RemoveAllItems, VR: checked
		REL::VariantOffset(0x7A, 0x7A, 0x7A),
		REL::VariantID(1080446, 2194162, 0x1B3AC0)  // BGSInventoryList::Clear, VR: checked
	};

	// The shader package reader's call that opens a shader package, ShadersFX/Shaders<number>.fxp, as a stream.
	// Archive2 Backport hooks it.
	inline constexpr CallSite ShaderPackageStream{
		REL::VariantID(545406, 2316538, 0x27F4800),  // OG 545406, VR: checked
		REL::VariantOffset(0x86, 0x89, 0x6A),
		REL::VariantID(623298, 2275793, 0x1D459C0)  // BSIStream::BSIStream, VR: checked
	};

	// TES::GridArrayLoad's call, for each cell of the grid it has loaded, that attaches the cell's combined objects.
	// Its Load3D call follows. Batched Runtime Object Combiner and Realistic Reflections hook this loop.
	inline constexpr CallSite GridArrayLoadCombinedArt{
		REL::VariantID(858506, 2192159, 0xFFC70),  // TES::GridArrayLoad, VR: checked
		REL::VariantOffset(0x38E, 0x343, 0x38E),
		REL::VariantID(1491658, 2200254, 0x39A2F0)  // TESObjectCELL::AttachCombinedObjectArt, VR: checked
	};

	// TES::GridArrayLoad's call that returns the 3D of each cell of the grid it has loaded, before it updates the 3D's
	// transforms.
	inline constexpr CallSite GridArrayLoad3D{
		REL::VariantID(858506, 2192159, 0xFFC70),  // TES::GridArrayLoad, VR: checked
		REL::VariantOffset(0x396, 0x34B, 0x396),
		REL::VariantID(1116612, 2200233, 0x398810)  // TESObjectCELL::Load3D, VR: checked
	};

	// Main::StartUp's call of `anonymous_namespace'::Main_InitGameData: the start of the game's data load, once.
	inline constexpr CallSite StartUpInitGameData{
		REL::VariantID(665510, 2228907, 0xD80B20),  // Main::StartUp, VR: checked
		REL::VariantOffset(0xAD2, 0x1028, 0xB87, 0x10BD),
		REL::VariantID(407290, 2229085, 0xD8AC90)  // `anonymous_namespace'::Main_InitGameData, VR: checked
	};

	// Interface3D::Renderer::Create's call that empties a renderer of that name it finds: its roots, its names and its
	// settings. NGVR hooks it.
	inline constexpr CallSite InterfaceRendererCreateReset{
		REL::VariantID(9993, 2222562, 0xB02120),  // OG 9993, VR: checked
		REL::VariantOffset(0x165, 0x162, 0x17E, 0x160),
		REL::VariantID(445986, 2222564, 0xB02980)  // OG 445986, VR: checked
	};

	// Interface3D::Renderer's destructor's call that empties it. NGVR hooks it.
	inline constexpr CallSite InterfaceRendererDestroyReset{
		REL::VariantID(1258129, 2222563, 0xB027B0),  // Interface3D::Renderer::~Renderer, VR: checked
		REL::VariantOffset(0xD, 0x12, 0xD),
		REL::VariantID(445986, 2222564, 0xB02980)  // OG 445986, VR: checked
	};

	// The scope menu's call, once its fade out has ended, that queues the player's first person 3D to be hidden. FO4VR
	// has none. NGVR hooks it.
	inline constexpr CallSite ScopeMenuFadeOutPlayerCull{
		REL::VariantID(1125701, 2224485, 0),  // OG 1125701, VR: broken (VR has none)
		REL::VariantOffset(0x3D, 0x1EE, 0),
		REL::VariantID(1548154, 2229282, 0)  // OG 1548154, VR: broken (VR has none)
	};

	// The scope menu's call as it leaves the scope that queues the player's first person 3D to be shown again. FO4VR
	// has none. NGVR hooks it.
	inline constexpr CallSite ScopeMenuFadeInPlayerCull{
		REL::VariantID(1112032, 2224485, 0),  // ScopeMenu::OnExitingFade, VR: broken (VR has none)
		REL::VariantOffset(0x82, 0x102, 0),
		REL::VariantID(1548154, 2229282, 0)  // OG 1548154, VR: broken (VR has none)
	};

	// VATS' change of mode: the call that queues the player's first person 3D to be hidden. FO4VR has none. NGVR hooks
	// it.
	inline constexpr CallSite VATSModePlayerCull{
		REL::VariantID(358301, 2224736, 0),  // OG 358301, VR: broken (VR has none)
		REL::VariantOffset(0x204, 0x1EA, 0),
		REL::VariantID(1548154, 2229282, 0)  // OG 1548154, VR: broken (VR has none)
	};

	// The VATS menu's call that queues the player's first person 3D to be shown again. FO4VR has none. NGVR hooks it.
	inline constexpr CallSite VATSEndPlayerCull{
		REL::VariantID(1368828, 2224745, 0),  // OG 1368828, VR: broken (VR has none)
		REL::VariantOffset(0xAB1, 0xB8B, 0),
		REL::VariantID(1548154, 2229282, 0)  // OG 1548154, VR: broken (VR has none)
	};

	// The aiming zoom's call that queues the player's first person 3D to be hidden behind a scope's overlay (OG
	// 1311933). FO4VR has none. NGVR hooks it.
	inline constexpr CallSite IronSightsOverlayPlayerCull{
		REL::VariantID(1311933, 2237308, 0),  // OG 1311933, VR: broken (VR has none)
		REL::VariantOffset(0x48B, 0x615, 0),
		REL::VariantID(1548154, 2229282, 0)  // OG 1548154, VR: broken (VR has none)
	};

	// The same function's other call that queues the first person 3D to be hidden, on its way without the overlay.
	// FO4VR has none. NGVR hooks it.
	inline constexpr CallSite IronSightsPlayerCull{
		REL::VariantID(1311933, 2237308, 0),  // OG 1311933, VR: broken (VR has none)
		REL::VariantOffset(0x6FC, 0x8F7, 0),
		REL::VariantID(1548154, 2229282, 0)  // OG 1548154, VR: broken (VR has none)
	};

	// The world's visibility update's call of BSPrecomputedVisibility::MultiCellVisibilityData::LaunchQuery (OG
	// 891949). NGVR hooks it.
	inline constexpr CallSite MainVisibilityQuery{
		REL::VariantID(891949, 2228949, 0xD86FB0),  // OG 891949, VR: checked
		REL::VariantOffset(0xBA, 0xBA, 0xBA),
		REL::VariantID(1276848, 2317367, 0x277CDB0)  // BSPrecomputedVisibility::MultiCellVisibilityData::LaunchQuery, VR: checked
	};

	// PlayerCamera::Update's call of TESCamera::Update, which runs the current camera state. NGVR hooks it.
	inline constexpr CallSite PlayerCameraUpdateBase{
		REL::VariantID(779851, 2248327, 0x12CB4E0),  // OG 779851, VR: checked
		REL::VariantOffset(0x1ED, 0x215, 0x1ED),
		REL::VariantID(1311278, 2214740, 0x81EED0)  // TESCamera::Update, VR: checked
	};

	// PlayerCamera::Update's call of PlayerCamera::StartAutoVanityMode when vanity mode is forced. NGVR hooks it.
	inline constexpr CallSite PlayerCameraForcedVanity{
		REL::VariantID(779851, 2248327, 0x12CB4E0),  // OG 779851, VR: checked
		REL::VariantOffset(0x93, 0xA8, 0x93),
		REL::VariantID(853233, 2248417, 0x12CFEE0)  // PlayerCamera::StartAutoVanityMode, VR: checked
	};

	// The idle input timer's call of PlayerCamera::StartAutoVanityMode (OG 179038). NGVR hooks it.
	inline constexpr CallSite PlayerCameraIdleVanity{
		REL::VariantID(179038, 2248331, 0x12CBB20),  // OG 179038, VR: checked
		REL::VariantOffset(0x54, 0x54, 0x54),
		REL::VariantID(853233, 2248417, 0x12CFEE0)  // PlayerCamera::StartAutoVanityMode, VR: checked
	};

	// BSPreCulledObjects::AddToCullingGroup's last jump, to the function that runs the queued visibility callbacks (OG
	// 887475). NGVR hooks it.
	inline constexpr PatchSite PreCulledVisibilityCallbacks{
		REL::VariantID(997287, 2317327, 0x27E0F40),  // BSPreCulledObjects::AddToCullingGroup, VR: checked
		REL::VariantOffset(0x273, 0x4D4, 0xD),
		REL::VariantBytes("E9 88 06 00 00", "E9 07 07 00 00", "E9 EE 09 00 00")
	};

	// MultiCellVisibilityData::LaunchQuery's count of the culling jobs it starts for the first pass, 4. FO4VR reads
	// its count from a global. NGVR writes another.
	inline constexpr PatchSite VisibilityQueryBlockCount{
		REL::VariantID(1276848, 2317367, 0),  // BSPrecomputedVisibility::MultiCellVisibilityData::LaunchQuery, VR: broken (VR has none)
		REL::VariantOffset(0x93, 0xAE, 0),
		REL::VariantBytes("41 8D 6E 04", "45 8D 6E 04", "")
	};

	// MultiCellVisibilityData::LaunchQuery's count of the culling jobs it starts for the second pass, 4. FO4VR reads
	// its count from a global. NGVR writes another.
	inline constexpr PatchSite VisibilityQueryBlockCount2{
		REL::VariantID(1276848, 2317367, 0),  // BSPrecomputedVisibility::MultiCellVisibilityData::LaunchQuery, VR: broken (VR has none)
		REL::VariantOffset(0x133, 0x215, 0),
		REL::VariantBytes("41 8D 6E 04", "45 8D 6E 04", "")
	};

	// The `lea` of the job function MultiCellVisibilityData::LaunchQuery starts for the first pass's blocks. NGVR
	// points it at its own.
	inline constexpr PatchSite VisibilityQueryJob{
		REL::VariantID(1276848, 2317367, 0x277CDB0),  // BSPrecomputedVisibility::MultiCellVisibilityData::LaunchQuery, VR: checked
		REL::VariantOffset(0xC4, 0x187, 0xE1),
		REL::VariantBytes("48 8D 15 A5 1A 00 00", "48 8D 15 E2 1D 00 00", "48 8D 15 68 19 00 00")
	};

	// MultiCellVisibilityData::LaunchQuery's call that adds each of the first pass's jobs. NGVR hooks it.
	inline constexpr CallSite VisibilityQueryAddJob{
		REL::VariantID(1276848, 2317367, 0x277CDB0),  // BSPrecomputedVisibility::MultiCellVisibilityData::LaunchQuery, VR: checked
		REL::VariantOffset(0xD1, 0x19F, 0xEE),
		REL::VariantID(546314, 2268875, 0x1BCFD30)  // BSJobs::JobList::AddJob, VR: checked
	};

	// The `lea` of the job function MultiCellVisibilityData::LaunchQuery starts for the second pass's blocks. NGVR
	// points it at its own.
	inline constexpr PatchSite VisibilityQueryJob2{
		REL::VariantID(1276848, 2317367, 0x277CDB0),  // BSPrecomputedVisibility::MultiCellVisibilityData::LaunchQuery, VR: checked
		REL::VariantOffset(0x168, 0x2F9, 0x1C5),
		REL::VariantBytes("48 8D 15 01 1A 00 00", "48 8D 15 70 1C 00 00", "48 8D 15 84 18 00 00")
	};

	// MultiCellVisibilityData::LaunchQuery's call that adds each of the second pass's jobs. NGVR hooks it.
	inline constexpr CallSite VisibilityQueryAddJob2{
		REL::VariantID(1276848, 2317367, 0x277CDB0),  // BSPrecomputedVisibility::MultiCellVisibilityData::LaunchQuery, VR: checked
		REL::VariantOffset(0x175, 0x311, 0x1D2),
		REL::VariantID(546314, 2268875, 0x1BCFD30)  // BSJobs::JobList::AddJob, VR: checked
	};

	// The culling job's count of blocks it hands to the occlusion query, 4 (OG 868835). FO4VR's job has none. NGVR
	// writes another.
	inline constexpr PatchSite VisibilityQueryJobBlocks{
		REL::VariantID(868835, 2317385, 0),  // OG 868835, VR: broken (VR has none)
		REL::VariantOffset(0x86, 0x92, 0),
		REL::VariantBytes("C7 44 24 40 04 00 00 00", "C7 44 24 40 04 00 00 00", "")
	};

	// The count of blocks past the first that the reader of a visibility query's results merges into the first, 3 (OG
	// 903843). FO4VR reads its count from a global. NGVR writes another.
	inline constexpr PatchSite VisibilityResultBlockCount{
		REL::VariantID(903843, 2317368, 0),  // OG 903843, VR: broken (VR has none)
		REL::VariantOffset(0x226, 0x20C, 0),
		REL::VariantBytes("BF 03 00 00 00", "41 BE 03 00 00 00", "")
	};

	// DrawWorld::RenderPreUI's helper's call that reads the visibility query's results (OG 1264353). 1.10.984 and later have the
	// helper inlined in RenderPreUI. NGVR hooks it.
	inline constexpr CallSite PreUIVisibilityResults{
		REL::VariantID(1264353, 2318321, 0x2842E60),  // OG 1264353 or RenderPreUI, VR: checked
		REL::VariantOffset(0x12F, 0x180, 0x209),
		REL::VariantID(903843, 2317368, 0x277D010)  // OG 903843, VR: checked
	};

	// DrawWorld::LightUpdate right after it has hidden the first person node. NGVR hides its own nodes here.
	inline constexpr PatchSite LightUpdateFirstPersonHidden{
		REL::VariantID(102390, 2318287, 0x2841A30),  // DrawWorld::LightUpdate, VR: checked
		REL::VariantOffset(0x16, 0x16, 0x16),
		REL::VariantBytes("48 8B 0D E3 54 ED 03", "48 8B 0D 8B 2C C1 01", "48 8B 0D E3 42 04 04", "48 8B 0D FB 13 C7 01")
	};

	// DrawWorld::MainAccumulate right after it has hidden the first person node for the world's pass. NGVR hides its
	// own nodes here.
	inline constexpr PatchSite AccumulateFirstPersonHidden{
		REL::VariantID(718911, 2318292, 0),  // DrawWorld::MainAccumulate, VR: broken (VR has none)
		REL::VariantOffset(0x4C, 0x49, 0),
		REL::VariantBytes("48 8B 05 2D 3F ED 03", "48 8B 05 88 17 C1 01", "", "48 8B 05 F8 FE C6 01")
	};

	// DrawWorld::MainAccumulate right after it has set the first person node's hidden flag again. NGVR sets its own
	// nodes' here.
	inline constexpr PatchSite AccumulateFirstPersonShown{
		REL::VariantID(718911, 2318292, 0x28430A0),  // DrawWorld::MainAccumulate, VR: checked
		REL::VariantOffset(0x889, 0x809, 0x8C9),
		REL::VariantBytes("48 85 DB", "48 85 DB", "48 85 DB")
	};

	// DrawWorld::MainAccumulate right after its last change of the first person node's hidden flag, as it ends. NGVR
	// sets its own nodes' here.
	inline constexpr PatchSite AccumulateFirstPersonEnd{
		REL::VariantID(718911, 2318292, 0x28430A0),  // DrawWorld::MainAccumulate, VR: checked
		REL::VariantOffset(0x8D5, 0x855, 0x925),
		REL::VariantBytes("48 8B 7C 24 78", "48 83 C4 40", "E8 86 D3 F9 FF")
	};

	// DrawWorld::DeferredLightsImpl right after it has shown the first person node again, as it ends. NGVR shows its
	// own nodes here.
	inline constexpr PatchSite DeferredLightsFirstPersonShown{
		REL::VariantID(1108521, 2318312, 0x2846D60),  // DrawWorld::DeferredLightsImpl, VR: checked
		REL::VariantOffset(0x3486, 0x3289, 0x20AE),
		REL::VariantBytes("48 81 C4 70 07 00 00 5D", "4C 8D 9C 24 F8 06 00 00", "4C 8D 9C 24 A8 15 00 00")
	};

	// DrawWorld::DeferredLightsImpl's call that culls the sun's shadow casters on its own thread, without jobs (OG
	// 1390075). FO4VR's passes two arguments more, the mask of the cascades and a bool. NGVR hooks it.
	inline constexpr CallSite DeferredLightsSunShadowCull{
		REL::VariantID(1108521, 2318312, 0x2846D60),  // DrawWorld::DeferredLightsImpl, VR: checked
		REL::VariantOffset(0xE49, 0xD38, 0xBC1),
		REL::VariantID(1390075, 2319338, 0x290D640)  // OG 1390075, VR: checked
	};

	// DrawWorld::RenderUI's call that draws the image space effects 15 to 21, by another name. NGVR hooks it.
	inline constexpr CallSite RenderUIEffects = EffectRangeAfterInterface;

	// The cascaded sun shadow pass' call that sets a cascade's depth target (OG 1144068). NGVR hooks it.
	inline constexpr CallSite CascadeDepthTarget{
		REL::VariantID(1144068, 2319309, 0x2931940),  // OG 1144068, VR: checked
		REL::VariantOffset(0xCA, 0xD2, 0xF4),
		REL::VariantID(704517, 2277189, 0x1DB9E40)  // BSGraphics::RenderTargetManager::SetCurrentDepthStencilTarget, VR: checked
	};

	// LockpickingMenu's update of the lock's angle: the call that sets the value of the sound's channel as the lock
	// turns (OG 1008851). NGVR hooks it.
	inline constexpr CallSite LockpickRotationVibration{
		REL::VariantID(1008851, 2249278, 0x131DB40, 4486497),  // OG 1008851, VR: checked
		REL::VariantOffset(0x17A, 0x17C, 0x2A3, 0x182),
		REL::VariantID(1205875, 2268320, 0x1BB2430)  // OG 1205875, VR: checked
	};

	// BSEffectShader::SetupGeometry's copy of a constant group's data: where it takes the count of the elements to
	// clear. Only 1.10.984 and 1.11.x have it in this form. NGVR replaces the code up to EffectConstantsSetupEnd.
	inline constexpr PatchSite EffectConstantsSetup{
		REL::VariantID(0, 2318786, 0),  // BSEffectShader::SetupGeometry, VR: broken (VR has none)
		REL::VariantOffset(0, 0x9D9, 0),
		REL::VariantBytes("", "8B D1 41 B8 04 00 00 00", "")
	};

	// The jump from the end of that copy to EffectConstantsSetupEnd. Only 1.10.984 and 1.11.x have it.
	inline constexpr PatchSite EffectConstantsSetupJump{
		REL::VariantID(0, 2318786, 0),  // BSEffectShader::SetupGeometry, VR: broken (VR has none)
		REL::VariantOffset(0, 0xAD3, 0),
		REL::VariantBytes("", "EB 07", "")
	};

	// Where BSEffectShader::SetupGeometry goes on after that copy. Only 1.10.984 and 1.11.x have it.
	inline constexpr PatchSite EffectConstantsSetupEnd{
		REL::VariantID(0, 2318786, 0),  // BSEffectShader::SetupGeometry, VR: broken (VR has none)
		REL::VariantOffset(0, 0xADC, 0),
		REL::VariantBytes("", "48 8B 85 C0 01 00 00", "")
	};

	// BSShadowDirectionalLight::UpdateCamerasI's call that updates a cascade's camera. NGVR hooks it.
	inline constexpr CallSite ShadowCascadeCameraUpdate{
		REL::VariantID(1242204, 2319339, 0x290DBD0),  // BSShadowDirectionalLight::UpdateCamerasI, VR: checked
		REL::VariantOffset(0x1E73, 0x1D8E, 0x19E1),
		REL::VariantID(121052, 2270101, 0x1C22FB0)  // NiAVObject::Update, VR: checked
	};

	// ExamineMenu::AdvanceMovie's call of the player's GetSitSleepState (slot 24, 25 on FO4VR), which closes the menu
	// when the player stands. NGVR answers for it.
	inline constexpr PatchSite ExamineMenuSitCheck{
		REL::VariantID(1395000, 2223001, 0),  // ExamineMenu::AdvanceMovie, VR: broken (VR has none)
		REL::VariantOffset(0xF1, 0xF1, 0, 0xFB),
		REL::VariantBytes("FF 90 20 01 00 00", "FF 90 20 01 00 00", "")
	};

	// WorkbenchMenuBase::ShutdownMenu's call of the player's GetSitSleepState (slot 24, 25 on FO4VR), which makes a
	// seated player stand up. NGVR answers for it.
	inline constexpr PatchSite WorkbenchShutdownSitCheck{
		REL::VariantID(913039, 2224932, 0xBFA4D0),  // WorkbenchMenuBase::ShutdownMenu, VR: checked
		REL::VariantOffset(0xCA, 0x94, 0x9D),
		REL::VariantBytes("FF 90 20 01 00 00", "FF 90 20 01 00 00", "FF 90 28 01 00 00")
	};

	// Main::Swap's call that sets the frame up for the first person's draw, before Main::DrawWorld_And_UI (OG 378257).
	// NGVR hooks it.
	inline constexpr CallSite SwapFrameStart{
		REL::VariantID(1075087, 2228913, 0xD831F0),  // Main::Swap, VR: checked
		REL::VariantOffset(0x1F7, 0x1DA, 0x61A),
		REL::VariantID(378257, 2228974, 0xD88F90)  // OG 378257, VR: checked
	};

	// Main::OnIdle's call that waits for the frame's jobs, right after Main::Swap: what runs here has the main thread
	// alone. RuntimeBaker and Faster Shadows hook it.
	inline constexpr CallSite OnIdleWaitForJobs{
		REL::VariantID(633524, 2228917, 0xD83DE0),  // Main::OnIdle, VR: tested
		REL::VariantOffset(0x6FB, 0xCEB, 0x6E1),
		REL::VariantID(790315, 2227538, 0xD04460)  // JobListManager's wait, OG 790315, VR: checked
	};

	// Main::Swap's call that finds the actors the camera sees. Faster Shadows hooks it.
	inline constexpr CallSite SwapHighActorCull{
		REL::VariantID(1075087, 2228913, 0xD831F0),  // Main::Swap, VR: tested
		REL::VariantOffset(0x1CC, 0x1AF, 0x201),
		REL::VariantID(1127689, 2232734, 0xEE91B0)  // HighActorCuller::Run, VR: checked
	};

	// The sun's shadow culling asks here whether the precomputed visibility is in use. Faster Shadows hooks it.
	inline constexpr CallSite SunShadowsPreCulledCheck{
		REL::VariantID(1390075, 2319338, 0x290D640),  // BSShadowDirectionalLight::AccumulateFromLists, VR: tested
		REL::VariantOffset(0xBD, 0xB9, 0xBD),
		REL::VariantID(917969, 2317322, 0x27E0D50)  // BSPreCulledObjects::QEnabled, VR: checked
	};

	// The sun's shadow culling with the precomputed visibility in use, for each cascade: tests what lies in it. Faster
	// Shadows hooks it.
	inline constexpr CallSite SunShadowsProcess{
		REL::VariantID(1390075, 2319338, 0x290D640),  // BSShadowDirectionalLight::AccumulateFromLists, VR: tested
		REL::VariantOffset(0x28D, 0x33E, 0x2B2),
		REL::VariantID(1147875, 2275918, 0x1D4C860)  // BSCullingGroup::Process, VR: checked
	};

	// And registers what SunShadowsProcess has found with the cascade's accumulator. Faster Shadows hooks it.
	inline constexpr CallSite SunShadowsAccumulate{
		REL::VariantID(1390075, 2319338, 0x290D640),  // BSShadowDirectionalLight::AccumulateFromLists, VR: tested
		REL::VariantOffset(0x2A3, 0x354, 0x2C8),
		REL::VariantID(626862, 2275919, 0x1D4CF30)  // BSCullingGroup::AccumulatePasses, VR: checked
	};

	// The same without the precomputed visibility. Faster Shadows hooks it.
	inline constexpr CallSite SunShadowsAccumulateNoPrevis{
		REL::VariantID(1390075, 2319338, 0x290D640),  // BSShadowDirectionalLight::AccumulateFromLists, VR: tested
		REL::VariantOffset(0x4A3, 0x5B1, 0x54D),
		REL::VariantID(626862, 2275919, 0x1D4CF30)  // BSCullingGroup::AccumulatePasses, VR: checked
	};

	// BSCullingGroup::AccumulatePasses' call that starts the threaded registration. MTAEndAccumulationSubmit is what
	// ends it. Faster Shadows hooks it.
	inline constexpr CallSite AccumulatePassesThreaded{
		REL::VariantID(626862, 2275919, 0x1D4CF30),  // BSCullingGroup::AccumulatePasses, VR: tested
		REL::VariantOffset(0x2C, 0x2A, 0x30),
		REL::VariantID(312795, 2318473, 0x28755C0)  // BSMTAManager::StartAccumulation, VR: checked
	};

	// PrepareSunShadow places the cascades' cameras before the frame's draw unless this says no. 1.10.984 and later have it
	// inlined in the function that sets the draw up. Faster Shadows hooks it.
	inline constexpr CallSite SunShadowsCameraCheck{
		REL::VariantID(432406, 2318298, 0x28440C0),  // DrawWorld::PrepareSunShadow or its caller, VR: checked
		REL::VariantOffset(0x4, 0x168, 0xC),
		REL::VariantID(891082, 2275902, 0x1D4B6C0)  // CullingJob::QBatchEnabled, VR: checked
	};

	// And gathers what casts a shadow into them unless this says no. Faster Shadows hooks it.
	inline constexpr CallSite SunShadowsBatchCheck{
		REL::VariantID(432406, 2318298, 0x28440C0),  // DrawWorld::PrepareSunShadow or its caller, VR: checked
		REL::VariantOffset(0x31, 0x195, 0x58),
		REL::VariantID(891082, 2275902, 0x1D4B6C0)  // CullingJob::QBatchEnabled, VR: checked
	};

	// The draw of the lights does both now where this says that PrepareSunShadow hasn't. Faster Shadows hooks it.
	inline constexpr CallSite DeferredLightsBatchCheck{
		REL::VariantID(1108521, 2318312, 0x2846D60),  // DrawWorld::DeferredLightsImpl, VR: tested
		REL::VariantOffset(0xE26, 0xD15, 0xB68),
		REL::VariantID(891082, 2275902, 0x1D4B6C0)  // CullingJob::QBatchEnabled, VR: checked
	};

	// The call that asks how much of the sun is seen. 1.10.163 has a function for one of the sun's three queries, the others ask in
	// the loop over them. Faster Shadows hooks it.
	inline constexpr CallSite SunGlareQueryResults{
		REL::VariantID(223119, 2317889, 0x281DCA0),  // the poll of the sun's queries, OG 223119, VR: tested
		REL::VariantOffset(0x3A, 0x86, 0x5D),
		REL::VariantID(1030798, 2276965, 0x1D948D0)  // BSGraphics::Renderer::GetOcclusionQueryResults, VR: checked
	};

	// DrawWorld::LightUpdate's call that adds and takes away the lights queued since the last frame. Faster Shadows
	// hooks it.
	inline constexpr CallSite LightUpdateQueuedLights{
		REL::VariantID(102390, 2318287, 0x2841A30),  // DrawWorld::LightUpdate, VR: tested
		REL::VariantOffset(0x1D, 0x1D, 0x1D),
		REL::VariantID(1421093, 2317469, 0x27EAE30)  // ShadowSceneNode::ProcessAllQueuedLights, VR: checked
	};

	// BSFadeNode::OnVisible's call that works out which lights reach the node. Faster Shadows hooks it.
	inline constexpr CallSite FadeNodeVisibleLighting{
		REL::VariantID(531348, 2316460, 0x27A8280),  // BSFadeNode::OnVisible, VR: tested
		REL::VariantOffset(0x2CF, 0x2C7, 0x31C),
		REL::VariantID(1311210, 2317475, 0x27EB740)  // ShadowSceneNode::UpdateQueuedObjectLightingStart, VR: checked
	};

	// Each job thread's first call, on that thread: a place to set a thread up. Faster Shadows hooks it.
	inline constexpr CallSite JobThreadEventFlag{
		REL::VariantID(1492866, 2268871, 0x1BD3860),  // a job thread's function, OG 1492866, VR: tested
		REL::VariantOffset(0x31, 0x31, 0x31),
		REL::VariantID(584048, 2268808, 0x1BC7F90)  // BSSystemFileStreamer::SetThreadEventFlag, VR: checked
	};

	// The serving thread's call that takes its render context, on that thread. Faster Shadows hooks it.
	inline constexpr CallSite ServingThreadSetContext{
		REL::VariantID(1166392, 2227631, 0xD07D70),  // JobListManager's serving thread's function, OG 1166392, VR: tested
		REL::VariantOffset(0x31, 0x31, 0x31),
		REL::VariantID(93981, 2276993, 0x1D993D0)  // BSGraphics::Renderer::SetContext, VR: checked
	};

	// The pass draw asks here how many triangles of a shape with levels of detail to draw. PassDrawLODStart is the next
	// call. Dynamic Texture LOD hooks it.
	inline constexpr CallSite PassDrawLODTriangles{
		REL::VariantID(1152191, 2318696, 0x28909C0),  // OG 1152191, VR: tested
		REL::VariantOffset(0x397, 0x3A7, 0x3BE),
		REL::VariantID(307173, 2319097, 0x28F9A30)  // BSMeshLODTriShape::GetNumPrimitivesAtLodMode, VR: checked
	};

	// And here from which index on. Dynamic Texture LOD hooks it.
	inline constexpr CallSite PassDrawLODStart{
		REL::VariantID(1152191, 2318696, 0x28909C0),  // OG 1152191, VR: tested
		REL::VariantOffset(0x3A6, 0x3B5, 0x3CC),
		REL::VariantID(759964, 2319094, 0x28F9920)  // BSMeshLODTriShape::GetStartIndex, VR: checked
	};

	// And draws it with both. Dynamic Texture LOD hooks it.
	inline constexpr CallSite PassDrawLODDraw{
		REL::VariantID(1152191, 2318696, 0x28909C0),  // OG 1152191, VR: tested
		REL::VariantOffset(0x3C7, 0x3D6, 0x3ED),
		REL::VariantID(763320, 2276846, 0x1D8E7C0)  // BSGraphics::Renderer::DrawTriShape, VR: checked
	};

	// The renderer's call, once a frame, that lets the resource thread's finished work in and released buffers go.
	// Dynamic Texture LOD hooks it.
	inline constexpr CallSite ResourceCreatorFrame{
		REL::VariantID(288964, 2276833, 0x1D8D860),  // BSGraphics::Renderer::Begin, VR: tested
		REL::VariantOffset(0x30, 0x32, 0x23),
		REL::VariantID(1130247, 2277435, 0x1DD3A90)  // BSD3DResourceCreator::FrameUpdate, VR: checked
	};

	// Interface3D keeps the world's ambient light here, before it draws a model. FO4VR's has no such step. Realistic
	// Reflections hooks it.
	inline constexpr CallSite Interface3DGetAmbient{
		REL::VariantID(917134, 2222570, 0),  // Interface3D's draw of a model, OG 917134, VR: broken (VR has none)
		REL::VariantOffset(0x24C, 0x281, 0),
		REL::VariantID(601946, 2316553, 0)  // BSShaderManager::GetDirectionalAmbientColors, VR: broken (VR has none)
	};

	// Interface3D sets one color from every side, that of a global, for the model. Realistic Reflections hooks it.
	inline constexpr CallSite Interface3DSetAmbient{
		REL::VariantID(917134, 2222570, 0),  // Interface3D's draw of a model, OG 917134, VR: broken (VR has none)
		REL::VariantOffset(0x2AC, 0x2C7, 0),
		REL::VariantID(1427080, 2316552, 0)  // BSShaderManager::SetDirectionalAmbientColors, VR: broken (VR has none)
	};

	// Interface3D puts the world's ambient light back, after the draw. Realistic Reflections hooks it.
	inline constexpr CallSite Interface3DRestoreAmbient{
		REL::VariantID(917134, 2222570, 0),  // Interface3D's draw of a model, OG 917134, VR: broken (VR has none)
		REL::VariantOffset(0x6DC, 0x724, 0),
		REL::VariantID(1427080, 2316552, 0)  // BSShaderManager::SetDirectionalAmbientColors, VR: broken (VR has none)
	};

	// BSDFPrePassShader::CreateCommandBuffer's call that gives the environment map of a pass its place among the
	// frame's. Realistic Reflections hooks it.
	inline constexpr CallSite PrePassTextures{
		REL::VariantID(1285447, 2318501, 0),  // BSDFPrePassShader::CreateCommandBuffer, VR: broken (VR has none)
		REL::VariantOffset(0xE20, 0xD1D, 0),
		REL::VariantID(1396762, 2318986, 0)  // BSDFCompositeShaderEnvmapAccumulator::AssignUsedTexture, VR: broken (VR has none)
	};

	// ViewCaster::UpdatePickRef's call for the 3D its cast sphere has met. FO4VR's wands have functions of their own.
	// b21's vehicles hooks it.
	inline constexpr CallSite PickRefShapeCastRef{
		REL::VariantID(795749, 2219554, 0),  // ViewCaster::UpdatePickRef, VR: broken (VR has none)
		REL::VariantOffset(0x672, 0xA9F, 0),
		REL::VariantID(766937, 2201082, 0)  // TESObjectREFR::FindReferenceFor3D, VR: broken (VR has none)
	};

	// The same for the 3D its ray has met. b21's vehicles hooks it.
	inline constexpr CallSite PickRefRayRef{
		REL::VariantID(795749, 2219554, 0),  // ViewCaster::UpdatePickRef, VR: broken (VR has none)
		REL::VariantOffset(0x1155, 0x1995, 0),
		REL::VariantID(766937, 2201082, 0)  // TESObjectREFR::FindReferenceFor3D, VR: broken (VR has none)
	};

	// UI::ScreenSpace_RenderMenus' call that sets the target the menus are drawn on. 1.10.984 and later have it inlined.
	// Realistic Reflections hooks it.
	inline constexpr CallSite MenusSetRenderTarget{
		REL::VariantID(230711, 0, 0x20CC750),  // UI::ScreenSpace_RenderMenus, VR: tested
		REL::VariantOffset(0x38, 0, 0x38),
		REL::VariantID(1121747, 0, 0x20CC660)  // UI::ScreenSpace_SetRenderTarget, VR: checked
	};

	// GameVM's constructor's call that makes the script VM. Faster-Papyrus takes the VM it gives.
	inline constexpr CallSite GameVMCreateVirtualMachine{
		REL::VariantID(35833, 2251292, 0x13F5970),  // GameVM::GameVM, VR: tested
		REL::VariantOffset(0x51A, 0x73B, 0x51A),
		REL::VariantID(424587, 2314605, 0x26CB700)  // BSScript::CreateVirtualMachine, VR: checked
	};

	// CodeTasklet::HandleArrayCreate's limit of a new array's size, 128 elements (cmp ebx, 0x80; the limit is at +2).
	// Faster-Papyrus raises it.
	inline constexpr PatchSite ArrayCreateSizeLimit{
		REL::VariantID(1337567, 2315689, 0x2742570),  // BSScript::Internal::CodeTasklet::HandleArrayCreate, VR: tested
		REL::VariantOffset(0x186, 0x1BE, 0x186),
		REL::VariantBytes("81 FB 80 00 00 00", "81 FB 80 00 00 00", "81 FB 80 00 00 00")
	};

	// LinkerProcessor::ConvertVariableType's branch on a script that failed to link, whose type becomes None: taken to keep the type
	// on 1.10.163 and VR, taken to drop it on 1.10.984 and 1.11.x. Faster-Papyrus keeps every type.
	inline constexpr PatchSite ConvertVariableTypeInvalidLink{
		REL::VariantID(1067614, 2316087, 0x2767AB0),  // BSScript::LinkerProcessor::ConvertVariableType, VR: tested
		REL::VariantOffset(0x62A, 0x3FE, 0x62A),
		REL::VariantBytes("75 18", "74 19", "75 18")
	};

	// GameVM::HandleOverflows' test of whether a warning lasted long enough to write every stack to the script log. Faster-Papyrus
	// never lets it.
	inline constexpr PatchSite HandleOverflowsDump{
		REL::VariantID(857394, 2251364, 0x13FC2D0),  // GameVM::HandleOverflows, VR: tested
		REL::VariantOffset(0x1E0, 0x1B9, 0x1E0),
		REL::VariantBytes("80 7C 24 70 00 0F 84 B7 00 00 00", "44 38 65 38 0F 84 CC 01 00 00", "80 7C 24 70 00 0F 84 B7 00 00 00")
	};

	// GameScript::Logger::PostErrorImpl's test for an error (severity 2 or more), which it formats a second time and throws away.
	// Faster-Papyrus skips that.
	inline constexpr PatchSite ScriptLogErrorSeverity{
		REL::VariantID(511441, 2250474, 0x13A09B0),  // GameScript::Logger::PostErrorImpl, VR: tested
		REL::VariantOffset(0x5D, 0x5D, 0x5D),
		REL::VariantBytes("83 FF 02 7C 22", "83 FF 02 7C 22", "83 FF 02 7C 22")
	};

	// CodeTasklet::Process where it gives the tasklet back to the VM: PushTask, inlined. 1.10.163 and VR call it.
	inline constexpr PatchSite TaskletProcessPushTask{
		REL::VariantID(0, 2315660, 0),  // BSScript::Internal::CodeTasklet::Process, VR: broken (VR has none)
		REL::VariantOffset(0, 0xA9B, 0),
		REL::VariantBytes("", "48 8D 9E 40 02 00 00", "")
	};

	// CreateHandle<Hazard> with no free reference handle left, as HandleTableFull.
	inline constexpr PatchSite HandleTableFullHazard{
		REL::VariantID(472884, 2226228, 0xCA5C60),  // BSPointerHandleManagerInterface<Hazard>::CreateHandle, VR: tested
		REL::VariantOffset(0xA5, 0xC6, 0xA5),
		REL::VariantBytes("C7 07 00 00 00 00", "C7 03 00 00 00 00", "C7 07 00 00 00 00")
	};

	// CreateHandle<Projectile> with no free reference handle left, as HandleTableFull.
	inline constexpr PatchSite HandleTableFullProjectile{
		REL::VariantID(505174, 2228633, 0xD6C190),  // BSPointerHandleManagerInterface<Projectile>::CreateHandle, VR: tested
		REL::VariantOffset(0xA5, 0xC6, 0xA5),
		REL::VariantBytes("C7 07 00 00 00 00", "C7 03 00 00 00 00", "C7 07 00 00 00 00")
	};

	// CreateHandle<Explosion> with no free reference handle left, as HandleTableFull.
	inline constexpr PatchSite HandleTableFullExplosion{
		REL::VariantID(1478967, 2236714, 0x103A370),  // BSPointerHandleManagerInterface<Explosion>::CreateHandle, VR: tested
		REL::VariantOffset(0xA5, 0xC6, 0xA5),
		REL::VariantBytes("C7 07 00 00 00 00", "C7 03 00 00 00 00", "C7 07 00 00 00 00")
	};

	// Main::StartUp's call that builds the free list of reference handles. 1.10.984 and 1.11.x have it inlined.
	inline constexpr CallSite StartUpInitHandles{
		REL::VariantID(665510, 0, 0xD80B20),  // Main::StartUp, VR: tested
		REL::VariantOffset(0x446, 0, 0x47A),
		REL::VariantID(354567, 0, 0xD9AFF0)  // HandleManager::InitSDM, VR: checked
	};

	// TESFile::DecompressCurrentForm's call of zlib's inflateInit. FastDecompress puts its own decompression here.
	inline constexpr CallSite DecompressFormInflateInit{
		REL::VariantID(116758, 2192561, 0x139100),  // TESFile::DecompressCurrentForm, VR: tested
		REL::VariantOffset(0x17D, 0x1B2, 0x17D),
		REL::VariantID(598687, 2168030, 0x1BD8180)  // zlib::inflateInit_, VR: checked
	};

	// TESFile::DecompressCurrentForm's call of zlib's inflate.
	inline constexpr CallSite DecompressFormInflate{
		REL::VariantID(116758, 2192561, 0x139100),  // TESFile::DecompressCurrentForm, VR: tested
		REL::VariantOffset(0x1AF, 0x1E4, 0x1AF),
		REL::VariantID(224011, 2168026, 0x1BD66A0)  // zlib::inflate, VR: checked
	};

	// PluginsFile::WriteOut's call of SetFileAttributesA that takes the read-only mark off Plugins.txt before the file is deleted.
	inline constexpr PatchSite PluginsFileSetAttributes{
		REL::VariantID(420121, 2189106, 0x46F80),  // PluginsFile::WriteOut, VR: tested
		REL::VariantOffset(0x92, 0x92, 0x92),
		REL::VariantBytes("FF 15 50 11 BD 02", "FF 15 88 59 05 02", "FF 15 78 50 C0 02", "FF 15 B0 30 1F 02")
	};

	// TESLeveledList::AddScriptAddedLeveledObject's call that puts the entry in the list.
	inline constexpr CallSite ScriptAddedLeveledObject{
		REL::VariantID(860553, 2193269, 0x164020),  // TESLeveledList::AddScriptAddedLeveledObject, VR: tested
		REL::VariantOffset(0x6C, 0x6D, 0x6C),
		REL::VariantID(1163308, 2193258, 0x162760)  // TESLeveledList::AddLeveledObject, VR: checked
	};

	// TESObjectCELL::GetLocation's call for the cell's own location, before it asks the world space.
	inline constexpr CallSite CellLocationFromExtra{
		REL::VariantID(868663, 2200179, 0x395C60),  // TESObjectCELL::GetLocation, VR: tested
		REL::VariantOffset(0x3E, 0x3E, 0x3E),
		REL::VariantID(270059, 2190358, 0x90F70)  // ExtraDataList::GetLocation, VR: checked
	};

	// The player's level-up: the call that updates an actor whose level goes by the player's. 1.10.163 and VR make it in
	// ProcessLists::ForAllActors, 1.10.984 and 1.11.x in PlayerCharacter::FinishLevelUp itself. SPID hooks this
	// call.
	inline constexpr CallSite PlayerLevelUpActorUpdate{
		REL::VariantID(1091255, 2232967, 0xF423A0),  // PlayerCharacter::FinishLevelUp or its loop, VR: tested
		REL::VariantOffset(0x86, 0xA6, 0x86),
		REL::VariantID(986062, 2230995, 0xE48740)  // Actor::HandleUpdatePlayerLevel, VR: checked
	};

	// TESObjectREFR::AddInventoryItem where it cuts the count of a new stack to 16 bits (movzx r8d, word [rsp + ...]). Addictol
	// reads the whole number.
	inline constexpr PatchSite AddInventoryItemCount{
		REL::VariantID(78185, 2200949, 0x3E3DD0),  // TESObjectREFR::AddInventoryItem, VR: tested
		REL::VariantOffset(0x43E, 0x531, 0x43E),
		REL::VariantBytes("44 0F B7 44 24 74", "44 0F B7 44 24 70", "44 0F B7 44 24 74")
	};

	// TESObjectREFR::SetParentCell's test for a reference visible from far, whose old cell's count goes down.
	inline constexpr PatchSite SetParentCellDistantRelease{
		REL::VariantID(921453, 2201169, 0x3F7620),  // TESObjectREFR::SetParentCell, VR: tested
		REL::VariantOffset(0x6B, 0x6B, 0x6B),
		REL::VariantBytes("F7 43 10 00 80 00 00 75 16", "F7 43 10 00 80 00 00 75 16", "F7 43 10 00 80 00 00 75 16")
	};

	// TESObjectREFR::SetParentCell's test for a reference visible from far, whose new cell's count goes up.
	inline constexpr PatchSite SetParentCellDistantAdd{
		REL::VariantID(921453, 2201169, 0x3F7620),  // TESObjectREFR::SetParentCell, VR: tested
		REL::VariantOffset(0xCC, 0xCC, 0xCC),
		REL::VariantBytes("F7 43 10 00 80 00 00 75 16", "F7 43 10 00 80 00 00 75 16", "F7 43 10 00 80 00 00 75 16")
	};

	// PairedStopHandler's call that ends the paired animations the actor has a part in.
	inline constexpr CallSite PairedStopRemoveScenes{
		REL::VariantID(1194942, 2235324, 0xFF1870),  // PairedStopHandler::executeHandler, VR: tested
		REL::VariantOffset(0x92, 0x92, 0x92),
		REL::VariantID(435062, 2214441, 0x8023F0)  // BGSSynchronizedAnimationManager::RemoveScenesContainingReference, VR: checked
	};

	// hkbBehaviorGraph::processEventlessGlobalTransitions where it reads a transition's index as a signed number (movsx r9d, word
	// [...]; the byte that says so is at +2). Addictol reads it as unsigned.
	inline constexpr PatchSite EventlessTransitionIndex{
		REL::VariantID(919820, 2260478, 0x17C0F80),  // hkbBehaviorGraph::processEventlessGlobalTransitions, VR: tested
		REL::VariantOffset(0x89, 0x8C, 0x89),
		REL::VariantBytes("44 0F BF 0C 07", "44 0F BF 0C 07", "44 0F BF 0C 07")
	};

	// TESNPC::Load's test for a face preset before it reads a tint's color and strength (TEND). Any other NPC of the game's own
	// plugins goes without it while bUseFaceGenPreprocessedHeads:General is on.
	inline constexpr PatchSite NPCLoadTintValue{
		REL::VariantID(588473, 2207355, 0x599DF0),  // TESNPC::Load, VR: tested
		REL::VariantOffset(0x63D, 0x654, 0x63D),
		REL::VariantBytes("41 8B 47 70 C1 E8 02 A8 01 75 2A", "41 8B 47 70 C1 E8 02 A8 01 75 2A", "41 8B 47 70 C1 E8 02 A8 01 75 2A")
	};

	// TESNPC::Load's test for a face preset before it reads which tint the next values are for (TETI), as NPCLoadTintValue.
	inline constexpr PatchSite NPCLoadTintIndex{
		REL::VariantID(588473, 2207355, 0x599DF0),  // TESNPC::Load, VR: tested
		REL::VariantOffset(0x850, 0x89B, 0x850),
		REL::VariantBytes("41 8B 47 70 C1 E8 02 A8 01 75 2A", "41 8B 47 70 C1 E8 02 A8 01 75 2A", "41 8B 47 70 C1 E8 02 A8 01 75 2A")
	};

	// TESNPC::FreeTintingData's test for a face preset, whose tints it keeps. Addictol makes it keep every NPC's.
	inline constexpr PatchSite NPCFreeTintingData{
		REL::VariantID(1264833, 2207492, 0x5A85F0),  // TESNPC::FreeTintingData, VR: tested
		REL::VariantOffset(0xF9, 0xF3, 0xF9),
		REL::VariantBytes("8B 4F 70 C1 E9 02 F6 C1 01 0F 85 92 00 00 00", "8B 4E 70 C1 E9 02 F6 C1 01 75 77", "8B 4F 70 C1 E9 02 F6 C1 01 0F 85 92 00 00 00")
	};

	// BSFaceGenManager::QueueHeadParts' walk to the NPC whose face is shown (TESNPC::faceNPC), before it names the prepared face
	// textures.
	inline constexpr PatchSite QueueHeadPartsFaceNPC{
		REL::VariantID(1211128, 2209307, 0x667780),  // BSFaceGenManager::QueueHeadParts, VR: tested
		REL::VariantOffset(0x350, 0x483, 0x350),
		REL::VariantBytes("49 8B 85 70 02 00 00 48 85 C0 74 13", "49 8B 85 70 02 00 00 48 85 C0 74 10", "49 8B 85 70 02 00 00 48 85 C0 74 13")
	};

	// BSScaleformManager::LoadMovie's call that sets the movie's background alpha (slot 21). 1.10.984 and 1.11.x take the function's
	// address here and call it 2E later.
	inline constexpr PatchSite LoadMovieBackgroundAlpha{
		REL::VariantID(1526234, 2287422, 0x219A9A0),  // BSScaleformManager::LoadMovie, VR: tested
		REL::VariantOffset(0x216, 0x279, 0x216),
		REL::VariantBytes("FF 90 08 01 00 00", "48 8B 91 08 01 00 00", "FF 90 08 01 00 00")
	};

	// LoadingMenu::ProcessMessage's last test before it takes the message's cell as the one that is loaded. Addictol turns it into
	// a jump.
	inline constexpr PatchSite LoadingMenuPickGate{
		REL::VariantID(991513, 2249217, 0x1313DB0),  // LoadingMenu::ProcessMessage, VR: tested
		REL::VariantOffset(0x116, 0x116, 0x106),
		REL::VariantBytes("75 1E", "75 1E", "75 1E")
	};

	// LoadingMenu::PopulateLoadScreens' test for a load without a load screen (LoadingMenu +270). Addictol makes it always so.
	inline constexpr PatchSite LoadScreenPick{
		REL::VariantID(316170, 2249232, 0x1315C00),  // LoadingMenu::PopulateLoadScreens, VR: tested
		REL::VariantOffset(0x1B, 0x15, 0x1B),
		REL::VariantBytes("0F 85 33 02 00 00", "0F 85 FB 01 00 00", "0F 85 33 02 00 00")
	};

	// LoadingMenu::Render's call that draws the interface's 3D after anti-aliasing, over the load screen.
	inline constexpr CallSite LoadingMenuRenderUI{
		REL::VariantID(135719, 2249225, 0x1314B70),  // LoadingMenu::Render, VR: tested
		REL::VariantOffset(0x414, 0x3CC, 0x4CF),
		REL::VariantID(386550, 2222551, 0xB01550)  // Interface3D::Renderer::RenderPostAA, VR: checked
	};

	// WorkshopMenu::ProcessMessage where it notes that the first of its interpolators still runs, after it asked for its value.
	// Addictol hooks it.
	inline constexpr PatchSite WorkshopMenuInterpolating{
		REL::VariantID(1280212, 2224975, 0xBFE4B0),  // WorkshopMenu::ProcessMessage, VR: tested
		REL::VariantOffset(0x3A5, 0x39F, 0x49B, 0x3A0),
		REL::VariantBytes("41 B4 01 41 8B DE", "B3 01 44 38 B6 34 03 00 00", "41 B4 01 41 8B DE")
	};

	// The HUD message queue's arena where a page ran empty: it reads the next page's address from the page. Only 1.10.984 and
	// 1.11.x have it as a function of its own.
	inline constexpr PatchSite HUDMessageArenaNextPage{
		REL::VariantID(0, 2220806, 0),  // BSTObjectArena<HUDNotification>'s end of a page, VR: broken (VR has none)
		REL::VariantOffset(0, 0x10, 0),
		REL::VariantBytes("", "48 8B B9 C0 00 00 00", "")
	};

	// HUDMessagesModel::UpdateHUDModel where it reads the first message's place in the queue. Only 1.10.984 and 1.11.x have it in
	// this form.
	inline constexpr PatchSite HUDMessagesQueueRead{
		REL::VariantID(0, 2220746, 0),  // HUDMessagesModel::UpdateHUDModel, VR: broken (VR has none)
		REL::VariantOffset(0, 0x3F0, 0),
		REL::VariantBytes("", "4C 8B B7 28 01 00 00", "")
	};

	// Moon::Init's mode of the moon's billboard node, 4 (NiBillboardNode's kAlwaysFaceCenter; the byte at +7). Addictol writes 3
	// (kRigidFaceCamera) there.
	inline constexpr PatchSite MoonBillboardMode{
		REL::VariantID(114988, 2208804, 0x6328C0),  // Moon::Init, VR: tested
		REL::VariantOffset(0x1DB, 0x1F0, 0x1DB),
		REL::VariantBytes("66 83 88 40 01 00 00 04", "66 83 88 40 01 00 00 04", "66 83 88 80 01 00 00 04")
	};

	// The game window's creation: its call of RegisterClassA. Addictol gives the class the exe's icon.
	inline constexpr PatchSite RegisterWindowClass{
		REL::VariantID(193854, 2276814, 0x1D9C4C0),  // BSGraphics::Renderer::Init, on 1.10.163 and VR a function of its own, VR: tested
		REL::VariantOffset(0x92, 0x194, 0xA3),
		REL::VariantBytes("FF 15 68 02 F0 00", "FF 15 7E 39 B5 00", "FF 15 0F 0C EB 00", "FF 15 1E A9 C2 00")
	};

	// The call of CoCreateInstance that makes XAudio2: in XAudio2Create on 1.10.163 and VR, in BSXAudio2Graph's constructor on
	// 1.10.984 and 1.11.x.
	inline constexpr PatchSite XAudio2CreateInstance{
		REL::VariantID(303985, 2267547, 0x1B77810),  // XAudio2Create or BSXAudio2Graph::BSXAudio2Graph, VR: tested
		REL::VariantOffset(0x43, 0x108, 0x43),
		REL::VariantBytes("FF 15 2F 37 12 01", "FF 15 52 1E D2 00", "FF 15 DF 5B 0D 01", "FF 15 8A 9B DF 00")
	};

	// BSResource::Archive2::Index::AddDataFromReader where it writes the archive's number into a file's entry: 8 bits, 16 on
	// 1.11.240.
	inline constexpr PatchSite ArchiveIndexFileArchive{
		REL::VariantID(960903, 2269367, 0x1BF5D00),  // BSResource::Archive2::Index::AddDataFromReader, VR: tested
		REL::VariantOffset(0x207, 0xF5, 0x207, 0x14F),
		REL::VariantBytes("40 88 7C 24 4C", "44 88 64 24 3C", "40 88 7C 24 4C", "66 44 89 64 24 4C")
	};

	// SDirectory2::Retrieve (for a stream) where it compares a file's archive number with the count of archives: 8 bits, 16 on
	// 1.11.240, whose lists are longer.
	inline constexpr PatchSite ArchiveRetrieveStreamCheck{
		REL::VariantID(1298455, 2269311, 0x1BF0F10),  // BSResource::SDirectory2::Retrieve, VR: tested
		REL::VariantOffset(0xB5, 0xB5, 0xB5),
		REL::VariantBytes("0F B6 85 54 01 00 00 3B 81 30 1C 00 00", "0F B6 85 54 01 00 00 3B 81 30 1C 00 00", "0F B6 85 54 01 00 00 3B 81 30 1C 00 00", "0F B7 85 54 01 00 00 3B 81 30 70 00 00")
	};

	// SDirectory2::Retrieve (for a stream) where it takes the archive's stream from the list.
	inline constexpr PatchSite ArchiveRetrieveStreamGet{
		REL::VariantID(1298455, 2269311, 0x1BF0F10),  // BSResource::SDirectory2::Retrieve, VR: tested
		REL::VariantOffset(0xD6, 0xC8, 0xD6),
		REL::VariantBytes("48 8B 54 C1 30", "48 8B 54 C1 30", "48 8B 54 C1 30")
	};

	// SDirectory2::Retrieve (for a stream) where it reads a file's archive number again, for the stream it gives.
	inline constexpr PatchSite ArchiveRetrieveStreamName{
		REL::VariantID(1298455, 2269311, 0x1BF0F10),  // BSResource::SDirectory2::Retrieve, VR: tested
		REL::VariantOffset(0x13F, 0x12F, 0x13F),
		REL::VariantBytes("0F B6 85 54 01 00 00", "0F B6 85 54 01 00 00", "0F B6 85 54 01 00 00", "0F B7 85 54 01 00 00")
	};

	// SDirectory2::Retrieve (for an asynchronous stream) where it compares a file's archive number with the count of archives.
	inline constexpr PatchSite ArchiveRetrieveAsyncCheck{
		REL::VariantID(788223, 2269323, 0x1BF1C10),  // BSResource::SDirectory2::Retrieve, VR: tested
		REL::VariantOffset(0x8C, 0x8C, 0x8C),
		REL::VariantBytes("0F B6 86 54 01 00 00 3B 81 30 1C 00 00", "0F B6 86 54 01 00 00 3B 81 30 1C 00 00", "0F B6 86 54 01 00 00 3B 81 30 1C 00 00", "0F B7 87 54 01 00 00 3B 81 30 70 00 00")
	};

	// SDirectory2::Retrieve (for an asynchronous stream) where it takes the archive's stream from the list.
	inline constexpr PatchSite ArchiveRetrieveAsyncGet{
		REL::VariantID(788223, 2269323, 0x1BF1C10),  // BSResource::SDirectory2::Retrieve, VR: tested
		REL::VariantOffset(0xB5, 0xAD, 0xB5),
		REL::VariantBytes("48 8B 94 C1 30 08 00 00", "48 8B 94 C1 30 08 00 00", "48 8B 94 C1 30 08 00 00", "48 8B 94 C1 30 20 00 00")
	};

	// SDirectory2::ReplicateDirTo where it writes the directory's hash into a copied file's entry.
	inline constexpr PatchSite ArchiveReplicateDir{
		REL::VariantID(338420, 2269319, 0x1BF15B0),  // BSResource::SDirectory2::ReplicateDirTo, VR: tested
		REL::VariantOffset(0x2FD, 0x296, 0x2FD),
		REL::VariantBytes("89 5F 08", "89 5F 08", "89 5F 08")
	};

	// BSTextureStreamer::Manager::StartStreamingChunks where it compares a texture's archive number with the count of archives.
	inline constexpr PatchSite ArchiveTextureChunks{
		REL::VariantID(844246, 2275576, 0x1D3A250),  // BSTextureStreamer::Manager::StartStreamingChunks, VR: tested
		REL::VariantOffset(0x3D, 0x3D, 0x3D),
		REL::VariantBytes("41 0F B6 56 0C", "45 0F B6 46 0C", "41 0F B6 56 0C", "45 0F B7 46 0C")
	};

	// BSGraphics::Renderer::CreateStreamingTexture where it writes into the texture's stream data, after the archive number, whose
	// width moves the place.
	inline constexpr PatchSite ArchiveTextureStreamData{
		REL::VariantID(917602, 2276914, 0x1D91520),  // BSGraphics::Renderer::CreateStreamingTexture, VR: tested
		REL::VariantOffset(0x8B, 0x8B, 0x8B),
		REL::VariantBytes("48 8B 4C 24 30 0F B6 51 3C 66 89 50 06", "48 8B 4C 24 30 0F B6 51 3C 66 89 50 06", "48 8B 4C 24 30 0F B6 51 3C 66 89 50 06", "48 8B 4C 24 30 0F B6 51 3C 66 89 50 08")
	};

	// BSGraphics::CreateStreamingDDSTexture where it writes the texture's archive number into the description of what is read.
	inline constexpr PatchSite ArchiveTextureReadDesc{
		REL::VariantID(823682, 2277293, 0x1DC1790),  // BSGraphics::CreateStreamingDDSTexture, VR: checked
		REL::VariantOffset(0xA5, 0x95, 0xA5),
		REL::VariantBytes("66 41 89 46 12", "66 41 89 46 12", "66 41 89 46 12")
	};

	// BSTextureStreamer::Manager::LoadChunks where it reads a texture's archive number for the read it starts.
	inline constexpr PatchSite ArchiveTextureLoad{
		REL::VariantID(979945, 2275550, 0x1D37A70),  // BSTextureStreamer::Manager::LoadChunks, VR: checked
		REL::VariantOffset(0x27, 0x32, 0x27),
		REL::VariantBytes("0F B6 5A 0C", "0F B6 5A 0C", "0F B6 5A 0C", "0F B7 5A 0C")
	};

	// BSScaleformExternalTexture::SetTexture's jump to BSScaleformImageLoader::MountImage at its end (E9, not a call).
	inline constexpr PatchSite ExternalTextureMountImage{
		REL::VariantID(119731, 2287494, 0x219E730),  // BSScaleformExternalTexture::SetTexture, VR: tested
		REL::VariantOffset(0xBC, 0x6B, 0xBC),
		REL::VariantBytes("E9 BF 15 1D 00", "E9 C0 D9 17 00", "E9 EF 13 1D 00", "E9 F0 DA 17 00")
	};

	// Main loop, Main::OnIdle and the update it runs, VR only.

	// Once a frame on the main thread, a call to a small lock helper, right before OnIdleDemoteQueuedActors;
	// FO4-CommonFramework's frame tick on VR.
	inline constexpr CallSite MainUpdateFrameTick{
		REL::VariantID(0, 0, 0xD83DE0),  // Main::OnIdle, VR: tested
		REL::VariantOffset(0, 0, 0x27E),
		REL::VariantID(0, 0, 0xD3C820)  // 0xD3C820, VR: tested
	};
	// Main::OnIdle's call of the VR locomotion step; FRIK's smooth movement.
	inline constexpr CallSite OnIdleVRMovement{
		REL::VariantID(0, 0, 0xD83DE0),  // Main::OnIdle, VR: tested
		REL::VariantOffset(0, 0, 0xE4),
		REL::VariantID(0, 0, 0x1BA7BA0)  // the VR locomotion step, VR: tested
	};
	inline constexpr CallSite MainUpdateSwap{
		REL::VariantID(0, 0, 0xD83DE0),  // Main::OnIdle, VR: tested
		REL::VariantOffset(0, 0, 0x6DC),
		REL::VariantID(0, 0, 0xD831F0)  // Main::Swap, VR: tested
	};
	inline constexpr CallSite MainUpdateMultiBoundCulling{
		REL::VariantID(0, 0, 0xD83DE0),  // Main::OnIdle, VR: tested
		REL::VariantOffset(0, 0, 0x67D),
		REL::VariantID(0, 0, 0xD84930)  // Main::OnIdle_MultiBoundCulling, VR: tested
	};
	inline constexpr CallSite MainUpdateBoneTreeUpdate{
		REL::VariantID(0, 0, 0xD84D30),  // the update Main::OnIdle runs, VR: tested
		REL::VariantOffset(0, 0, 0x1B4),
		REL::VariantID(0, 0, 0xF10ED0)  // PlayerCharacter::Update3rdPSceneGraph, VR: tested
	};
	inline constexpr CallSite MainUpdateEnd{
		REL::VariantID(0, 0, 0xD84D30),  // the update Main::OnIdle runs, VR: tested
		REL::VariantOffset(0, 0, 0x1FC),
		REL::VariantID(0, 0, 0xDA09A0)  // BSTEventSource<PlayerUpdateEvent>::Notify, VR: tested
	};
	inline constexpr CallSite DrawWorldAndUIDraw{
		REL::VariantID(0, 0, 0xD87A80),  // Main::DrawWorld_And_UI, VR: tested
		REL::VariantOffset(0, 0, 0x4E),
		REL::VariantID(0, 0, 0x2841530)  // 0x2841530, VR: tested
	};

	// The player, VR only.

	// The player update's NiAVObject::Update of the player's 3D.
	inline constexpr CallSite PlayerUpdate3D{
		REL::VariantID(0, 0, 0xF0FC60),  // the player update, VR: tested
		REL::VariantOffset(0, 0, 0x30A),
		REL::VariantID(0, 0, 0x1C22FB0)  // NiAVObject::Update, VR: tested
	};
	// The player update's call of TESObjectREFR::SetupAnimationUpdateDataForReference, with the frame's delta time.
	inline constexpr CallSite PlayerAnimationUpdateData{
		REL::VariantID(0, 0, 0xF0FA50),  // PlayerCharacter::UpdateAnimation, VR: tested
		REL::VariantOffset(0, 0, 0x18F),
		REL::VariantID(0, 0, 0x4189C0)  // TESObjectREFR::SetupAnimationUpdateDataForReference, VR: tested
	};
	// PlayerCharacter::Update1stPersonArm, called twice a frame.
	inline constexpr CallSite Update1stPersonArm1{
		REL::VariantID(0, 0, 0xEF5BE0),  // 0xEF5BE0, VR: tested
		REL::VariantOffset(0, 0, 0x528),
		REL::VariantID(0, 0, 0xEF6280)  // PlayerCharacter::Update1stPersonArm, VR: tested
	};
	inline constexpr CallSite Update1stPersonArm2{
		REL::VariantID(0, 0, 0xEF5BE0),  // 0xEF5BE0, VR: tested
		REL::VariantOffset(0, 0, 0x56B),
		REL::VariantID(0, 0, 0xEF6280)  // PlayerCharacter::Update1stPersonArm, VR: tested
	};
	// Actor::ReEquipAll when leaving power armor.
	inline constexpr CallSite PowerArmorExitReEquipAll{
		REL::VariantID(0, 0, 0xF01020),  // 0xF01020, VR: tested
		REL::VariantOffset(0, 0, 0x508),
		REL::VariantID(0, 0, 0xDDF050)  // Actor::ReEquipAll, VR: tested
	};
	// ExtraDataList::SetMultiBoundRef when entering power armor.
	inline constexpr CallSite PowerArmorEnterSetMultiBoundRef{
		REL::VariantID(0, 0, 0xF00680),  // 0xF00680, VR: tested
		REL::VariantOffset(0, 0, 0x746),
		REL::VariantID(0, 0, 0x91320)  // ExtraDataList::SetMultiBoundRef, VR: tested
	};
	inline constexpr CallSite GunReloadGetCurrentWeapon{
		REL::VariantID(0, 0, 0xF30260),  // 0xF30260, VR: checked
		REL::VariantOffset(0, 0, 0x1C),
		REL::VariantID(0, 0, 0xE50DA0)  // Actor::GetCurrentWeapon, VR: checked
	};
	// BSFlattenedBoneTree's NiNode::UpdateDownwardPass, right before it refreshes its own world transforms.
	inline constexpr CallSite BoneTreeUpdateDownwardPass{
		REL::VariantID(0, 0, 0x1C21130),  // 0x1C21130, VR: checked
		REL::VariantOffset(0, 0, 0x26),
		REL::VariantID(0, 0, 0x1C18620)  // NiNode::UpdateDownwardPass, VR: checked
	};
	// PipboyManager::InitPipboy's PlayerCharacter::IsPipboyLightOn as the Pip-Boy opens: it saves the result as
	// wasPipboyLightActive and hides the light when set, and the close shows it again. In power armor it stores
	// false without the call, which is why the light stays on there; an `xor eax, eax` in its place does that
	// everywhere.
	inline constexpr CallSite InitPipboyIsPipboyLightOn{
		REL::VariantID(0, 0, 0xC34780),  // PipboyManager::InitPipboy, VR: tested
		REL::VariantOffset(0, 0, 0x331),
		REL::VariantID(0, 0, 0xF27790)  // PlayerCharacter::IsPipboyLightOn, VR: tested
	};

	// The calls of BGSAudio::PlaySoundDescriptor that play an item's equip and unequip sounds; the last is in the player's
	// fast equip sound handler. ROCK redirects them. No engine code reaches EquipSound1's and UnequipSound1's lambdas
	// (.pdata only).
	inline constexpr CallSite EquipSound1{
		REL::VariantID(0, 0, 0xFF4870),  // 0xFF4870, VR: checked
		REL::VariantOffset(0, 0, 0x61),
		REL::VariantID(0, 0, 0x81FBF0)  // BGSAudio::PlaySoundDescriptor, VR: checked
	};
	inline constexpr CallSite EquipSound2{
		REL::VariantID(0, 0, 0xFF5FA0),  // 0xFF5FA0, VR: checked
		REL::VariantOffset(0, 0, 0xA6),
		REL::VariantID(0, 0, 0x81FBF0)  // BGSAudio::PlaySoundDescriptor, VR: checked
	};
	inline constexpr CallSite UnequipSound1{
		REL::VariantID(0, 0, 0xFF4900),  // 0xFF4900, VR: checked
		REL::VariantOffset(0, 0, 0x61),
		REL::VariantID(0, 0, 0x81FBF0)  // BGSAudio::PlaySoundDescriptor, VR: checked
	};
	inline constexpr CallSite UnequipSound2{
		REL::VariantID(0, 0, 0xFF5E40),  // 0xFF5E40, VR: checked
		REL::VariantOffset(0, 0, 0xA6),
		REL::VariantID(0, 0, 0x81FBF0)  // BGSAudio::PlaySoundDescriptor, VR: checked
	};
	inline constexpr CallSite FastEquipSound{
		REL::VariantID(0, 0, 0xFF4510),  // 0xFF4510, VR: checked
		REL::VariantOffset(0, 0, 0x62),
		REL::VariantID(0, 0, 0x81FBF0)  // BGSAudio::PlaySoundDescriptor, VR: checked
	};
	// The call of Actor::GetItemSound for the player's pickup and putdown sound: null plays nothing.
	inline constexpr CallSite PlayerItemSound{
		REL::VariantID(0, 0, 0xF20720),  // 0xF20720, VR: checked
		REL::VariantOffset(0, 0, 0x1A),
		REL::VariantID(0, 0, 0xDC13D0)  // Actor::GetItemSound, VR: checked
	};

	// Equipping, VR only; ROCK redirects these for a weapon in each hand.

	// ActorEquipManager::ToggleEquipItem's BGSEquipType::GetEquipSlotForForm, and its test whether the equip waits for the
	// animation.
	inline constexpr CallSite ToggleEquipItemGetSlot{
		REL::VariantID(0, 0, 0xE70920),  // ActorEquipManager::ToggleEquipItem, VR: checked
		REL::VariantOffset(0, 0, 0x117),
		REL::VariantID(0, 0, 0x146260)  // BGSEquipType::GetEquipSlotForForm, VR: checked
	};
	inline constexpr CallSite ToggleEquipItemQueues{
		REL::VariantID(0, 0, 0xE70920),  // ActorEquipManager::ToggleEquipItem, VR: checked
		REL::VariantOffset(0, 0, 0x159),
		REL::VariantID(0, 0, 0xDF5050)  // Actor::ShouldQueueEquipObject, VR: checked
	};
	// ActorEquipManager::RestoreLastOneHandItem, at the end of each Equip and Unequip.
	inline constexpr CallSite EquipSpellRestoreOneHand{
		REL::VariantID(0, 0, 0xE72780),  // ActorEquipManager::Equip of a spell, VR: checked
		REL::VariantOffset(0, 0, 0x569),
		REL::VariantID(0, 0, 0xE714A0)  // ActorEquipManager::RestoreLastOneHandItem, VR: checked
	};
	inline constexpr CallSite EquipItemRestoreOneHand{
		REL::VariantID(0, 0, 0xE72DA0),  // ActorEquipManager::Equip of an item, VR: checked
		REL::VariantOffset(0, 0, 0x50A),
		REL::VariantID(0, 0, 0xE714A0)  // ActorEquipManager::RestoreLastOneHandItem, VR: checked
	};
	inline constexpr CallSite UnequipSpellRestoreOneHand{
		REL::VariantID(0, 0, 0xE742B0),  // ActorEquipManager::Unequip of a spell, VR: checked
		REL::VariantOffset(0, 0, 0x28D),
		REL::VariantID(0, 0, 0xE714A0)  // ActorEquipManager::RestoreLastOneHandItem, VR: checked
	};
	inline constexpr CallSite UnequipItemRestoreOneHand{
		REL::VariantID(0, 0, 0xE745F0),  // ActorEquipManager::Unequip of an item, VR: checked
		REL::VariantOffset(0, 0, 0x27D),
		REL::VariantID(0, 0, 0xE714A0)  // ActorEquipManager::RestoreLastOneHandItem, VR: checked
	};
	// BGSEquipType::GetEquipSlot for one bit of a stack being unequipped: the bit's base slot (a slot with no parents under
	// the item's slot), the slot the functor then unequips from. No engine code reaches the functor (.pdata only).
	inline constexpr CallSite UnequipStackGetSlot{
		REL::VariantID(0, 0, 0xE202E0),  // 0xE202E0, VR: checked
		REL::VariantOffset(0, 0, 0xD),
		REL::VariantID(0, 0, 0x1462E0)  // BGSEquipType::GetEquipSlot, VR: checked
	};
	// The search for the worn copy's extra data as an equipped item's model is put together.
	inline constexpr CallSite EquippedModelFindExtra{
		REL::VariantID(0, 0, 0x1CCEC0),  // 0x1CCEC0, VR: checked
		REL::VariantOffset(0, 0, 0xF8),
		REL::VariantID(0, 0, 0x1CE8A0)  // BGSInventoryItem::ForEachStack<FindEquippedExtraDataFunctor>, VR: checked
	};
	// The player's recoil in TESObjectWEAP::Fire.
	inline constexpr CallSite WeaponFireRecoil{
		REL::VariantID(0, 0, 0x333740),  // TESObjectWEAP::Fire, VR: checked
		REL::VariantOffset(0, 0, 0x6E6),
		REL::VariantID(0, 0, 0xEF96B0)  // 0xEF96B0, VR: checked
	};
	// The inventory's 3D preview drawing its composite. Inventory 3D Fix redirects it.
	inline constexpr CallSite Inventory3DComposite{
		REL::VariantID(0, 0, 0xB02E30),  // 0xB02E30, VR: checked
		REL::VariantOffset(0, 0, 0x667),
		REL::VariantID(0, 0, 0x27B08C0)  // 0x27B08C0, VR: checked
	};

	// Rendering, VR only.

	// The scene depth-stencil is bound while this commits the graphics state.
	inline constexpr CallSite SceneDepthCommitGraphicsState{
		REL::VariantID(0, 0, 0x1D8E7C0),  // 0x1D8E7C0, VR: tested
		REL::VariantOffset(0, 0, 0x8A),
		REL::VariantID(0, 0, 0x1D9B5D0)  // CommitGraphicsState, VR: tested
	};
	// The player-space pass draw: the Pip-Boy, then PlayerWorldNode (hands, wands).
	inline constexpr CallSite PlayerPassDraw{
		REL::VariantID(0, 0, 0x284E370),  // 0x284E370, VR: tested
		REL::VariantOffset(0, 0, 0x31C),
		REL::VariantID(0, 0, 0x27FF820)  // BSShaderUtil::RenderScene, VR: tested
	};

	// The console, VR only.

	// ConsoleLog::Print handing the line it formatted to ConsoleLog::AddString: a hook here sees every
	// line the console prints, also before the console menu first opens. RPS UI Framework hooks it.
	inline constexpr CallSite ConsolePrintAddString{
		REL::VariantID(0, 0, 0x12E3E80),  // ConsoleLog::Print, VR: tested
		REL::VariantOffset(0, 0, 0x5F),
		REL::VariantID(0, 0, 0x12E3F10)  // ConsoleLog::AddString, VR: tested
	};

	// Patch sites, VR only.

	// The body of a PlayerCharacter virtual that, after the animation graph update, resets the body
	// pose to hang off the camera; FRIK replaces it.
	inline constexpr PatchSite PlayerPostAnimGraph{
		REL::VariantID(0, 0, 0xF2F0A0),  // 0xF2F0A0, VR: tested
		REL::VariantOffset(0, 0, 0x8),
		REL::VariantBytes("", "", "F6 81 56 12 00 00 10")
	};
	// The player update's virtual call (call [rax+458h], 6 bytes).
	inline constexpr PatchSite PlayerUpdateVirtualCall458{
		REL::VariantID(0, 0, 0xF0FC60),  // the player update, VR: checked
		REL::VariantOffset(0, 0, 0x3EC),
		REL::VariantBytes("", "", "FF 90 58 04 00 00")
	};
	// The primary wand's mesh path, a string the game loads it from.
	inline constexpr PatchSite PrimaryWandMeshPath{
		REL::VariantID(0, 0, 0x2D686D8),  // 0x2D686D8, not a function, VR: tested
		REL::VariantOffset(0, 0, 0),
		REL::VariantBytes("", "", "44 61 74 61 5C 4D 65 73 68 65 73 5C 77 6F 72 6C 64 5F 70 72 69 6D 61 72 79 57 61 6E 64 2E 6E 69 66 00")
	};
	// ActorEquipManager's Equip asking the item for its slot (mov rax, [r14]; mov rdx, rbx; mov rcx, r14; call [rax+38h]).
	// ROCK puts its own choice of hand there.
	inline constexpr PatchSite EquipItemGetSlot{
		REL::VariantID(0, 0, 0xE72DA0),  // ActorEquipManager::Equip of an item, VR: checked
		REL::VariantOffset(0, 0, 0x79),
		REL::VariantBytes("", "", "49 8B 06 48 8B D3 49 8B CE FF 50 38")
	};
	// The player update's test whether the weapon's alpha changed (ucomiss xmm6, [rdi+910h]; je). ROCK keeps the alpha at 1
	// there.
	inline constexpr PatchSite PlayerWeaponAlpha{
		REL::VariantID(0, 0, 0xEF7B00),  // 0xEF7B00, VR: checked
		REL::VariantOffset(0, 0, 0x3AA),
		REL::VariantBytes("", "", "0F 2E B7 10 09 00 00 0F 84 7D 00 00 00")
	};

	// Patch sites of every runtime.

	// The start of BGSEntryPoint::HandleEntryPoint, its first 4 instructions (mov rax, rsp, then rdx, r8 and r9 stored
	// to the shadow space): none is rip-relative, so a detour's thunk runs them as copied and a 5-byte branch fits over
	// them. 16 int3 bytes come before it on 1.10.163 and VR, room for a hot patch's long jump at the start minus 5, which
	// a short jump over the first 2 bytes (EB F9) reaches. 1.10.984 and 1.11.240 have 1 there, after the previous
	// function's ret, and 9 at the start minus 0x69, filler between two earlier functions: outside every .pdata range, and
	// no branch or address in the exe lands in it. Cheats and Tools detours it.
	inline constexpr PatchSite HandleEntryPointStart{
		REL::VariantID(714336, 2206243, 0x54B7E0),  // BGSEntryPoint::HandleEntryPoint, VR: tested
		REL::VariantOffset(0, 0, 0),
		REL::VariantBytes("48 8B C4 48 89 50 10 4C 89 40 18 4C 89 48 20", "48 8B C4 48 89 50 10 4C 89 40 18 4C 89 48 20", "48 8B C4 48 89 50 10 4C 89 40 18 4C 89 48 20"),
		5,
		REL::VariantOffset(5, 0x69, 5)
	};

	// The `mov r12d, 0FFFFh` (6 bytes) in DynamicNavmesh::BuildThread::AppendNavmeshToNavmesh before a loop whose 16-bit
	// triangle index runs up to the navmesh's 32-bit triangle count: past 0xFFFF triangles it never ends. FRIK jumps from
	// here to code that also masks the count (edi) to 16 bits.
	inline constexpr PatchSite AppendNavmeshLoopEnd{
		REL::VariantID(1512556, 2301453, 0x25672E0),  // DynamicNavmesh::BuildThread::AppendNavmeshToNavmesh, VR: tested
		REL::VariantOffset(0x384, 0x3A0, 0x384),
		REL::VariantBytes("41 BC FF FF 00 00", "41 BC FF FF 00 00", "41 BC FF FF 00 00")
	};

	// The start of BSShaderPropertyLightData::CreateActiveLightList (mov [rsp+8], rbx), the one place that picks which of an object's lights
	// a surface drawn forward gets. A 5-byte branch fits over it. All four callers call it, on every version.
	inline constexpr PatchSite CreateActiveLightListStart{
		REL::VariantID(1312870, 2319067, 0x28F2150),  // BSShaderPropertyLightData::CreateActiveLightList, VR: checked
		REL::VariantOffset(0, 0, 0),
		REL::VariantBytes("48 89 5C 24 08", "48 89 5C 24 08", "48 89 5C 24 08")
	};

	// Starts of the jobs that DrawWorld's stages push to FO4VR's RenderSubmissionThread. A detour there runs on that thread, when the
	// stage's work is drawn and not when it is pushed. The bytes are whole instructions; five or more, so a 5-byte branch fits.

	// Binds the motion vectors' target and depth and clears it. Its second instruction is rip-relative: a detour has to relocate it.
	inline constexpr PatchSite MotionVectorsJobStart{
		REL::VariantID(0, 0, 0x2845260),  // 0x2845260, VR: checked
		REL::VariantOffset(0, 0, 0),
		REL::VariantBytes("", "", "48 83 EC 38 48 8D 0D D5 40 9F 03")
	};

	// The first half of the ambient occlusion, image space effect 0x46. The second is DrawWorld::ImagespaceSAO.
	inline constexpr PatchSite AmbientOcclusionJobStart{
		REL::VariantID(0, 0, 0x28455A0),  // 0x28455A0, VR: checked
		REL::VariantOffset(0, 0, 0),
		REL::VariantBytes("", "", "48 81 EC 08 03 00 00")
	};

	// The compute shader of the tiled lights.
	inline constexpr PatchSite TiledLightsJobStart{
		REL::VariantID(0, 0, 0x2848E70),  // 0x2848E70, VR: checked
		REL::VariantOffset(0, 0, 0),
		REL::VariantBytes("", "", "48 89 5C 24 08")
	};

	// Binds and clears the two light targets, then draws the stencil of the characters' own light.
	inline constexpr PatchSite LightTargetsJobStart{
		REL::VariantID(0, 0, 0x28493D0),  // 0x28493D0, VR: checked
		REL::VariantOffset(0, 0, 0),
		REL::VariantBytes("", "", "48 89 5C 24 08")
	};

	// The ambient lights.
	inline constexpr PatchSite AmbientLightsJobStart{
		REL::VariantID(0, 0, 0x284A7D0),  // 0x284A7D0, VR: checked
		REL::VariantOffset(0, 0, 0),
		REL::VariantBytes("", "", "48 89 5C 24 10")
	};

	// The lights without a shadow, one draw each. PassDraw5 is in it.
	inline constexpr PatchSite LocalLightsJobStart{
		REL::VariantID(0, 0, 0x284AFE0),  // 0x284AFE0, VR: checked
		REL::VariantOffset(0, 0, 0),
		REL::VariantBytes("", "", "48 89 5C 24 10")
	};

	// The light of one shadow light, after its shadow map.
	inline constexpr PatchSite ShadowLightJobStart{
		REL::VariantID(0, 0, 0x284B630),  // 0x284B630, VR: checked
		REL::VariantOffset(0, 0, 0),
		REL::VariantBytes("", "", "48 89 5C 24 08")
	};

	// Binds the composite's target and masks what the lenses don't show, before the G-buffer and the light are put together.
	inline constexpr PatchSite CompositeSetupJobStart{
		REL::VariantID(0, 0, 0x284CA70),  // 0x284CA70, VR: checked
		REL::VariantOffset(0, 0, 0),
		REL::VariantBytes("", "", "40 53 48 83 EC 30")
	};
}
