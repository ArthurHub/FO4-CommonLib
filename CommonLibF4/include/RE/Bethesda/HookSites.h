#pragma once

// Places in the game that mods redirect, the same instruction on every runtime that has it, each with what the
// unpatched game has there, so a mod can check it before writing and leave the game alone when the bytes differ
// (another mod already there). One declaration per site: its function, the offset into it and the function it calls,
// for every runtime. A runtime without the site has no ID for its function, and the site's address is 0 there (the
// sites only VR has are 0 on flat). VRHookSites and FlatHookSites keep the sites they had. The 1.11.x offsets are
// 1.11.240's.
namespace RE::HookSites
{
	// A `call rel32` (E8, 5 bytes) at an offset into a function, which a mod redirects with write_call<5>, and the
	// function it calls.
	struct CallSite
	{
	public:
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

	// Main loop.

	// Main::Run's call of Main::Run_WindowsMessageLoop. Print Scene Graph and Virtual Holsters hook it.
	inline constexpr CallSite MainRunMessageLoop{
		REL::VariantID(1125396, 2718225, 0xD81860, 4484191),  // Main::Run, VR: checked
		REL::VariantOffset(0x1E, 0x4E, 0x1E, 0x2E),
		REL::VariantID(847266, 2228915, 0xD83AC0)  // Main::Run_WindowsMessageLoop, VR: checked
	};
	// Main::OnIdle's call of BSResourceReloadManager::Update. Virtual Reloads hooks it.
	inline constexpr CallSite OnIdleResourceReload{
		REL::VariantID(633524, 2228917, 0xD83DE0),  // Main::OnIdle, VR: tested
		REL::VariantOffset(0x76, 0x158, 0x59),
		REL::VariantID(997618, 2725251, 0x28B3320)  // BSResourceReloadManager::Update, VR: tested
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
	// A native melee hit's call of Actor::CombatHit. SCISSORS hooks it. Not found on 1.10.984 and 1.11.x yet (address 0
	// there).
	inline constexpr CallSite MeleeCombatHit1{
		REL::VariantID(216550, 0, 0xE547D0),  // OG 216550, VR: tested
		REL::VariantOffset(0x3AD, 0x0, 0x3C1),
		REL::VariantID(401356, 0, 0xE57EB0)  // Actor::CombatHit, VR: tested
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
	// ScopeMenu's show callback's call of ImageSpaceModifierInstanceForm::Trigger (the scope blackout). True Scopes hooks
	// it.
	inline constexpr CallSite ScopeMenuBlackoutImodA{
		REL::VariantID(1125701, 2224474, 0xBC84E0),  // OG 1125701, VR: tested
		REL::VariantOffset(0xAE, 0xBF, 0x9B),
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
		REL::VariantID(679561, 2194908, 0x1FEC10),  // Workshop::Update, VR: checked
		REL::VariantOffset(0x349E, 0x3715, 0x3660),
		REL::VariantID(1565251, 2195650, 0x20BE90)  // OG 1565251, VR: checked
	};
	// Workshop::CreateNewReference's call of ImageSpaceEffectVatsTarget::SetOverrideColor. Place in Red hooks it.
	inline constexpr CallSite WorkshopNewReferenceOverrideColor{
		REL::VariantID(1042671, 2195118, 0x216AB0),  // Workshop::CreateNewReference, VR: checked
		REL::VariantOffset(0x479, 0x676, 0x450),
		REL::VariantID(403512, 2317986, 0x282D660)  // ImageSpaceEffectVatsTarget::SetOverrideColor, VR: checked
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
		REL::VariantID(1030129, 2222565, 0xB02C20),  // OG 1030129, VR: checked
		REL::VariantOffset(0x92, 0x145, 0xD7),
		REL::VariantID(1189309, 2222566, 0xB02E30)  // OG 1189309, VR: checked
	};
	// The inventory 3D scene step's call of BSShaderUtil::AccumulateScene. Inventory 3D Fix hooks it.
	inline constexpr CallSite Inventory3DAccumulateScene{
		REL::VariantID(917134, 2222570, 0xB03D60),  // OG 917134, VR: checked
		REL::VariantOffset(0x3A8, 0x3D3, 0x335),
		REL::VariantID(1551978, 2317574, 0x27FF370)  // BSShaderUtil::AccumulateScene, VR: checked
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
		REL::VariantID(73644, 2317577, 0x27FF8B0),  // OG 73644, VR: tested
		REL::VariantOffset(0x538, 0x5B1, 0x54A),
		REL::VariantID(1502425, 2277188, 0x1DB9DD0)  // BSGraphics::RenderTargetManager::SetCurrentRenderTarget, VR: tested
	};
	// An immediate draw's call of the pass geometry draw (OG 1152191). SCISSORS hooks it.
	inline constexpr CallSite PassDraw4{
		REL::VariantID(717552, 2318307, 0x2845820),  // OG 717552, VR: tested
		REL::VariantOffset(0x26, 0x26, 0x34),
		REL::VariantID(1152191, 2318696, 0x28909C0)  // OG 1152191, VR: tested
	};
	// A pass draw (OG 1152191). SCISSORS hooks it.
	inline constexpr CallSite PassDraw1{
		REL::VariantID(534855, 2318706, 0x2891AF0),  // OG 534855, VR: tested
		REL::VariantOffset(0x75, 0x75, 0x87),
		REL::VariantID(1152191, 2318696, 0x28909C0)  // OG 1152191, VR: tested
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

	// Main::OnIdle's call of a VR update step (0x1BA7A80). Better Scopes hooks it.
	inline constexpr CallSite OnIdleVRUpdate{
		REL::VariantID(0, 0, 0xD83DE0),  // Main::OnIdle, VR: checked
		REL::VariantOffset(0, 0, 0xDC),
		REL::VariantID(0, 0, 0x1BA7A80)  // 0x1BA7A80, VR: checked
	};
	// Main::OnIdle's call that runs the scope eye gate (0xEF19F0), right after the arm update. True Scopes hooks it.
	inline constexpr CallSite OnIdleScopeEyeGate{
		REL::VariantID(0, 0, 0xD83DE0),  // Main::OnIdle, VR: tested
		REL::VariantOffset(0, 0, 0x15C),
		REL::VariantID(0, 0, 0xEF19F0)  // 0xEF19F0, VR: tested
	};

	// Hits, damage and melee, VR only.

	// A VR melee hit's call of Actor::CombatHit. SCISSORS hooks it.
	inline constexpr CallSite MeleeCombatHit4{
		REL::VariantID(0, 0, 0xE56B10),  // 0xE56B10, VR: tested
		REL::VariantOffset(0, 0, 0x2FA),
		REL::VariantID(0, 0, 0xE57EB0)  // Actor::CombatHit, VR: tested
	};
	// The VR melee impact callback's first call of Actor::GetCurrentWeapon. ROCK hooks it.
	inline constexpr CallSite SecondaryMeleeWeapon1{
		REL::VariantID(0, 0, 0xEFF000),  // 0xEFF000, VR: tested
		REL::VariantOffset(0, 0, 0x43),
		REL::VariantID(0, 0, 0xE50DA0)  // Actor::GetCurrentWeapon, VR: tested
	};
	// The VR melee impact callback's second call of Actor::GetCurrentWeapon. ROCK hooks it.
	inline constexpr CallSite SecondaryMeleeWeapon2{
		REL::VariantID(0, 0, 0xEFF000),  // 0xEFF000, VR: tested
		REL::VariantOffset(0, 0, 0x63),
		REL::VariantID(0, 0, 0xE50DA0)  // Actor::GetCurrentWeapon, VR: tested
	};
	// The VR melee impact callback's call of the object impact (0xE56FA0). ROCK hooks it.
	inline constexpr CallSite SecondaryMeleeObjectImpact{
		REL::VariantID(0, 0, 0xEFF000),  // 0xEFF000, VR: tested
		REL::VariantOffset(0, 0, 0x8E2),
		REL::VariantID(0, 0, 0xE56FA0)  // 0xE56FA0, VR: tested
	};
	// The VR melee impact callback's call of the actor hit (0xE56B10). ROCK hooks it.
	inline constexpr CallSite SecondaryMeleeActorHit{
		REL::VariantID(0, 0, 0xEFF000),  // 0xEFF000, VR: tested
		REL::VariantOffset(0, 0, 0x8F3),
		REL::VariantID(0, 0, 0xE56B10)  // 0xE56B10, VR: tested
	};

	// Equipping and weapons, VR only.

	// Actor::EquipObject's call of VR's equip preparation (0xEF8E60), which delays the trigger after an equip. ROCK hooks
	// it.
	inline constexpr CallSite EquipObjectPrepare{
		REL::VariantID(0, 0, 0xE0F920),  // Actor::EquipObject, VR: tested
		REL::VariantOffset(0, 0, 0xE74),
		REL::VariantID(0, 0, 0xEF8E60)  // 0xEF8E60, VR: tested
	};
	// The player's recoil step's call of Actor::GetAimModel. ROCK hooks it.
	inline constexpr CallSite SecondaryAimModel1{
		REL::VariantID(0, 0, 0xEF96B0),  // callee, VR: tested
		REL::VariantOffset(0, 0, 0x2C),
		REL::VariantID(0, 0, 0xE526A0)  // Actor::GetAimModel, VR: tested
	};
	// A call of Actor::GetAimModel in the player's aim update. ROCK hooks it.
	inline constexpr CallSite SecondaryAimModel2{
		REL::VariantID(0, 0, 0xEFD0B0),  // 0xEFD0B0, VR: tested
		REL::VariantOffset(0, 0, 0x20),
		REL::VariantID(0, 0, 0xE526A0)  // Actor::GetAimModel, VR: tested
	};
	// A call of Actor::GetAimModel in the player's aim update. ROCK hooks it.
	inline constexpr CallSite SecondaryAimModel3{
		REL::VariantID(0, 0, 0xEFD1C0),  // 0xEFD1C0, VR: tested
		REL::VariantOffset(0, 0, 0x27),
		REL::VariantID(0, 0, 0xE526A0)  // Actor::GetAimModel, VR: tested
	};

	// Pip-Boy, menus and Scaleform, VR only.

	// The Pip-Boy's hand input's first call of BSUIScaleformData::SendUIScaleformEvent. ROCK hooks it.
	inline constexpr CallSite PipboyHandSendEvent1{
		REL::VariantID(0, 0, 0xBA2550),  // 0xBA2550, VR: tested
		REL::VariantOffset(0, 0, 0x8FF),
		REL::VariantID(0, 0, 0x20D9BF0)  // BSUIScaleformData::SendUIScaleformEvent, VR: tested
	};
	// The Pip-Boy's hand input's second call of BSUIScaleformData::SendUIScaleformEvent. ROCK hooks it.
	inline constexpr CallSite PipboyHandSendEvent2{
		REL::VariantID(0, 0, 0xBA2550),  // 0xBA2550, VR: tested
		REL::VariantOffset(0, 0, 0x93C),
		REL::VariantID(0, 0, 0x20D9BF0)  // BSUIScaleformData::SendUIScaleformEvent, VR: tested
	};
	// The Pip-Boy light handler's call of VR's flashlight-hold query (0xFC1C40). ROCK hooks it.
	inline constexpr CallSite PipboyLightHoldQuery{
		REL::VariantID(0, 0, 0x1326D90),  // 0x1326D90, VR: tested
		REL::VariantOffset(0, 0, 0x2ED),
		REL::VariantID(0, 0, 0xFC1C40)  // 0xFC1C40, VR: tested
	};

	// World, references and decals, VR only.

	// BGSDistantTreeBlock::UpdateTreeVisibility's call of VR's loaded-mod count. FalloutVRESL hooks it.
	inline constexpr CallSite DistantTreeVisibilityFileForTempID{
		REL::VariantID(0, 0, 0x79EF50),  // BGSDistantTreeBlock::UpdateTreeVisibility, VR: tested
		REL::VariantOffset(0, 0, 0xBA),
		REL::VariantID(0, 0, 0x11E8D0)  // 0x11E8D0, VR: tested
	};
	// The pre-culled objects' AddObjectByID worker's call of Get3DForID (0x27E0980). Buffout 4 hooks it.
	inline constexpr CallSite PreCulledGet3DForID{
		REL::VariantID(0, 0, 0x27E05F0),  // 0x27E05F0, VR: tested
		REL::VariantOffset(0, 0, 0x85),
		REL::VariantID(0, 0, 0x27E0980)  // 0x27E0980, VR: tested
	};

	// Rendering, VR only.

	// The eye gate's call that feeds its per-frame scope proximity verdict (True Scopes' pose gate; ROCK's native scopes).
	// ROCK and True Scopes hook it.
	inline constexpr CallSite ScopeEyeGateVerdict{
		REL::VariantID(0, 0, 0xEF7B00),  // 0xEF7B00, VR: tested
		REL::VariantOffset(0, 0, 0xA1F),
		REL::VariantID(0, 0, 0xEFAA60)  // 0xEFAA60, VR: tested
	};
	// The eye gate's call of ImageSpaceModifierInstanceForm::Trigger: the aim controller's approach fade. True Scopes
	// hooks it.
	inline constexpr CallSite ScopeApproachFade{
		REL::VariantID(0, 0, 0xEF7B00),  // 0xEF7B00, VR: tested
		REL::VariantOffset(0, 0, 0xB1C),
		REL::VariantID(0, 0, 0x37CF50)  // ImageSpaceModifierInstanceForm::Trigger, VR: tested
	};
	// The scope state update's read of the renderer's scoped flag (0x1D947B0). True Scopes hooks it.
	inline constexpr CallSite ScopeStateRead{
		REL::VariantID(0, 0, 0xEFAA60),  // 0xEFAA60, VR: tested
		REL::VariantOffset(0, 0, 0x57),
		REL::VariantID(0, 0, 0x1D947B0)  // 0x1D947B0, VR: tested
	};
	// The scope state update's write of the renderer's scoped flag (0x1D947A0), its only caller. True Scopes hooks it.
	inline constexpr CallSite ScopeArmWrite{
		REL::VariantID(0, 0, 0xEFAA60),  // 0xEFAA60, VR: tested
		REL::VariantOffset(0, 0, 0x6E),
		REL::VariantID(0, 0, 0x1D947A0)  // 0x1D947A0, VR: tested
	};
	// The renderer's frame end: the full submit of the stereo texture (0x1BABE90). RPS UI Framework hooks it.
	inline constexpr CallSite SubmitStereoTextureFull{
		REL::VariantID(0, 0, 0x1D8DAB0),  // BSGraphics::Renderer::End, VR: tested
		REL::VariantOffset(0, 0, 0x72),
		REL::VariantID(0, 0, 0x1BABE90)  // 0x1BABE90, VR: tested
	};
	// The second submit of the stereo texture (0x1BABE90); the full one and this run both or neither. RPS UI Framework
	// hooks it.
	inline constexpr CallSite SubmitStereoTextureSpecial{
		REL::VariantID(0, 0, 0x1D8DBF0),  // 0x1D8DBF0, VR: tested
		REL::VariantOffset(0, 0, 0x35),
		REL::VariantID(0, 0, 0x1BABE90)  // 0x1BABE90, VR: tested
	};
	// A record draw (0x1DA51E0) in the geometry record pass (0x1D97AA0). SCISSORS hooks it.
	inline constexpr CallSite RecordDraw1{
		REL::VariantID(0, 0, 0x1D97AA0),  // 0x1D97AA0, VR: tested
		REL::VariantOffset(0, 0, 0xE5C),
		REL::VariantID(0, 0, 0x1DA51E0)  // 0x1DA51E0, VR: tested
	};
	// A record draw (0x1DA4C40) in the geometry record pass. SCISSORS hooks it.
	inline constexpr CallSite RecordDraw2{
		REL::VariantID(0, 0, 0x1D97AA0),  // 0x1D97AA0, VR: tested
		REL::VariantOffset(0, 0, 0xE73),
		REL::VariantID(0, 0, 0x1DA4C40)  // 0x1DA4C40, VR: tested
	};
	// A record draw (0x1DA51E0) in the geometry record pass. SCISSORS hooks it.
	inline constexpr CallSite RecordDraw3{
		REL::VariantID(0, 0, 0x1D97AA0),  // 0x1D97AA0, VR: tested
		REL::VariantOffset(0, 0, 0xE91),
		REL::VariantID(0, 0, 0x1DA51E0)  // 0x1DA51E0, VR: tested
	};
	// A record draw (0x1DA4FA0) in the geometry record pass. SCISSORS hooks it.
	inline constexpr CallSite RecordDraw4{
		REL::VariantID(0, 0, 0x1D97AA0),  // 0x1D97AA0, VR: tested
		REL::VariantOffset(0, 0, 0xEA8),
		REL::VariantID(0, 0, 0x1DA4FA0)  // 0x1DA4FA0, VR: tested
	};
	// BSShaderUtil::RenderScene's forward render pass (0x281CC90). Inventory 3D Fix hooks it.
	inline constexpr CallSite RenderSceneForwardPass{
		REL::VariantID(0, 0, 0x27FF820),  // BSShaderUtil::RenderScene, VR: checked
		REL::VariantOffset(0, 0, 0x56),
		REL::VariantID(0, 0, 0x281CC90)  // 0x281CC90, VR: checked
	};
	// The deferred resolve's light-accumulation bind of slot 0 (BSGraphics::RenderTargetManager::SetCurrentRenderTarget).
	// True Scopes hooks it.
	inline constexpr CallSite ResolveAccumBind0{
		REL::VariantID(0, 0, 0x27FF8B0),  // 0x27FF8B0, VR: tested
		REL::VariantOffset(0, 0, 0x51B),
		REL::VariantID(0, 0, 0x1DB9DD0)  // BSGraphics::RenderTargetManager::SetCurrentRenderTarget, VR: tested
	};
	// BSShaderUtil::SetCameraFOV's call that sets up each eye's projection. Better Scopes and VRCP FovUtil hook it.
	inline constexpr CallSite SetCameraFOVEyeProjection{
		REL::VariantID(0, 0, 0x2804A90),  // BSShaderUtil::SetCameraFOV, VR: tested
		REL::VariantOffset(0, 0, 0x196),
		REL::VariantID(0, 0, 0x1C2BF60)  // 0x1C2BF60, VR: tested
	};
	// An immediate draw's call of the pass geometry draw (0x28909C0). SCISSORS hooks it.
	inline constexpr CallSite PassDraw5{
		REL::VariantID(0, 0, 0x284AFE0),  // 0x284AFE0, VR: tested
		REL::VariantOffset(0, 0, 0x33B),
		REL::VariantID(0, 0, 0x28909C0)  // 0x28909C0, VR: tested
	};
	// A cached group replay (0x28AA8D0). SCISSORS hooks it.
	inline constexpr CallSite ReplayGroup1{
		REL::VariantID(0, 0, 0x28AAB20),  // 0x28AAB20, VR: tested
		REL::VariantOffset(0, 0, 0x41),
		REL::VariantID(0, 0, 0x28AA8D0)  // 0x28AA8D0, VR: tested
	};
	// A cached group replay (0x28AA8D0). SCISSORS hooks it.
	inline constexpr CallSite ReplayGroup2{
		REL::VariantID(0, 0, 0x28AABA0),  // 0x28AABA0, VR: tested
		REL::VariantOffset(0, 0, 0x27),
		REL::VariantID(0, 0, 0x28AA8D0)  // 0x28AA8D0, VR: tested
	};
	// A cached group replay (0x28AA8D0). SCISSORS hooks it.
	inline constexpr CallSite ReplayGroup3{
		REL::VariantID(0, 0, 0x28AABE0),  // 0x28AABE0, VR: tested
		REL::VariantOffset(0, 0, 0x2C),
		REL::VariantID(0, 0, 0x28AA8D0)  // 0x28AA8D0, VR: tested
	};
	// The effect shader's per-geometry setup call (0x2813560). FRIK hooks it.
	inline constexpr CallSite EffectShaderSetup{
		REL::VariantID(0, 0, 0x28D31F0),  // 0x28D31F0, VR: checked
		REL::VariantOffset(0, 0, 0x4A),
		REL::VariantID(0, 0, 0x2813560)  // 0x2813560, VR: checked
	};
}
