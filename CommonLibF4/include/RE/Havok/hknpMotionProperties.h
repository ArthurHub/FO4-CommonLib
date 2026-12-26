#pragma once

#include "RE/Havok/hkFreeListArray.h"
#include "RE/Havok/hkReferencedObject.h"
#include "RE/Havok/hkSignal.h"
#include "RE/Havok/hknpBodyCinfo.h"

namespace RE
{
	/**
	 * How a motion moves: gravity, damping, the speed limits and when it comes to rest. Havok compares and copies entries
	 * with aligned moves.
	 */
	struct alignas(0x10) hknpMotionProperties
	{
	public:
		enum class SolverStabilizationType : std::int32_t
		{
			kOff = 0,
			kLow = 1,
			kMedium = 2,
			kHigh = 3,
			kAggressive = 4
		};

		enum class DeactivationStrategy : std::int32_t
		{
			kAggressive = 3,
			kBalanced = 4,
			kAccurate = 5
		};

		enum FlagsEnum : std::uint32_t
		{
			kNeverRebuildMassProperties = 1u << 1,
			kEnableGravityModification = 1u << 29,
			kEnableTimeFactor = 1u << 30
		};

		/**
		 * Fills it as the engine does for a kind of body: gravity for a dynamic one and debris, damping for a frozen one and
		 * debris, the greatest speed 200 times a_worldScale (100 for debris) and when it comes to rest. Only debris gets
		 * solver stabilization, by a_gravity, which is a length in Havok's units.
		 */
		void SetPreset(hknpMotionPropertiesId::Preset a_preset, float a_gravity, float a_worldScale)
		{
			using func_t = decltype(&hknpMotionProperties::SetPreset);
			static REL::Relocation<func_t> func{ REL::RelocationID(1276985, 2259179) };  // VR: tested
			return func(this, a_preset, a_gravity, a_worldScale);
		}

		/**
		 * Has the solver slow down a motion below a small speed, which steadies piles: below 0.1 (kLow) to 0.4 (kAggressive)
		 * units a second it takes off 0.03 to 0.2 times a_gravity.
		 */
		void SetSolverStabilization(SolverStabilizationType a_type, float a_gravity = 10.0F)
		{
			using func_t = decltype(&hknpMotionProperties::SetSolverStabilization);
			static REL::Relocation<func_t> func{ REL::RelocationID(119658, 2259180) };  // VR: tested
			return func(this, a_type, a_gravity);
		}

		/**
		 * The members from pathingUpperThreshold on: by them the deactivation tells a body that moves on from one that only jitters.
		 * The thresholds are cosines, the scales are squared, and a_velocityScale stays below the minimum that is there.
		 */
		void SetAdvancedDeactivationParameters(float a_velocityScale, float a_pathingUpperThreshold, float a_pathingLowerThreshold, std::uint8_t a_spikingThreshold, float a_spikingScale)
		{
			using func_t = decltype(&hknpMotionProperties::SetAdvancedDeactivationParameters);
			static REL::Relocation<func_t> func{ REL::RelocationID(1328766, 2259182) };  // VR: checked
			return func(this, a_velocityScale, a_pathingUpperThreshold, a_pathingLowerThreshold, a_spikingThreshold, a_spikingScale);
		}

		// members
		std::uint32_t isExclusive;                           // 00 - in a free slot of the library: the next one's index
		std::uint32_t flags;                                 // 04
		float         gravityFactor;                         // 08
		float         timeFactor;                            // 0C
		float         maxLinearSpeed;                        // 10
		float         maxAngularSpeed;                       // 14
		float         linearDamping;                         // 18
		float         angularDamping;                        // 1C
		float         solverStabilizationSpeedThreshold;     // 20
		float         solverStabilizationSpeedReduction;     // 24
		float         maxDistSqrd;                           // 28
		float         maxRotSqrd;                            // 2C
		float         invBlockSize;                          // 30
		std::int16_t  pathingUpperThreshold;                 // 34
		std::int16_t  pathingLowerThreshold;                 // 36
		std::uint8_t  numDeactivationFrequencyPasses;        // 38
		std::uint8_t  deactivationVelocityScaleSquare;       // 39
		std::uint8_t  minimumPathingVelocityScaleSquare;     // 3A
		std::uint8_t  spikingVelocityScaleThresholdSquared;  // 3B
		std::uint8_t  minimumSpikingVelocityScaleSquared;    // 3C
	};
	static_assert(sizeof(hknpMotionProperties) == 0x40);

	/**
	 * A world's motion properties, by the ID that a motion has: the first five are static, dynamic, keyframed, frozen and
	 * debris.
	 */
	class __declspec(novtable) hknpMotionPropertiesLibrary :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hknpMotionPropertiesLibrary };
		static constexpr auto VTABLE{ VTABLE::hknpMotionPropertiesLibrary };

		/**
		 * Adds a copy, or gives the ID of an equal one unless a_properties is exclusive. For the world's thread: the array can
		 * move.
		 */
		hknpMotionPropertiesId_Handle AddEntry(const hknpMotionProperties& a_properties)
		{
			using func_t = hknpMotionPropertiesId_Handle* (*)(hknpMotionPropertiesLibrary*, hknpMotionPropertiesId_Handle*, const hknpMotionProperties&);
			static REL::Relocation<func_t> func{ REL::RelocationID(186042, 2257785) };  // VR: tested
			hknpMotionPropertiesId_Handle  result{ 0xFFFF };
			func(this, &result, a_properties);
			return result;
		}

		/**
		 * Copies a_properties over an entry and tells the world. The step reads the library, so every motion with this ID has
		 * them from the next step on.
		 */
		void UpdateEntry(hknpMotionPropertiesId_Handle a_id, const hknpMotionProperties& a_properties)
		{
			using func_t = decltype(&hknpMotionPropertiesLibrary::UpdateEntry);
			static REL::Relocation<func_t> func{ REL::RelocationID(1222540, 2257786) };  // VR: tested
			return func(this, a_id, a_properties);
		}

		// members
		hkSignal1<hknpMotionPropertiesId_Handle>                                entryAddedSignal;     // 10
		hkSignal1<hknpMotionPropertiesId_Handle>                                entryModifiedSignal;  // 18
		hkSignal1<hknpMotionPropertiesId_Handle>                                entryRemovedSignal;   // 20
		hkFreeListArray<hknpMotionProperties, hknpMotionPropertiesId_Handle, 8> entries;              // 28
	};
	static_assert(sizeof(hknpMotionPropertiesLibrary) == 0x40);
}
