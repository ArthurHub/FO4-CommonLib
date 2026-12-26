#pragma once

#include "RE/Havok/hkSimdFloat.h"
#include "RE/Havok/hkVector4.h"

namespace RE
{
	struct hknpSolverInfo
	{
	public:
		/**
		 * Sets the step's times and gravity: a_deltaTime is the whole step's, split in a_numSteps substeps of a_numMicroSteps
		 * solver iterations each; the fields that follow from them are worked out too.
		 */
		void SetStepInfo(const hkVector4f& a_gravity, float a_collisionTolerance, float a_deltaTime, std::int32_t a_numSteps, std::int32_t a_numMicroSteps)
		{
			using func_t = decltype(&hknpSolverInfo::SetStepInfo);
			static REL::Relocation<func_t> func{ REL::RelocationID(1387975, 2258824) };  // VR: tested
			return func(this, a_gravity, a_collisionTolerance, a_deltaTime, a_numSteps, a_numMicroSteps);
		}

		/**
		 * Sets how much of an error a substep corrects (a_tau) and of the velocity it takes (a_damping), with every field that
		 * follows from them. For bhkWorld's world this lasts until bhkWorld::ScaleSolverInfo, at each Update.
		 */
		void SetTauAndDamping(float a_tau, float a_damping)
		{
			using func_t = decltype(&hknpSolverInfo::SetTauAndDamping);
			static REL::Relocation<func_t> func{ REL::RelocationID(1401775, 2258823) };  // VR: tested
			return func(this, a_tau, a_damping);
		}

		/**
		 * Sets the longest linear movement the collision caches' 16 bit distances can hold: distanceToLinearTim and its inverse.
		 */
		void SetMaxTimDistance(float a_distance)
		{
			using func_t = decltype(&hknpSolverInfo::SetMaxTimDistance);
			static REL::Relocation<func_t> func{ REL::RelocationID(483138, 2258825) };  // VR: checked
			return func(this, a_distance);
		}

		// members
		float         tau;                                   // 000
		float         frictionTau;                           // 004
		hkSimdFloat32 damping;                               // 010
		hkSimdFloat32 deltaTime;                             // 020
		hkSimdFloat32 invDeltaTime;                          // 030
		hkSimdFloat32 subStepDeltaTime;                      // 040
		hkSimdFloat32 subStepInvDeltaTime;                   // 050
		hkSimdFloat32 distanceToLinearTim;                   // 060
		hkSimdFloat32 linearTimToDistance;                   // 070
		hkSimdFloat32 collisionTolerance;                    // 080
		hkSimdFloat32 unitScale;                             // 090
		hkSimdFloat32 collisionAccuracy;                     // 0A0
		float         maxApproachSpeedForHighQualitySolver;  // 0B0
		std::int32_t  numSteps;                              // 0B4
		float         invNumSteps;                           // 0B8
		std::int32_t  numMicroSteps;                         // 0BC
		float         invNumMicroSteps;                      // 0C0
		float         nominalGravityLength;                  // 0C4
		float         expectedDeltaTime;                     // 0C8
		std::uint32_t stepSolveCount;                        // 0CC
		hkVector4f    globalAccelerationPerSubStep;          // 0D0
		hkVector4f    globalAccelerationPerStep;             // 0E0
		hkVector4f    integrateVelocityFactor;               // 0F0
		hkVector4f    invIntegrateVelocityFactor;            // 100
		hkSimdFloat32 rhsFactor;                             // 110
		hkSimdFloat32 frictionRhsFactor;                     // 120
		float         dampDivTau;                            // 130
		float         tauDivDamp;                            // 134
		float         dampDivFrictionTau;                    // 138
		float         frictionTauDivDamp;                    // 13C
	};
	static_assert(sizeof(hknpSolverInfo) == 0x140);
}
