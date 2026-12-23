#pragma once

#include "RE/Bethesda/AITimeStamp.h"
#include "RE/Bethesda/BSPointerHandle.h"
#include "RE/NetImmerse/NiPoint.h"

namespace RE
{
	enum class ACTOR_LOS_LOCATION;

	class Actor;

	// What a DetectionData's result came from.
	enum class DETECTION_TYPE : std::int32_t
	{
		kNormal = 0,
		kProjectile = 1,
		kEvent = 2,  // a DetectionEvent, such as a noise
		kTotal = 3
	};

	// Which part of the detection formula to gather the data for.
	enum class DETECTION_FORMULA_TYPE : std::uint32_t
	{
		kFormula = 0,
		kRange = 1,
		kVisualRange = 2,
		kSoundRange = 3
	};

	// How well an actor sees and hears another. Both are -1000 for a target it knows nothing of; above 0 it is detected.
	struct DetectionLevels
	{
	public:
		// members
		std::int16_t visualLevel{ -1000 };  // 0
		std::int16_t soundLevel{ -1000 };   // 2
	};
	static_assert(sizeof(DetectionLevels) == 0x4);

	// A noise an actor made (AIProcess::SetActorsDetectionEvent): what others hear until it expires.
	struct DetectionEvent
	{
	public:
		// members
		std::int32_t    actionValue;  // 00 - the sound level
		NiPoint3        location;     // 04
		AITimeStamp     timeStamp;    // 10
		ObjectRefHandle ref;          // 14
	};
	static_assert(sizeof(DetectionEvent) == 0x18);

	// What the detection formula goes by. The defaults are the engine's constructor's: a target's visibility of 0 would hide it.
	struct DetectionFormulaData
	{
	public:
		// members
		ACTOR_LOS_LOCATION losLocation{};                                      // 00 - the part of the target in sight, kNone for none
		AITimeStamp        timeStamp{ -(std::numeric_limits<float>::max)() };  // 04
		std::uint32_t      ambush{ 0 };                                        // 08
		std::uint32_t      targetRaceSize{ 0 };                                // 0C
		std::uint32_t      targetActionSound{ 0 };                             // 10
		float              lightLevel{ 0.0f };                                 // 14
		float              modifiedLightLevel{ 0.0f };                         // 18 - with night eye and the target's perks
		float              visualDetectionDistance{ 0.0f };                    // 1C
		float              soundDetectionDistance{ 0.0f };                     // 20
		float              perception{ 0.0f };                                 // 24
		float              basePerception{ 0.0f };                             // 28
		float              blindness{ 0.0f };                                  // 2C
		float              deafness{ 0.0f };                                   // 30
		float              targetDistance{ 0.0f };                             // 34
		float              targetAngle{ 0.0f };                                // 38
		float              targetVerticalAngle{ 0.0f };                        // 3C
		float              targetAgility{ 0.0f };                              // 40
		float              targetSneakSkill{ 0.0f };                           // 44
		float              targetBaseStealth{ 0.0f };                          // 48
		float              targetEquippedWeight{ 0.0f };                       // 4C
		float              targetMovementNoiseMult{ 0.0f };                    // 50
		float              targetStealth{ 0.0f };                              // 54
		float              targetVisibility{ 1.0f };                           // 58
		float              visualDetectionLevel{ 0.0f };                       // 5C
		float              soundDetectionLevel{ 0.0f };                        // 60
		bool               LOS{ false };                                       // 64 - in sight and in front
		bool               LOS360{ false };                                    // 65 - in sight, whichever way it faces
		bool               exterior{ false };                                  // 66
		bool               alert{ false };                                     // 67
		bool               sleeping{ false };                                  // 68
		bool               nightEye{ false };                                  // 69
		bool               targetMoving{ false };                              // 6A
		bool               targetRunning{ false };                             // 6B
		bool               targetSneaking{ false };                            // 6C
		bool               targetInvisible{ false };                           // 6D
		bool               targetInCover{ false };                             // 6E
		bool               targetObserved{ false };                            // 6F
		bool               combatTarget{ false };                              // 70
		bool               flying{ false };                                    // 71
	};
	static_assert(sizeof(DetectionFormulaData) == 0x74);

	// One detection check, as Actor::CalculateDetectionFormula fills it. Start from DetectionData{}.
	struct DetectionData :
		public DetectionFormulaData  // 00
	{
	public:
		// members
		NiPoint3        detectedLocation{};  // 74
		DetectionLevels detectionLevel{};    // 80
		DETECTION_TYPE  detectionType{};     // 84
	};
	static_assert(sizeof(DetectionData) == 0x88);

	/**
	 * Fills a_data with what a_actor's detection of a_target goes by: the whole formula's inputs (kFormula, as
	 * Actor::CalculateDetectionFormula asks) or one of its ranges. False when there is nothing to detect by.
	 */
	inline bool GatherDetectionFormulaData(Actor* a_actor, Actor* a_target, DetectionFormulaData* a_data, DETECTION_FORMULA_TYPE a_type)
	{
		using func_t = decltype(&GatherDetectionFormulaData);
		static REL::Relocation<func_t> func{ REL::RelocationID(421115, 2230824) };  // VR: tested
		return func(a_actor, a_target, a_data, a_type);
	}
}
