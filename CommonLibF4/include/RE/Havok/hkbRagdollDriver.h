#pragma once

#include "RE/Havok/hkMap.h"
#include "RE/Havok/hkMatrix3.h"
#include "RE/Havok/hkReferencedObject.h"
#include "RE/Havok/hkVector4.h"

namespace RE
{
	class hkaSkeleton;
	class hkaSkeletonMapper;
	class hkbCharacter;
	class hkbContext;
	class hkbGeneratorOutput;
	class hkbPhysicsInterface;
	class hknpRagdollKeyFrameHierarchyController;
	struct hkbRagdollControllerData;
	struct hkbRagdollControllerInstanceSetup;
	struct hkbRagdollControllerSetup;
	struct hknpRagdollData;

	/**
	 * A character's ragdoll as Havok Behavior sees it: its bodies, constraints and skeleton in a physics world. The
	 * engine's is an hkbnpRagdollInterface. The slots without a name in the 1.11.221 PDB are Unk_.
	 */
	class __declspec(novtable) hkbRagdollInterface :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbRagdollInterface };
		static constexpr auto VTABLE{ VTABLE::hkbRagdollInterface };

		// add
		virtual bool                 IsAddedToWorld() const;                                             // 04
		virtual hkbRagdollInterface* Clone();                                                            // 05
		virtual void                 Rescale(float a_scale);                                             // 06 - makes the ragdoll anew at another size
		virtual hkReferencedObject*  GetRigidBodyHandle(std::int32_t a_index) const;                     // 07
		virtual void                 GetRigidBodyOfBone(std::int32_t a_bone);                            // 08 - a handle of the bone's body, an invalid one for a bone without
		virtual void                 UpdateConstraints();                                                // 09
		virtual const hkaSkeleton*   GetSkeleton();                                                      // 0A
		virtual void                 SetSkeleton(hkaSkeleton* a_skeleton);                               // 0B
		virtual void                 GetPoseWorldSpace(hkQsTransformf* a_pose) const;                    // 0C - by bone
		virtual void                 SetPoseWorldSpace(const hkQsTransformf* a_pose);                    // 0D - by bone; the bodies stand still after it
		virtual void                 AddToWorld(hkbPhysicsInterface* a_physicsInterface);                // 0E
		virtual void                 RemoveFromWorld();                                                  // 0F
		virtual void                 SetRigidBodyDisabled(hkReferencedObject* a_body, bool a_disabled);  // 10
		virtual bool                 IsRigidBodyDisabled(hkReferencedObject* a_body) const;              // 11
		virtual bool                 IsAnyBoneDisabled() const;                                          // 12
		virtual bool                 IsBoneDisabled(std::int32_t a_bone) const;                          // 13
		virtual void                 AddRagdollToWorld(hkbPhysicsInterface* a_physicsInterface);         // 14
		virtual void                 ResetDisabledBones(std::int16_t a_numBones);                        // 15 - none is disabled after it
		virtual std::int32_t         GetNumBones() const;                                                // 16 - of the disabled bones' field
	};
	static_assert(sizeof(hkbRagdollInterface) == 0x10);

	/**
	 * Drives a ragdoll's bodies toward a pose. The driver's powered controller is an
	 * hkbnpRagdollPoweredConstraintController.
	 */
	class __declspec(novtable) hkbRagdollController :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbRagdollController };
		static constexpr auto VTABLE{ VTABLE::hkbRagdollController };

		// add
		virtual void DriveToPose(hkbRagdollControllerData& a_data, float a_deltaTime);  // 04
	};
	static_assert(sizeof(hkbRagdollController) == 0x10);

	/**
	 * How the driver places the character's model while the ragdoll moves it: three bones to match and a mode.
	 */
	struct hkbWorldFromModelModeData
	{
	public:
		enum class WorldFromModelMode : std::int8_t
		{
			kUseOld = 0,
			kUseInput = 1,
			kCompute = 2,
			kNone = 3,
			kRagdoll = 4
		};

		// members
		std::int16_t poseMatchingBone0;  // 0 - -1 from the driver's constructor
		std::int16_t poseMatchingBone1;  // 2
		std::int16_t poseMatchingBone2;  // 4
		std::int8_t  mode;               // 6
		std::uint8_t pad7;               // 7
	};
	static_assert(sizeof(hkbWorldFromModelModeData) == 0x8);

	/**
	 * Moves a character's ragdoll between the animation and the physics each frame: hkbCharacter::ragdollDriver. The
	 * engine calls DriveToPose before the physics step and PostPhysics after it (BShkbAnimationGraph's
	 * Before/AfterWholePhysicsUpdate). Member names are Havok 2014's, at the offsets the constructor writes.
	 */
	class __declspec(novtable) hkbRagdollDriver :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbRagdollDriver };
		static constexpr auto VTABLE{ VTABLE::hkbRagdollDriver };

		/**
		 * Copies a_count transforms from a_in to a_out and scales their translations by a_scale times one of the two
		 * engine factors that a_flag picks. Does nothing when a_in or a_out is null.
		 */
		static void ScalePose(bool a_flag, std::int32_t a_count, const hkQsTransformf* a_in, hkQsTransformf* a_out, float a_scale)
		{
			using func_t = decltype(&hkbRagdollDriver::ScalePose);
			static REL::Relocation<func_t> func{ REL::RelocationID(159779, 2258040) };  // VR: tested
			return func(a_flag, a_count, a_in, a_out, a_scale);
		}

		/**
		 * Drives the ragdoll toward the generated pose a_inOut, before the physics step. Does nothing while the driver
		 * is off (isEnabled), without a ragdoll interface, or for a pose of two tracks or fewer.
		 */
		void DriveToPose(float a_deltaTime, const hkbContext& a_context, hkbGeneratorOutput& a_inOut)
		{
			using func_t = decltype(&hkbRagdollDriver::DriveToPose);
			static REL::Relocation<func_t> func{ REL::RelocationID(993992, 2258034) };  // VR: checked
			return func(this, a_deltaTime, a_context, a_inOut);
		}

		/**
		 * After the physics step: maps the ragdoll's pose back into a_inOut where the controllers ask for it.
		 */
		void PostPhysics(const hkbContext& a_context, float a_deltaTime, hkbGeneratorOutput& a_inOut)
		{
			using func_t = decltype(&hkbRagdollDriver::PostPhysics);
			static REL::Relocation<func_t> func{ REL::RelocationID(560275, 2258035) };  // VR: checked
			return func(this, a_context, a_deltaTime, a_inOut);
		}

		/**
		 * Maps a local pose of the animation skeleton to one of the ragdoll skeleton, through the character setup's
		 * animation-to-ragdoll mapper.
		 */
		void MapHighResPoseLocalToLowResPoseLocal(const hkQsTransformf* a_highResPoseLocal, std::int32_t a_numHighRes, hkQsTransformf* a_lowResPoseLocal, std::int32_t a_numLowRes)
		{
			using func_t = decltype(&hkbRagdollDriver::MapHighResPoseLocalToLowResPoseLocal);
			static REL::Relocation<func_t> func{ REL::RelocationID(1116532, 2258042) };  // VR: checked
			return func(this, a_highResPoseLocal, a_numHighRes, a_lowResPoseLocal, a_numLowRes);
		}

		/**
		 * Sets the ragdoll's bodies to the pose in a_output and gives them the velocities that reach it in a_timestep.
		 */
		void InitRagdollPoseAndVelocity(const hkbContext& a_context, const hkbGeneratorOutput& a_output, float a_timestep)
		{
			using func_t = decltype(&hkbRagdollDriver::InitRagdollPoseAndVelocity);
			static REL::Relocation<func_t> func{ REL::RelocationID(370522, 2258044) };  // VR: tested
			return func(this, a_context, a_output, a_timestep);
		}

		/**
		 * Reads the ragdoll's bodies into ragdollPoseWS, which it makes when there is none yet.
		 */
		void UpdateRagdollPoseWS(const hkbContext& a_context, float a_timeOffset)
		{
			using func_t = decltype(&hkbRagdollDriver::UpdateRagdollPoseWS);
			static REL::Relocation<func_t> func{ REL::RelocationID(724141, 2258046) };  // VR: checked
			return func(this, a_context, a_timeOffset);
		}

		// members
		float                                  ragdollBlendOutTime;                          // 10
		hkbWorldFromModelModeData              worldFromModelModeData;                       // 14
		bool                                   autoAddRemoveRagdollToWorld;                  // 1C - the constructor's argument
		bool                                   useAsynchronousStepping;                      // 1D
		std::uint16_t                          pad1E;                                        // 1E
		hkQsTransformf                         lastWorldFromModel;                           // 20
		hkbWorldFromModelModeData              worldFromModelModeDataInternal;               // 50
		hkPointerMap<hkReferencedObject*, int> attachedRigidBodyToIndexMap;                  // 58
		hkbCharacter*                          character;                                    // 68
		hkbRagdollInterface*                   ragdollInterface;                             // 70
		hkQsTransformf*                        ragdollPoseWS;                                // 78
		hkbRagdollController*                  ragdollPoweredController;                     // 80
		hkbRagdollController*                  ragdollRigidBodyController;                   // 88
		hkQsTransformf*                        ragdollPoseHiResLocal;                        // 90
		hkQsTransformf*                        lastPoseLocal;                                // 98
		std::int32_t                           lastNumPoseLocal;                             // A0
		float                                  lastFrameRigidBodyOnFraction;                 // A4
		float                                  lastFramePoweredOnFraction;                   // A8
		float                                  timeRigidBodyControllerActive;                // AC
		float                                  ragdollBlendOutTimeElapsed;                   // B0
		bool                                   firstGenerateAfterRagdollIsAddedToWorld;      // B4
		bool                                   firstGenerateAfterRigidBodyControllerActive;  // B5
		bool                                   firstGenerateAfterPoweredControllerActive;    // B6
		bool                                   isEnabled;                                    // B7
		bool                                   isPoweredControllerEnabled;                   // B8
		bool                                   isRigidBodyControllerEnabled;                 // B9
		bool                                   ragdollPoseWasUsed;                           // BA
		bool                                   allBonesKeyframed;                            // BB
		bool                                   unkBC;                                        // BC
	};
	static_assert(sizeof(hkbRagdollDriver) == 0xC0);
	static_assert(offsetof(hkbRagdollDriver, character) == 0x68);
	static_assert(offsetof(hkbRagdollDriver, isEnabled) == 0xB7);

	namespace hkbRagdollUtils
	{
		/**
		 * Makes a_controller when it is null (through a_physicsInterface) and drives it toward a_poseLocal: what the
		 * driver does for its powered and rigid-body controllers.
		 */
		inline void DriveControllerToPose(hkbPhysicsInterface* a_physicsInterface, hkbRagdollControllerSetup& a_setup, hkbRagdollControllerInstanceSetup& a_instanceSetup, hkbRagdollControllerData& a_data, bool a_isActive, float* a_boneWeights, std::int32_t a_numBones, float a_deltaTime, hkQsTransformf* a_poseLocal, std::int32_t a_numPoseLocal, hkQsTransformf& a_worldFromModel, hkbRagdollController*& a_controller)
		{
			using func_t = decltype(&DriveControllerToPose);
			static REL::Relocation<func_t> func{ REL::RelocationID(660257, 2261030) };  // VR: checked
			return func(a_physicsInterface, a_setup, a_instanceSetup, a_data, a_isActive, a_boneWeights, a_numBones, a_deltaTime, a_poseLocal, a_numPoseLocal, a_worldFromModel, a_controller);
		}
	}

	namespace hkbPhysicsUtils
	{
		/**
		 * Moves the keyframed body a_rigidBody to a_position and a_rotation by velocities that reach them in
		 * 1 / a_invDeltaTime seconds: the callers pass the inverse of the step's time.
		 */
		inline void ApplyHardKeyFrame(hkbPhysicsInterface* a_physicsInterface, const hkVector4f& a_position, const hkQuaternionf& a_rotation, float a_invDeltaTime, hkReferencedObject* a_rigidBody)
		{
			using func_t = decltype(&ApplyHardKeyFrame);
			static REL::Relocation<func_t> func{ REL::RelocationID(401475, 2261039) };  // VR: checked
			return func(a_physicsInterface, a_position, a_rotation, a_invDeltaTime, a_rigidBody);
		}
	}

	namespace hkbLodUtils
	{
		/**
		 * Maps the ragdoll's local pose onto the animation pose in a_output, through a_mapper (the ragdoll-to-animation
		 * one), for the bones the output's level of detail has.
		 */
		inline void MapRagdollPoseUsingPartialLocalPose(const hkQsTransformf* a_ragdollPoseLocal, hkbGeneratorOutput& a_output, const hkaSkeletonMapper* a_mapper, hkQsTransformf* a_poseLocalOut)
		{
			using func_t = decltype(&MapRagdollPoseUsingPartialLocalPose);
			static REL::Relocation<func_t> func{ REL::RelocationID(4969, 2261019) };  // VR: checked
			return func(a_ragdollPoseLocal, a_output, a_mapper, a_poseLocalOut);
		}
	}

	/**
	 * A hkbRagdollInterface of the engine's.
	 */
	class __declspec(novtable) hkbnpSerializedRagdollInterface :
		public hkbRagdollInterface  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbnpSerializedRagdollInterface };
		static constexpr auto VTABLE{ VTABLE::hkbnpSerializedRagdollInterface };

		// members
		hknpRagdollData* ragdollData;  // 10 - counted
	};
	static_assert(sizeof(hkbnpSerializedRagdollInterface) == 0x18);

	/**
	 * A hkbRagdollController of the engine's.
	 */
	class __declspec(novtable) hkbnpRagdollRigidBodyController :
		public hkbRagdollController  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbnpRagdollRigidBodyController };
		static constexpr auto VTABLE{ VTABLE::hkbnpRagdollRigidBodyController };

		// members
		hknpRagdollKeyFrameHierarchyController* keyFrameController;  // 10 - made by the constructor for the interface's ragdoll
	};
	static_assert(sizeof(hkbnpRagdollRigidBodyController) == 0x18);
}
