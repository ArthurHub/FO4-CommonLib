#pragma once

#include "RE/Bethesda/Actor.h"
#include "RE/Bethesda/BSFixedString.h"
#include "RE/Bethesda/TESBoundObjects.h"
#include "RE/Bethesda/bhkPickData.h"
#include "RE/NetImmerse/NiAVObject.h"
#include "RE/NetImmerse/NiPoint.h"

namespace RE
{
	namespace CombatUtilities
	{
		inline bool CalculateProjectileLOS(
			Actor*          a_actor,
			BGSProjectile*  a_projectile,
			float           a_projectileSpeed,
			const NiPoint3& a_launchPos,
			const NiPoint3& a_targetPos,
			NiPoint3*       a_hitPos,
			TESObjectREFR** a_collidee,
			float*          a_distanceFraction)
		{
			using func_t = bool (*)(Actor*, BGSProjectile*, float, const NiPoint3&, const NiPoint3&, NiPoint3*, TESObjectREFR**, float*);
			static REL::Relocation<func_t> func{ REL::RelocationID(798616, 2240617) };
			return func(a_actor, a_projectile, a_projectileSpeed, a_launchPos, a_targetPos, a_hitPos, a_collidee, a_distanceFraction);
		}

		inline bool CalculateProjectileLOS(Actor* a_actor, BGSProjectile* a_projectile, bhkPickData& a_pickData)
		{
			using func_t = bool (*)(Actor*, BGSProjectile*, bhkPickData&);
			static REL::Relocation<func_t> func{ REL::RelocationID(55339, 2240616) };
			return func(a_actor, a_projectile, a_pickData);
		}

		[[nodiscard]] inline bool IsActorUsingMagic(Actor* a_actor)
		{
			using func_t = decltype(&IsActorUsingMagic);
			static REL::Relocation<func_t> func{ REL::VariantID(1203754, 2240627, 0x1133C30) };  // VR: tested
			return func(a_actor);
		}

		[[nodiscard]] inline bool IsActorUsingMelee(Actor* a_actor)
		{
			using func_t = decltype(&IsActorUsingMelee);
			static REL::Relocation<func_t> func{ REL::RelocationID(858050, 2240626) };  // VR: checked
			return func(a_actor);
		}

		[[nodiscard]] inline bool IsActorUsingUnarmed(Actor* a_actor)
		{
			using func_t = decltype(&CombatUtilities::IsActorUsingUnarmed);
			static REL::Relocation<func_t> func{ REL::RelocationID(1483696, 2240625) };  // VR: tested
			return func(a_actor);
		}

		// The angles in radians that aim along a vector.
		inline void GetAimAnglesFromVector(const NiPoint3& a_vector, float& a_heading, float& a_pitch)
		{
			using func_t = decltype(&CombatUtilities::GetAimAnglesFromVector);
			static REL::Relocation<func_t> func{ REL::RelocationID(1306269, 2240698) };  // VR: tested
			return func(a_vector, a_heading, a_pitch);
		}

		inline bool CalculateProjectileTrajectory(
			const NiPoint3& a_projectilePos,
			const NiPoint3& a_projectileVelocity,
			float           a_projectileGravity,
			const NiPoint3& a_targetPos,
			float           a_heading,
			NiPoint3&       a_trajectoryPos)
		{
			using func_t = decltype(&CalculateProjectileTrajectory);
			static REL::Relocation<func_t> func{ REL::RelocationID(1575156, 2240611) };
			return func(a_projectilePos, a_projectileVelocity, a_projectileGravity, a_targetPos, a_heading, a_trajectoryPos);
		}

		static REL::Relocation<float> fWorldGravity{ REL::RelocationID(1378547, 2700340) };
	};

	namespace AnimationSystemUtils
	{
		inline bool WillEventChangeState(const TESObjectREFR& a_ref, const BSFixedString& a_evn)
		{
			using func_t = decltype(&WillEventChangeState);
			static REL::Relocation<func_t> func{ REL::RelocationID(35074, 2214271) };
			return func(a_ref, a_evn);
		}
	}

	namespace BGSAnimationSystemUtils
	{
		struct ActiveSyncInfo
		{
		public:
			// members
			BSTObjectArena<BSTTuple<BSFixedString, float>> otherSyncInfo;    // 00
			float                                          currentAnimTime;  // 40
			float                                          animSpeedMult;    // 44
			float                                          totalAnimTime;    // 48
		};
		static_assert(sizeof(ActiveSyncInfo) == 0x50);

		inline bool GetActiveSyncInfo(const IAnimationGraphManagerHolder* a_graphHolder, ActiveSyncInfo& a_infoOut)
		{
			using func_t = decltype(&GetActiveSyncInfo);
			static REL::Relocation<func_t> func{ REL::RelocationID(1349978, 2214289) };
			return func(a_graphHolder, a_infoOut);
		}

		inline bool InitializeActorInstant(Actor& a_actor, bool a_update3D)
		{
			using func_t = decltype(&InitializeActorInstant);
			static REL::Relocation<func_t> func{ REL::RelocationID(672857, 2236393) };
			return func(a_actor, a_update3D);
		}

		inline bool IsActiveGraphInTransition(const TESObjectREFR* a_refr)
		{
			using func_t = decltype(&IsActiveGraphInTransition);
			static REL::Relocation<func_t> func{ REL::RelocationID(839650, 2214305) };
			return func(a_refr);
		}
	};

	namespace PerkUtilities
	{
		inline void RemoveGrenadeTrajectory()
		{
			using func_t = decltype(&RemoveGrenadeTrajectory);
			static REL::Relocation<func_t> func{ REL::RelocationID(672186, 2233303) };
			return func();
		}
	}
}
