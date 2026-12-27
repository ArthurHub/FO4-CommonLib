#pragma once

#include "RE/Havok/hkVector4.h"
#include "RE/Havok/hknpBodyId.h"
#include "RE/Havok/hknpWorldCinfo.h"

namespace RE
{
	struct hknpManifold;

	class hknpContactJacobian;
	struct hkcdManifold4;
	struct hknpManifoldCollisionCache;
	struct hknpMotion;
	struct hknpSolverInfo;

	/**
	 * What the contact solver is given for one manifold, of the solver type the game uses (hknpContactSolverType::Enum::kStream):
	 * the normal, a row for each point, and behind the rows the friction's and what the modifiers added. The solver's threads
	 * read it in Solve, so change one in hknpModifier::PostContactJacobianSetup or PostContactJacobianReused.
	 */
	class alignas(0x10) hknpStreamContactJacobian
	{
	public:
		enum class ManifoldType : std::uint8_t
		{
			kNormal = 0,
			kTrigger = 1,
			kDisabled = 3  // hknpContactJacobianUtil::DisableContacts
		};

		enum FlagsEnum : std::uint8_t
		{
			kSticky = 1u << 2  // hknpContactJacobianUtil::EnableStickiness; also when the material asks for it
		};

		/**
		 * The row of a contact point.
		 */
		struct Point
		{
		public:
			// members
			float angularA[3];    // 00 - in A's axes
			float effectiveMass;  // 0C
			float angularB[3];    // 10 - in B's axes
			float rhs;            // 1C - the speed the solver brings the point to: the distance by hknpSolverInfo::rhsFactor, above 0 for a penetration
		};
		static_assert(sizeof(Point) == 0x20);

		/**
		 * One of the friction's two rows along the surface.
		 */
		struct Slide
		{
		public:
			// members
			float axis[3];            // 00 - in the world's axes
			float rhs;                // 0C
			float angularA[3];        // 10 - in A's axes
			float effectiveMassCopy;  // 1C - the solver doesn't read it
			float angularB[3];        // 20 - in B's axes
			float effectiveMass;      // 2C
		};
		static_assert(sizeof(Slide) == 0x30);

		/**
		 * The friction's rows: two along the surface and one for the twist about the normal.
		 */
		struct Friction
		{
		public:
			// members
			Slide slides[2];           // 00
			float twistAngularA[3];    // 60
			float twistEffectiveMass;  // 6C
			float twistAngularB[3];    // 70
			float twistRhs;            // 7C
			float unk80;               // 80 - ties the two slides together
			float maxImpulse;          // 84 - of one iteration, set each step from the last step's push: 0 for no grip
			float maxTwistImpulse;     // 88 - the same for the twist
			float coefficient;         // 8C - for frictionType 4, which limits by the push of the iteration
		};
		static_assert(sizeof(Friction) == 0x90);

		/**
		 * numPoints rows.
		 */
		[[nodiscard]] Point*       GetPoints() noexcept { return reinterpret_cast<Point*>(this + 1); }
		[[nodiscard]] const Point* GetPoints() const noexcept { return reinterpret_cast<const Point*>(this + 1); }

		/**
		 * The friction behind the points; null while the contact has none, as in the step it is made.
		 */
		[[nodiscard]] Friction* GetFriction() noexcept { return frictionType >= 3 ? reinterpret_cast<Friction*>(GetPoints() + numPoints) : nullptr; }

		// members
		std::uint8_t                unk00;              // 00 - bit 3: maxImpulse is set
		std::uint8_t                flags;              // 01
		std::uint8_t                numPoints;          // 02
		std::uint8_t                frictionType;       // 03 - 3 or 4 with rows for the friction, see GetFriction
		std::uint8_t                modifierData;       // 04 - which data follows the friction's rows
		ManifoldType                manifoldType;       // 05
		std::uint8_t                unk06;              // 06
		std::uint8_t                pad07;              // 07
		hknpBodyId                  bodyIds[2];         // 08
		std::uint32_t               solverIds[2];       // 10 - hknpMotion::solverId
		float                       maxImpulse;         // 18 - above it the impulse is clipped
		std::uint32_t               pad1C;              // 1C
		hkVector4f                  normal;             // 20 - w belongs to the linear part
		std::uint16_t               triangleNormal[3];  // 30 - packed, of the first three points
		std::uint16_t               pad36;              // 36
		hknpManifoldCollisionCache* collisionCache;     // 38 - where the pair's is stored
	};
	static_assert(sizeof(hknpStreamContactJacobian) == 0x40);

	/**
	 * Reads and changes a contact jacobian of either solver. Its functions are for a hknpModifier's callbacks on the physics'
	 * threads: a_type is the world's contactSolverType, the jacobian the callback's.
	 */
	namespace hknpContactJacobianUtil
	{
		/**
		 * The solver leaves the manifold out in this step.
		 */
		inline void DisableContacts(hknpContactSolverType::Enum a_type, hknpContactJacobian* a_jacobian)
		{
			using func_t = decltype(&DisableContacts);
			static REL::Relocation<func_t> func{ REL::RelocationID(496730, 2260803) };  // VR: tested
			return func(a_type, a_jacobian);
		}

		/**
		 * Lets an iteration of the solver take back what earlier ones of the step pushed; it never pulls on bodies that part. The stream
		 * solver's contacts have it from the start.
		 */
		inline void EnableStickiness(hknpContactSolverType::Enum a_type, hknpContactJacobian* a_jacobian, bool a_enable)
		{
			using func_t = decltype(&EnableStickiness);
			static REL::Relocation<func_t> func{ REL::RelocationID(1346624, 2260811) };  // VR: tested
			return func(a_type, a_jacobian, a_enable);
		}

		/**
		 * How strongly the solver corrects the points: below 1 softens the contact.
		 */
		inline void ScaleEffectiveMass(hknpContactSolverType::Enum a_type, hknpContactJacobian* a_jacobian, float a_factor)
		{
			using func_t = decltype(&ScaleEffectiveMass);
			static REL::Relocation<func_t> func{ REL::RelocationID(310333, 2260805) };  // VR: tested
			return func(a_type, a_jacobian, a_factor);
		}

		/**
		 * Scales the friction's rows, when the contact has some. The stream solver doesn't read the masses this scales, but for the
		 * twist's: for less grip set hknpStreamContactJacobian::Friction::maxImpulse.
		 */
		inline void ScaleFriction(hknpContactSolverType::Enum a_type, hknpContactJacobian* a_jacobian, float a_massFactor, float a_rhsFactor)
		{
			using func_t = decltype(&ScaleFriction);
			static REL::Relocation<func_t> func{ REL::RelocationID(1108302, 2260804) };  // VR: tested
			return func(a_type, a_jacobian, a_massFactor, a_rhsFactor);
		}

		/**
		 * Scales what the points push apart by: 0 leaves an overlap as it is but still stops the bodies.
		 */
		inline void ScalePenetrations(hknpContactSolverType::Enum a_type, hknpContactJacobian* a_jacobian, float a_factor)
		{
			using func_t = decltype(&ScalePenetrations);
			static REL::Relocation<func_t> func{ REL::RelocationID(921742, 2260806) };  // VR: tested
			return func(a_type, a_jacobian, a_factor);
		}

		/**
		 * Makes B's surface move against A's, as a conveyor belt does.
		 */
		inline void SetSurfaceVelocity(hknpContactSolverType::Enum a_type, hknpContactJacobian* a_jacobian, const hknpSolverInfo& a_solverInfo, const hkVector4f& a_linear, const hkVector4f& a_angular)
		{
			using func_t = decltype(&SetSurfaceVelocity);
			static REL::Relocation<func_t> func{ REL::RelocationID(1080751, 2260812) };  // VR: tested
			return func(a_type, a_jacobian, a_solverInfo, a_linear, a_angular);
		}

		/**
		 * hknpStreamContactJacobian::Point::effectiveMass.
		 */
		[[nodiscard]] inline float* AccessPointEffectiveMass(hknpContactSolverType::Enum a_type, hknpContactJacobian* a_jacobian, std::int32_t a_point)
		{
			using func_t = decltype(&AccessPointEffectiveMass);
			static REL::Relocation<func_t> func{ REL::RelocationID(1001149, 2260808) };  // VR: tested
			return func(a_type, a_jacobian, a_point);
		}

		/**
		 * hknpStreamContactJacobian::Point::rhs.
		 */
		[[nodiscard]] inline float* AccessPointRhs(hknpContactSolverType::Enum a_type, hknpContactJacobian* a_jacobian, std::int32_t a_point)
		{
			using func_t = decltype(&AccessPointRhs);
			static REL::Relocation<func_t> func{ REL::RelocationID(735646, 2260809) };  // VR: tested
			return func(a_type, a_jacobian, a_point);
		}

		/**
		 * Its number of points, up to 4.
		 */
		[[nodiscard]] inline std::int32_t GetNumContactPoints(hknpContactSolverType::Enum a_type, const hknpContactJacobian* a_jacobian)
		{
			using func_t = decltype(&GetNumContactPoints);
			static REL::Relocation<func_t> func{ REL::RelocationID(1028709, 2260801) };  // VR: tested
			return func(a_type, a_jacobian);
		}

		/**
		 * The part of A's shape that touches. Only for a contact with modifier data.
		 */
		[[nodiscard]] inline std::uint32_t GetShapeKeyA(hknpContactSolverType::Enum a_type, const hknpContactJacobian* a_jacobian)
		{
			using func_t = decltype(&GetShapeKeyA);
			static REL::Relocation<func_t> func{ REL::RelocationID(1387874, 2260797) };  // VR: checked
			return func(a_type, a_jacobian);
		}

		/**
		 * The part of B's shape that touches. Only for a contact with modifier data.
		 */
		[[nodiscard]] inline std::uint32_t GetShapeKeyB(hknpContactSolverType::Enum a_type, const hknpContactJacobian* a_jacobian)
		{
			using func_t = decltype(&GetShapeKeyB);
			static REL::Relocation<func_t> func{ REL::RelocationID(1121979, 2260798) };  // VR: checked
			return func(a_type, a_jacobian);
		}

		/**
		 * The first body.
		 */
		[[nodiscard]] inline hknpBodyId GetBodyIdA(hknpContactSolverType::Enum a_type, const hknpContactJacobian* a_jacobian)
		{
			using func_t = hknpBodyId* (*)(hknpBodyId*, hknpContactSolverType::Enum, const hknpContactJacobian*);
			static REL::Relocation<func_t> func{ REL::RelocationID(510588, 2260795) };  // VR: tested
			hknpBodyId                     id;
			func(&id, a_type, a_jacobian);
			return id;
		}

		/**
		 * The second body.
		 */
		[[nodiscard]] inline hknpBodyId GetBodyIdB(hknpContactSolverType::Enum a_type, const hknpContactJacobian* a_jacobian)
		{
			using func_t = hknpBodyId* (*)(hknpBodyId*, hknpContactSolverType::Enum, const hknpContactJacobian*);
			static REL::Relocation<func_t> func{ REL::RelocationID(949314, 2260796) };  // VR: tested
			hknpBodyId                     id;
			func(&id, a_type, a_jacobian);
			return id;
		}

		/**
		 * The contact points in the world and their distances, from the jacobian and the motions it was made for.
		 */
		inline void CalculateContactPointsPosition(hknpContactSolverType::Enum a_type, const hknpContactJacobian* a_jacobian, const hknpSolverInfo& a_solverInfo, const hknpMotion& a_motionA, const hknpMotion& a_motionB, hkcdManifold4* a_manifold)
		{
			using func_t = decltype(&CalculateContactPointsPosition);
			static REL::Relocation<func_t> func{ REL::RelocationID(110073, 2260813) };  // VR: tested
			return func(a_type, a_jacobian, a_solverInfo, a_motionA, a_motionB, a_manifold);
		}
	}

	/**
	 * Turns contacts into what the physics solver works on.
	 */
	namespace StreamContactSolver
	{
		/**
		 * Writes the solver's rows for one contact of two bodies and returns them, null for a contact without points.
		 * The arguments but the manifold aren't mapped.
		 */
		[[nodiscard]] inline hknpStreamContactJacobian* buildContact(const void* a_solverInfo, const hknpManifold* a_manifold, const void* a_config, void* a_buildState, void* a_constraintState, const void* a_bodyA, const void* a_bodyB, void* a_writer)
		{
			using func_t = decltype(&buildContact);
			static REL::Relocation<func_t> func{ REL::RelocationID(253820, 2257614) };  // VR: checked
			return func(a_solverInfo, a_manifold, a_config, a_buildState, a_constraintState, a_bodyA, a_bodyB, a_writer);
		}
	}
}
