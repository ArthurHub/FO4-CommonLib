#pragma once

// hknpConstraintCinfo — Creation info for physics constraints
//
// Constraints connect two bodies with a physical relationship (hinge, ball-socket,
// ragdoll limits, etc.). This struct is passed to hknpWorld::CreateConstraint().
//
// FO4/FO4VR uses the OLD Havok (hkp*) constraint data classes wrapped in the
// new hknp world. The constraintData pointer must be one of:
//   - hkpBallAndSocketConstraintData  (0x70 bytes) — simplest, single pivot point
//   - hkpRagdollConstraintData        (0x1A0 bytes) — twist/cone/plane limits
//   - hkpHingeConstraintData          — single-axis rotation
//   - hkpLimitedHingeConstraintData   — hinge with angle limits
//   - hkpFixedConstraintData          — rigid weld (no relative motion)
//   - hkpStiffSpringConstraintData    — distance constraint
//   - hkpPrismaticConstraintData      — sliding joint
//   - hknpBreakableConstraintData     — wrapper that breaks under force
//   - hknpMalleableConstraintData     — soft constraint
//
// For HIGGS-style grab mechanics (6-DOF grab):
//   Use hkpBallAndSocketConstraintData with the grab point as pivot.
//   The grabbed object stays DYNAMIC, the hand body stays KEYFRAMED.
//   The constraint tethers them, so the object swings naturally and
//   collides with the world while held.
//
// RE'd from hknpWorld::createConstraint at 0x1415469b0 and
// hknpConstraint::init at 0x1417e39c0 (Fallout4VR.exe.unpacked.exe).
//
// Usage:
//   // Create a ball-and-socket constraint for grab
//   auto* data = createBallAndSocketData(pivotA, pivotB);  // see below
//
//   RE::hknpConstraintCinfo cinfo;
//   cinfo.constraintData = data;
//   cinfo.bodyIdA = handBodyId.value;
//   cinfo.bodyIdB = objectBodyId.value;
//   cinfo.flags = 0;
//   uint32_t constraintId = world->CreateConstraint(cinfo);
//
//   // Later: destroy it
//   world->DestroyConstraints(&constraintId, 1);

#include "RE/Bethesda/bhkCharacterController.h"
#include "RE/Havok/hkBaseTypes.h"
#include "RE/Havok/hkMemoryRouter.h"
#include "RE/Havok/hkRefPtr.h"
#include "RE/Havok/hkVector4.h"
#include "RE/Havok/hknpBodyId.h"
#include "RE/Havok/hknpConstraintId.h"
#include "RE/Havok/hkpConstraintAtom.h"

namespace RE
{
	class hkTransformf;
	class hkpConstraintData;
	class hkpConstraintMotor;
	class hkpParametricCurve;

	/// hknpConstraintCinfo — parameters for creating a constraint between two bodies.
	///
	/// Memory layout: 0x18 bytes (confirmed via Ghidra RE).
	/// Passed by reference to hknpWorld::CreateConstraint().
	struct hknpConstraintCinfo
	{
	public:
		/// Polymorphic constraint data object (hkpBallAndSocketConstraintData, etc.)
		/// Must be ref-counted (inherits hkReferencedObject). The world takes a reference,
		/// so you can release yours after CreateConstraint returns.
		hkpConstraintData* constraintData;  // 00

		/// Body ID of the first body in the constraint pair.
		/// For grab: this is typically the hand/controller body (KEYFRAMED).
		std::uint32_t bodyIdA;  // 08

		/// Body ID of the second body in the constraint pair.
		/// For grab: this is the object being grabbed (DYNAMIC).
		std::uint32_t bodyIdB;  // 0C

		/// Bits of hknpConstraint::FlagsEnum, copied to the constraint. Typically 0.
		std::uint8_t flags;  // 10

		std::uint8_t pad11[7];  // 11
	};
	static_assert(sizeof(hknpConstraintCinfo) == 0x18);

	/// hknpConstraint — runtime constraint stored in the world's constraint array.
	///
	/// Memory layout: 0x38 bytes (stride in constraint array at hknpWorld+0x128).
	/// Created by hknpWorld::CreateConstraint, destroyed by DestroyConstraints.
	/// You typically don't construct these directly — they're managed by the world.
	struct hknpConstraint
	{
	public:
		enum class FlagsEnum : std::uint8_t
		{
			kNoFlags = 0,
			kIsExportable = 1u << 0,
			kIsImmediate = 1u << 1,
			kIsDisabled = 1u << 2,
			kIsDestructionInternal = 1u << 3,
			kAutoRemoveOnDestructionReset = 1u << 4,
			kAutoRemoveOnDestruction = 1u << 5,
			kRaiseConstraintForceEvents = 1u << 6,
			kRaiseConstraintForceExceededEvents = 1u << 7
		};

		/**
		 * Fills the constraint from a_cinfo, as hknpWorld::CreateConstraint does for its row: takes a reference to the
		 * constraint data (releasing the one it held), copies the bodies and a_id, and allocates the solver's runtime
		 * buffer from the thread's Havok heap when the data needs one.
		 */
		void Init(const hknpConstraintCinfo& a_cinfo, hknpConstraintId a_id)
		{
			using func_t = decltype(&hknpConstraint::Init);
			static REL::Relocation<func_t> func{ REL::RelocationID(269044, 2258787) };  // VR: tested
			func(this, a_cinfo, a_id);
		}

		/**
		 * The game's deleting destructor: frees the runtime buffer to the thread's Havok heap, releases constraintData,
		 * and frees the constraint itself (0x38 bytes, Havok heap) when bit 0 of a_flags is set.
		 */
		void Destroy(std::uint32_t a_flags)
		{
			using func_t = decltype(&hknpConstraint::Destroy);
			static REL::Relocation<func_t> func{ REL::RelocationID(1273873, 2255806) };  // VR: tested
			func(this, a_flags);
		}

		std::uint32_t      bodyIdA;         // 00 — first body
		std::uint32_t      bodyIdB;         // 04 — second body
		hkpConstraintData* constraintData;  // 08 — ref-counted constraint data
		std::uint32_t      constraintId;    // 10 — ID returned by CreateConstraint
		std::uint16_t      immediateId;     // 14 — for a constraint made for one step, its ID there; 0xFFFF otherwise
		std::uint8_t       flags;           // 16 — bit 0x04 = disabled
		std::uint8_t       constraintType;  // 17 — type from constraintData vtable
		void*              atomChainPtr;    // 18 — pointer to constraint atom chain
		std::uint16_t      schemaSize;      // 20 — Jacobian schema workspace size
		std::int16_t       sizeOfSchemas;   // 22 — from hkpConstraintInfo.m_sizeOfSchemas (Ghidra-verified)
		std::uint8_t       pad24;           // 24
		std::uint8_t       pad25;           // 25
		std::int16_t       runtimeSize;     // 26 — solver runtime data size
		void*              runtimeData;     // 28 — allocated solver runtime buffer
		std::uint64_t      pad30;           // 30
	};
	static_assert(sizeof(hknpConstraint) == 0x38);

	// =========================================================================
	// Constraint Data Types
	//
	// These are the OLD Havok (hkp*) constraint data classes. FO4 uses them
	// directly inside the hknp world. They inherit hkReferencedObject and have
	// a vtable for the solver.
	//
	// You typically don't construct these via C++ new — use the Havok allocator
	// through TLS (see the pattern in the decompiled code). However, you CAN
	// allocate them on the Havok heap and set fields manually.
	// =========================================================================

	/// hkpConstraintData — abstract base class for all constraint data types.
	///
	/// All concrete constraint data inherit this. The vtable determines the
	/// constraint solver behavior.
	///
	/// Key vtable methods:
	///   +0x20: GetType() — returns constraint type enum
	///   +0x28: GetConstraintInfo() — fills in solver atom info
	///   +0x90: GetRuntimeSize() — solver runtime buffer size
	///   +0xC0: GetWrappedData() — for compound types (0x0C, 0x0D)
	class hkpConstraintData
	{
	public:
		/// Constraint type enum (from vtable+0x20 GetType() return value).
		/// These identify which solver algorithm to use.
		enum class ConstraintType : std::uint8_t
		{
			kBallAndSocket = 0,  ///< Ball-and-socket (3 DOF rotation free)
			kHinge = 1,          ///< Single-axis hinge
			kLimitedHinge = 2,   ///< Hinge with angle limits
			kPrismatic = 6,      ///< Sliding joint
			kRagdoll = 7,        ///< Ragdoll (cone + twist + plane limits)
			kStiffSpring = 8,    ///< Fixed-distance spring
			kFixed = 0x17,       ///< Rigid weld (no relative motion)
			kBreakable = 0xC,    ///< Breakable wrapper (compound type)
			kMalleable = 0xD,    ///< Soft/malleable wrapper (compound type)
		};

		/**
		 * Sums what the solver needs for a run of atoms into a_infoOut, a 0x20-byte hkpConstraintData::ConstraintInfo
		 * (a_atoms at +10, a_sizeOfAllAtoms at +18): a getConstraintInfo override calls it on its own atoms, as the
		 * ball-and-socket's does with (this + 0x20, 0x50). Unavailable on 1.10.984 and 1.11.x: they keep the function, but
		 * the Address Library has no ID for it, so the call stops with the missing-ID box.
		 */
		static void GetConstraintInfoUtils(const void* a_atoms, std::int32_t a_sizeOfAllAtoms, void* a_infoOut)
		{
			using func_t = decltype(&hkpConstraintData::GetConstraintInfoUtils);
			static REL::Relocation<func_t> func{ REL::VariantID(1108443, 0, 0x1A4AD20) };  // VR: tested
			return func(a_atoms, a_sizeOfAllAtoms, a_infoOut);
		}

		// members (hkReferencedObject base)
		void*         vtable;            // 00
		std::uint32_t refCountAndFlags;  // 08 — lower 16 bits = ref count
		std::uint16_t pad0C;             // 0C
		std::uint16_t pad0E;             // 0E
		std::uint64_t userData;          // 10 — constraint user data (often 0)
	};
	static_assert(sizeof(hkpConstraintData) == 0x18);

	/**
	 * Havok's helpers over constraint datas.
	 */
	struct hkpConstraintDataUtils
	{
	public:
		/**
		 * Copies a constraint's two pivots, each in its body's space, for a ball-and-socket, hinge, limited hinge,
		 * ragdoll, fixed or deformable fixed data; any other type fails and gives zeros.
		 */
		static hkResult GetConstraintPivots(const hkpConstraintData* a_data, hkVector4f& a_pivotA, hkVector4f& a_pivotB)
		{
			using func_t = decltype(&hkpConstraintDataUtils::GetConstraintPivots);
			static REL::Relocation<func_t> func{ REL::VariantID(873308, 2259185, 0x18428A0) };  // VR: tested
			return func(a_data, a_pivotA, a_pivotB);
		}
	};

	/// hkpBallAndSocketConstraintData — simple ball-and-socket (spherical) joint.
	///
	/// Memory layout: 0x70 bytes (confirmed via constructor at VR 0x1419af690).
	///
	/// The simplest constraint type. Connects two bodies at a shared pivot point
	/// with all 3 rotation axes free. Perfect for HIGGS-style grab mechanics:
	/// the grabbed object can rotate freely around the grab point.
	///
	/// Pivot points are in each body's LOCAL space. When the constraint is
	/// active, the solver tries to keep both pivots at the same world position.
	///
	/// Usage:
	///   // Construct on Havok heap memory (0x70 bytes): the constructor sets the vtable
	///   auto* data = new (memory) RE::hkpBallAndSocketConstraintData();
	///   data->SetInBodySpace(grabPointInHandLocalSpace, grabPointInObjectLocalSpace);  // +0x30, +0x40
	///
	/// For grab: pivotA is typically {0,0,0} (hand center), pivotB is the
	/// grab point transformed into the object's local space.
	///
	/// VR addresses:
	///   Constructor: 0x1419af690
	///   SetPivots:   0x1419af6e0
	///   Vtable:      0x142e17a58
	struct hkpBallAndSocketConstraintData : public hkpConstraintData
	{
	public:
		struct Atoms
		{
		public:
			// members
			hkpSetLocalTranslationsConstraintAtom pivots;              // 00
			hkpSetupStabilizationAtom             setupStabilization;  // 30
			hkpBallSocketConstraintAtom           ballSocket;          // 40
		};
		static_assert(sizeof(Atoms) == 0x50);

		// CHANGED: the engine's constructor (vtable, a reference count of 1, zero pivots). The struct is no longer an
		// aggregate: `hkpBallAndSocketConstraintData d{}` runs it instead of zero-filling, and designated initializers
		// don't compile. Code that set the vtable by hand can drop that; set the pivots after constructing.
		hkpBallAndSocketConstraintData() { ctor(); }

		// Sets the two pivots, each in its own body's space. The engine's own is inline in 1.10.984 and later.
		void SetInBodySpace(const hkVector4f& a_pivotA, const hkVector4f& a_pivotB) noexcept
		{
			pivotA = a_pivotA;
			pivotB = a_pivotB;
		}

		// Atoms data (solver atoms start at +0x18 in base, but with alignment)
		std::uint8_t atomData[0x18];  // 18 — solver atom header (bridge atom type=3, etc.)

		/// Pivot point in body A's local space (hkVector4f).
		/// For grab: the point on the hand where the grab connects.
		/// Typically {0,0,0,0} for grabbing at hand center.
		hkVector4f pivotA;  // 30

		/// Pivot point in body B's local space (hkVector4f).
		/// For grab: the point on the grabbed object where contact was made,
		/// transformed into the object's local coordinate frame.
		hkVector4f pivotB;  // 40

		// Remaining atom/solver data
		std::uint8_t pad50[0x20];  // 50

	private:
		hkpBallAndSocketConstraintData* ctor()
		{
			using func_t = decltype(&hkpBallAndSocketConstraintData::ctor);
			static REL::Relocation<func_t> func{ REL::RelocationID(404219, 2261961) };  // VR: tested
			return func(this);
		}
	};
	static_assert(sizeof(hkpBallAndSocketConstraintData) == 0x70);

	/**
	 * A hinge with angle limits, a motor and friction: its atoms in Havok's order. Make it with its constructor on
	 * memory from Havok's heap; the world takes a reference when hknpWorld::CreateConstraint gets it.
	 */
	struct hkpLimitedHingeConstraintData : public hkpConstraintData
	{
	public:
		struct Atoms
		{
		public:
			enum class Axis : std::int32_t
			{
				kAxle = 0,
				kPerpToAxle1 = 1,
				kPerpToAxle2 = 2
			};

			// members
			hkpSetLocalTransformsConstraintAtom transforms;          // 000
			hkpSetupStabilizationAtom           setupStabilization;  // 090
			hkpAngMotorConstraintAtom           angMotor;            // 0A0
			hkpAngFrictionConstraintAtom        angFriction;         // 0C8
			hkpAngLimitConstraintAtom           angLimit;            // 0D8
			hkp2dAngConstraintAtom              ang2d;               // 0E8
			hkpBallSocketConstraintAtom         ballSocket;          // 0F8
		};
		static_assert(sizeof(Atoms) == 0x110);

		hkpLimitedHingeConstraintData() { ctor(); }

		/**
		 * Sets both bodies' frames from a pivot and a hinge axis in world space, given the bodies' transforms.
		 */
		void SetInWorldSpace(const hkTransformf& a_bodyA, const hkTransformf& a_bodyB, const hkVector4f& a_pivot, const hkVector4f& a_axis)
		{
			using func_t = decltype(&hkpLimitedHingeConstraintData::SetInWorldSpace);
			static REL::Relocation<func_t> func{ REL::VariantID(554221, 2261900, 0x19ACD90) };  // VR: tested
			return func(this, a_bodyA, a_bodyB, a_pivot, a_axis);
		}

		/**
		 * Gives the hinge a_motor, which it holds a reference to, and gives back the old one's. Null takes the motor away.
		 */
		void SetMotor(hkpConstraintMotor* a_motor)
		{
			using func_t = decltype(&hkpLimitedHingeConstraintData::SetMotor);
			static REL::Relocation<func_t> func{ REL::RelocationID(526598, 2261901) };  // VR: checked
			return func(this, a_motor);
		}

		// Turns the motor on or off, and friction the other way; clears a_runtime (0x20 bytes) when it isn't null.
		void SetMotorEnabled(void* a_runtime, bool a_enabled)
		{
			using func_t = decltype(&hkpLimitedHingeConstraintData::SetMotorEnabled);
			static REL::Relocation<func_t> func{ REL::RelocationID(1310652, 2261902) };  // VR: tested
			return func(this, a_runtime, a_enabled);
		}

		// members
		std::uint64_t pad18;                   // 18
		std::uint16_t transformsType;          // 20 - the atoms' types are Havok's hkpConstraintAtom::AtomType
		std::uint8_t  pad22[0xE];              // 22
		hkVector4f    transformA[4];           // 30 - body A's frame: rotation columns, then the pivot
		hkVector4f    transformB[4];           // 70 - body B's
		std::uint16_t stabilizationType;       // B0
		bool          stabilizationEnabled;    // B2
		std::uint8_t  padB3;                   // B3
		float         maxLinearImpulse;        // B4
		float         maxAngularImpulse;       // B8
		float         maxStabilizationAngle;   // BC
		std::uint16_t motorType;               // C0
		bool          motorEnabled;            // C2
		std::uint8_t  motorAxis;               // C3
		std::int16_t  motorOffsets[3];         // C4 - places in the constraint's runtime: 0x50, 0x54, 0x20 from the constructor
		std::uint16_t padCA;                   // CA
		float         motorTargetAngle;        // CC
		void*         motor;                   // D0 - hkpConstraintMotor*, none from the constructor
		std::uint8_t  padD8[0x10];             // D8
		std::uint16_t frictionType;            // E8
		bool          frictionEnabled;         // EA
		std::uint8_t  firstFrictionAxis;       // EB
		std::uint8_t  numFrictionAxes;         // EC
		std::uint8_t  padED[3];                // ED
		float         maxFrictionTorque;       // F0
		std::uint32_t padF4;                   // F4
		std::uint16_t limitType;               // F8
		bool          limitEnabled;            // FA
		std::uint8_t  limitAxis;               // FB
		float         minAngle;                // FC - radians, -pi from the constructor
		float         maxAngle;                // 100 - radians, pi from the constructor
		float         angularLimitsTauFactor;  // 104
		std::uint16_t twoDAngType;             // 108
		std::uint8_t  freeRotationAxis;        // 10A
		std::uint8_t  pad10B[0xD];             // 10B
		std::uint16_t ballSocketType;          // 118
		std::uint8_t  ballSocketData[0xE];     // 11A
		std::uint64_t pad128;                  // 128

	private:
		hkpLimitedHingeConstraintData* ctor()
		{
			using func_t = decltype(&hkpLimitedHingeConstraintData::ctor);
			static REL::Relocation<func_t> func{ REL::RelocationID(595492, 2261898) };  // VR: tested
			return func(this);
		}
	};
	static_assert(sizeof(hkpLimitedHingeConstraintData) == 0x130);
	static_assert(offsetof(hkpLimitedHingeConstraintData, limitEnabled) == 0xFA);
	static_assert(offsetof(hkpLimitedHingeConstraintData, minAngle) == 0xFC);

	/**
	 * A slider: the bodies move along one axis with limits, a motor and friction, and don't turn.
	 */
	struct hkpPrismaticConstraintData : public hkpConstraintData
	{
	public:
		struct Atoms
		{
		public:
			enum class Axis : std::int32_t
			{
				kShaft = 0,
				kPerpToShaft = 1
			};

			// members
			hkpSetLocalTransformsConstraintAtom transforms;  // 00
			hkpLinMotorConstraintAtom           motor;       // 90
			hkpLinFrictionConstraintAtom        friction;    // A8
			hkpAngConstraintAtom                ang;         // B8
			hkpLinConstraintAtom                lin0;        // C8
			hkpLinConstraintAtom                lin1;        // D8
			hkpLinLimitConstraintAtom           linLimit;    // E8
		};
		static_assert(sizeof(Atoms) == 0x100);

		hkpPrismaticConstraintData() { ctor(); }

		/**
		 * Sets both bodies' frames from a pivot and a sliding axis in world space, given the bodies' transforms.
		 */
		void SetInWorldSpace(const hkTransformf& a_bodyA, const hkTransformf& a_bodyB, const hkVector4f& a_pivot, const hkVector4f& a_axis)
		{
			using func_t = decltype(&hkpPrismaticConstraintData::SetInWorldSpace);
			static REL::Relocation<func_t> func{ REL::VariantID(1348990, 2262005, 0x19B1520) };  // VR: tested
			return func(this, a_bodyA, a_bodyB, a_pivot, a_axis);
		}

		// members
		std::uint64_t pad18;              // 18
		std::uint16_t transformsType;     // 20
		std::uint8_t  pad22[0xE];         // 22
		hkVector4f    transformA[4];      // 30
		hkVector4f    transformB[4];      // 70
		std::uint16_t motorType;          // B0
		bool          motorEnabled;       // B2 - false from the constructor
		std::uint8_t  motorData[0x15];    // B3
		std::uint16_t frictionType;       // C8
		bool          frictionEnabled;    // CA
		std::uint8_t  frictionData[0xD];  // CB
		std::uint16_t angType;            // D8
		std::uint8_t  angData[0xE];       // DA
		std::uint16_t lin0Type;           // E8
		std::uint8_t  lin0Axis;           // EA
		std::uint8_t  padEB[0xD];         // EB
		std::uint16_t lin1Type;           // F8
		std::uint8_t  lin1Axis;           // FA
		std::uint8_t  padFB[0xD];         // FB
		std::uint16_t linLimitType;       // 108
		std::uint8_t  linLimitAxis;       // 10A
		std::uint8_t  pad10B;             // 10B
		float         minDistance;        // 10C - -FLT_MAX from the constructor
		float         maxDistance;        // 110 - FLT_MAX from the constructor
		std::uint32_t pad114;             // 114
		std::uint64_t pad118;             // 118

	private:
		hkpPrismaticConstraintData* ctor()
		{
			using func_t = decltype(&hkpPrismaticConstraintData::ctor);
			static REL::Relocation<func_t> func{ REL::RelocationID(1283447, 2262003) };  // VR: tested
			return func(this);
		}
	};
	static_assert(sizeof(hkpPrismaticConstraintData) == 0x120);
	static_assert(offsetof(hkpPrismaticConstraintData, minDistance) == 0x10C);

	/// hkpRagdollConstraintData — ragdoll constraint with cone, twist, and plane limits.
	///
	/// Memory layout: 0x1A0 bytes (confirmed via constructor at VR 0x1419b1d50).
	///
	/// The most complex standard constraint type. Used for NPC ragdoll joints.
	/// Has three rotation limits:
	///   - Cone limit: restricts the angle between twist axes
	///   - Twist limit: restricts rotation around the twist axis
	///   - Plane limit: restricts rotation in the remaining plane
	///
	/// Each body has a full reference frame (3 axes) defining the joint orientation.
	/// The constructor initializes with identity frames and default ragdoll limits.
	///
	/// For PLANCK-style NPC physics: create ragdoll constraints between NPC limb
	/// bodies to enable partial ragdoll (e.g., arms go limp on hit).
	///
	/// Key offsets:
	///   +0x30..+0x5F = body A reference frame (3x hkVector4f: twist, plane, normal)
	///   +0x60..+0x6F = zero padding
	///   +0x70..+0x9F = body B reference frame (3x hkVector4f)
	///   +0xC0 = the motor atom: +0xC2 enabled, +0xD0 target_bRca (3x hkVector4f), +0x100 the motors of twist, plane, cone
	///   +0x138..+0x13B = twist limit min angle
	///   +0x13C..+0x13F = twist limit max angle
	///   +0x158 / +0x15C = cone limit min / max angle (-100 and 1 from the constructor)
	///
	/// VR addresses:
	///   Constructor: 0x1419b1d50
	///   Vtable:      0x142e18298
	struct hkpRagdollConstraintData : public hkpConstraintData
	{
	public:
		struct Atoms
		{
		public:
			enum class Axis : std::int32_t
			{
				kTwist = 0,
				kPlanes = 1,
				kCrossProduct = 2
			};

			// members
			hkpSetLocalTransformsConstraintAtom transforms;          // 000
			hkpSetupStabilizationAtom           setupStabilization;  // 090
			hkpRagdollMotorConstraintAtom       ragdollMotors;       // 0A0
			hkpAngFrictionConstraintAtom        angFriction;         // 100
			hkpTwistLimitConstraintAtom         twistLimit;          // 110
			hkpConeLimitConstraintAtom          coneLimit;           // 130
			hkpConeLimitConstraintAtom          planesLimit;         // 150
			hkpBallSocketConstraintAtom         ballSocket;          // 170
		};
		static_assert(sizeof(Atoms) == 0x180);

		enum class MotorIndex : std::int32_t
		{
			kTwist = 0,
			kPlane = 1,
			kCone = 2
		};

		/**
		 * Makes one with the engine's constructor (identity frames, its default limits, no motors) from Havok's heap,
		 * with one reference, the caller's. The world takes its own when hknpWorld::CreateConstraint gets it.
		 */
		[[nodiscard]] static hkpRagdollConstraintData* Create()
		{
			void* memory = hkMemoryRouter::GetInstance().heap->BlockAlloc(0x1A0);
			return memory ? static_cast<hkpRagdollConstraintData*>(memory)->ctor() : nullptr;
		}

		/**
		 * Sets both bodies' frames, each in its own body's space: the pivot, and the twist and plane axes (normalized
		 * here; the third axis is their cross product). Also sets the motor's target to body B's frame.
		 */
		void SetInBodySpace(const hkVector4f& a_pivotA, const hkVector4f& a_pivotB, const hkVector4f& a_planeAxisA, const hkVector4f& a_planeAxisB, const hkVector4f& a_twistAxisA, const hkVector4f& a_twistAxisB)
		{
			using func_t = decltype(&hkpRagdollConstraintData::SetInBodySpace);
			static REL::Relocation<func_t> func{ REL::RelocationID(227284, 2262016) };  // VR: tested
			return func(this, a_pivotA, a_pivotB, a_planeAxisA, a_planeAxisB, a_twistAxisA, a_twistAxisB);
		}

		/**
		 * Gives the motor of one axis a_motor, which it holds a reference to, and gives back the old one's. Null takes
		 * the motor away.
		 */
		void SetMotor(MotorIndex a_index, hkpConstraintMotor* a_motor)
		{
			using func_t = decltype(&hkpRagdollConstraintData::SetMotor);
			static REL::Relocation<func_t> func{ REL::RelocationID(1329208, 2262019) };  // VR: tested
			return func(this, a_index, a_motor);
		}

		/**
		 * Turns the three motors on or off, and friction the other way. a_runtime, the constraint's runtime data or null,
		 * forgets the motors' state.
		 */
		void SetMotorsEnabled(void* a_runtime, bool a_enabled)
		{
			using func_t = decltype(&hkpRagdollConstraintData::SetMotorsEnabled);
			static REL::Relocation<func_t> func{ REL::RelocationID(1315551, 2262026) };  // VR: checked
			return func(this, a_runtime, a_enabled);
		}

		/**
		 * Sets the motors' target: a_bRa turns a direction in body A's space into body B's.
		 */
		void SetTargetRelativeOrientationOfBodies(const hkRotationf& a_bRa)
		{
			using func_t = decltype(&hkpRagdollConstraintData::SetTargetRelativeOrientationOfBodies);
			static REL::Relocation<func_t> func{ REL::RelocationID(78951, 2262027) };  // VR: checked
			return func(this, a_bRa);
		}

		// members: Havok's atoms from 0x20, each beginning with its 16-bit hkpConstraintAtom::AtomType
		// RENAMED: data[0x188] (0x18) is these members now.
		std::uint64_t       pad18;                         // 018
		std::uint16_t       transformsType;                // 020 - 2, SET_LOCAL_TRANSFORMS
		std::uint8_t        pad022[0xE];                   // 022
		hkVector4f          transformA[4];                 // 030 - body A's frame: twist axis, plane axis, their cross product, pivot
		hkVector4f          transformB[4];                 // 070 - body B's
		std::uint16_t       setupStabilizationType;        // 0B0
		bool                setupStabilizationEnabled;     // 0B2
		std::uint8_t        pad0B3;                        // 0B3
		float               maxLinImpulse;                 // 0B4
		float               maxAngImpulse;                 // 0B8
		float               maxAngle;                      // 0BC
		std::uint16_t       ragdollMotorsType;             // 0C0
		bool                ragdollMotorsEnabled;          // 0C2 - false from the constructor
		std::uint8_t        pad0C3;                        // 0C3
		std::int16_t        initializedOffset;             // 0C4 - places in the constraint's runtime: 0x90
		std::int16_t        previousTargetAnglesOffset;    // 0C6 - 0x94
		std::uint64_t       pad0C8;                        // 0C8
		hkVector4f          target_bRca[3];                // 0D0 - the motors' target, as SetInBodySpace leaves it: body B's rotation
		hkpConstraintMotor* motors[3];                     // 100 - by MotorIndex; SetMotor sets them
		std::uint64_t       pad118;                        // 118
		std::uint16_t       angFrictionType;               // 120
		bool                angFrictionEnabled;            // 122
		std::uint8_t        firstFrictionAxis;             // 123 - 0 from the constructor
		std::uint8_t        numFrictionAxes;               // 124 - 3
		std::uint8_t        pad125[3];                     // 125
		float               maxFrictionTorque;             // 128
		std::uint32_t       pad12C;                        // 12C
		std::uint16_t       twistLimitType;                // 130
		bool                twistLimitEnabled;             // 132
		std::uint8_t        twistAxis;                     // 133
		std::uint8_t        refAxis;                       // 134
		std::uint8_t        pad135[3];                     // 135
		float               twistMinAngle;                 // 138 - radians
		float               twistMaxAngle;                 // 13C
		float               twistAngularLimitsTauFactor;   // 140
		std::uint8_t        pad144[0xC];                   // 144
		std::uint16_t       coneLimitType;                 // 150
		bool                coneLimitEnabled;              // 152
		std::uint8_t        coneTwistAxisInA;              // 153
		std::uint8_t        coneRefAxisInB;                // 154
		std::uint8_t        coneAngleMeasurementMode;      // 155
		std::uint8_t        coneMemOffsetToAngleOffset;    // 156
		std::uint8_t        pad157;                        // 157
		float               coneMinAngle;                  // 158
		float               coneMaxAngle;                  // 15C
		float               coneAngularLimitsTauFactor;    // 160
		std::uint8_t        pad164[0xC];                   // 164
		std::uint16_t       planesLimitType;               // 170
		bool                planesLimitEnabled;            // 172
		std::uint8_t        planesTwistAxisInA;            // 173
		std::uint8_t        planesRefAxisInB;              // 174
		std::uint8_t        planesAngleMeasurementMode;    // 175 - 1 from the constructor
		std::uint8_t        planesMemOffsetToAngleOffset;  // 176
		std::uint8_t        pad177;                        // 177
		float               planesMinAngle;                // 178
		float               planesMaxAngle;                // 17C
		float               planesAngularLimitsTauFactor;  // 180
		std::uint8_t        pad184[0xC];                   // 184
		std::uint16_t       ballSocketType;                // 190
		std::uint8_t        solvingMethod;                 // 192
		std::uint8_t        bodiesToNotify;                // 193
		std::uint8_t        velocityStabilizationFactor;   // 194
		bool                enableLinearImpulseLimit;      // 195
		std::uint16_t       pad196;                        // 196
		float               breachImpulse;                 // 198
		float               inertiaStabilizationFactor;    // 19C

	private:
		hkpRagdollConstraintData* ctor()
		{
			using func_t = decltype(&hkpRagdollConstraintData::ctor);
			static REL::Relocation<func_t> func{ REL::RelocationID(282104, 2262013) };  // VR: tested
			return func(this);
		}
	};
	static_assert(sizeof(hkpRagdollConstraintData) == 0x1A0);
	static_assert(offsetof(hkpRagdollConstraintData, motors) == 0x100);
	static_assert(offsetof(hkpRagdollConstraintData, coneMaxAngle) == 0x15C);
	static_assert(offsetof(hkpRagdollConstraintData, inertiaStabilizationFactor) == 0x19C);

	/**
	 * A hkpConstraintData of the engine's.
	 */
	class __declspec(novtable) hkpCogWheelConstraintData :
		public hkpConstraintData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkpCogWheelConstraintData };
		static constexpr auto VTABLE{ VTABLE::hkpCogWheelConstraintData };

		struct Atoms
		{
		public:
			// members
			hkpSetLocalTransformsConstraintAtom transforms;  // 00
			hkpCogWheelConstraintAtom           cogWheels;   // 90
		};
		static_assert(sizeof(Atoms) == 0xA0);

		// members
		Atoms atoms;  // 20
	};
	static_assert(sizeof(hkpCogWheelConstraintData) == 0xC0);

	/**
	 * A hkpConstraintData of the engine's.
	 */
	class __declspec(novtable) hkpDeformableFixedConstraintData :
		public hkpConstraintData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkpDeformableFixedConstraintData };
		static constexpr auto VTABLE{ VTABLE::hkpDeformableFixedConstraintData };

		struct Atoms
		{
		public:
			// members
			hkpSetLocalTransformsConstraintAtom transforms;  // 000
			hkpDeformableLinConstraintAtom      lin;         // 090
			hkpDeformableAngConstraintAtom      ang;         // 0F0
		};
		static_assert(sizeof(Atoms) == 0x150);

		// members
		Atoms atoms;  // 20
	};
	static_assert(sizeof(hkpDeformableFixedConstraintData) == 0x170);

	/**
	 * A hkpConstraintData of the engine's.
	 */
	class __declspec(novtable) hkpHingeLimitsData :
		public hkpConstraintData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkpHingeLimitsData };
		static constexpr auto VTABLE{ VTABLE::hkpHingeLimitsData };

		struct Atoms
		{
		public:
			enum class Axis : std::int32_t
			{
				kAxle = 0,
				kPerpToAxle1 = 1,
				kPerpToAxle2 = 2
			};

			// members
			hkpSetLocalRotationsConstraintAtom rotations;  // 00
			hkpAngLimitConstraintAtom          angLimit;   // 70
			hkp2dAngConstraintAtom             ang2d;      // 80
		};
		static_assert(sizeof(Atoms) == 0x90);

		// members
		Atoms atoms;  // 20
	};
	static_assert(sizeof(hkpHingeLimitsData) == 0xB0);

	/**
	 * A hkpConstraintData of the engine's.
	 */
	class __declspec(novtable) hkpLinearClearanceConstraintData :
		public hkpConstraintData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkpLinearClearanceConstraintData };
		static constexpr auto VTABLE{ VTABLE::hkpLinearClearanceConstraintData };

		enum class Type : std::int32_t
		{
			kPrismatic = 0,
			kHinge = 1,
			kBallSocket = 2
		};

		struct Atoms
		{
		public:
			enum class Axis : std::int32_t
			{
				kShaft = 0,
				kPerpToShaft = 1
			};

			// members
			hkpSetLocalTransformsConstraintAtom transforms;  // 000
			hkpLinMotorConstraintAtom           motor;       // 090
			hkpLinFrictionConstraintAtom        friction0;   // 0A8
			hkpLinFrictionConstraintAtom        friction1;   // 0B8
			hkpLinFrictionConstraintAtom        friction2;   // 0C8
			hkpAngConstraintAtom                ang;         // 0D8
			hkpLinLimitConstraintAtom           linLimit0;   // 0E8
			hkpLinLimitConstraintAtom           linLimit1;   // 0F8
			hkpLinLimitConstraintAtom           linLimit2;   // 108
		};
		static_assert(sizeof(Atoms) == 0x120);

		// members
		Atoms atoms;  // 20
	};
	static_assert(sizeof(hkpLinearClearanceConstraintData) == 0x140);

	/**
	 * A hkpConstraintData of the engine's.
	 */
	class __declspec(novtable) hkpPointToPathConstraintData :
		public hkpConstraintData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkpPointToPathConstraintData };
		static constexpr auto VTABLE{ VTABLE::hkpPointToPathConstraintData };

		enum class OrientationConstraintType : std::int8_t
		{
			kInvalid = 0,
			kNone = 1,
			kAllowSpin = 2,
			kToPath = 3,
			kMaxId = 4
		};

		// members
		hkpBridgeAtoms                                 atoms;                  // 20
		hkRefPtr<hkpParametricCurve>                   path;                   // 40
		float                                          maxFrictionForce;       // 48
		hkEnum<OrientationConstraintType, std::int8_t> angularConstrainedDOF;  // 4C
		hkTransformf                                   transform_OS_KS[2];     // 50
	};
	static_assert(sizeof(hkpPointToPathConstraintData) == 0xD0);

	/**
	 * A hkpConstraintData of the engine's.
	 */
	class __declspec(novtable) hkpPointToPlaneConstraintData :
		public hkpConstraintData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkpPointToPlaneConstraintData };
		static constexpr auto VTABLE{ VTABLE::hkpPointToPlaneConstraintData };

		struct Atoms
		{
		public:
			// members
			hkpSetLocalTransformsConstraintAtom transforms;  // 00
			hkpLinConstraintAtom                lin;         // 90
		};
		static_assert(sizeof(Atoms) == 0xA0);

		// members
		Atoms atoms;  // 20
	};
	static_assert(sizeof(hkpPointToPlaneConstraintData) == 0xC0);

	/**
	 * A hkpConstraintData of the engine's.
	 */
	class __declspec(novtable) hkpPulleyConstraintData :
		public hkpConstraintData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkpPulleyConstraintData };
		static constexpr auto VTABLE{ VTABLE::hkpPulleyConstraintData };

		struct Atoms
		{
		public:
			// members
			hkpSetLocalTranslationsConstraintAtom translations;  // 00
			hkpPulleyConstraintAtom               pulley;        // 30
		};
		static_assert(sizeof(Atoms) == 0x70);

		// members
		Atoms atoms;  // 20
	};
	static_assert(sizeof(hkpPulleyConstraintData) == 0x90);

	/**
	 * A hkpConstraintData of the engine's.
	 */
	class __declspec(novtable) hkpRackAndPinionConstraintData :
		public hkpConstraintData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkpRackAndPinionConstraintData };
		static constexpr auto VTABLE{ VTABLE::hkpRackAndPinionConstraintData };

		enum class Type : std::int32_t
		{
			kRackAndPinion = 0,
			kScrew = 1
		};

		struct Atoms
		{
		public:
			// members
			hkpSetLocalTransformsConstraintAtom transforms;     // 00
			hkpRackAndPinionConstraintAtom      rackAndPinion;  // 90
		};
		static_assert(sizeof(Atoms) == 0xA0);

		// members
		Atoms atoms;  // 20
	};
	static_assert(sizeof(hkpRackAndPinionConstraintData) == 0xC0);

	/**
	 * A hkpConstraintData of the engine's.
	 */
	class __declspec(novtable) hkpRagdollLimitsData :
		public hkpConstraintData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkpRagdollLimitsData };
		static constexpr auto VTABLE{ VTABLE::hkpRagdollLimitsData };

		struct Atoms
		{
		public:
			enum class Axis : std::int32_t
			{
				kTwist = 0,
				kPlanes = 1,
				kCrossProduct = 2
			};

			// members
			hkpSetLocalRotationsConstraintAtom rotations;    // 00
			hkpTwistLimitConstraintAtom        twistLimit;   // 70
			hkpConeLimitConstraintAtom         coneLimit;    // 90
			hkpConeLimitConstraintAtom         planesLimit;  // B0
		};
		static_assert(sizeof(Atoms) == 0xD0);

		// members
		Atoms atoms;  // 20
	};
	static_assert(sizeof(hkpRagdollLimitsData) == 0xF0);

	/**
	 * A hkpConstraintData of the engine's.
	 */
	class __declspec(novtable) hkpRotationalConstraintData :
		public hkpConstraintData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkpRotationalConstraintData };
		static constexpr auto VTABLE{ VTABLE::hkpRotationalConstraintData };

		struct Atoms
		{
		public:
			// members
			hkpSetLocalRotationsConstraintAtom rotations;  // 00
			hkpAngConstraintAtom               ang;        // 70
		};
		static_assert(sizeof(Atoms) == 0x80);

		// members
		Atoms atoms;  // 20
	};
	static_assert(sizeof(hkpRotationalConstraintData) == 0xA0);

	/**
	 * A hkpConstraintData of the engine's.
	 */
	class __declspec(novtable) hkpWheelConstraintData :
		public hkpConstraintData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkpWheelConstraintData };
		static constexpr auto VTABLE{ VTABLE::hkpWheelConstraintData };

		struct Atoms
		{
		public:
			enum class Axis : std::int32_t
			{
				kSuspension = 0,
				kPerpSuspension = 1,
				kAxle = 0,
				kSteering = 1
			};

			// members
			hkpSetLocalTransformsConstraintAtom suspensionBase;  // 000
			hkpLinLimitConstraintAtom           lin0Limit;       // 090
			hkpLinSoftConstraintAtom            lin0Soft;        // 0A0
			hkpLinConstraintAtom                lin1;            // 0B0
			hkpLinConstraintAtom                lin2;            // 0C0
			hkpSetLocalRotationsConstraintAtom  steeringBase;    // 0D0
			hkp2dAngConstraintAtom              ang2d;           // 140
		};
		static_assert(sizeof(Atoms) == 0x150);

		// members
		Atoms      atoms;                   // 20
		hkVector4f initialAxleInB;          // 170
		hkVector4f initialSteeringAxisInB;  // 180
	};
	static_assert(sizeof(hkpWheelConstraintData) == 0x190);

	/**
	 * A hkpConstraintData of the engine's. Not all of its fields are mapped.
	 */
	class __declspec(novtable) hkpWheelFrictionConstraintData :
		public hkpConstraintData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkpWheelFrictionConstraintData };
		static constexpr auto VTABLE{ VTABLE::hkpWheelFrictionConstraintData };

		struct Runtime
		{
		public:
			// members
			std::uint8_t unk00[0x1];  // 00
		};
		static_assert(sizeof(Runtime) == 0x1);

		struct Atoms
		{
		public:
			// members
			hkpSetLocalTransformsConstraintAtom transforms;  // 00
			hkpWheelFrictionConstraintAtom      friction;    // 90
		};
		static_assert(sizeof(Atoms) == 0xC0);

		// members
		Atoms atoms;  // 20
	};
	static_assert(sizeof(hkpWheelFrictionConstraintData) == 0xE0);

	/**
	 * A hkpConstraintData of the engine's.
	 */
	class __declspec(novtable) hkpFixedConstraintData :
		public hkpConstraintData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkpFixedConstraintData };
		static constexpr auto VTABLE{ VTABLE::hkpFixedConstraintData };

		struct Atoms
		{
		public:
			// members
			hkpSetLocalTransformsConstraintAtom transforms;          // 00
			hkpSetupStabilizationAtom           setupStabilization;  // 90
			hkpBallSocketConstraintAtom         ballSocket;          // A0
			hkp3dAngConstraintAtom              ang;                 // B0
		};
		static_assert(sizeof(Atoms) == 0xC0);

		// members
		Atoms atoms;  // 20
	};
	static_assert(sizeof(hkpFixedConstraintData) == 0xE0);

	/**
	 * A hkpConstraintData of the engine's.
	 */
	class __declspec(novtable) hkpHingeConstraintData :
		public hkpConstraintData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkpHingeConstraintData };
		static constexpr auto VTABLE{ VTABLE::hkpHingeConstraintData };

		struct Atoms
		{
		public:
			enum class Axis : std::int32_t
			{
				kAxle = 0
			};

			// members
			hkpSetLocalTransformsConstraintAtom transforms;          // 00
			hkpSetupStabilizationAtom           setupStabilization;  // 90
			hkp2dAngConstraintAtom              ang2d;               // A0
			hkpBallSocketConstraintAtom         ballSocket;          // B0
		};
		static_assert(sizeof(Atoms) == 0xC0);

		// members
		Atoms atoms;  // 20
	};
	static_assert(sizeof(hkpHingeConstraintData) == 0xE0);

	/**
	 * A hkpConstraintData of the engine's.
	 */
	class __declspec(novtable) hkpStiffSpringConstraintData :
		public hkpConstraintData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkpStiffSpringConstraintData };
		static constexpr auto VTABLE{ VTABLE::hkpStiffSpringConstraintData };

		struct Atoms
		{
		public:
			// members
			hkpSetLocalTranslationsConstraintAtom pivots;              // 00
			hkpSetupStabilizationAtom             setupStabilization;  // 30
			hkpStiffSpringConstraintAtom          spring;              // 40
		};
		static_assert(sizeof(Atoms) == 0x50);

		// members
		Atoms atoms;  // 20
	};
	static_assert(sizeof(hkpStiffSpringConstraintData) == 0x70);

	/**
	 * A hkpConstraintData of the engine's.
	 */
	class __declspec(novtable) hkpWrappedConstraintData :
		public hkpConstraintData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkpWrappedConstraintData };
		static constexpr auto VTABLE{ VTABLE::hkpWrappedConstraintData };

		// members
		hkRefPtr<hkpConstraintData> constraintData;  // 18
	};
	static_assert(sizeof(hkpWrappedConstraintData) == 0x20);

	/**
	 * A hkpWrappedConstraintData of the engine's.
	 */
	class __declspec(novtable) hknpBreakableConstraintData :
		public hkpWrappedConstraintData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hknpBreakableConstraintData };
		static constexpr auto VTABLE{ VTABLE::hknpBreakableConstraintData };

		// members
		float threshold;  // 20
	};
	static_assert(sizeof(hknpBreakableConstraintData) == 0x28);

	/**
	 * A hkpWrappedConstraintData of the engine's.
	 */
	class __declspec(novtable) hknpMalleableConstraintData :
		public hkpWrappedConstraintData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hknpMalleableConstraintData };
		static constexpr auto VTABLE{ VTABLE::hknpMalleableConstraintData };

		// members
		hknpBridgeConstraintAtom atom;          // 20
		hkBool                   wantsRuntime;  // 38
		float                    strength;      // 3C
	};
	static_assert(sizeof(hknpMalleableConstraintData) == 0x40);
}
