#pragma once

// hknpBodyCinfo — Body creation info for hknpWorld::CreateBody()
//
// This struct configures all properties of a new physics body before creation.
// Fill it out, then pass to hknpWorld::CreateBody().
//
// CRITICAL: For non-static bodies, you MUST allocate a motion first:
//   cinfo.motionId = { world->AllocateMotion() };
//   Without this, the body has no motion slot and behavior is undefined.
//
// CRITICAL: Set userData = 0 for custom bodies (hand colliders, etc.)
//   FOIslandActivationListener dereferences userData unconditionally.
//   If it's garbage, the game crashes.
//
// Motion property presets:
//   STATIC (0)    — never moves, no gravity, no collision response
//   DYNAMIC (1)   — full simulation with gravity
//   KEYFRAMED (2) — position controlled externally (VR tracking), no gravity
//
// Layout verified via Ghidra decompilation of constructor at VR 0x141561dd0
// and initFromCinfo at VR 0x1415616f0 (reads shape from offset 0x00).
//
// Usage:
//   RE::hknpBodyCinfo cinfo;
//   cinfo.shape = myShape;
//   cinfo.motionId = { world->AllocateMotion() };
//   cinfo.qualityId = 0xFF;  // the default of its kind; the motion's creation info has the motion properties
//   cinfo.position = { x * BS_TO_HK_SCALE, y * BS_TO_HK_SCALE, z * BS_TO_HK_SCALE, 0 };
//   cinfo.userData = 0;  // MUST be 0 or valid pointer!
//   auto bodyId = world->CreateBody(cinfo);

#include "RE/Havok/hkRefPtr.h"
#include "RE/Havok/hkVector4.h"
#include "RE/Havok/hknpBodyId.h"
#include "RE/Havok/hknpCollisionFlags.h"
#include "RE/Havok/hknpMaterialId.h"
#include "RE/Havok/hknpShape.h"

namespace RE
{
	struct hknpMotionIdBaseDiscriminant
	{};

	struct hknpMotionPropertiesIdBaseDiscriminant
	{};

	struct hknpBodyQualityIdDiscriminant;

	/// Motion ID handle — indexes into the world's motion array.
	/// 0 = the world's static motion: a static body's. 0x7FFFFFFF (the cinfo constructor's) is no motion and no
	/// auto-assign: createBody hands any ID but 0 to addBodyToMotion unchecked, which crashes on it.
	struct hknpMotionId :
		public hkHandle<std::uint32_t, 0x7FFF'FFFF, hknpMotionIdBaseDiscriminant>
	{
	public:
	};
	static_assert(sizeof(hknpMotionId) == 0x4);

	/// Motion properties ID — selects the physics behavior preset.
	/// Lower byte is the preset index:
	///   0 = STATIC  (no velocity allowed)
	///   1 = DYNAMIC (gravity, solver-driven)
	///   2 = KEYFRAMED (externally driven, no gravity — for VR controllers)
	///   3 = FROZEN  (high damping, no gravity)
	///   4 = DEBRIS  (dynamic with aggressive deactivation)
	/// 0xFFFF = none: a new motion gets DYNAMIC.
	struct hknpMotionPropertiesId_Handle :
		public hkHandle<std::uint16_t, 0xFFFF, hknpMotionPropertiesIdBaseDiscriminant>
	{
	public:
	};
	static_assert(sizeof(hknpMotionPropertiesId_Handle) == 0x2);

	/// Body quality ID — affects solver iteration count for this body.
	/// 0xFF = default quality.
	struct hknpBodyQualityId :
		public hkHandle<std::uint8_t, 0xFF, hknpBodyQualityIdDiscriminant>
	{
	public:
	};
	static_assert(sizeof(hknpBodyQualityId) == 0x1);

	/// hknpBodyCinfo — all parameters needed to create a physics body.
	///
	/// Memory layout: 0x60 bytes. Constructor at REL::ID(718403) initializes
	/// defaults (identity quaternion, auto-assign IDs, zero position).
	struct hknpBodyCinfo
	{
	public:
		/// Default constructor — sets safe defaults.
		/// After construction: no shape, a body ID that the world chooses, the default quality, identity orientation, zero
		/// position, and a motionId of none, with which CreateBody crashes: set it (see motionId).
		hknpBodyCinfo()
		{
			typedef hknpBodyCinfo*         func_t(hknpBodyCinfo*);
			static REL::Relocation<func_t> func{ REL::RelocationID(718403, 2255967) };
			func(this);
		}

		// Layout verified via Ghidra decompilation of constructor (VR 0x141561dd0)
		// and initFromCinfo (VR 0x1415616f0) which reads shape from offset 0x00.

		// members
		const hknpShape* shape;     // 00 — collision shape (raw pointer, NOT ref-counted here)
		hknpBodyId       bodyId;    // 08 — 0x7FFFFFFF = auto-assign (default)
		hknpMotionId     motionId;  // 0C — motion slot index: CreateMotion's for a moving body, 0 for a static one
		// RENAMED: was motionPropertiesId. To make a body keyframed, set the preset in its motion's creation info (hknpMotionCinfo) or call
		// hknpBSWorld::SetBodyKeyframed. MOVED: qualityId was the name of the byte at 0x50, which is spuFlags.
		std::uint8_t       qualityId;                   // 10 — an index into the world's quality library, 0xFF = 0 for a static body, 3 for another
		hknpMaterialId     materialId;                  // 12 — physics material (friction/restitution)
		std::uint32_t      collisionFilterInfo;         // 14 — collision layer bits
		hknpCollisionFlags flags;                       // 18 — the body's own flags; the low four bits are the engine's
		float              collisionLookAheadDistance;  // 1C — CCD look-ahead distance
		const char*        name;                        // 20 — debug name string (can be nullptr)
		std::uintptr_t     userData;                    // 28 — user data (SET TO 0 for custom bodies!)
		hkVector4f         position;                    // 30 — world-space position (Havok coordinates)
		hkVector4f         orientation;                 // 40 — quaternion {x,y,z,w}, identity = {0,0,0,1}
		std::uint8_t       spuFlags;                    // 50
		std::uint8_t       pad51[7];                    // 51
		// RENAMED: was reserved58.
		std::uint64_t localFrame;  // 58 — a counted hkLocalFrame*, don't touch
	};
	static_assert(sizeof(hknpBodyCinfo) == 0x60);
}
