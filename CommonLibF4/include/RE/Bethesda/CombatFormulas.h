#pragma once

#include "RE/Bethesda/ActorValueInfo.h"
#include "RE/Bethesda/BGSBodyPartDefs.h"
#include "RE/Bethesda/TESForms.h"
#include "RE/Bethesda/TESObjectREFRs.h"

namespace RE
{
	class ActorValueOwner;
	class BGSObjectInstance;

	struct DetectionFormulaData;

	class HitData;

	class Actor;
	class BGSAttackData;
	class BGSBodyPart;

	class Actor;

	namespace CombatFormulas
	{
		/**
		 * The action points an attack of a_attackData with a_weapon costs a_owner.
		 */
		[[nodiscard]] inline float CalcAttackActionPointsDrain(ActorValueOwner* a_owner, BGSAttackData* a_attackData, BGSObjectInstanceT<TESObjectWEAP>& a_weapon)
		{
			using func_t = decltype(&CombatFormulas::CalcAttackActionPointsDrain);
			static REL::Relocation<func_t> func{ REL::RelocationID(1294986, 2209015) };  // VR: tested
			return func(a_owner, a_attackData, a_weapon);
		}

		[[nodiscard]] inline float GetWeaponDisplayAccuracy(const BGSObjectInstanceT<TESObjectWEAP>& a_weapon, Actor* a_actor)
		{
			using func_t = decltype(&CombatFormulas::GetWeaponDisplayAccuracy);
			static REL::Relocation<func_t> func{ REL::RelocationID(1137654, 2209049) };
			return func(a_weapon, a_actor);
		}

		[[nodiscard]] inline float GetWeaponDisplayDamage(const BGSObjectInstanceT<TESObjectWEAP>& a_weapon, const TESAmmo* a_ammo, float a_condition)
		{
			using func_t = decltype(&CombatFormulas::GetWeaponDisplayDamage);
			static REL::Relocation<func_t> func{ REL::RelocationID(1431014, 2209046) };
			return func(a_weapon, a_ammo, a_condition);
		}

		[[nodiscard]] inline float GetWeaponDisplayRange(const BGSObjectInstanceT<TESObjectWEAP>& a_weapon)
		{
			using func_t = decltype(&CombatFormulas::GetWeaponDisplayRange);
			static REL::Relocation<func_t> func{ REL::RelocationID(1324037, 2209047) };
			return func(a_weapon);
		}

		[[nodiscard]] inline float GetWeaponDisplayRateOfFire(const TESObjectWEAP& a_weapon, const TESObjectWEAP::InstanceData* a_data)
		{
			using func_t = decltype(&CombatFormulas::GetWeaponDisplayRateOfFire);
			static REL::Relocation<func_t> func{ REL::RelocationID(1403591, 2209048) };
			return func(a_weapon, a_data);
		}

		// The share of a damage that goes through, 1 for all of it.
		[[nodiscard]] inline float CalcResistedPercentage(const ActorValueInfo& a_resistance, float a_damage, float a_resistancePoints)
		{
			using func_t = decltype(&CombatFormulas::CalcResistedPercentage);
			static REL::Relocation<func_t> func{ REL::RelocationID(420470, 2209007) };  // VR: tested
			return func(a_resistance, a_damage, a_resistancePoints);
		}

		// What holding the breath in a scope changes the action points by, so below 0.
		[[nodiscard]] inline float CalcScopeSteadyActionPointDrain(Actor& a_actor, float a_deltaSec)
		{
			using func_t = decltype(&CombatFormulas::CalcScopeSteadyActionPointDrain);
			static REL::Relocation<func_t> func{ REL::RelocationID(380926, 2209045) };  // VR: tested
			return func(a_actor, a_deltaSec);
		}

		// The damage to a body part's condition, 0 to 100, with the target's resistances taken off. a_damageTypes may be null.
		[[nodiscard]] inline float CalcTargetedLimbDamage(Actor& a_target, const BGSBodyPart& a_bodyPart, float a_physicalDamage, BSTArray<BSTTuple<TESForm*, BGSTypedFormValuePair::SharedVal>>* a_damageTypes)
		{
			using func_t = decltype(&CombatFormulas::CalcTargetedLimbDamage);
			static REL::Relocation<func_t> func{ REL::VariantID(1530751, 2209033, 0x64F080) };  // VR: tested
			return func(a_target, a_bodyPart, a_physicalDamage, a_damageTypes);
		}

		[[nodiscard]] inline float CalcWeaponAnimationSpeed(Actor* a_actor, const BGSObjectInstanceT<TESObjectWEAP>& a_weapon, BGSEquipIndex a_equipIndex)
		{
			using func_t = decltype(&CombatFormulas::CalcWeaponAnimationSpeed);
			static REL::Relocation<func_t> func{ REL::RelocationID(700855, 2209006) };  // VR: tested
			return func(a_actor, a_weapon, a_equipIndex);
		}

		/**
		 * The damage a shot of a_data with a_ammo does: a_condition is the weapon's health (0 to 1), a_rangeMult the
		 * range's share. a_avOwner's actor values and perks count when it is an actor; nullptr leaves them out.
		 */
		[[nodiscard]] inline float CalcWeaponDamage(const TESForm* a_avOwner, const TESObjectWEAP::InstanceData* a_data, const TESAmmo* a_ammo, float a_condition, float a_rangeMult)
		{
			using func_t = decltype(&CombatFormulas::CalcWeaponDamage);
			static REL::Relocation<func_t> func{ REL::RelocationID(651643, 2209001) };  // VR: tested
			return func(a_avOwner, a_data, a_ammo, a_condition, a_rangeMult);
		}

		// How many of the limbs an actor attacks with are crippled.
		[[nodiscard]] inline std::int32_t GetNumCrippledAttackConditions(Actor& a_actor)
		{
			using func_t = decltype(&CombatFormulas::GetNumCrippledAttackConditions);
			static REL::Relocation<func_t> func{ REL::RelocationID(170270, 2209041) };  // VR: checked
			return func(a_actor);
		}

		// The force that throws a body killed by a_damage: from the fDeathForce(Ranged)ForceMin to ...ForceMax setting as
		// the damage's size goes from fDeathForce(Ranged)DamageMin to ...DamageMax, the Ranged ones for a_ranged.
		[[nodiscard]] inline float GetDeathForce(float a_damage, bool a_ranged)
		{
			using func_t = decltype(&CombatFormulas::GetDeathForce);
			static REL::Relocation<func_t> func{ REL::RelocationID(708559, 2209023) };  // VR: tested
			return func(a_damage, a_ranged);
		}

		[[nodiscard]] inline float CalculateAimModelWobble(Actor* a_actor)
		{
			using func_t = decltype(&CombatFormulas::CalculateAimModelWobble);
			static REL::Relocation<func_t> func{ REL::RelocationID(211411, 2209037) };  // VR: checked
			return func(a_actor);
		}

		/**
		* The action points a block of the hit drains.
		*/
		[[nodiscard]] inline float CalcBlockActionPointsDrain(HitData& a_hit)
		{
			using func_t = decltype(&CalcBlockActionPointsDrain);
			static REL::Relocation<func_t> func{ REL::VariantID(1015274, 2209016, 0x64E850) };  // VR: tested
			return func(a_hit);
		}

		/**
		 * A random float between the two values, in either order; the value itself when they are equal.
		 */
		[[nodiscard]] inline float GetRandomBetween(float a_min, float a_max)
		{
			using func_t = decltype(&CombatFormulas::GetRandomBetween);
			static REL::Relocation<func_t> func{ REL::RelocationID(1520091, 2209019) };  // VR: tested
			return func(a_min, a_max);
		}

		/**
		 * A weapon's reach in game units: a_reach (the weapon's) times a game setting's factor.
		 */
		[[nodiscard]] inline float CalcWeaponReach(float a_reach)
		{
			using func_t = decltype(&CombatFormulas::CalcWeaponReach);
			static REL::Relocation<func_t> func{ REL::RelocationID(458560, 2209011) };  // VR: tested
			return func(a_reach);
		}

		/**
		 * An explosion's power at a_distance: 1 inside a_innerRadius, 0 outside a_outerRadius, and
		 * 1 - ((a_distance - a_innerRadius) / (a_outerRadius - a_innerRadius))^2 between.
		 */
		[[nodiscard]] inline float CalcExplosionPower(float a_innerRadius, float a_outerRadius, float a_distance)
		{
			using func_t = decltype(&CombatFormulas::CalcExplosionPower);
			static REL::Relocation<func_t> func{ REL::RelocationID(148606, 2209027) };  // VR: tested
			return func(a_innerRadius, a_outerRadius, a_distance);
		}

		/**
		 * The distance at which an explosion has a_power, CalcExplosionPower's inverse: a_innerRadius +
		 * sqrt(1 - a_power) * (a_outerRadius - a_innerRadius); 0 when a_power is above 1.
		 */
		[[nodiscard]] inline float CalcExplosionPowerDistance(float a_innerRadius, float a_outerRadius, float a_power)
		{
			using func_t = decltype(&CombatFormulas::CalcExplosionPowerDistance);
			static REL::Relocation<func_t> func{ REL::RelocationID(321239, 2209028) };  // VR: tested
			return func(a_innerRadius, a_outerRadius, a_power);
		}

		/**
		 * The distance at which an explosion does a_damage of a_fullDamage: CalcExplosionPowerDistance with the power
		 * a_damage / a_fullDamage; 0 when that share is above 1.
		 */
		[[nodiscard]] inline float CalcExplosionDamageDistance(float a_innerRadius, float a_outerRadius, float a_fullDamage, float a_damage)
		{
			using func_t = decltype(&CombatFormulas::CalcExplosionDamageDistance);
			static REL::Relocation<func_t> func{ REL::RelocationID(55227, 2209029) };  // VR: tested
			return func(a_innerRadius, a_outerRadius, a_fullDamage, a_damage);
		}

		/**
		 * A bow's arrow speed multiplier for a_speedMult: 1 at fArrowBowSlowMult, falling linearly to fArrowMinBowVelocity
		 * at fArrowBowFastMult (a_speedMult clamped between the two).
		 */
		[[nodiscard]] inline float GetArrowWeaponSpeedMult(float a_speedMult)
		{
			using func_t = decltype(&CombatFormulas::GetArrowWeaponSpeedMult);
			static REL::Relocation<func_t> func{ REL::RelocationID(362444, 2209022) };  // VR: tested
			return func(a_speedMult);
		}

		/**
		 * An arrow's power after drawing for a_drawTime seconds: fArrowMinPower up to fArrowBowMinTime, rising linearly to
		 * 1 at (fBowDrawTime - fArrowBowMinTime) / a_drawSpeed past it (a_drawSpeed of 0 or less counts as 1).
		 */
		[[nodiscard]] inline float CalcArrowPower(float a_drawTime, float a_drawSpeed)
		{
			using func_t = decltype(&CombatFormulas::CalcArrowPower);
			static REL::Relocation<func_t> func{ REL::RelocationID(283038, 2209020) };  // VR: tested
			return func(a_drawTime, a_drawSpeed);
		}

		/**
		 * How many blood splatters a hit of a_damage puts on the screen: fBloodSplatterCountBase + fBloodSplatterCountDamageBase
		 * + a_damage x fBloodSplatterCountDamageMult, plus a random value within fBloodSplatterCountRandomMargin; never below 0.
		 */
		[[nodiscard]] inline std::int32_t GetScreenSplatterCount(float a_damage)
		{
			using func_t = decltype(&CombatFormulas::GetScreenSplatterCount);
			static REL::Relocation<func_t> func{ REL::RelocationID(41379, 2209032) };  // VR: tested
			return func(a_damage);
		}

		/**
		 * The block formula: m = fArmorRatingBase + (fArmorRatingMax - fArmorRatingBase) x a_ratingPercent / 100; with a
		 * shield (both weapon flags false) (m + a_shieldBonus) x a_factor x fShieldScalingFactor + fShieldBaseFactor, else
		 * m x a_factor x fBlockWeaponScaling + fBlockWeaponBase; times fBlockPowerAttackMult for a power attack.
		 * The parameter names are ours (the PDB gives the types only).
		 */
		[[nodiscard]] inline float CalcBlock(float a_factor, float a_ratingPercent, float a_shieldBonus, bool a_weapon, bool a_weapon2, bool a_powerAttack)
		{
			using func_t = decltype(&CombatFormulas::CalcBlock);
			static REL::Relocation<func_t> func{ REL::VariantID(113319, 2209010, 0x64E300) };  // VR: tested
			return func(a_factor, a_ratingPercent, a_shieldBonus, a_weapon, a_weapon2, a_powerAttack);
		}

		/**
		 * The armor rating factor of a_skill (0 to 100): base + (max - base) x a_skill / 100, with fArmorRatingPCBase/Max
		 * when a_owner is the player's (GetIsPlayerOwner), fArmorRatingBase/Max otherwise or for null.
		 */
		[[nodiscard]] inline float CalcArmorSkillFactor(ActorValueOwner* a_owner, float a_skill)
		{
			using func_t = decltype(&CombatFormulas::CalcArmorSkillFactor);
			static REL::Relocation<func_t> func{ REL::VariantID(1349891, 2209009, 0x64E280) };  // VR: tested
			return func(a_owner, a_skill);
		}

		/**
		 * The knockback speed of a_damage: (a_damage x fKnockbackDamageMult + fKnockbackDamageBase) x (fKnockbackAgilMult x 50
		 * + fKnockbackAgilBase). The code never reads a_owner.
		 */
		[[nodiscard]] inline float GetKnockbackSpeed(ActorValueOwner* a_owner, std::int32_t a_damage)
		{
			using func_t = decltype(&CombatFormulas::GetKnockbackSpeed);
			static REL::Relocation<func_t> func{ REL::VariantID(1346899, 2209018, 0x64E9F0) };  // VR: tested
			return func(a_owner, a_damage);
		}

		/**
		 * The time a grenade bounces before it goes off: halfway between fCombatGrenadeBounceTimeMin and Max. The code never
		 * reads a_owner.
		 */
		[[nodiscard]] inline float GetGrenadeBounceTime(ActorValueOwner* a_owner)
		{
			using func_t = decltype(&CombatFormulas::GetGrenadeBounceTime);
			static REL::Relocation<func_t> func{ REL::VariantID(228176, 2209030, 0x64EF30) };  // VR: tested
			return func(a_owner);
		}

		/**
		 * A combat target's starting value: powf(1 / (1 + max(a_distance - fCombatDistanceMin, 0) / 100), fCombatDamageScale)
		 * x ((a_value - a_otherValue) x fCombatVulnerabilityMod + a_damage / a_otherDamage x fCombatRelativeDamageMod).
		 * The parameter names are ours (the PDB gives the types only).
		 */
		[[nodiscard]] inline float GetInitialTargetValue(float a_value, float a_otherValue, float a_otherDamage, float a_damage, float a_distance)
		{
			using func_t = decltype(&CombatFormulas::GetInitialTargetValue);
			static REL::Relocation<func_t> func{ REL::VariantID(348660, 2209024, 0x64EC80) };  // VR: tested
			return func(a_value, a_otherValue, a_otherDamage, a_damage, a_distance);
		}

		/**
		 * Whether a VATS kill gets the kill camera: true when a random value in 0..1 is at most fKillCamBaseOdds +
		 * min(max(max(a_level x fKillCamLevelFactor, iKillCamLevelOffset) - (a_level - a_otherLevel), 0) x fKillCamLevelBias,
		 * fKillCamLevelMaxBias). The parameter names are ours (the PDB gives the types only).
		 */
		[[nodiscard]] inline bool GetVATSKillCamera(std::uint16_t a_level, std::uint16_t a_otherLevel)
		{
			using func_t = decltype(&CombatFormulas::GetVATSKillCamera);
			static REL::Relocation<func_t> func{ REL::VariantID(400654, 2209031, 0x64EF70) };  // VR: tested
			return func(a_level, a_otherLevel);
		}

		/**
		 * The damage a second the combat AI expects of a weapon.
		 */
		[[nodiscard]] inline float CalcCombatWeaponDPS(TESForm* a_attacker, TESForm* a_target, const BGSObjectInstanceT<TESObjectWEAP>& a_weapon, TESAmmo* a_ammo, TESCombatStyle* a_style)
		{
			using func_t = decltype(&CalcCombatWeaponDPS);
			static REL::Relocation<func_t> func{ REL::RelocationID(102673, 2209005) };  // VR: tested
			return func(a_attacker, a_target, a_weapon, a_ammo, a_style);
		}

		/**
		 * The damage multiplier of a hit at a_distance: 1 within the weapon's minimum range, falling to its out of range
		 * multiplier at the maximum one. The attacker's perks, null for none, scale both ranges.
		 */
		[[nodiscard]] inline float CalcWeaponRangeDamageMult(Actor* a_attacker, const BGSObjectInstanceT<TESObjectWEAP>& a_weapon, float a_distance)
		{
			using func_t = decltype(&CalcWeaponRangeDamageMult);
			static REL::Relocation<func_t> func{ REL::RelocationID(394672, 2209044) };  // VR: tested
			return func(a_attacker, a_weapon, a_distance);
		}

		/**
		 * The player's chance to hit a_bodyPart of a_target with a_weapon, as V.A.T.S. shows it. The weapon goes by value: the
		 * engine destroys the copy it is given.
		 */
		[[nodiscard]] inline float GetVATSChanceToHit(TESObjectREFR& a_target, BGSObjectInstanceT<TESObjectWEAP> a_weapon, BGSBodyPart* a_bodyPart, float a_partPercentVisible)
		{
			using func_t = decltype(&GetVATSChanceToHit);
			static REL::Relocation<func_t> func{ REL::VariantID(984570, 2209034, 0x64F200) };  // VR: tested
			return func(a_target, a_weapon, a_bodyPart, a_partPercentVisible);
		}

		/**
		 * The points one hit in V.A.T.S. adds to the critical meter (fVATSCriticalChargeLimit, 100, fill it): by the attacker's luck, the
		 * weapon and the player's perks.
		 */
		[[nodiscard]] inline float CalculateCriticalChargeReward(ActorValueOwner& a_attacker, const BGSObjectInstanceT<TESObjectWEAP>& a_weapon)
		{
			using func_t = decltype(&CalculateCriticalChargeReward);
			static REL::Relocation<func_t> func{ REL::VariantID(678135, 2209089, 0x653640) };  // VR: tested
			return func(a_attacker, a_weapon);
		}

		/**
		 * The size of the stagger an attack with a weapon causes; 0 is none.
		 */
		[[nodiscard]] inline std::uint32_t CalcAttackStagger(ActorValueOwner* a_attacker, ActorValueOwner* a_target, const BGSObjectInstance& a_weapon)
		{
			using func_t = decltype(&CalcAttackStagger);
			static REL::Relocation<func_t> func{ REL::RelocationID(1336123, 2209012) };  // VR: checked
			return func(a_attacker, a_target, a_weapon);
		}
	}

	namespace AiFormulas
	{
		// What an item of a value costs the player, or brings with a_selling: charisma, then the player's perks for the trader,
		// within the fBarter limits.
		[[nodiscard]] inline float GetBarterValue(float a_baseValue, float a_charisma, bool a_selling, TESObjectREFR* a_refTarget)
		{
			using func_t = decltype(&AiFormulas::GetBarterValue);
			static REL::Relocation<func_t> func{ REL::RelocationID(984344, 2208969) };  // VR: tested
			return func(a_baseValue, a_charisma, a_selling, a_refTarget);
		}

		// The chance to pick a pocket, in percent.
		[[nodiscard]] inline std::int32_t ComputePickpocketSuccess(float a_thiefSkill, float a_targetSkill, std::uint32_t a_valueStolen, float a_weightStolen, Actor* a_thief, Actor* a_target, TESForm* a_itemPickpocketing, bool a_placingItem)
		{
			using func_t = decltype(&AiFormulas::ComputePickpocketSuccess);
			static REL::Relocation<func_t> func{ REL::RelocationID(915759, 2208977) };  // VR: tested
			return func(a_thiefSkill, a_targetSkill, a_valueStolen, a_weightStolen, a_thief, a_target, a_itemPickpocketing, a_placingItem);
		}

		// The reach of a sound level (the iSoundLevel settings) times a_mult, as detection counts it.
		[[nodiscard]] inline std::int32_t GetSoundLevelValue(SOUND_LEVEL a_level, float a_mult)
		{
			using func_t = decltype(&AiFormulas::GetSoundLevelValue);
			static REL::Relocation<func_t> func{ REL::RelocationID(134575, 2208966) };  // VR: verified
			return func(a_level, a_mult);
		}

		/**
		 * Works out from the gathered a_data how well a_actor sees and hears a_target. Hook it to change what stealth is worth.
		 */
		inline void CalculateDetectionFormula(Actor& a_actor, Actor& a_target, DetectionFormulaData& a_data)
		{
			using func_t = decltype(&CalculateDetectionFormula);
			static REL::Relocation<func_t> func{ REL::RelocationID(1267425, 2208963) };  // VR: checked
			return func(a_actor, a_target, a_data);
		}

		/**
		 * The health an owner has left under his radiation; the formula of the actor value of that name.
		 */
		[[nodiscard]] inline float AVDeriveRadHealthMax(ActorValueOwner* a_owner, ActorValueInfo& a_info)
		{
			using func_t = decltype(&AVDeriveRadHealthMax);
			static REL::Relocation<func_t> func{ REL::RelocationID(273817, 2208992) };  // VR: tested
			return func(a_owner, a_info);
		}
	}

	/**
	 * The formulas of the combat AI's decisions.
	 */
	namespace CombatAIFormulas
	{
		/**
		 * What the others who fight the player make of an actor's will to attack him: his combat style's groupOffensiveMult to the power of
		 * their number. 1 for an actor with another target, for a style with 1 or more, and as a rule for one the player aims at.
		 */
		[[nodiscard]] inline float CalcGroupOffensiveMult(Actor* a_actor)
		{
			using func_t = decltype(&CalcGroupOffensiveMult);
			static REL::Relocation<func_t> func{ REL::RelocationID(1468495, 2248134) };  // VR: checked
			return func(a_actor);
		}
	}
}
