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
//   auto* data = RE::hkpBallAndSocketConstraintData::Create();
//   data->SetInBodySpace(pivotA, pivotB);
//
//   RE::hknpConstraintCinfo cinfo;
//   cinfo.constraintData = data;
//   cinfo.bodyIdA = handBodyId.value;
//   cinfo.bodyIdB = objectBodyId.value;
//   cinfo.flags = 0;
//   std::uint32_t constraintId;
//   world->CreateConstraint(&constraintId, cinfo);  // 0xFFFFFFFF: none was made
//
//   // Later: destroy it
//   world->DestroyConstraints(&constraintId, 1);

#include "RE/Bethesda/bhkCharacterController.h"
#include "RE/Havok/hkBaseTypes.h"
#include "RE/Havok/hkHeap.h"
#include "RE/Havok/hkMemoryRouter.h"
#include "RE/Havok/hkRefPtr.h"
#include "RE/Havok/hkReferencedObject.h"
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
			static REL::Relocation<func_t> func{ REL::RelocationID(269044, 2258787) };  // VR: verified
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

		/**
		 * Init for a constraint that lives for one step only, in a mod's own array: no id, and no runtime buffer.
		 */
		void InitImmediate(hknpBodyId a_bodyA, hknpBodyId a_bodyB, hkpConstraintData* a_data)
		{
			using func_t = void (*)(hknpConstraint*, std::uint32_t, std::uint32_t, hkpConstraintData*);
			static REL::Relocation<func_t> func{ REL::RelocationID(334683, 2258788) };  // VR: tested
			func(this, a_bodyA.value, a_bodyB.value, a_data);
		}

		std::uint32_t      bodyIdA;             // 00 — first body
		std::uint32_t      bodyIdB;             // 04 — second body
		hkpConstraintData* constraintData;      // 08 — ref-counted constraint data
		std::uint32_t      constraintId;        // 10 — ID returned by CreateConstraint
		std::uint16_t      immediateId;         // 14 — for a constraint made for one step, its ID there; 0xFFFF otherwise
		std::uint8_t       flags;               // 16 — FlagsEnum
		std::uint8_t       constraintType;      // 17 — hkpConstraintData::ConstraintType, of what a wrapper wraps
		void*              atomChainPtr;        // 18 — pointer to constraint atom chain
		std::uint16_t      schemaSize;          // 20 — the size of all atoms (hkpConstraintData::ConstraintInfo::sizeOfAllAtoms)
		std::int16_t       sizeOfSchemas;       // 22 — ConstraintInfo's sizeOfSchemas plus extraSchemaSize
		std::uint8_t       numSolverResults;    // 24
		std::uint8_t       numSolverElemTemps;  // 25
		std::int16_t       runtimeSize;         // 26 — solver runtime data size
		void*              runtimeData;         // 28 — allocated solver runtime buffer
		std::uint64_t      userData;            // 30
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
	class __declspec(novtable) hkpConstraintData :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkpConstraintData };
		static constexpr auto VTABLE{ VTABLE::hkpConstraintData };

		/// Constraint type enum (from vtable+0x20 GetType() return value).
		/// These identify which solver algorithm to use.
		enum class ConstraintType : std::uint8_t
		{
			kBallAndSocket = 0,  ///< Ball-and-socket (3 DOF rotation free)
			kHinge = 1,          ///< Single-axis hinge
			kLimitedHinge = 2,   ///< Hinge with angle limits
			kPointToPath = 3,    ///< Along a curve; hknpWorld::CreateConstraint refuses it
			kPrismatic = 6,      ///< Sliding joint
			kRagdoll = 7,        ///< Ragdoll (cone + twist + plane limits)
			kStiffSpring = 8,    ///< Fixed-distance spring
			kWheel = 9,          ///< A wheel on a suspension
			kPointToPlane = 14,  ///< A point kept in a plane
			kPulley = 15,        ///< Two bodies on a rope
			kRotational = 16,    ///< Keeps the orientation only
			kHingeLimits = 18,   ///< The limits of a hinge without its joint
			kRagdollLimits = 19,
			kWheelFriction = 20,
			kRackAndPinion = 21,
			kCogWheel = 22,
			kDeformableFixed = 24,
			kLinearClearance = 25,
			kFixed = 0x17,     ///< Rigid weld (no relative motion)
			kBreakable = 0xC,  ///< Breakable wrapper (compound type)
			kMalleable = 0xD,  ///< Soft/malleable wrapper (compound type)
		};

		/**
		 * What the solver needs of a constraint.
		 */
		struct ConstraintInfo
		{
		public:
			// members
			std::int32_t       maxSizeOfSchema;     // 00
			std::int32_t       sizeOfSchemas;       // 04
			std::int32_t       numSolverResults;    // 08
			std::int32_t       numSolverElemTemps;  // 0C
			hkpConstraintAtom* atoms;               // 10
			std::uint32_t      sizeOfAllAtoms;      // 18
			std::uint32_t      extraSchemaSize;     // 1C
		};
		static_assert(sizeof(ConstraintInfo) == 0x20);

		/**
		 * The buffer a constraint keeps from one step to the next, in the thread's Havok heap (hknpConstraint::runtimeData).
		 */
		struct RuntimeInfo
		{
		public:
			// members
			std::int32_t sizeOfExternalRuntime;  // 0 - bytes; 0 for a constraint that keeps nothing
			std::int32_t numSolverResults;       // 4 - how many SolverResults it starts with
		};
		static_assert(sizeof(RuntimeInfo) == 0x8);

		/**
		 * One axis' result of the last step.
		 */
		struct SolverResults
		{
		public:
			// members
			float impulseApplied;  // 0
			float internal;        // 4
		};
		static_assert(sizeof(SolverResults) == 0x8);

		// add
		[[nodiscard]] virtual ConstraintType GetType() const;                                     // 04
		virtual void                         GetConstraintInfo(ConstraintInfo& a_infoOut) const;  // 05
		/**
		 * Whether the frames and limits make sense: square frames of unit axes, no limit's min above its max, a length on a
		 * stiff spring, a limited hinge's limits on while its motor is. The engine doesn't ask by itself: do after each setup.
		 */
		[[nodiscard]] virtual hkBool IsValid() const;  // 06
		/**
		 * The most the joint may push in one solver step before it gives way. Only a ball and socket and a fixed constraint
		 * take it, and only with the kStabilized method, which a fixed one has from the start.
		 */
		virtual void SetMaximumLinearImpulse(float a_impulse);  // 07
		/**
		 * The same for turning. Only a fixed constraint takes it.
		 */
		virtual void SetMaximumAngularImpulse(float a_impulse);  // 08
		/**
		 * Sets the ball socket atom's breachImpulse, of a ball and socket, a hinge, a limited hinge or a ragdoll. It breaks
		 * nothing: for that, wrap the data in a hknpBreakableConstraintData.
		 */
		virtual void SetBreachImpulse(float a_impulse);  // 09
		// FLT_MAX for a kind that has no such setting
		[[nodiscard]] virtual float GetMaximumLinearImpulse() const;       // 0A
		[[nodiscard]] virtual float GetMaximumAngularImpulse() const;      // 0B
		[[nodiscard]] virtual float GetBreachImpulse() const;              // 0C
		virtual void                SetBodyToNotify(std::int32_t a_body);  // 0D - 0 or 1
		virtual std::uint8_t        GetNotifiedBodyIndex() const;          // 0E - 0xFF for a kind without the setting
		/**
		 * kStabilized works the pivots out before the angles, so that a long arm or a chain doesn't come apart; it also turns
		 * the setup atom on, which it needs. For a ball and socket, a hinge, a limited hinge, a ragdoll and a fixed
		 * constraint; the others have no such setting.
		 */
		virtual void SetSolvingMethod(hkpConstraintAtom::SolvingMethod a_method);  // 0F
		/**
		 * 0 to 1 (held to that): how far the solver raises the lighter body's inertia, for a joint between bodies of very
		 * different mass. Fails for a kind without the setting.
		 */
		virtual hkResult SetInertiaStabilizationFactor(float a_factor);            // 10
		virtual hkResult GetInertiaStabilizationFactor(float& a_factorOut) const;  // 11
		/**
		 * The size of the runtime buffer the data needs. a_wantRuntime: also when it only holds the solver's results.
		 */
		virtual void           GetRuntimeInfo(bool a_wantRuntime, RuntimeInfo& a_infoOut) const;  // 12
		virtual SolverResults* GetSolverResults(void* a_runtime);                                 // 13
		virtual void           AddInstance(void* a_runtime, std::int32_t a_sizeOfRuntime) const;  // 14 - clears it
		virtual void           BuildJacobian(const void* a_in, void* a_out);                      // 15
		virtual hkBool         IsBuildJacobianCallbackRequired() const;                           // 16
		virtual void           BuildJacobianCallback();                                           // 17 - the exe's versions read no arguments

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

		// members
		std::uint64_t userData;  // 10 — constraint user data (often 0)

	protected:
		/**
		 * A body's frame as the atoms keep it: the axis, one square to it and their cross product, then the pivot. The axes
		 * are normalized here.
		 */
		static void SetFrame(hkVector4f* a_columns, const hkVector4f& a_pivot, const hkVector4f& a_axis, const hkVector4f& a_axisPerp)
		{
			const auto unit = [](const hkVector4f& a_vector) {
				const float length = std::sqrt(a_vector.x * a_vector.x + a_vector.y * a_vector.y + a_vector.z * a_vector.z);
				return length > 0.0f ? hkVector4f(a_vector.x / length, a_vector.y / length, a_vector.z / length) : hkVector4f();
			};
			const auto x = unit(a_axis);
			const auto y = unit(a_axisPerp);
			a_columns[0] = x;
			a_columns[1] = y;
			a_columns[2] = { x.y * y.z - x.z * y.y, x.z * y.x - x.x * y.z, x.x * y.y - x.y * y.x };
			a_columns[3] = a_pivot;
		}

		/**
		 * A world position in the space of the body at a_body.
		 */
		[[nodiscard]] static hkVector4f ToBodySpace(const hkTransformf& a_body, const hkVector4f& a_world) noexcept
		{
			const auto* columns = reinterpret_cast<const hkVector4f*>(&a_body);
			const float x = a_world.x - columns[3].x;
			const float y = a_world.y - columns[3].y;
			const float z = a_world.z - columns[3].z;
			const auto  along = [&](const hkVector4f& a_axis) { return a_axis.x * x + a_axis.y * y + a_axis.z * z; };
			return { along(columns[0]), along(columns[1]), along(columns[2]) };
		}

		/**
		 * A block of the Havok heap with T made in it by the engine's constructor: one reference, the caller's.
		 */
		template <class T>
		[[nodiscard]] static T* CreateOnHeap()
		{
			void* memory = hkHeap::Alloc(static_cast<std::int32_t>(sizeof(T)));
			return memory ? ::new (memory) T() : nullptr;
		}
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

		/**
		 * Gives a ragdoll's three motors or a limited hinge's one a_motor, and turns them on or off. Another kind is left alone.
		 */
		static void ConvertToPowered(hkpConstraintData* a_data, hkpConstraintMotor* a_motor, bool a_enable)
		{
			using func_t = decltype(&hkpConstraintDataUtils::ConvertToPowered);
			static REL::Relocation<func_t> func{ REL::VariantID(1540060, 2259183, 0x1842470) };  // VR: tested
			func(a_data, a_motor, a_enable);
		}

		/**
		 * The limits of a ragdoll or a limited hinge as a data of their own (hkpRagdollLimitsData, hkpHingeLimitsData), to put
		 * beside another joint between the same bodies. It has one reference, the caller's. Null for another kind.
		 */
		[[nodiscard]] static hkpConstraintData* CreateLimited(const hkpConstraintData* a_data)
		{
			using func_t = decltype(&hkpConstraintDataUtils::CreateLimited);
			static REL::Relocation<func_t> func{ REL::VariantID(1087396, 2259184, 0x1842580) };  // VR: tested
			return func(a_data);
		}

		/**
		 * The motors of a ragdoll (twist, cone, plane) or of a limited hinge (the first). No references are taken. Fails, with
		 * three nulls, for another kind.
		 */
		static hkResult GetConstraintMotors(const hkpConstraintData* a_data, hkpConstraintMotor*& a_motor0, hkpConstraintMotor*& a_motor1, hkpConstraintMotor*& a_motor2)
		{
			using func_t = decltype(&hkpConstraintDataUtils::GetConstraintMotors);
			static REL::Relocation<func_t> func{ REL::VariantID(1298353, 2259186, 0x18429D0) };  // VR: tested
			return func(a_data, a_motor0, a_motor1, a_motor2);
		}

		/**
		 * Widens a ragdoll's or a limited hinge's limits until the bodies, as they are now, are inside them: for a joint made
		 * on a pose its limits don't allow, which would jerk otherwise.
		 */
		static hkResult LoosenConstraintLimits(hkpConstraintData* a_data, const hkTransformf& a_bodyA, const hkTransformf& a_bodyB)
		{
			using func_t = decltype(&hkpConstraintDataUtils::LoosenConstraintLimits);
			static REL::Relocation<func_t> func{ REL::RelocationID(1284663, 2259187) };  // VR: tested
			return func(a_data, a_bodyA, a_bodyB);
		}

		/**
		 * A copy of a limited hinge, prismatic or ragdoll data, with copies of its motors. One reference, the caller's. Null for
		 * another kind.
		 */
		[[nodiscard]] static hkpConstraintData* CloneIfCanHaveMotors(const hkpConstraintData* a_data)
		{
			using func_t = decltype(&hkpConstraintDataUtils::CloneIfCanHaveMotors);
			static REL::Relocation<func_t> func{ REL::RelocationID(1251286, 2259197) };  // VR: tested
			return func(a_data);
		}

		/**
		 * A copy of any data, and of what a wrapper wraps. One reference, the caller's.
		 */
		[[nodiscard]] static hkpConstraintData* DeepClone(const hkpConstraintData* a_data)
		{
			using func_t = decltype(&hkpConstraintDataUtils::DeepClone);
			static REL::Relocation<func_t> func{ REL::RelocationID(1583009, 2259198) };  // VR: tested
			return func(a_data);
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
	///   auto* data = RE::hkpBallAndSocketConstraintData::Create();  // on Havok's heap
	///   data->SetInBodySpace(grabPointInHandLocalSpace, grabPointInObjectLocalSpace);  // +0x30, +0x40
	///
	/// For grab: pivotA is typically {0,0,0} (hand center), pivotB is the
	/// grab point transformed into the object's local space.
	///
	/// VR addresses:
	///   Constructor: 0x1419af690
	///   SetPivots:   0x1419af6e0
	///   Vtable:      0x142e17a58
	struct __declspec(novtable) hkpBallAndSocketConstraintData : public hkpConstraintData
	{
	public:
		HK_HEAP_REDEFINE_NEW()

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

		/**
		 * Makes one on Havok's heap with one reference, the caller's: give it back once hknpWorld::CreateConstraint has taken
		 * its own.
		 */
		[[nodiscard]] static hkpBallAndSocketConstraintData* Create() { return CreateOnHeap<hkpBallAndSocketConstraintData>(); }

		[[nodiscard]] Atoms& GetAtoms() noexcept { return *reinterpret_cast<Atoms*>(reinterpret_cast<std::byte*>(this) + 0x20); }

		/**
		 * Sets both pivots to one point of the world, given where the bodies are.
		 */
		void SetInWorldSpace(const hkTransformf& a_bodyA, const hkTransformf& a_bodyB, const hkVector4f& a_pivot) noexcept { SetInBodySpace(ToBodySpace(a_bodyA, a_pivot), ToBodySpace(a_bodyB, a_pivot)); }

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
	struct __declspec(novtable) hkpLimitedHingeConstraintData : public hkpConstraintData
	{
	public:
		HK_HEAP_REDEFINE_NEW()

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
		 * Makes one on Havok's heap with one reference, the caller's: give it back once hknpWorld::CreateConstraint has taken
		 * its own.
		 */
		[[nodiscard]] static hkpLimitedHingeConstraintData* Create() { return CreateOnHeap<hkpLimitedHingeConstraintData>(); }

		[[nodiscard]] Atoms& GetAtoms() noexcept { return *reinterpret_cast<Atoms*>(reinterpret_cast<std::byte*>(this) + 0x20); }

		/**
		 * Sets each body's frame in its own space: the pivot, the hinge's axis, and an axis square to it. The angle is 0 where
		 * the two square axes point the same way. The engine's own has no Address Library ID from 1.10.984 on.
		 */
		void SetInBodySpace(const hkVector4f& a_pivotA, const hkVector4f& a_pivotB, const hkVector4f& a_axisA, const hkVector4f& a_axisB, const hkVector4f& a_axisAPerp, const hkVector4f& a_axisBPerp)
		{
			SetFrame(transformA, a_pivotA, a_axisA, a_axisAPerp);
			SetFrame(transformB, a_pivotB, a_axisB, a_axisBPerp);
		}

		/**
		 * Holds the angle between a_min and a_max, in radians. Near pi either way the limit flickers between its ends.
		 */
		void SetLimits(float a_min, float a_max) noexcept
		{
			minAngle = a_min;
			maxAngle = a_max;
			limitEnabled = true;
		}

		/**
		 * The torque that friction on the axis can hold; 0 is none. It is off while the motor is on.
		 */
		void SetMaxFrictionTorque(float a_torque) noexcept
		{
			maxFrictionTorque = a_torque;
			frictionEnabled = !motorEnabled;
		}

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
			static REL::Relocation<func_t> func{ REL::RelocationID(526598, 2261901) };  // VR: tested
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
	struct __declspec(novtable) hkpPrismaticConstraintData : public hkpConstraintData
	{
	public:
		HK_HEAP_REDEFINE_NEW()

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
		 * Makes one on Havok's heap with one reference, the caller's: give it back once hknpWorld::CreateConstraint has taken
		 * its own.
		 */
		[[nodiscard]] static hkpPrismaticConstraintData* Create() { return CreateOnHeap<hkpPrismaticConstraintData>(); }

		[[nodiscard]] Atoms& GetAtoms() noexcept { return *reinterpret_cast<Atoms*>(reinterpret_cast<std::byte*>(this) + 0x20); }

		/**
		 * Sets each body's frame in its own space: the pivot, the sliding axis, and an axis square to it, which the bodies are
		 * kept from turning away from. The engine's own has no Address Library ID from 1.10.984 on.
		 */
		void SetInBodySpace(const hkVector4f& a_pivotA, const hkVector4f& a_pivotB, const hkVector4f& a_axisA, const hkVector4f& a_axisB, const hkVector4f& a_axisAPerp, const hkVector4f& a_axisBPerp)
		{
			SetFrame(transformA, a_pivotA, a_axisA, a_axisAPerp);
			SetFrame(transformB, a_pivotB, a_axisB, a_axisBPerp);
		}

		/**
		 * How far body B's pivot may slide along the axis from body A's.
		 */
		void SetLimits(float a_min, float a_max) noexcept
		{
			minDistance = a_min;
			maxDistance = a_max;
		}

		/**
		 * Gives the slider a_motor, which it holds a reference to, and gives back the old one's. Null takes the motor away.
		 */
		void SetMotor(hkpConstraintMotor* a_motor)
		{
			using func_t = decltype(&hkpPrismaticConstraintData::SetMotor);
			static REL::Relocation<func_t> func{ REL::VariantID(1294127, 2262006, 0x19B19A0) };  // VR: tested
			func(this, a_motor);
		}

		/**
		 * Turns the motor on or off, and friction the other way. a_runtime, the constraint's runtime data or null, forgets the
		 * motor's state.
		 */
		void SetMotorEnabled(void* a_runtime, bool a_enabled) noexcept
		{
			auto& atoms = GetAtoms();
			atoms.motor.isEnabled = a_enabled;
			atoms.friction.isEnabled = !a_enabled;
			if (a_runtime) {
				std::memset(a_runtime, 0, 0x20);
			}
		}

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
	struct __declspec(novtable) hkpRagdollConstraintData : public hkpConstraintData
	{
	public:
		HK_HEAP_REDEFINE_NEW()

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
		 * The engine's constructor: the vtable, a reference count of 1, identity frames, its default limits and no motors.
		 */
		hkpRagdollConstraintData() { ctor(); }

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

		[[nodiscard]] Atoms& GetAtoms() noexcept { return *reinterpret_cast<Atoms*>(reinterpret_cast<std::byte*>(this) + 0x20); }

		/**
		 * Sets both bodies' frames from a pivot, a twist axis (along the limb) and a plane axis (square to it) in world space,
		 * given the bodies' transforms.
		 */
		void SetInWorldSpace(const hkTransformf& a_bodyA, const hkTransformf& a_bodyB, const hkVector4f& a_pivot, const hkVector4f& a_twistAxis, const hkVector4f& a_planeAxis)
		{
			using func_t = decltype(&hkpRagdollConstraintData::SetInWorldSpace);
			static REL::Relocation<func_t> func{ REL::VariantID(959406, 2262015, 0x19B1F70) };  // VR: tested
			func(this, a_bodyA, a_bodyB, a_pivot, a_twistAxis, a_planeAxis);
		}

		/**
		 * A cone that reaches from a_min to a_max instead of the same both ways: body B's frame is turned by the middle of the
		 * two, and coneMaxAngle becomes half of what is between them. Call it after the frames are set.
		 */
		void SetAsymmetricConeAngle(float a_min, float a_max)
		{
			using func_t = decltype(&hkpRagdollConstraintData::SetAsymmetricConeAngle);
			static REL::Relocation<func_t> func{ REL::VariantID(372357, 2262018, 0x19B2450) };  // VR: tested
			func(this, a_min, a_max);
		}

		/**
		 * Keeps the cone limit's last angle in the runtime data, so that the cone holds when the bone swings past straight back.
		 */
		void SetConeLimitStabilization(bool a_enable)
		{
			using func_t = decltype(&hkpRagdollConstraintData::SetConeLimitStabilization);
			static REL::Relocation<func_t> func{ REL::RelocationID(1077089, 2262017) };  // VR: tested
			func(this, a_enable);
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
			static REL::Relocation<func_t> func{ REL::RelocationID(1315551, 2262026) };  // VR: tested
			return func(this, a_runtime, a_enabled);
		}

		/**
		 * Sets the motors' target: a_bRa turns a direction in body A's space into body B's.
		 */
		void SetTargetRelativeOrientationOfBodies(const hkRotationf& a_bRa)
		{
			using func_t = decltype(&hkpRagdollConstraintData::SetTargetRelativeOrientationOfBodies);
			static REL::Relocation<func_t> func{ REL::RelocationID(78951, 2262027) };  // VR: tested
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
	 * Welds two bodies: they neither move nor turn against each other. The constructor sets the stabilized method.
	 */
	class __declspec(novtable) hkpFixedConstraintData :
		public hkpConstraintData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkpFixedConstraintData };
		static constexpr auto VTABLE{ VTABLE::hkpFixedConstraintData };

		HK_HEAP_REDEFINE_NEW()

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

		hkpFixedConstraintData() { ctor(); }

		/**
		 * Makes one on Havok's heap with one reference, the caller's: give it back once hknpWorld::CreateConstraint has taken
		 * its own.
		 */
		[[nodiscard]] static hkpFixedConstraintData* Create() { return CreateOnHeap<hkpFixedConstraintData>(); }

		/**
		 * Holds the bodies as they are now: a_pivot is a frame of the world, its position where the joint is.
		 */
		void SetInWorldSpace(const hkTransformf& a_bodyA, const hkTransformf& a_bodyB, const hkTransformf& a_pivot)
		{
			using func_t = decltype(&hkpFixedConstraintData::SetInWorldSpace);
			static REL::Relocation<func_t> func{ REL::VariantID(509741, 2261917, 0x19AD860) };  // VR: tested
			func(this, a_bodyA, a_bodyB, a_pivot);
		}

		/**
		 * Sets the joint's frame in each body's own space: the two are kept on each other.
		 */
		void SetInBodySpace(const hkTransformf& a_pivotA, const hkTransformf& a_pivotB) noexcept
		{
			atoms.transforms.transformA = a_pivotA;
			atoms.transforms.transformB = a_pivotB;
		}

		// members
		Atoms atoms;  // 20

	private:
		hkpFixedConstraintData* ctor()
		{
			using func_t = decltype(&hkpFixedConstraintData::ctor);
			static REL::Relocation<func_t> func{ REL::VariantID(1400834, 2261916, 0x19AD760) };  // VR: tested
			return func(this);
		}
	};
	static_assert(sizeof(hkpFixedConstraintData) == 0xE0);

	/**
	 * A hinge without limits, motor or friction: cheaper to solve than a limited one with its limits off.
	 */
	class __declspec(novtable) hkpHingeConstraintData :
		public hkpConstraintData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkpHingeConstraintData };
		static constexpr auto VTABLE{ VTABLE::hkpHingeConstraintData };

		HK_HEAP_REDEFINE_NEW()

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

		hkpHingeConstraintData() { ctor(); }

		/**
		 * Makes one on Havok's heap with one reference, the caller's: give it back once hknpWorld::CreateConstraint has taken
		 * its own.
		 */
		[[nodiscard]] static hkpHingeConstraintData* Create() { return CreateOnHeap<hkpHingeConstraintData>(); }

		/**
		 * Sets both bodies' frames from a pivot and a hinge axis in world space, given the bodies' transforms.
		 */
		void SetInWorldSpace(const hkTransformf& a_bodyA, const hkTransformf& a_bodyB, const hkVector4f& a_pivot, const hkVector4f& a_axis)
		{
			using func_t = decltype(&hkpHingeConstraintData::SetInWorldSpace);
			static REL::Relocation<func_t> func{ REL::VariantID(1525182, 2261989, 0x19B0DF0) };  // VR: tested
			func(this, a_bodyA, a_bodyB, a_pivot, a_axis);
		}

		/**
		 * Sets each body's pivot and hinge axis, in its own space.
		 */
		void SetInBodySpace(const hkVector4f& a_pivotA, const hkVector4f& a_pivotB, const hkVector4f& a_axisA, const hkVector4f& a_axisB)
		{
			using func_t = decltype(&hkpHingeConstraintData::SetInBodySpace);
			static REL::Relocation<func_t> func{ REL::VariantID(1207217, 2261988, 0x19B0B30) };  // VR: tested
			func(this, a_pivotA, a_pivotB, a_axisA, a_axisB);
		}

		// members
		Atoms atoms;  // 20

	private:
		hkpHingeConstraintData* ctor()
		{
			using func_t = decltype(&hkpHingeConstraintData::ctor);
			static REL::Relocation<func_t> func{ REL::RelocationID(1566553, 2261987) };  // VR: tested
			return func(this);
		}
	};
	static_assert(sizeof(hkpHingeConstraintData) == 0xE0);

	/**
	 * Keeps a point of one body at a distance from a point of the other, as a rod does. Not valid until it has a length.
	 */
	class __declspec(novtable) hkpStiffSpringConstraintData :
		public hkpConstraintData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkpStiffSpringConstraintData };
		static constexpr auto VTABLE{ VTABLE::hkpStiffSpringConstraintData };

		HK_HEAP_REDEFINE_NEW()

		struct Atoms
		{
		public:
			// members
			hkpSetLocalTranslationsConstraintAtom pivots;              // 00
			hkpSetupStabilizationAtom             setupStabilization;  // 30
			hkpStiffSpringConstraintAtom          spring;              // 40
		};
		static_assert(sizeof(Atoms) == 0x50);

		hkpStiffSpringConstraintData() { ctor(); }

		/**
		 * Makes one on Havok's heap with one reference, the caller's: give it back once hknpWorld::CreateConstraint has taken
		 * its own.
		 */
		[[nodiscard]] static hkpStiffSpringConstraintData* Create() { return CreateOnHeap<hkpStiffSpringConstraintData>(); }

		/**
		 * Sets each body's pivot in its own space, and the distance to keep between them. With a_maxLength above a_length, the
		 * distance is free in between.
		 */
		void SetInBodySpace(const hkVector4f& a_pivotA, const hkVector4f& a_pivotB, float a_length, float a_maxLength = 0.0f) noexcept
		{
			atoms.pivots.translationA = a_pivotA;
			atoms.pivots.translationB = a_pivotB;
			atoms.spring.length = a_length;
			atoms.spring.maxLength = std::max(a_length, a_maxLength);
		}

		/**
		 * Keeps two points of the world, one on each body, as far from each other as they are now.
		 */
		void SetInWorldSpace(const hkTransformf& a_bodyA, const hkTransformf& a_bodyB, const hkVector4f& a_pivotA, const hkVector4f& a_pivotB) noexcept
		{
			const float x = a_pivotA.x - a_pivotB.x;
			const float y = a_pivotA.y - a_pivotB.y;
			const float z = a_pivotA.z - a_pivotB.z;
			SetInBodySpace(ToBodySpace(a_bodyA, a_pivotA), ToBodySpace(a_bodyB, a_pivotB), std::sqrt(x * x + y * y + z * z));
		}

		// members
		Atoms atoms;  // 20

	private:
		hkpStiffSpringConstraintData* ctor()
		{
			using func_t = decltype(&hkpStiffSpringConstraintData::ctor);
			static REL::Relocation<func_t> func{ REL::VariantID(166001, 2261955, 0x19AF480) };  // VR: tested
			return func(this);
		}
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

		// add
		virtual const hkpConstraintData* GetWrappedConstraintData() const;  // 18
		virtual hkpConstraintData*       AccessWrappedConstraintData();     // 19
		virtual hkpConstraintData*       DeepClone() const;                 // 1A

		// members
		hkRefPtr<hkpConstraintData> constraintData;  // 18 - what is wrapped
	};
	static_assert(sizeof(hkpWrappedConstraintData) == 0x20);

	/**
	 * A constraint that tells when it was pushed too hard: a step in which its impulses, squared and summed, are above
	 * threshold squared raises kBreakableConstraintForceExceeded. It holds on: the handler has to destroy the constraint.
	 */
	class __declspec(novtable) hknpBreakableConstraintData :
		public hkpWrappedConstraintData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hknpBreakableConstraintData };
		static constexpr auto VTABLE{ VTABLE::hknpBreakableConstraintData };

		/**
		 * Wraps a_data, which it takes a reference to. Made on Havok's heap with one reference, the caller's.
		 */
		[[nodiscard]] static hknpBreakableConstraintData* Create(hkpConstraintData* a_data, float a_threshold)
		{
			auto* data = static_cast<hknpBreakableConstraintData*>(hkHeap::Alloc(sizeof(hknpBreakableConstraintData)));
			if (data) {
				data->ctor(a_data);
				data->threshold = a_threshold;
			}
			return data;
		}

		// members
		float threshold;  // 20 - an impulse; 10 from the constructor

	private:
		hknpBreakableConstraintData* ctor(hkpConstraintData* a_data)
		{
			using func_t = decltype(&hknpBreakableConstraintData::ctor);
			static REL::Relocation<func_t> func{ REL::RelocationID(785479, 2261472) };  // VR: tested
			return func(this, a_data);
		}
	};
	static_assert(sizeof(hknpBreakableConstraintData) == 0x28);

	/**
	 * A constraint that gives way: the solver's tau is multiplied by strength, so the joint works out only that part of its
	 * error in each solver step.
	 */
	class __declspec(novtable) hknpMalleableConstraintData :
		public hkpWrappedConstraintData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hknpMalleableConstraintData };
		static constexpr auto VTABLE{ VTABLE::hknpMalleableConstraintData };

		/**
		 * Wraps a_data, which it takes a reference to. a_wantsRuntime keeps the solver's results. Made on Havok's heap with one
		 * reference, the caller's.
		 */
		[[nodiscard]] static hknpMalleableConstraintData* Create(hkpConstraintData* a_data, float a_strength, bool a_wantsRuntime = false)
		{
			auto* data = static_cast<hknpMalleableConstraintData*>(hkHeap::Alloc(sizeof(hknpMalleableConstraintData)));
			if (data) {
				data->ctor(a_data, a_wantsRuntime);
				data->strength = a_strength;
			}
			return data;
		}

		// members
		hknpBridgeConstraintAtom atom;          // 20
		hkBool                   wantsRuntime;  // 38
		float                    strength;      // 3C - 0.01 from the constructor

	private:
		hknpMalleableConstraintData* ctor(hkpConstraintData* a_data, bool a_wantsRuntime)
		{
			using func_t = decltype(&hknpMalleableConstraintData::ctor);
			static REL::Relocation<func_t> func{ REL::RelocationID(1075416, 2282181) };  // VR: tested
			return func(this, a_data, a_wantsRuntime);
		}
	};
	static_assert(sizeof(hknpMalleableConstraintData) == 0x40);
}
