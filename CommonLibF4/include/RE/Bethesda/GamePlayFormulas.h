#pragma once

namespace RE
{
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

		inline float GetLockXPReward(LOCK_LEVEL a_lockLevel)
		{
			using func_t = decltype(&GamePlayFormulas::GetLockXPReward);
			static REL::Relocation<func_t> func{ REL::RelocationID(880926, 2209070) };
			return func(a_lockLevel);
		}
	}
}
