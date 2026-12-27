#pragma once

#include "RE/Bethesda/BSFixedString.h"
#include "RE/Bethesda/BSTSmartPointer.h"
#include "RE/NetImmerse/NiPoint.h"

namespace RE
{
	class BSPathingFaceTarget;

	class BSPathingSolution;

	class NiTransform;

	class BSPathingNode;

	class NiPoint3;

	class BSPathingLocation;
	class BSPathingRequest;
	class IMovementParameters;

	namespace Movement
	{
		struct MaxSpeeds;
	}

	struct __declspec(novtable) IMovementInterface
	{
	public:
		static constexpr auto RTTI{ RTTI::IMovementInterface };
		static constexpr auto VTABLE{ VTABLE::IMovementInterface };

		virtual ~IMovementInterface() = default;  // 00
	};
	static_assert(sizeof(IMovementInterface) == 0x8);

	struct __declspec(novtable) IMovementState :
		public IMovementInterface  // 0
	{
	public:
		static constexpr auto RTTI{ RTTI::IMovementState };
		static constexpr auto VTABLE{ VTABLE::IMovementState };

		enum class CHARACTER_STATE
		{
			kOnGround = 0,
			kJumping = 1,
			kInAir = 2,
			kClimbing = 3,
			kFlying = 4,
			kSwimming = 5,
			kFloating = 6
		};

		// add
		virtual std::uint32_t              DoGetNumericID() const = 0;                                                                     // 01
		virtual void                       DoGetPathingLocation(BSPathingLocation& a_retLocation) const = 0;                               // 02
		virtual void                       DoGetLocation(NiPoint3& a_retLocation) const = 0;                                               // 03
		virtual void                       DoGetEulerAngles(NiPoint3& a_retAngles) const = 0;                                              // 04
		virtual float                      DoGetMovementSpeed() const = 0;                                                                 // 05
		virtual float                      DoGetAnimationSpeed() const = 0;                                                                // 06
		virtual float                      DoGetCurrentSpeed() const = 0;                                                                  // 07
		virtual void                       DoGetRotationSpeed(NiPoint3& a_outRotationSpeed) const = 0;                                     // 08
		virtual void                       DoGetMovementRotation(NiPoint3& a_retMovementRotation) const = 0;                               // 09
		virtual bool                       DoGetCurrentMaxSpeeds(Movement::MaxSpeeds& a_retMaxSpeeds) const = 0;                           // 0A
		virtual float                      DoGetMovementRadius() const = 0;                                                                // 0B
		virtual float                      DoGetMovementWidth() const = 0;                                                                 // 0C
		virtual float                      DoGetMovementLength() const = 0;                                                                // 0D
		virtual float                      DoGetMovementHeight() const = 0;                                                                // 0E
		virtual float                      DoGetMovementPitch() const = 0;                                                                 // 0F
		virtual float                      DoGetLookingHeight() const = 0;                                                                 // 10
		virtual float                      DoGetPathingRadius() const = 0;                                                                 // 11
		virtual bool                       DoMakeDefaultMovementParameters(BSTSmartPointer<IMovementParameters>& a_parameters) const = 0;  // 12
		virtual const IMovementParameters& DoGetDefaultMovementParameters() const = 0;                                                     // 13
		virtual float                      DoGetFlightAngleGain() const = 0;                                                               // 14
		virtual CHARACTER_STATE            DoGetCharacterState() const = 0;                                                                // 15
		virtual bool                       DoGetUseVelocityObstacles() const = 0;                                                          // 16
		virtual std::uint32_t              DoGetCollisionFilter() const = 0;                                                               // 17
		virtual bool                       DoCanRotate() const = 0;                                                                        // 18
		virtual bool                       DoUpdatePathingRequest(const BSTSmartPointer<BSPathingRequest>& a_request) const = 0;           // 19
		virtual void                       DoGetFaceTargetSource(NiPoint3& a_location, NiPoint3& a_orientation) const = 0;                 // 1A
		virtual bool                       DoGetFaceTargetAllowRoll() const = 0;                                                           // 1B
		virtual bool                       DoShouldDecelerateToStop(float a_currentSpeed, float& a_nonDecelerateStopDistance) const = 0;   // 1C
		virtual void                       DoGetMaxAngles(NiPoint3& a_maxAngles) const = 0;                                                // 1D
		virtual void                       DoGetLookingLocation(NiPoint3& a_location) const = 0;                                           // 1E
		virtual bool                       DoGetSprinting() const = 0;                                                                     // 1F
		virtual bool                       DoIsHovering() const = 0;                                                                       // 20
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
		// FO4VR only. ActorState returns its extra movement bit (ActorState::vrMoveModeFlag).
		virtual bool DoGetVRMoveModeFlag() const = 0;  // VR 21
#endif

		/**
		 * Whether a movement is asked for: DoGetMovementSpeed() is 5 or more.
		 */
		[[nodiscard]] bool RequestedMoving() const
		{
			using func_t = decltype(&IMovementState::RequestedMoving);
			static REL::Relocation<func_t> func{ REL::RelocationID(1147436, 2301279) };  // VR: tested
			return func(this);
		}
	};
	static_assert(sizeof(IMovementState) == 0x8);

	// The interface registry of a movement controller: its parts find each other's IMovementInterface by name.
	class __declspec(novtable) IMovementControllerRegisterInterface
	{
	public:
		static constexpr auto RTTI{ RTTI::IMovementControllerRegisterInterface };
		static constexpr auto VTABLE{ VTABLE::IMovementControllerRegisterInterface };

		virtual ~IMovementControllerRegisterInterface() = default;  // 00

		// add
		virtual bool RegisterInterface(const BSFixedString& a_name, IMovementInterface& a_interface) = 0;  // 01
		// The engine's two GetInterface slots do the same lookup; which of them is the const one isn't known. MSVC
		// puts overloads in the vtable in reverse order, so these are slots 03 and 02.
		virtual const IMovementInterface* GetInterface(const BSFixedString& a_name) const = 0;   // 03
		virtual IMovementInterface*       GetInterface(const BSFixedString& a_name) = 0;         // 02
		virtual void                      UnregisterInterface(const BSFixedString& a_name) = 0;  // 04
	};
	static_assert(sizeof(IMovementControllerRegisterInterface) == 0x8);

	// Turns, moves and speeds an actor directly, without its path planner. Slot names are a lead (DearModdingUI's
	// CommonLibF4); the arguments are proven by MovementControllerNPC's implementations on VR.
	class __declspec(novtable) IMovementDirectControl :
		public IMovementInterface  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::IMovementDirectControl };
		static constexpr auto VTABLE{ VTABLE::IMovementDirectControl };

		// add
		virtual void SetDirectControl() = 0;                                                  // 01
		virtual void SetMovementDirection(const NiPoint3& a_direction) = 0;                   // 02
		virtual void SetMovementSpeed(float a_speed) = 0;                                     // 03
		virtual void SetMovementRotationSpeed(const NiPoint3& a_rotationSpeed) = 0;           // 04
		virtual void RampToMovementDirection(const NiPoint3& a_direction, float a_time) = 0;  // 05
		virtual void RampToMovementSpeed(float a_speed, float a_time) = 0;                    // 06
		virtual void RampToRotationSpeed(const NiPoint3& a_rotationSpeed, float a_time) = 0;  // 07
		virtual void ClearDirectControl() = 0;                                                // 08
	};
	static_assert(sizeof(IMovementDirectControl) == 0x8);

	// Gives the path planner a direction, speed and angle to aim for. Slot names as IMovementDirectControl's.
	class __declspec(novtable) IMovementPlannerDirectControl :
		public IMovementInterface  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::IMovementPlannerDirectControl };
		static constexpr auto VTABLE{ VTABLE::IMovementPlannerDirectControl };

		// add
		virtual void SetPlannerDirectControl() = 0;                        // 01
		virtual void SetTargetDirection(const NiPoint3& a_direction) = 0;  // 02
		virtual void SetTargetSpeed(float a_speed) = 0;                    // 03
		virtual void SetTargetAngle(const NiPoint3& a_angle) = 0;          // 04
		virtual void ClearPlannerDirectControl() = 0;                      // 05
	};
	static_assert(sizeof(IMovementPlannerDirectControl) == 0x8);

	// The interfaces below are bases of MovementControllerNPC. Their slots have no names and their arguments aren't
	// known: they are declared so the class has its layout, not to be called.
	class __declspec(novtable) IMovementMessageInterface :
		public IMovementInterface  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::IMovementMessageInterface };
		static constexpr auto VTABLE{ VTABLE::IMovementMessageInterface };

		// add
		virtual void Unk_01() = 0;  // 01
		virtual void Unk_02() = 0;  // 02
		virtual void Unk_03() = 0;  // 03
	};
	static_assert(sizeof(IMovementMessageInterface) == 0x8);

	class __declspec(novtable) IMovementMotionDrivenControl :
		public IMovementInterface  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::IMovementMotionDrivenControl };
		static constexpr auto VTABLE{ VTABLE::IMovementMotionDrivenControl };

		// add
		virtual void SetAnimationDriven() = 0;  // 01
		virtual void SetMotionDriven() = 0;     // 02
		virtual void Unk_03() = 0;              // 03
		virtual void Unk_04() = 0;              // 04
		virtual void Unk_05() = 0;              // 05
		virtual void Unk_06() = 0;              // 06
		virtual void Unk_07() = 0;              // 07
		virtual void Unk_08() = 0;              // 08
		virtual void Unk_09() = 0;              // 09
	};
	static_assert(sizeof(IMovementMotionDrivenControl) == 0x8);

	class __declspec(novtable) IMovementSelectIdle :
		public IMovementInterface  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::IMovementSelectIdle };
		static constexpr auto VTABLE{ VTABLE::IMovementSelectIdle };

		// add
		virtual bool SelectIdle() = 0;                          // 01 - PDB: MovementControllerNPC::SelectIdle(IdleSelectionMovementData const &,ISelectIdleFilter &,IdleResultMovementData &)
		virtual bool RetrieveIdleData() const = 0;              // 02 - PDB: MovementControllerNPC::RetrieveIdleData(unsigned int,BSFixedString const &,IMovementSelectIdle::MOVEMENT_IDLE_TYPE const &,IdleMovementData &)const
		virtual void Unk_03() = 0;                              // 03
		virtual bool StopIdle(float a_idleStopTime) const = 0;  // 04
		virtual void Unk_05() = 0;                              // 05
		virtual void Unk_06() = 0;                              // 06
		virtual void Unk_07() = 0;                              // 07
		virtual bool GetAdjustedSpeedForIdle() const = 0;       // 08 - PDB: MovementControllerNPC::GetAdjustedSpeedForIdle(float,float,float const (&)[4],float &)const
	};
	static_assert(sizeof(IMovementSelectIdle) == 0x8);

	class __declspec(novtable) IMovementQueryAnimDeltas :
		public IMovementInterface  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::IMovementQueryAnimDeltas };
		static constexpr auto VTABLE{ VTABLE::IMovementQueryAnimDeltas };

		// add
		virtual void Unk_01() = 0;                                                                                                          // 01
		virtual bool GetRemainingDeltas(float a_timeRemaining, NiPoint3& a_outRemainingDelta, NiPoint3& a_outRemainingRotDelta) const = 0;  // 02
		virtual void Unk_03() = 0;                                                                                                          // 03
		virtual void Unk_04() = 0;                                                                                                          // 04
	};
	static_assert(sizeof(IMovementQueryAnimDeltas) == 0x8);

	struct MovementData
	{
	public:
		// members
		NiPoint3A movementRotation;  // 00
		NiPoint3A rotationSpeed;     // 10
		float     movementSpeed;     // 20
	};
	static_assert(sizeof(MovementData) == 0x30);

	struct PlayerControlsMovementData :
		public MovementData  // 00
	{
	public:
		// members
		NiPoint3A targetAngle;  // 30
	};
	static_assert(sizeof(PlayerControlsMovementData) == 0x40);

	struct __declspec(novtable) IMovementPlayerControls :
		public IMovementInterface  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::IMovementPlayerControls };
		static constexpr auto VTABLE{ VTABLE::IMovementPlayerControls };

		// add
		virtual void GetControllerOutput(std::uint32_t a_numericID, PlayerControlsMovementData& a_normalizedOutputData) = 0;  // 01
	};
	static_assert(sizeof(IMovementPlayerControls) == 0x8);

	class __declspec(novtable) IMovementPlayerControlsFilter :
		public IMovementInterface  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::IMovementPlayerControlsFilter };
		static constexpr auto VTABLE{ VTABLE::IMovementPlayerControlsFilter };

		// add
		virtual void  FilterControllerOutput(const MovementData& a_previousFrameData, MovementData& a_inOutData, float a_timeDelta) const = 0;  // 01
		virtual bool  ShouldPlayLargeDeltas() const = 0;                                                                                        // 02
		virtual bool  IsInCombatStance() const = 0;                                                                                             // 03
		virtual bool  DampenRotationInput() const = 0;                                                                                          // 04
		virtual bool  DampenInput(float& a_acceleration, float& a_deceleration) const = 0;                                                      // 05
		virtual bool  IsInThirdPerson() const = 0;                                                                                              // 06
		virtual void  FilterDampenedOutput(const MovementData&, MovementData& a_inOutData) const = 0;                                           // 07
		virtual bool  ForceWalkBeforeRun() const = 0;                                                                                           // 08
		virtual float GetNormalizedAngleAccelerationMultiplier() const = 0;                                                                     // 09
	};
	static_assert(sizeof(IMovementPlayerControlsFilter) == 0x8);

	/**
	 * A IMovementState of the engine's. It adds no fields to IMovementState.
	 */
	struct __declspec(novtable) MovementStateTransformOverride :
		public IMovementState  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::MovementStateTransformOverride };
		static constexpr auto VTABLE{ VTABLE::MovementStateTransformOverride };

		// add
		virtual void Unk_21();  // 21 (VR 22)
	};
	static_assert(sizeof(MovementStateTransformOverride) == 0x8);

	/**
	 * A IMovementInterface of the engine's. It adds no fields to IMovementInterface.
	 */
	class __declspec(novtable) IMovementQueryPathFollowing :
		public IMovementInterface  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::IMovementQueryPathFollowing };
		static constexpr auto VTABLE{ VTABLE::IMovementQueryPathFollowing };
		struct INodeVisitor;

		// add
		virtual void                 Unk_01();                                                                                                      // 01
		virtual void                 Unk_02();                                                                                                      // 02
		virtual void                 Unk_03();                                                                                                      // 03
		virtual void                 Unk_04();                                                                                                      // 04
		virtual bool                 IsMoving() const;                                                                                              // 05
		virtual void                 Unk_06();                                                                                                      // 06
		virtual void                 Unk_07();                                                                                                      // 07
		virtual bool                 GetCurrentGoalAndRadius() const;                                                                               // 08 - PDB: MovementAgentPathFollowerStandard::GetCurrentGoalAndRadius(NiPoint3 &,float &)const
		virtual void                 Unk_09();                                                                                                      // 09
		virtual bool                 HasCurrentGoalAngle() const;                                                                                   // 0A
		virtual bool                 CalculateAnticipatedLocation(float a_time, NiPoint3& a_retPoint) const;                                        // 0B
		virtual bool                 CalculateAnticipatedLocationAndDirection(float a_seconds, NiPoint3& a_location, NiPoint3& a_direction) const;  // 0C
		virtual void                 Unk_0D();                                                                                                      // 0D
		virtual bool                 FindPointOnPath() const;                                                                                       // 0E - PDB: MovementAgentPathFollowerStandard::FindPointOnPath(float,NiPoint3A &,NiPoint3A &,float &)const
		virtual void                 Unk_0F();                                                                                                      // 0F
		virtual bool                 FindClosestPointOnPath() const;                                                                                // 10 - PDB: MovementAgentPathFollowerStandard::FindClosestPointOnPath(NiPoint3A const &,float &,NiPoint3A &,NiPoint3A &)const
		virtual void                 Unk_11();                                                                                                      // 11
		virtual void                 Unk_12();                                                                                                      // 12
		virtual bool                 GetStoppingPoint() const;                                                                                      // 13 - PDB: MovementAgentPathFollowerStandard::GetStoppingPoint(NiPoint3A &,float &)const
		virtual bool                 GetNextAction() const;                                                                                         // 14 - PDB: MovementAgentPathFollowerStandard::GetNextAction(BSTSmartPointer<MovementMessage> &,float &,BSPathingLocation &)const
		virtual void                 Unk_15();                                                                                                      // 15
		virtual const BSPathingNode* GetNextNode() const;                                                                                           // 16
		virtual const BSPathingNode* GetLastNode() const;                                                                                           // 17
		virtual std::uint32_t        FindLastCloserNode() const;                                                                                    // 18
		virtual bool                 IterateOverNextNodes() const;                                                                                  // 19 - PDB: MovementAgentPathFollowerStandard::IterateOverNextNodes(IMovementQueryPathFollowing::INodeVisitor &)const
		virtual void                 Unk_1A();                                                                                                      // 1A
		virtual std::uint32_t        IsPathFollowerTurningInPlace() const;                                                                          // 1B
		virtual void                 Unk_1C();                                                                                                      // 1C
	};
	static_assert(sizeof(IMovementQueryPathFollowing) == 0x8);

	/**
	 * A IMovementInterface of the engine's. It adds no fields to IMovementInterface.
	 */
	class __declspec(novtable) IMovementSetGoal :
		public IMovementInterface  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::IMovementSetGoal };
		static constexpr auto VTABLE{ VTABLE::IMovementSetGoal };

		// add
		virtual bool SetGoal(const BSTSmartPointer<BSPathingRequest>& a_request);                                                    // 01
		virtual void SetRequestRestrictions(const BSTSmartPointer<BSPathingRequest>& a_request);                                     // 02
		virtual void SetPath(const BSTSmartPointer<BSPathingSolution>& a_path, const BSTSmartPointer<BSPathingRequest>& a_request);  // 03
		virtual void ClearGoal();                                                                                                    // 04
		virtual void Unk_05();                                                                                                       // 05
		virtual void Unk_06();                                                                                                       // 06
	};
	static_assert(sizeof(IMovementSetGoal) == 0x8);

	/**
	 * A IMovementInterface of the engine's. It adds no fields to IMovementInterface.
	 */
	class __declspec(novtable) IMovementQueryPathingState :
		public IMovementInterface  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::IMovementQueryPathingState };
		static constexpr auto VTABLE{ VTABLE::IMovementQueryPathingState };

		// add
		virtual void          Unk_01();                                                                       // 01
		virtual void          Unk_02();                                                                       // 02
		virtual void          Unk_03();                                                                       // 03
		virtual void          Unk_04();                                                                       // 04
		virtual std::uint32_t IsRequestProcessing(const BSTSmartPointer<BSPathingRequest>& a_request) const;  // 05
		virtual void          Unk_06();                                                                       // 06
		virtual void          Unk_07();                                                                       // 07
		virtual void          Unk_08();                                                                       // 08
		virtual void          Unk_09();                                                                       // 09
		virtual void          Unk_0A();                                                                       // 0A
		virtual void          Unk_0B();                                                                       // 0B
		virtual void          Unk_0C();                                                                       // 0C
		virtual void          Unk_0D();                                                                       // 0D
	};
	static_assert(sizeof(IMovementQueryPathingState) == 0x8);

	/**
	 * A IMovementInterface of the engine's. It adds no fields to IMovementInterface.
	 */
	class __declspec(novtable) IMovementQueryDeltas :
		public IMovementInterface  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::IMovementQueryDeltas };
		static constexpr auto VTABLE{ VTABLE::IMovementQueryDeltas };

		// add
		virtual void Unk_01();                                             // 01
		virtual void Unk_02();                                             // 02
		virtual void Unk_03();                                             // 03
		virtual void GetPredictedLocation(NiPoint3& a_retLocation) const;  // 04
	};
	static_assert(sizeof(IMovementQueryDeltas) == 0x8);

	/**
	 * A IMovementInterface of the engine's. It adds no fields to IMovementInterface.
	 */
	class __declspec(novtable) IMovementDeltaStore :
		public IMovementInterface  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::IMovementDeltaStore };
		static constexpr auto VTABLE{ VTABLE::IMovementDeltaStore };

		// add
		virtual void Unk_01();  // 01
	};
	static_assert(sizeof(IMovementDeltaStore) == 0x8);

	/**
	 * A IMovementInterface of the engine's. It adds no fields to IMovementInterface.
	 */
	class __declspec(novtable) IMovementSetTweener :
		public IMovementInterface  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::IMovementSetTweener };
		static constexpr auto VTABLE{ VTABLE::IMovementSetTweener };

		// add
		virtual void Unk_01();  // 01
		virtual void Unk_02();  // 02
		virtual void Unk_03();  // 03
	};
	static_assert(sizeof(IMovementSetTweener) == 0x8);

	/**
	 * A IMovementInterface of the engine's. It adds no fields to IMovementInterface.
	 */
	class __declspec(novtable) IMovementQueryTweener :
		public IMovementInterface  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::IMovementQueryTweener };
		static constexpr auto VTABLE{ VTABLE::IMovementQueryTweener };

		// add
		virtual void  Unk_01();                                           // 01
		virtual bool  GetCCTransform(NiTransform& a_retTransform) const;  // 02
		virtual void  Unk_03();                                           // 03
		virtual void  Unk_04();                                           // 04
		virtual void  Unk_05();                                           // 05
		virtual float GetTweenerTimeRemaining() const;                    // 06
	};
	static_assert(sizeof(IMovementQueryTweener) == 0x8);

	/**
	 * A IMovementInterface of the engine's. It adds no fields to IMovementInterface.
	 */
	struct __declspec(novtable) IMovementSetPlayerControls :
		public IMovementInterface  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::IMovementSetPlayerControls };
		static constexpr auto VTABLE{ VTABLE::IMovementSetPlayerControls };

		// add
		virtual void Unk_01();  // 01
	};
	static_assert(sizeof(IMovementSetPlayerControls) == 0x8);

	/**
	 * A IMovementInterface of the engine's. It adds no fields to IMovementInterface.
	 */
	class __declspec(novtable) IMovementQueryDesiredDeltas :
		public IMovementInterface  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::IMovementQueryDesiredDeltas };
		static constexpr auto VTABLE{ VTABLE::IMovementQueryDesiredDeltas };

		// add
		virtual void Unk_01();  // 01
		virtual void Unk_02();  // 02
		virtual void Unk_03();  // 03
	};
	static_assert(sizeof(IMovementQueryDesiredDeltas) == 0x8);

	/**
	 * A IMovementInterface of the engine's. It adds no fields to IMovementInterface.
	 */
	class __declspec(novtable) IMovementSetSprinting :
		public IMovementInterface  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::IMovementSetSprinting };
		static constexpr auto VTABLE{ VTABLE::IMovementSetSprinting };

		// add
		virtual void Unk_01();  // 01
		virtual void Unk_02();  // 02
		virtual void Unk_03();  // 03
		virtual void Unk_04();  // 04
	};
	static_assert(sizeof(IMovementSetSprinting) == 0x8);

	/**
	 * A IMovementInterface of the engine's. It adds no fields to IMovementInterface.
	 */
	class __declspec(novtable) IMovementQueryStaticAvoider :
		public IMovementInterface  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::IMovementQueryStaticAvoider };
		static constexpr auto VTABLE{ VTABLE::IMovementQueryStaticAvoider };

		// add
		virtual void Unk_01();  // 01
		virtual void Unk_02();  // 02
		virtual void Unk_03();  // 03
	};
	static_assert(sizeof(IMovementQueryStaticAvoider) == 0x8);

	/**
	 * A IMovementInterface of the engine's. It adds no fields to IMovementInterface.
	 */
	class __declspec(novtable) IMovementSetStaticAvoider :
		public IMovementInterface  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::IMovementSetStaticAvoider };
		static constexpr auto VTABLE{ VTABLE::IMovementSetStaticAvoider };

		// add
		virtual void Unk_01();  // 01
		virtual void Unk_02();  // 02
	};
	static_assert(sizeof(IMovementSetStaticAvoider) == 0x8);

	/**
	 * A IMovementInterface of the engine's. It adds no fields to IMovementInterface.
	 */
	class __declspec(novtable) IMovementQueryState :
		public IMovementInterface  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::IMovementQueryState };
		static constexpr auto VTABLE{ VTABLE::IMovementQueryState };

		// add
		virtual void Unk_01();                     // 01
		virtual bool CanIgnoreFaceTarget() const;  // 02
	};
	static_assert(sizeof(IMovementQueryState) == 0x8);

	/**
	 * A IMovementInterface of the engine's. It adds no fields to IMovementInterface.
	 */
	struct __declspec(novtable) IMovementSetWarp :
		public IMovementInterface  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::IMovementSetWarp };
		static constexpr auto VTABLE{ VTABLE::IMovementSetWarp };

		// add
		virtual void OnPathFailed(const BSTSmartPointer<BSPathingRequest>& a_request, const BSTSmartPointer<BSPathingSolution>& a_path);  // 01
		virtual void OnNewPath();                                                                                                         // 02 - PDB: MovementPlannerAgentWarp::OnNewPath(PathingRequestPtr const *)
		virtual void Unk_03();                                                                                                            // 03
		virtual void Unk_04();                                                                                                            // 04
		virtual void Unk_05();                                                                                                            // 05
		virtual void ResetStateToIdle();                                                                                                  // 06
	};
	static_assert(sizeof(IMovementSetWarp) == 0x8);

	/**
	 * A IMovementInterface of the engine's. It adds no fields to IMovementInterface.
	 */
	struct __declspec(novtable) IMovementSetCorrectionData :
		public IMovementInterface  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::IMovementSetCorrectionData };
		static constexpr auto VTABLE{ VTABLE::IMovementSetCorrectionData };

		// add
		virtual void Unk_01();  // 01
	};
	static_assert(sizeof(IMovementSetCorrectionData) == 0x8);

	/**
	 * A IMovementInterface of the engine's. It adds no fields to IMovementInterface.
	 */
	struct __declspec(novtable) IMovementQueryTweenerState :
		public IMovementInterface  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::IMovementQueryTweenerState };
		static constexpr auto VTABLE{ VTABLE::IMovementQueryTweenerState };

		// add
		virtual void Unk_01();  // 01
		virtual void Unk_02();  // 02
	};
	static_assert(sizeof(IMovementQueryTweenerState) == 0x8);

	/**
	 * A IMovementInterface of the engine's. It adds no fields to IMovementInterface.
	 */
	class __declspec(novtable) ITweenerNodeFollowerSetup :
		public IMovementInterface  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ITweenerNodeFollowerSetup };
		static constexpr auto VTABLE{ VTABLE::ITweenerNodeFollowerSetup };

		// add
		virtual void Unk_01();  // 01
	};
	static_assert(sizeof(ITweenerNodeFollowerSetup) == 0x8);

	/**
	 * A IMovementInterface of the engine's. It adds no fields to IMovementInterface.
	 */
	class __declspec(novtable) IMovementPlannerSetArbitration :
		public IMovementInterface  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::IMovementPlannerSetArbitration };
		static constexpr auto VTABLE{ VTABLE::IMovementPlannerSetArbitration };

		// add
		virtual void Unk_01();  // 01
		virtual void Unk_02();  // 02
		virtual void Unk_03();  // 03
		virtual void Unk_04();  // 04
		virtual void Unk_05();  // 05
		virtual void Unk_06();  // 06
	};
	static_assert(sizeof(IMovementPlannerSetArbitration) == 0x8);

	/**
	 * A IMovementInterface of the engine's. It adds no fields to IMovementInterface.
	 */
	class __declspec(novtable) IMovementQueryActorAvoidance :
		public IMovementInterface  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::IMovementQueryActorAvoidance };
		static constexpr auto VTABLE{ VTABLE::IMovementQueryActorAvoidance };

		// add
		virtual void Unk_01();                    // 01
		virtual bool GetSphereObstacles() const;  // 02 - PDB: MovementAgentActorAvoider::GetSphereObstacles(BSTObjectArena<VelocityObstacle::ObstacleMovingSphere,BSTObjectArenaScrapAlloc,32> &)const
	};
	static_assert(sizeof(IMovementQueryActorAvoidance) == 0x8);

	/**
	 * A IMovementInterface of the engine's. It adds no fields to IMovementInterface.
	 */
	class __declspec(novtable) IMovementSetState :
		public IMovementInterface  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::IMovementSetState };
		static constexpr auto VTABLE{ VTABLE::IMovementSetState };

		// add
		virtual void SetFaceTarget(const BSPathingFaceTarget& a_target, float a_speed, float a_tolerance);  // 01
		virtual void Unk_02();                                                                              // 02
	};
	static_assert(sizeof(IMovementSetState) == 0x8);

	/**
	 * A IMovementInterface of the engine's. It adds no fields to IMovementInterface.
	 */
	class __declspec(novtable) IMovementSetPathFollowing :
		public IMovementInterface  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::IMovementSetPathFollowing };
		static constexpr auto VTABLE{ VTABLE::IMovementSetPathFollowing };

		// add
		virtual std::uint32_t StopMoving();  // 01 - PDB: MovementAgentPathFollowerStandard::StopMoving(IMovementSetPathFollowing::STOP_MOVING_PREFERENCE)
	};
	static_assert(sizeof(IMovementSetPathFollowing) == 0x8);

	/**
	 * A class of the engine's.
	 */
	struct __declspec(novtable) IMovementQueryPathFollowing::INodeVisitor
	{
	public:
		static constexpr auto RTTI{ RTTI::IMovementQueryPathFollowing__INodeVisitor };
		static constexpr auto VTABLE{ VTABLE::IMovementQueryPathFollowing__INodeVisitor };

		// add
		virtual ~INodeVisitor();  // 00
		virtual void Unk_01();    // 01
	};
	static_assert(sizeof(IMovementQueryPathFollowing::INodeVisitor) == 0x8);

	/**
	 * A IMovementInterface of the engine's. It adds no fields to IMovementInterface.
	 */
	class __declspec(novtable) IMovementQueryFlight :
		public IMovementInterface  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::IMovementQueryFlight };
		static constexpr auto VTABLE{ VTABLE::IMovementQueryFlight };
	};
	static_assert(sizeof(IMovementQueryFlight) == 0x8);
}
