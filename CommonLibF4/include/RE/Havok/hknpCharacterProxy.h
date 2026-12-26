#pragma once

#include "RE/Havok/hkAabb.h"
#include "RE/Havok/hkArray.h"
#include "RE/Havok/hkMatrix3.h"
#include "RE/Havok/hkRefPtr.h"
#include "RE/Havok/hkReferencedObject.h"
#include "RE/Havok/hkVector4.h"
#include "RE/Havok/hknpBodyId.h"

namespace RE
{
	class hknpCharacterProxy;
	class hknpShape;
	class hknpWorld;
	struct hkContactPoint;
	struct hkSimplexSolverInput;
	struct hknpCharacterObjectInteractionEvent;
	struct hknpCharacterObjectInteractionResult;

	/**
	 * One surface a character proxy touches: an element of its manifold.
	 */
	struct hknpCharacterProxyContact
	{
	public:
		// members
		hkVector4f    position;             // 00
		hkVector4f    separatingNormal;     // 10
		float         distance;             // 20 - to the surface, below 0 inside it
		float         fraction;             // 24 - of the cast that found it
		hknpBodyId    bodyId;               // 28 - the body touched
		std::uint32_t shapeKey;             // 2C - the part of its shape
		std::uint32_t characterShapeKey;    // 30
		std::uint32_t collisionFilterInfo;  // 34 - the body's
		bool          unk38;                // 38
		std::uint8_t  pad39[7];             // 39
	};
	static_assert(sizeof(hknpCharacterProxyContact) == 0x40);

	/**
	 * What hkSimplexSolverSolve moves a character proxy through: the surfaces the proxy's manifold became, one
	 * 0x40-byte hkSurfaceConstraintInfo each. FireConstraintsProcessed hands it to the listeners before the solve.
	 */
	struct hkSimplexSolverInput
	{
	public:
		/**
		 * A plane the character may not cross, with the speed and the friction of the surface behind it.
		 */
		struct Constraint
		{
		public:
			// members
			hkVector4f    plane;                    // 00 - the normal, and in w the distance to it
			hkVector4f    velocity;                 // 10
			float         staticFriction;           // 20
			float         extraUpStaticFriction;    // 24 - added when the character is pushed up the slope
			float         extraDownStaticFriction;  // 28
			float         dynamicFriction;          // 2C - 1 for none
			std::int32_t  priority;                 // 30 - the higher one wins between surfaces that can't both be kept
			std::uint32_t pad34[3];                 // 34
		};
		static_assert(sizeof(Constraint) == 0x40);

		// members
		hkVector4f    position;            // 00 - the solve starts its output's +00 from it
		hkVector4f    velocity;            // 10 - and its output's +10
		hkVector4f    maxSurfaceVelocity;  // 20
		hkVector4f    upVector;            // 30
		float         deltaTime;           // 40
		float         minDeltaTime;        // 44 - the solve ends when less than this is left
		void*         constraints;         // 48 - hkSurfaceConstraintInfo[numConstraints]
		std::int32_t  numConstraints;      // 50
		std::uint32_t pad54;               // 54
		std::uint64_t pad58;               // 58
	};
	static_assert(offsetof(hkSimplexSolverInput, constraints) == 0x48);
	static_assert(sizeof(hkSimplexSolverInput) == 0x60);

	/**
	 * Told what a character proxy runs into. A mod's own listener derives from it, sets memSizeAndRefCount to 1 (a
	 * memory size of 0 keeps the proxy from counting references to it) and goes in with hknpCharacterProxy::AddListener.
	 */
	class __declspec(novtable) hknpCharacterProxyListener :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hknpCharacterProxyListener };
		static constexpr auto VTABLE{ VTABLE::hknpCharacterProxyListener };

		// add
		virtual void ProcessConstraintsCallback([[maybe_unused]] const hknpCharacterProxy* a_proxy, [[maybe_unused]] const hkArray<hknpCharacterProxyContact>& a_manifold, [[maybe_unused]] hkSimplexSolverInput& a_input) { return; }          // 04 - the surfaces it is about to be solved against
		virtual void ContactPointAddedCallback([[maybe_unused]] const hknpCharacterProxy* a_proxy, [[maybe_unused]] const hknpCharacterProxyContact& a_contact) { return; }                                                                     // 05
		virtual void ContactPointRemovedCallback([[maybe_unused]] const hknpCharacterProxy* a_proxy, [[maybe_unused]] const hknpCharacterProxyContact& a_contact) { return; }                                                                   // 06
		virtual void CharacterInteractionCallback([[maybe_unused]] hknpCharacterProxy* a_proxy, [[maybe_unused]] hknpCharacterProxy* a_otherProxy, [[maybe_unused]] const hkContactPoint& a_contact) { return; }                                // 07
		virtual void ObjectInteractionCallback([[maybe_unused]] hknpCharacterProxy* a_proxy, [[maybe_unused]] const hknpCharacterObjectInteractionEvent& a_event, [[maybe_unused]] hknpCharacterObjectInteractionResult& a_result) { return; }  // 08
		virtual void ShapeChangedCallback([[maybe_unused]] hknpCharacterProxy* a_proxy) { return; }                                                                                                                                             // 09 - also when it is added
		virtual void PostSolveCallback([[maybe_unused]] hknpCharacterProxy* a_proxy) { return; }                                                                                                                                                // 0A - from the proxy's world post-solve signal
		virtual void TriggerVolumeInteractionCallback([[maybe_unused]] hknpCharacterProxy* a_proxy, [[maybe_unused]] hknpBodyId a_triggerBody, [[maybe_unused]] std::uint32_t a_shapeKey, [[maybe_unused]] std::uint32_t a_status) { return; }  // 0B
	};
	static_assert(sizeof(hknpCharacterProxyListener) == 0x10);

	/**
	 * Havok's character proxy: a shape cast through the world each step. The engine's is a hknpBSCharacterProxy,
	 * made by bhkCharacterProxy::Init; bhkCharProxyController::GetCharacterProxy finds an actor's.
	 */
	class __declspec(novtable) hknpCharacterProxy :
		public hkReferencedObject  // 000
	{
	public:
		static constexpr auto RTTI{ RTTI::hknpCharacterProxy };
		static constexpr auto VTABLE{ VTABLE::hknpCharacterProxy };

		using Contact = hknpCharacterProxyContact;

		// Adds a listener, with a reference on it, and calls its ShapeChangedCallback.
		void AddListener(hknpCharacterProxyListener* a_listener)
		{
			using func_t = decltype(&hknpCharacterProxy::AddListener);
			static REL::Relocation<func_t> func{ REL::RelocationID(723671, 2266311) };  // VR: tested
			return func(this, a_listener);
		}

		// Removes a listener and releases the proxy's reference on it.
		void RemoveListener(hknpCharacterProxyListener* a_listener)
		{
			using func_t = decltype(&hknpCharacterProxy::RemoveListener);
			static REL::Relocation<func_t> func{ REL::RelocationID(363893, 2266312) };  // VR: tested
			return func(this, a_listener);
		}

		// Gives the proxy another shape (with a reference) and rebuilds its manifold; the body it collects with too.
		void SetShape(hknpShape* a_shape)
		{
			using func_t = decltype(&hknpCharacterProxy::SetShape);
			static REL::Relocation<func_t> func{ REL::RelocationID(1369577, 2266009) };  // VR: tested
			return func(this, a_shape);
		}

		// Calls every listener's ProcessConstraintsCallback, the last added first: what the proxy does before it solves.
		void FireConstraintsProcessed(hkArray<Contact>& a_manifold, hkSimplexSolverInput& a_input)
		{
			using func_t = decltype(&hknpCharacterProxy::FireConstraintsProcessed);
			static REL::Relocation<func_t> func{ REL::RelocationID(429540, 2266316) };  // VR: tested
			return func(this, a_manifold, a_input);
		}

		/**
		 * A trigger the character is in.
		 */
		struct TriggerShape
		{
		public:
			// members
			hknpBodyId    bodyId;    // 0
			std::uint32_t shapeKey;  // 4
			bool          isSeen;    // 8 - in this step: the others were left
		};
		static_assert(sizeof(TriggerShape) == 0xC);

		// members
		hkArray<Contact>                     manifold;                       // 010
		hkRefPtr<hknpShape>                  shape;                          // 020
		std::uint64_t                        userData;                       // 028 - the cinfo's
		hknpBodyId                           bodyId;                         // 030 - the body it collects with, 0x7FFFFFFF without one
		std::uint32_t                        collisionFilterInfo;            // 034
		hknpWorld*                           world;                          // 038 - counted
		hkRotationf                          rotation;                       // 040
		hkVector4f                           position;                       // 070
		hkAabb                               aabb;                           // 080 - of the shape at its rotation, without the position
		hkVector4f                           velocity;                       // 0A0
		hkVector4f                           displacement;                   // 0B0 - of the last step: the way it wanted to go, then the way it went
		float                                dynamicFriction;                // 0C0
		float                                staticFriction;                 // 0C4
		std::uint64_t                        pad0C8;                         // 0C8
		hkVector4f                           up;                             // 0D0 - a unit vector
		float                                keepDistance;                   // 0E0 - how far it stays from what it touches
		float                                keepContactTolerance;           // 0E4
		float                                contactAngleSensitivity;        // 0E8
		std::uint32_t                        userPlanes;                     // 0EC
		float                                maxCharacterSpeedForSolver;     // 0F0
		float                                characterStrength;              // 0F4
		float                                characterMass;                  // 0F8
		std::uint32_t                        pad0FC;                         // 0FC
		hkArray<hknpCharacterProxyListener*> listeners;                      // 100
		hkArray<TriggerShape>                triggers;                       // 110 - it is in
		float                                maxSlopeCosine;                 // 120 - of the cinfo's maxSlope
		float                                penetrationRecoverySpeed;       // 124
		std::int32_t                         maxCastIterations;              // 128
		bool                                 refreshManifoldInCheckSupport;  // 12C
	};
	static_assert(sizeof(hknpCharacterProxy) == 0x130);

	/**
	 * A hknpCharacterProxy of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hknpBSCharacterProxy :
		public hknpCharacterProxy  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hknpBSCharacterProxy };
		static constexpr auto VTABLE{ VTABLE::hknpBSCharacterProxy };

		// members
		std::uint64_t unk130;        // 130
		bool          isSubscribed;  // 138 - to the world's signals
		std::uint8_t  pad139[7];     // 139
	};
	static_assert(sizeof(hknpBSCharacterProxy) == 0x140);
}
