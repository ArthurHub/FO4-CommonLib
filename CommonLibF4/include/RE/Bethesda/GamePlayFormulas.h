#pragma once

#include "RE/Bethesda/TESObjectREFRs.h"

namespace RE
{
	class TESObjectWEAP;

	class TBO_InstanceData;
	class TESObjectARMO;

	class ActorValueInfo;

	enum class LOCK_LEVEL;

	enum class DIFFICULTY_LEVEL
	{
		kVeryEasy = 0x0,
		kLow = 0x0,
		kEasy = 0x1,
		kNormal = 0x2,
		kHard = 0x3,
		kVeryHard = 0x4,
		kSurvival = 0x5,
		kTrueSurvival = 0x6,
		kHigh = 0x6,
	};

	namespace GamePlayFormulas
	{
		enum class EXPERIENCE_ACTIVITY
		{
			kKillNPC = 0,
			kHackComputer = 1,
		};

		inline bool CanHackGateCheck(LOCK_LEVEL a_lockLevel)
		{
			using func_t = decltype(&GamePlayFormulas::CanHackGateCheck);
			static REL::Relocation<func_t> func{ REL::VariantID(269668, 2209069, 0x652C80) };
			return func(a_lockLevel);
		}

		inline bool CanPickLockGateCheck(LOCK_LEVEL a_lockLevel)
		{
			using func_t = decltype(&GamePlayFormulas::CanPickLockGateCheck);
			static REL::Relocation<func_t> func{ REL::RelocationID(1160841, 2209066) };
			return func(a_lockLevel);
		}

		/**
		 * The experience total a character needs to reach a_level: two game settings times (a_level - 1) and
		 * (a_level - 1)(a_level - 2), so it grows quadratically.
		 */
		inline float GetRequiredExperiencePoints(std::uint32_t a_level)
		{
			using func_t = decltype(&GamePlayFormulas::GetRequiredExperiencePoints);
			static REL::Relocation<func_t> func{ REL::RelocationID(242078, 2209075) };  // VR: tested
			return func(a_level);
		}

		// What a difficulty multiplies a change of an actor value by: for Health the fDiffMultHPToPC* settings where
		// the player takes the damage (a_toPlayer) and fDiffMultHPByPC* where the player deals it, for Experience
		// fDiffMultXP*, for any other value 1. Actor::DoDamage asks it for Health, for damage the player takes or deals
		// alone, so a teammate's is not scaled.
		inline float GetDifficultyMultiplier(DIFFICULTY_LEVEL a_difficulty, const ActorValueInfo& a_info, bool a_toPlayer)
		{
			using func_t = decltype(&GamePlayFormulas::GetDifficultyMultiplier);
			static REL::Relocation<func_t> func{ REL::RelocationID(228393, 2209077) };  // VR: tested
			return func(a_difficulty, a_info, a_toPlayer);
		}

		inline float GetExperienceReward(EXPERIENCE_ACTIVITY a_activity, DIFFICULTY_LEVEL a_difficulty, float a_xpBase)
		{
			using func_t = decltype(&GamePlayFormulas::GetExperienceReward);
			static REL::Relocation<func_t> func{ REL::RelocationID(853500, 2209076) };
			return func(a_activity, a_difficulty, a_xpBase);
		}

		// The chance (0 to fLockMaxChance) of forcing a lock of that numeric level with that skill.
		inline float GetForceLockChance(float a_skill, std::int32_t a_lockLevel)
		{
			using func_t = decltype(&GamePlayFormulas::GetForceLockChance);
			static REL::Relocation<func_t> func{ REL::RelocationID(549534, 2209065) };  // VR: tested
			return func(a_skill, a_lockLevel);
		}

		// The number of words a terminal's hack shows, between iHackingMinWords and iHackingMaxWords.
		inline std::uint32_t GetHackingWordCount(float a_skill)
		{
			using func_t = decltype(&GamePlayFormulas::GetHackingWordCount);
			static REL::Relocation<func_t> func{ REL::RelocationID(190347, 2209067) };  // VR: tested
			return func(a_skill);
		}

		// The action points sprinting drains over a_elapsedTime.
		inline float CalcSprintingActionPoints(float a_equippedWeight, float a_elapsedTime, float a_endurance)
		{
			using func_t = decltype(&GamePlayFormulas::CalcSprintingActionPoints);
			static REL::Relocation<func_t> func{ REL::RelocationID(1053786, 2209071) };  // VR: tested
			return func(a_equippedWeight, a_elapsedTime, a_endurance);
		}

		// An item's value at a condition.
		inline float CalculateItemValue(float a_baseValue, float a_health)
		{
			using func_t = decltype(&GamePlayFormulas::CalculateItemValue);
			static REL::Relocation<func_t> func{ REL::RelocationID(960532, 2209074) };  // VR: tested
			return func(a_baseValue, a_health);
		}

		// The damage bonus of an item's condition, never below 0.
		inline float CalculateItemHealthDamageBonus(float a_itemHealth)
		{
			using func_t = decltype(&GamePlayFormulas::CalculateItemHealthDamageBonus);
			static REL::Relocation<func_t> func{ REL::RelocationID(612133, 2209087) };  // VR: tested
			return func(a_itemHealth);
		}

		// The lock's sweet spot (fSweetSpot<level>) widened by the skill (times a_skillMult) and the picks broken on it.
		inline float GetSweetSpotAngle(float a_skill, LOCK_LEVEL a_lockLevel, std::uint32_t a_brokenPicks, float a_skillMult)
		{
			using func_t = decltype(&GamePlayFormulas::GetSweetSpotAngle);
			static REL::Relocation<func_t> func{ REL::RelocationID(293819, 2209082) };  // VR: tested
			return func(a_skill, a_lockLevel, a_brokenPicks, a_skillMult);
		}

		// The angle around the sweet spot that turns the lock partly.
		inline float GetPartialPickAngle(float a_skill, LOCK_LEVEL a_lockLevel)
		{
			using func_t = decltype(&GamePlayFormulas::GetPartialPickAngle);
			static REL::Relocation<func_t> func{ REL::RelocationID(1078228, 2209083) };  // VR: tested
			return func(a_skill, a_lockLevel);
		}

		// How long a pick lasts when forced (fLockpickBreak<level> times a_mult, scaled by the skill).
		inline float GetPickBreakSeconds(float a_skill, LOCK_LEVEL a_lockLevel, float a_mult)
		{
			using func_t = decltype(&GamePlayFormulas::GetPickBreakSeconds);
			static REL::Relocation<func_t> func{ REL::RelocationID(984807, 2209084) };  // VR: tested
			return func(a_skill, a_lockLevel, a_mult);
		}

		inline float GetLockXPReward(LOCK_LEVEL a_lockLevel)
		{
			using func_t = decltype(&GamePlayFormulas::GetLockXPReward);
			static REL::Relocation<func_t> func{ REL::RelocationID(880926, 2209070) };
			return func(a_lockLevel);
		}

		/**
		* The armor rating bonus of an item's health.
		*/
		[[nodiscard]] inline float CalculateItemHealthArmorBonus(float a_health, TESObjectARMO* a_armor, TBO_InstanceData* a_data)
		{
			using func_t = decltype(&CalculateItemHealthArmorBonus);
			static REL::Relocation<func_t> func{ REL::RelocationID(518806, 2209088) };  // VR: tested
			return func(a_health, a_armor, a_data);
		}

		/**
		* The movement speed multiplier of a carried weight.
		*/
		[[nodiscard]] inline float GetHavokMovementMult(float a_weight)
		{
			using func_t = decltype(&GetHavokMovementMult);
			static REL::Relocation<func_t> func{ REL::RelocationID(1046117, 2209053) };  // VR: tested
			return func(a_weight);
		}

		/**
		 * An enchantment's cost: 0 when a_baseCost is 0, else a_baseCost + a_points x fEnchantmentPointsMult + a_effectPoints
		 * x fEnchantmentEffectPointsMult. The parameter names are ours (the PDB gives the types only).
		 */
		[[nodiscard]] inline float CalculateEnchantmentCost(float a_baseCost, float a_points, float a_effectPoints)
		{
			using func_t = decltype(&CalculateEnchantmentCost);
			static REL::Relocation<func_t> func{ REL::RelocationID(127341, 2209058) };  // VR: tested
			return func(a_baseCost, a_points, a_effectPoints);
		}

		/**
		 * The health the player loses each second under water without breath, a share of a_maxHealth.
		 */
		[[nodiscard]] inline float CalculateDrowningDamage(std::uint32_t a_maxHealth)
		{
			using func_t = decltype(&CalculateDrowningDamage);
			static REL::Relocation<func_t> func{ REL::VariantID(642793, 2209063, 0x652AC0) };  // VR: tested
			return func(a_maxHealth);
		}

		/**
		 * A difficulty's factors for legendary enemies: of the chance each has, and of how many must come before the next one can.
		 */
		inline void GetDifficultyLegendaryMultipliers(DIFFICULTY_LEVEL a_difficulty, float& a_chanceMult, float& a_waitMult)
		{
			using func_t = decltype(&GetDifficultyLegendaryMultipliers);
			static REL::Relocation<func_t> func{ REL::RelocationID(746800, 2209078) };  // VR: tested
			return func(a_difficulty, a_chanceMult, a_waitMult);
		}
	}

	/**
	 * The action points an attack with a weapon costs: none in god mode, and out of VATS the weapon's cost times
	 * fActionPointsRunAndGunMult, which can be 0. A special attack of a melee weapon is its power attack.
	 */
	[[nodiscard]] inline float GetWeaponAttackActionPoints(BGSObjectInstanceT<TESObjectWEAP> a_weapon, bool a_vats, bool a_special)
	{
		using func_t = decltype(&GetWeaponAttackActionPoints);
		static REL::Relocation<func_t> func{ REL::VariantID(85995, 2209661, 0x6874C0) };  // VR: checked
		return func(a_weapon, a_vats, a_special);
	}
}
