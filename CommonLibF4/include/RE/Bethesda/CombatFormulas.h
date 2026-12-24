#pragma once

#include "RE/Bethesda/ActorValueInfo.h"
#include "RE/Bethesda/BGSBodyPartDefs.h"
#include "RE/Bethesda/TESForms.h"
#include "RE/Bethesda/TESObjectREFRs.h"

namespace RE
{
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
			static REL::Relocation<func_t> func{ REL::RelocationID(170270, 2209041) };  // VR: tested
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
			static REL::Relocation<func_t> func{ REL::RelocationID(211411, 2209037) };  // VR: tested
			return func(a_actor);
		}

		/**
		* The action points a block of the hit drains.
		*/
		[[nodiscard]] inline float CalcBlockActionPointsDrain(HitData& a_hit)
		{
			using func_t = decltype(&CalcBlockActionPointsDrain);
			static REL::Relocation<func_t> func{ REL::VariantID(1015274, 2209016, 0x64E850) };  // VR: checked
			return func(a_hit);
		}

		/**
		 * A random float between the two values, in either order; the value itself when they are equal.
		 */
		[[nodiscard]] inline float GetRandomBetween(float a_min, float a_max)
		{
			using func_t = decltype(&CombatFormulas::GetRandomBetween);
			static REL::Relocation<func_t> func{ REL::RelocationID(1520091, 2209019) };  // VR: checked
			return func(a_min, a_max);
		}

		/**
		 * A weapon's reach in game units: a_reach (the weapon's) times a game setting's factor.
		 */
		[[nodiscard]] inline float CalcWeaponReach(float a_reach)
		{
			using func_t = decltype(&CombatFormulas::CalcWeaponReach);
			static REL::Relocation<func_t> func{ REL::RelocationID(458560, 2209011) };  // VR: checked
			return func(a_reach);
		}

		/**
		 * An explosion's power at a_distance: 1 inside a_innerRadius, 0 outside a_outerRadius, and
		 * 1 - ((a_distance - a_innerRadius) / (a_outerRadius - a_innerRadius))^2 between.
		 */
		[[nodiscard]] inline float CalcExplosionPower(float a_innerRadius, float a_outerRadius, float a_distance)
		{
			using func_t = decltype(&CombatFormulas::CalcExplosionPower);
			static REL::Relocation<func_t> func{ REL::RelocationID(148606, 2209027) };  // VR: checked
			return func(a_innerRadius, a_outerRadius, a_distance);
		}

		/**
		 * The distance at which an explosion has a_power, CalcExplosionPower's inverse: a_innerRadius +
		 * sqrt(1 - a_power) * (a_outerRadius - a_innerRadius); 0 when a_power is above 1.
		 */
		[[nodiscard]] inline float CalcExplosionPowerDistance(float a_innerRadius, float a_outerRadius, float a_power)
		{
			using func_t = decltype(&CombatFormulas::CalcExplosionPowerDistance);
			static REL::Relocation<func_t> func{ REL::RelocationID(321239, 2209028) };  // VR: checked
			return func(a_innerRadius, a_outerRadius, a_power);
		}

		/**
		 * The distance at which an explosion does a_damage of a_fullDamage: CalcExplosionPowerDistance with the power
		 * a_damage / a_fullDamage; 0 when that share is above 1.
		 */
		[[nodiscard]] inline float CalcExplosionDamageDistance(float a_innerRadius, float a_outerRadius, float a_fullDamage, float a_damage)
		{
			using func_t = decltype(&CombatFormulas::CalcExplosionDamageDistance);
			static REL::Relocation<func_t> func{ REL::RelocationID(55227, 2209029) };  // VR: checked
			return func(a_innerRadius, a_outerRadius, a_fullDamage, a_damage);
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
			static REL::Relocation<func_t> func{ REL::RelocationID(134575, 2208966) };  // VR: tested
			return func(a_level, a_mult);
		}
	}
}
