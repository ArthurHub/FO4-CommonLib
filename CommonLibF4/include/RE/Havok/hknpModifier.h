#pragma once

#include "RE/Bethesda/BSTSingleton.h"
#include "RE/Havok/hkArray.h"

namespace RE
{
	class hkVector4f;
	class hknpContactJacobian;
	class hknpSimulationThreadContext;
	class hknpStreamContactJacobian;
	struct hknpCdBody;
	struct hknpCdBodyBase;
	struct hknpManifold;
	struct hknpManifoldCollisionCache;
	struct hknpModifierSharedData;
	struct hknpSolverInfo;

	/**
	 * Something that looks at or changes the contacts of a step: hknpModifierManager::AddModifier adds one for the pairs with
	 * certain flags. Its callbacks run on the physics' threads, several at a time. A class that derives from it overrides
	 * GetCallbackMask, which has no body here as in the engine, and the callbacks it asks for; the others do nothing.
	 */
	class __declspec(novtable) hknpModifier
	{
	public:
		/**
		 * The last argument of ManifoldCreatedCallback.
		 */
		struct ManifoldCreatedCallbackInput
		{
		public:
			// members
			hknpManifoldCollisionCache* collisionCache;  // 00
			hknpManifoldCollisionCache* storedCache;     // 08 - the same cache where it is stored
			hknpManifold*               manifold;        // 10
		};

		/**
		 * The second argument of PostContactSolve and PostContactImpulseClipped.
		 */
		struct ContactSolverCallbackInput
		{
		public:
			// members
			hknpContactJacobian*        jacobian;        // 00
			hknpContactJacobian*        jacobianAgain;   // 08 - the same one, for the stream solver
			hknpManifoldCollisionCache* collisionCache;  // 10 - nullptr for a contact without one
			std::uint8_t                manifoldIndex;   // 18 - in the jacobian
			std::int32_t                wasClipped;      // 1C - not 0: the solver clipped an impulse to its maximum; any value for a contact without a maximum
		};

		static constexpr auto RTTI{ RTTI::hknpModifier };
		static constexpr auto VTABLE{ VTABLE::hknpModifier };

		// add
		virtual ~hknpModifier() = default;                                                                                                                                                                                                                                                                                                             // 00
		virtual std::uint32_t GetCallbackMask();                                                                                                                                                                                                                                                                                                       // 01 - a bit per hknpModifierManager::Callback that it wants
		virtual void          ManifoldCreatedCallback(hknpSimulationThreadContext& /*a_context*/, hknpModifierSharedData& /*a_shared*/, hknpCdBody& /*a_bodyA*/, hknpCdBody& /*a_bodyB*/, ManifoldCreatedCallbackInput* /*a_input*/) {}                                                                                                                // 02 - PDB: hknpTriggerModifier::manifoldCreatedCallback(hknpSimulationThreadContext&,hknpModifierSharedData&,hknpCdBody&,hknpCdBody&,hknpModifier::ManifoldCreatedCallbackInput*)
		virtual void          ManifoldProcessCallback(hknpSimulationThreadContext& /*a_context*/, hknpModifierSharedData& /*a_shared*/, hknpCdBody& /*a_bodyA*/, hknpCdBody& /*a_bodyB*/, hknpManifold* /*a_manifold*/) {}                                                                                                                             // 03 - PDB: hknpTriggerModifier::manifoldProcessCallback(hknpSimulationThreadContext&,hknpModifierSharedData&,hknpCdBody&,hknpCdBody&,hknpManifold*)
		virtual void          ManifoldDestroyedCallback(hknpSimulationThreadContext& /*a_context*/, hknpModifierSharedData& /*a_shared*/, hknpCdBodyBase& /*a_bodyA*/, hknpCdBodyBase& /*a_bodyB*/, hknpManifoldCollisionCache* /*a_cache*/, std::int32_t /*a_reason*/) {}                                                                             // 04 - PDB: hknpContactImpulseEventCreator::manifoldDestroyedCallback(hknpSimulationThreadContext&,hknpModifierSharedData&,hknpCdBodyBase&,hknpCdBodyBase&,hknpManifoldCollisionCache*,hknpCollisionCacheDestructReason::Enum)
		virtual void          PostContactJacobianSetup(hknpSimulationThreadContext& /*a_context*/, const hknpSolverInfo& /*a_solverInfo*/, hknpCdBodyBase& /*a_bodyA*/, hknpCdBodyBase& /*a_bodyB*/, hknpManifoldCollisionCache* /*a_cache*/, hknpManifold* /*a_manifold*/, hknpContactJacobian* /*a_jacobian*/, std::int32_t /*a_manifoldIndex*/) {}  // 05 - PDB: hknpTriggerModifier::postContactJacobianSetup(hknpSimulationThreadContext&,hknpSolverInfo&,hknpCdBodyBase&,hknpCdBodyBase&,hknpManifoldCollisionCache*,hknpManifold*,hknpContactJacobian*,int)
		virtual void          PostContactJacobianReused(hknpSimulationThreadContext& /*a_context*/, const hknpSolverInfo& /*a_solverInfo*/, hknpCdBodyBase& /*a_bodyA*/, hknpCdBodyBase& /*a_bodyB*/, hknpManifoldCollisionCache* /*a_cache*/, hknpStreamContactJacobian* /*a_jacobian*/) {}                                                           // 06 - PDB: hknpSoftContactModifier::postContactJacobianReused(hknpSimulationThreadContext&,hknpSolverInfo&,hknpCdBodyBase&,hknpCdBodyBase&,hknpManifoldCollisionCache*,hknpStreamContactJacobian*)
		virtual void          PostContactSolve(hknpSimulationThreadContext& /*a_context*/, const ContactSolverCallbackInput& /*a_input*/, const hkVector4f& /*a_impulses*/, float /*a_unk4*/) {}                                                                                                                                                       // 07 - PDB: hknpContactImpulseEventCreator::postContactSolve(hknpSimulationThreadContext&,hknpModifier::ContactSolverCallbackInput&,hkVector4f&,float)
		virtual void          PostContactImpulseClipped(hknpSimulationThreadContext& /*a_context*/, const ContactSolverCallbackInput& /*a_input*/, const float& /*a_unk3*/, const float& /*a_unk4*/) {}                                                                                                                                                // 08 - PDB: hknpContactImpulseClippedEventCreator::postContactImpulseClipped(hknpSimulationThreadContext&,hknpModifier::ContactSolverCallbackInput&,float&,float&)
		virtual void          PostConstraintExport() {}                                                                                                                                                                                                                                                                                                // 09 - PDB: hknpConstraintForceEventCreator::postConstraintExport(hknpSimulationThreadContext&,hknpModifier::ConstraintSolverCallbackInput&,hkpSolverResults*)
		virtual std::int32_t  CompositeKeysCallback(hknpSimulationThreadContext& /*a_context*/, void* /*a_queryContext*/, void* /*a_query*/, void* /*a_shapeInfoA*/, void* /*a_shapeInfoB*/, std::uint32_t* /*a_shapeKeys*/, std::int32_t a_numKeys, std::int32_t /*a_capacity*/) { return a_numKeys; }                                                // 0A - the parts of a composite near the other shape were found: the modifier may take shape keys out before they are collided, or put some in up to a_capacity, and returns how many there are now
		virtual void          modifyMotionGravity() {}                                                                                                                                                                                                                                                                                                 // 0B - never called: no code reads the entries of its bit, 8 - PDB: hknpModifier::modifyMotionGravity(hknpSimulationThreadContext const &,hknpMotionId,hkVector4f &)
		virtual void          PairCollideCallback(hknpSimulationThreadContext& /*a_context*/, hknpModifierSharedData& /*a_shared*/, hknpCdBody& /*a_bodyA*/, hknpCdBody& /*a_bodyB*/, void* /*a_collisionCache*/) {}                                                                                                                                   // 0C - each pair, right before it is collided
		virtual void          PairActivatedCallback(hknpSimulationThreadContext& /*a_context*/, hknpModifierSharedData& /*a_shared*/, hknpCdBody& /*a_bodyA*/, hknpCdBody& /*a_bodyB*/, void* /*a_collisionCache*/) {}                                                                                                                                 // 0D - each pair whose cache wakes with its island; the same bit as PairCollideCallback
	};
	static_assert(sizeof(hknpModifier) == 0x8);

	/**
	 * A hknpModifier of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hknpBSMoveLimitModifier :
		public hknpModifier,                             // 00
		public BSTSingletonSDM<hknpBSMoveLimitModifier>  // 08
	{
	public:
		static constexpr auto RTTI{ RTTI::hknpBSMoveLimitModifier };
		static constexpr auto VTABLE{ VTABLE::hknpBSMoveLimitModifier };

		// members
		std::uint8_t unk09[0x7];  // 09
	};
	static_assert(sizeof(hknpBSMoveLimitModifier) == 0x10);

	/**
	 * A hknpModifier of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hknpBackfaceCollisionModifier :
		public hknpModifier,                                   // 00
		public BSTSingletonSDM<hknpBackfaceCollisionModifier>  // 08
	{
	public:
		static constexpr auto RTTI{ RTTI::hknpBackfaceCollisionModifier };
		static constexpr auto VTABLE{ VTABLE::hknpBackfaceCollisionModifier };

		// members
		std::uint8_t unk09[0x7];  // 09
	};
	static_assert(sizeof(hknpBackfaceCollisionModifier) == 0x10);

	/**
	 * A hknpModifier of the engine's. It adds no fields to hknpModifier.
	 */
	class __declspec(novtable) hknpConstraintForceEventCreator :
		public hknpModifier  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hknpConstraintForceEventCreator };
		static constexpr auto VTABLE{ VTABLE::hknpConstraintForceEventCreator };
	};
	static_assert(sizeof(hknpConstraintForceEventCreator) == 0x8);

	/**
	 * A hknpModifier of the engine's. It adds no fields to hknpModifier.
	 */
	class __declspec(novtable) hknpConstraintForceExceededEventCreator :
		public hknpModifier  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hknpConstraintForceExceededEventCreator };
		static constexpr auto VTABLE{ VTABLE::hknpConstraintForceExceededEventCreator };
	};
	static_assert(sizeof(hknpConstraintForceExceededEventCreator) == 0x8);

	/**
	 * A hknpModifier of the engine's. It adds no fields to hknpModifier.
	 */
	class __declspec(novtable) hknpContactImpulseClippedEventCreator :
		public hknpModifier  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hknpContactImpulseClippedEventCreator };
		static constexpr auto VTABLE{ VTABLE::hknpContactImpulseClippedEventCreator };
	};
	static_assert(sizeof(hknpContactImpulseClippedEventCreator) == 0x8);

	/**
	 * A hknpModifier of the engine's. It adds no fields to hknpModifier.
	 */
	class __declspec(novtable) hknpContactImpulseEventCreator :
		public hknpModifier  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hknpContactImpulseEventCreator };
		static constexpr auto VTABLE{ VTABLE::hknpContactImpulseEventCreator };
	};
	static_assert(sizeof(hknpContactImpulseEventCreator) == 0x8);

	/**
	 * A hknpModifier of the engine's. It adds no fields to hknpModifier.
	 */
	class __declspec(novtable) hknpManifoldEventCreator :
		public hknpModifier  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hknpManifoldEventCreator };
		static constexpr auto VTABLE{ VTABLE::hknpManifoldEventCreator };
	};
	static_assert(sizeof(hknpManifoldEventCreator) == 0x8);

	/**
	 * A hknpModifier of the engine's. It adds no fields to hknpModifier.
	 */
	class __declspec(novtable) hknpMassChangerModifier :
		public hknpModifier  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hknpMassChangerModifier };
		static constexpr auto VTABLE{ VTABLE::hknpMassChangerModifier };
	};
	static_assert(sizeof(hknpMassChangerModifier) == 0x8);

	/**
	 * A hknpModifier of the engine's. It adds no fields to hknpModifier.
	 */
	class __declspec(novtable) hknpRestitutionModifier :
		public hknpModifier  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hknpRestitutionModifier };
		static constexpr auto VTABLE{ VTABLE::hknpRestitutionModifier };
	};
	static_assert(sizeof(hknpRestitutionModifier) == 0x8);

	/**
	 * A hknpModifier of the engine's. It adds no fields to hknpModifier.
	 */
	class __declspec(novtable) hknpSoftContactModifier :
		public hknpModifier  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hknpSoftContactModifier };
		static constexpr auto VTABLE{ VTABLE::hknpSoftContactModifier };
	};
	static_assert(sizeof(hknpSoftContactModifier) == 0x8);

	/**
	 * A hknpModifier of the engine's. It adds no fields to hknpModifier.
	 */
	class __declspec(novtable) hknpSurfaceVelocityModifier :
		public hknpModifier  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hknpSurfaceVelocityModifier };
		static constexpr auto VTABLE{ VTABLE::hknpSurfaceVelocityModifier };
	};
	static_assert(sizeof(hknpSurfaceVelocityModifier) == 0x8);

	/**
	 * A hknpModifier of the engine's. It adds no fields to hknpModifier.
	 */
	class __declspec(novtable) hknpTriggerModifier :
		public hknpModifier  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hknpTriggerModifier };
		static constexpr auto VTABLE{ VTABLE::hknpTriggerModifier };
	};
	static_assert(sizeof(hknpTriggerModifier) == 0x8);

	/**
	 * A hknpModifier of the engine's. It adds no fields.
	 */
	class __declspec(novtable) RagdollFurnitureModifier :
		public hknpModifier,                              // 00
		public BSTSingletonSDM<RagdollFurnitureModifier>  // 08
	{
	public:
		static constexpr auto RTTI{ RTTI::RagdollFurnitureModifier };
		static constexpr auto VTABLE{ VTABLE::RagdollFurnitureModifier };

		// override (hknpModifier)
		~RagdollFurnitureModifier() override;                                                                                                                                                                              // 00
		std::uint32_t GetCallbackMask() override;                                                                                                                                                                          // 01
		void          ManifoldProcessCallback(hknpSimulationThreadContext& /*a_context*/, hknpModifierSharedData& /*a_shared*/, hknpCdBody& /*a_bodyA*/, hknpCdBody& /*a_bodyB*/, hknpManifold* /*a_manifold*/) override;  // 03
	};
	static_assert(sizeof(RagdollFurnitureModifier) == 0x10);
}
