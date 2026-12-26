#pragma once

// hknpMotion — Havok 2014 (New Physics) motion data
//
// Each motion lives in a flat array inside hknpWorld (world+0xE0, stride 0x80).
// Motions store the actual world-space position, orientation, and velocity of bodies.
// Multiple bodies can share one motion (compound objects).
//
// Key insight: body position is NOT at body+0x00 (that's AABB data).
// Real position lives here in the motion struct at offset +0x00.
//
// Motion index 0 is the "shared static motion" — all static bodies point here.
// Dynamic/keyframed bodies have their own motion slot (allocated via AllocateMotion()).
//
// Offsets RE'd via Ghidra on Fallout4VR.exe.unpacked.exe.
// Confirmed by reading actual motion data in HIGGS-FO4VR contact detection.
//
// Coordinate space: all positions/velocities are in Havok space (1 unit = 70 game units).
// Use HavokUtils::kHavokScale (1/70) to convert to game space.
//
// Usage:
//   // Get motion for a body
//   auto* motionArray = *reinterpret_cast<uint8_t**>(
//       reinterpret_cast<uintptr_t>(hknpWorld) + 0xE0);
//   auto* motion = reinterpret_cast<RE::hknpMotion*>(
//       motionArray + body.motionIndex * sizeof(RE::hknpMotion));
//
//   // Read world position (Havok space)
//   float worldX = motion->position.x;  // multiply by 70.0 for game units
//
//   // Read velocity
//   float speed = motion->linearVelocity.Length();
//
//   // Whether a body is active (not sleeping) is a flag of the body: hknpCollisionFlagsEnum::kIsActive

#include "RE/Havok/hkBaseTypes.h"
#include "RE/Havok/hkMatrix3.h"
#include "RE/Havok/hkSimdFloat.h"
#include "RE/Havok/hkVector4.h"
#include "RE/Havok/hknpBodyId.h"

namespace RE
{
	class hkAabb;
	class hkIntSpaceUtil;
	class hknpShape;
	class hknpSimulationThreadContext;
	class hknpWorld;
	struct hknpBody;
	struct hknpBodyQuality;
	struct hknpSolverInfo;

	/// hknpMotion — per-motion data stored in the world's motion array.
	///
	/// Memory layout: 0x80 bytes per motion (stride confirmed via Ghidra).
	/// The motion array is at hknpWorld+0xE0.
	///
	/// Motion index 0 is reserved for the "shared static motion" (all static
	/// bodies reference this). Custom bodies need their own motion slot
	/// allocated with hknpWorld::AllocateMotion().
	/// Ghidra-verified layout (2026-03-22), confirmed against FRIK GrabConstraint.h
	/// (MOTION_PACKED_INERTIA_OFFSET = 0x20) and Hand.h (body+0x30 = translation).
	///
	/// IMPORTANT: Velocities are at +0x40/+0x50, NOT at +0x20/+0x30.
	/// +0x20 is packed inverse inertia (int16[4]), not velocity!
	///
	///   +0x00  hkVector4f  COM position (world-space, Havok coords)
	///   +0x10  hkVector4f  orientation quaternion (x, y, z, w)
	///   +0x20  int16[4]    packed inverse inertia [invInertiaX, Y, Z, invMass]
	///   +0x28  uint32      firstBodyId
	///   +0x2C  uint32      solverId (0x7FFFFFFF while the motion isn't active)
	///   +0x30  hkHalf[3]   linearVelocityCage
	///   +0x36  hkHalf      integrationFactor
	///   +0x38  uint16      motionPropertiesId (2=KEYFRAMED)
	///   +0x3A  hkHalf      maxLinearAccelerationDistancePerStep
	///   +0x3C  hkHalf      maxRotationToPreventTunneling
	///   +0x3E  uint8       cellIndex
	///   +0x3F  uint8       spaceSplitterWeight
	///   +0x40  hkVector4f  LINEAR VELOCITY (world-space, Havok units/sec)
	///   +0x50  hkVector4f  ANGULAR VELOCITY (body-local, 2x scaled)
	///   +0x60  hkVector4f  previousStepLinearVelocity (SDK hknpPatches.cxx:1334)
	///   +0x70  hkVector4f  previousStepAngularVelocity (SDK hknpPatches.cxx:1335)
	struct hknpMotion
	{
	public:
		// +0x00: World-space position (Havok coordinates, divide by kHavokScale for game units).
		// This is the CENTER OF MASS position, not necessarily the visual origin.
		// w is the mass factor: RebuildMotionMassProperties multiplies the shapes' mass by it, and SetBodyMass sets it.
		hkVector4f position;  // 00

		// +0x10: Orientation quaternion (x, y, z, w).
		// Normalized quaternion representing the body's current rotation.
		hkVector4f orientation;  // 10

		// +0x20: Packed inverse inertia (NOT velocity — velocity is at +0x40!).
		// int16[4]: invInertiaX, invInertiaY, invInertiaZ, invMass.
		// FRIK GrabConstraint.h confirms: MOTION_PACKED_INERTIA_OFFSET = 0x20.
		std::int16_t packedInverseInertia[4];  // 20

		// +0x28: First body ID that references this motion.
		std::uint32_t firstBodyId;  // 28

		// +0x2C: its place among the active motions the solver handles; 0x7FFFFFFF without one.
		// RENAMED: was deactivationListIndex.
		std::uint32_t solverId;  // 2C

		// +0x30: the velocity the collision look-ahead was made for.
		// RENAMED: the eight bytes were internalData.
		hkHalf linearVelocityCage[3];  // 30
		hkHalf integrationFactor;      // 36

		// +0x38: Motion properties ID — determines physics behavior preset.
		// 0=STATIC, 1=DYNAMIC, 2=KEYFRAMED, 3=FROZEN
		std::uint16_t motionPropertiesId;  // 38

		// +0x3A: how far a step may move the body beyond what its velocity asks; hknpWorld::SetBodyCollisionLookAheadDistance sets it.
		// RENAMED: was maxLinearVelocity. The speed limits are in the world's motion properties: hknpMotionProperties::maxLinearSpeed
		// and maxAngularSpeed, at motionPropertiesId in hknpWorld::motionPropertiesLibrary.
		hkHalf maxLinearAccelerationDistancePerStep;  // 3A

		// +0x3C: how far a step may turn the body.
		// RENAMED: was maxAngularVelocity.
		hkHalf maxRotationToPreventTunneling;  // 3C

		// RENAMED: cellIndex was deactivationState, spaceSplitterWeight was activationTickCounter. Whether a body sleeps is in its flags:
		// hknpCollisionFlagsEnum::kIsActive, or bhkWorld::IsActive for an object.
		std::uint8_t cellIndex;            // 3E - the cell of the solver's grid it is in
		std::uint8_t spaceSplitterWeight;  // 3F

		// +0x40: LINEAR VELOCITY in Havok space (units/second).
		// For keyframed bodies, this is set via ComputeHardKeyFrame() each frame.
		// WARNING: This is at +0x40, NOT +0x20 (which is packed inertia).
		hkVector4f linearVelocity;  // 40

		// +0x50: ANGULAR VELOCITY (body-local frame, 2x scaled, radians/second).
		// For grabbed objects, set to zero to prevent gyroscope spinning.
		// WARNING: This is at +0x50, NOT +0x30.
		hkVector4f angularVelocity;  // 50

		// +0x60: Previous physics step's linear velocity (world-space, Havok units/sec).
		// Used by predictBodyTransform for sub-step interpolation: small dt uses this
		// (previous step), large dt uses current linearVelocity at +0x40.
		// Initialized to zero (no previous step at creation). Updated by the solver
		// during physics step, NOT by user-facing SetBodyLinearVelocity.
		// Name confirmed by Havok SDK hknpPatches.cxx line 1334: "previousStepLinearVelocity"
		hkVector4f previousStepLinearVelocity;  // 60

		// +0x70: Previous physics step's angular velocity (body-local, 2x scaled).
		// Used by predictBodyTransform for sub-step interpolation alongside +0x60.
		// Ghidra-verified 2026-03-31: MULPS xmmword ptr [RBX+0x70] in predictBodyTransform
		// proves this is a single 16-byte SIMD vector, NOT 4 independent scalar fields.
		//
		// IMPORTANT: The previous names here (spaceSplitterWeight, maxLinearAcceleration,
		// maxRotationToPreventTunneling, timeFactor) belong to hknpMotionProperties —
		// a DIFFERENT Havok struct. They were incorrectly placed in hknpMotion.
		// Name confirmed by Havok SDK hknpPatches.cxx line 1335: "previousStepAngularVelocity"
		hkVector4f previousStepAngularVelocity;  // 70

		/**
		 * The matrix that turns a change of velocity wanted at a point of the world into the impulse for it.
		 */
		void BuildEffMassMatrixAt(const hkVector4f& a_point, hkMatrix3f& a_matrix) const
		{
			using func_t = decltype(&hknpMotion::BuildEffMassMatrixAt);
			static REL::Relocation<func_t> func{ REL::RelocationID(24447, 2258606) };  // VR: checked
			return func(this, a_point, a_matrix);
		}

		/**
		 * The angular velocity in the world's axes; the member angularVelocity is in the body's own.
		 */
		void GetAngularVelocity(hkVector4f& a_velocity) const
		{
			using func_t = decltype(&hknpMotion::GetAngularVelocity);
			static REL::Relocation<func_t> func{ REL::RelocationID(733049, 2258597) };  // VR: checked
			return func(this, a_velocity);
		}

		/**
		 * The inverse of the inertia in the world's axes.
		 */
		void GetInverseInertiaWorld(hkMatrix3f& a_inertia) const
		{
			using func_t = decltype(&hknpMotion::GetInverseInertiaWorld);
			static REL::Relocation<func_t> func{ REL::RelocationID(1012269, 2258595) };  // VR: checked
			return func(this, a_inertia);
		}

		/**
		 * Takes back the part of the last step after a_fraction: hknpWorld::ReintegrateBody does it and moves the bodies.
		 */
		void Reintegrate(const hkSimdFloat32& a_fraction, const hkSimdFloat32& a_deltaTime)
		{
			using func_t = decltype(&hknpMotion::Reintegrate);
			static REL::Relocation<func_t> func{ REL::RelocationID(822946, 2258605) };  // VR: checked
			return func(this, a_fraction, a_deltaTime);
		}

		/**
		 * Sets the angular velocity from one in the world's axes. It doesn't wake the body: hknpWorld has a setter that does.
		 */
		void SetAngularVelocity(const hkVector4f& a_velocity)
		{
			using func_t = decltype(&hknpMotion::SetAngularVelocity);
			static REL::Relocation<func_t> func{ REL::RelocationID(1462033, 2258602) };  // VR: checked
			return func(this, a_velocity);
		}

		/**
		 * Gives the body the impulse at a point of the world that makes the point move with a_velocity.
		 */
		void SetPointVelocity(const hkVector4f& a_velocity, const hkVector4f& a_point)
		{
			using func_t = decltype(&hknpMotion::SetPointVelocity);
			static REL::Relocation<func_t> func{ REL::RelocationID(79963, 2258601) };  // VR: checked
			return func(this, a_velocity, a_point);
		}

		/**
		 * Sets the velocities so that a_point of the world moves with a_linear while the body turns with a_angular.
		 */
		void SetVelocities(const hkVector4f& a_linear, const hkVector4f& a_angular, const hkVector4f& a_point)
		{
			using func_t = decltype(&hknpMotion::SetVelocities);
			static REL::Relocation<func_t> func{ REL::RelocationID(664114, 2258603) };  // VR: checked
			return func(this, a_linear, a_angular, a_point);
		}

		/**
		 * The world velocity of a world-space point of the body, its spin included. Havok units.
		 */
		void getPointVelocity(const hkVector4f& a_point, hkVector4f& a_velocity) const
		{
			using func_t = decltype(&hknpMotion::getPointVelocity);
			static REL::Relocation<func_t> func{ REL::RelocationID(1517161, 2258598) };  // VR: tested
			return func(this, a_point, a_velocity);
		}
	};
	static_assert(sizeof(hknpMotion) == 0x80);

	/// Helper: stride between motions in the world's motion array.
	/// Use this when doing pointer arithmetic on the raw motion array.
	inline constexpr std::size_t kHknpMotionStride = 0x80;

	/// Helper: stride between bodies in the world's body array.
	inline constexpr std::size_t kHknpBodyStride = 0x90;

	/**
	 * How the engine moves motions and their bodies on: the last part of a step.
	 */
	namespace hknpMotionUtil
	{
		/**
		 * Moves and turns a motion for a time: the angular velocity is in the body's axes, as the member is.
		 */
		inline void IntegrateMotionTransform(const hkVector4f& a_linearVelocity, const hkVector4f& a_angularVelocity, const hkSimdFloat32& a_deltaTime, hknpMotion* a_motion)
		{
			using func_t = decltype(&IntegrateMotionTransform);
			static REL::Relocation<func_t> func{ REL::RelocationID(210141, 2258637) };  // VR: checked
			return func(a_linearVelocity, a_angularVelocity, a_deltaTime, a_motion);
		}

		/**
		 * Puts a body where its motion is, and gives it the box the next broadphase uses.
		 */
		inline void UpdateBodyAfterMotionIntegration(hknpWorld* a_world, hknpBodyId a_bodyId)
		{
			using func_t = decltype(&UpdateBodyAfterMotionIntegration);
			static REL::Relocation<func_t> func{ REL::RelocationID(901006, 2258638) };  // VR: checked
			return func(a_world, a_bodyId);
		}

		/**
		 * The box of the shape where the body will be after a_deltaTime at its velocity.
		 */
		inline void CalcFutureAabb(const hknpBody& a_body, const hknpShape* a_shape, const hknpMotion& a_motion, const hkSimdFloat32& a_deltaTime, hkAabb* a_box)
		{
			using func_t = decltype(&CalcFutureAabb);
			static REL::Relocation<func_t> func{ REL::RelocationID(226922, 2258633) };  // VR: checked
			return func(a_body, a_shape, a_motion, a_deltaTime, a_box);
		}

		/**
		 * The transforms and boxes of the active bodies after the solver, on the physics' threads: the end of the solve, for a
		 * batch of bodies at a time.
		 */
		inline void UpdateAllBodies(hknpSimulationThreadContext* a_context, const hknpBodyId* a_bodyIds, std::int32_t a_numBodies, hknpBody* a_bodies, hknpMotion* a_motions, const hknpBodyQuality* a_qualities, const hknpSolverInfo& a_solverInfo, const hkIntSpaceUtil& a_intSpaceUtil)
		{
			using func_t = decltype(&UpdateAllBodies);
			static REL::Relocation<func_t> func{ REL::RelocationID(472788, 2258639) };  // VR: checked
			return func(a_context, a_bodyIds, a_numBodies, a_bodies, a_motions, a_qualities, a_solverInfo, a_intSpaceUtil);
		}
	}
}
