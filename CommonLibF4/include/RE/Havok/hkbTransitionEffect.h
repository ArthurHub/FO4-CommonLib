#pragma once

#include "RE/Havok/hkArray.h"
#include "RE/Havok/hkBaseTypes.h"
#include "RE/Havok/hkMatrix3.h"
#include "RE/Havok/hkRefPtr.h"
#include "RE/Havok/hkVector4.h"
#include "RE/Havok/hkbGeneratorSyncInfo.h"
#include "RE/Havok/hkbNode.h"

namespace RE
{
	class hkbContext;
	class hkbStateMachine;

	class hkbCustomIdSelector;
	class hkbGenerator;
	class hkbTransitionEffect;

	/**
	 * A generator that runs a transition of a state machine from one generator to another.
	 */
	class __declspec(novtable) hkbTransitionEffect :
		public hkbGenerator  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbTransitionEffect };
		static constexpr auto VTABLE{ VTABLE::hkbTransitionEffect };

		enum class SelfTransitionMode : std::int8_t
		{
			kContinueIfCyclicBlendIfAcyclic = 0,
			kContinue = 1,
			kReset = 2,
			kBlend = 3
		};

		enum class EventMode : std::int8_t
		{
			kDefault = 0,
			kProcessAll = 1,
			kIgnoreFromGenerator = 2,
			kIgnoreToGenerator = 3
		};

		~hkbTransitionEffect() override;  // 00

		// add
		virtual bool isDone();                                                                                         // 1E
		virtual void Unk_1F();                                                                                         // 1F
		virtual void Unk_20();                                                                                         // 20
		virtual void setParentStateMachine(const hkbContext& a_context, const hkbStateMachine& a_parentStateMachine);  // 21
		virtual void ComputePatchedBindings();                                                                         // 22 - PDB: hkbTransitionEffect::computePatchedBindings(hkbContext&,hkbBehaviorGraph&)

		// members
		std::int8_t   selfTransitionMode;  // 88
		std::int8_t   eventMode;           // 89
		std::int8_t   defaultEventMode;    // 8A
		void*         patchedBindingInfo;  // 90
		hkbGenerator* fromGenerator;       // 98
		hkbGenerator* toGenerator;         // A0
	};
	static_assert(sizeof(hkbTransitionEffect) == 0xA8);

	/**
	 * A transition that blends the pose from the generator it leaves into the one it enters over duration seconds.
	 */
	class __declspec(novtable) hkbBlendingTransitionEffect :
		public hkbTransitionEffect  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbBlendingTransitionEffect };
		static constexpr auto VTABLE{ VTABLE::hkbBlendingTransitionEffect };

		enum class FlagBits : std::uint32_t
		{
			kNone = 0,
			kIgnoreFromWorldFromModel = 1u << 0,
			kSync = 1u << 1,
			kIgnoreToWorldFromModel = 1u << 2,
			kIgnoreToWorldFromModelRotation = 1u << 3
		};

		enum class EndMode : std::int8_t
		{
			kNone = 0,
			kTransitionUntilEndOfFromGenerator = 1,
			kCapDurationAtEndOfFromGenerator = 2
		};

		~hkbBlendingTransitionEffect() override;  // 00

		/**
		 * The effect's own update: advances timeInTransition by a_timestep and takes it off timeRemaining.
		 */
		void Update(const hkbContext& a_context, float a_timestep) override  // 08
		{
			using func_t = void (*)(hkbBlendingTransitionEffect*, const hkbContext&, float);
			static REL::Relocation<func_t> func{ REL::RelocationID(1547691, 2282534) };  // VR: checked
			return func(this, a_context, a_timestep);
		}

		// add
		virtual bool IsSyncable(hkbBehaviorGraph& a_behaviorGraph);  // 23
		virtual void Unk_24();                                       // 24
		virtual void Unk_25();                                       // 25
		virtual void GetFromGeneratorSyncInfo();                     // 26 - PDB: hkbBlendingTransitionEffect::getFromGeneratorSyncInfo(hkbBehaviorGraph&)
		virtual void Unk_27();                                       // 27

		// members
		float                 duration;                              // 0A8 - seconds
		float                 toGeneratorStartTimeFraction;          // 0AC
		std::uint16_t         flags;                                 // 0B0
		std::int8_t           endMode;                               // 0B2
		std::int8_t           blendCurve;                            // 0B3
		std::int16_t          alignmentBone;                         // 0B4
		hkVector4f            fromPos;                               // 0C0
		hkQuaternionf         fromRot;                               // 0D0
		hkVector4f            toPos;                                 // 0E0
		hkQuaternionf         toRot;                                 // 0F0
		hkVector4f            lastPos;                               // 100
		hkQuaternionf         lastRot;                               // 110
		hkArray<std::uint8_t> characterPoseAtBeginningOfTransition;  // 120
		float                 timeRemaining;                         // 130
		float                 timeInTransition;                      // 134
		std::int8_t           toGeneratorSelfTranstitionMode;        // 138
		bool                  initializeCharacterPose;               // 139
		bool                  alignThisFrame;                        // 13A
		bool                  alignmentFinished;                     // 13B
	};
	static_assert(sizeof(hkbBlendingTransitionEffect) == 0x140);

	/**
	 * A hkbBlendingTransitionEffect of the engine's.
	 */
	class __declspec(novtable) hkbExtrapolatingTransitionEffect :
		public hkbBlendingTransitionEffect  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbExtrapolatingTransitionEffect };
		static constexpr auto VTABLE{ VTABLE::hkbExtrapolatingTransitionEffect };

		// members
		hkbGeneratorSyncInfo      fromGeneratorSyncInfo;       // 140
		hkbGeneratorPartitionInfo fromGeneratorPartitionInfo;  // 1E8
		hkQsTransformf            worldFromModel;              // 210
		hkQsTransformf            motion;                      // 240
		hkArray<std::byte>        pose;                        // 270 - of what is not reflected
		hkArray<std::byte>        additivePose;                // 280 - of what is not reflected
		hkArray<std::byte>        boneWeights;                 // 290 - of what is not reflected
		float                     toGeneratorDuration;         // 2A0
		hkBool                    isFromGeneratorActive;       // 2A4
		hkBool                    gotPose;                     // 2A5
		hkBool                    gotAdditivePose;             // 2A6
	};
	static_assert(sizeof(hkbExtrapolatingTransitionEffect) == 0x2B0);

	/**
	 * A hkbBlendingTransitionEffect of the engine's.
	 */
	class __declspec(novtable) hkbHoldFromBlendingTransitionEffect :
		public hkbBlendingTransitionEffect  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbHoldFromBlendingTransitionEffect };
		static constexpr auto VTABLE{ VTABLE::hkbHoldFromBlendingTransitionEffect };

		// members
		void*          heldFromPose;        // 140
		std::int32_t   heldFromPoseSize;    // 148
		hkQsTransformf heldWorldFromModel;  // 150
		void*          heldFromSkeleton;    // 180
	};
	static_assert(sizeof(hkbHoldFromBlendingTransitionEffect) == 0x190);

	/**
	 * A hkbTransitionEffect of the engine's.
	 */
	class __declspec(novtable) hkbGeneratorTransitionEffect :
		public hkbTransitionEffect  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbGeneratorTransitionEffect };
		static constexpr auto VTABLE{ VTABLE::hkbGeneratorTransitionEffect };

		enum class ToGeneratorState : std::int8_t
		{
			kInactive = 0,
			kReadyForSetLocalTime = 1,
			kReadyForApplySelfTransitionMode = 2,
			kActive = 3
		};

		enum class Stage : std::int8_t
		{
			kBlendingIn = 0,
			kPlayingTransitionGenerator = 1,
			kBlendingOut = 2
		};

		enum class ChildState : std::int8_t
		{
			kFromGenerator = 0,
			kTransitionGenerator = 1,
			kToGenerator = 2,
			kNone = 3
		};

		// members
		hkRefPtr<hkbGenerator>                                       transitionGenerator;            // A8
		float                                                        blendInDuration;                // B0
		float                                                        blendOutDuration;               // B4
		hkBool                                                       syncToGeneratorStartTime;       // B8 - default true
		hkEnum<ChildState, std::int8_t>                              childState;                     // B9
		float                                                        timeInTransition;               // BC
		float                                                        duration;                       // C0
		float                                                        effectiveBlendInDuration;       // C4
		float                                                        effectiveBlendOutDuration;      // C8
		hkEnum<ToGeneratorState, std::int8_t>                        toGeneratorState;               // CC
		hkBool                                                       echoTransitionGenerator;        // CD
		hkEnum<hkbTransitionEffect::SelfTransitionMode, std::int8_t> toGeneratorSelfTransitionMode;  // CE
		hkBool                                                       justActivated;                  // CF
		hkBool                                                       updateActiveNodes;              // D0
		hkEnum<Stage, std::int8_t>                                   stage;                          // D1
	};
	static_assert(sizeof(hkbGeneratorTransitionEffect) == 0xD8);

	/**
	 * A hkbTransitionEffect of the engine's.
	 */
	class __declspec(novtable) hkbManualSelectorTransitionEffect :
		public hkbTransitionEffect  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbManualSelectorTransitionEffect };
		static constexpr auto VTABLE{ VTABLE::hkbManualSelectorTransitionEffect };

		// members
		hkArray<hkbTransitionEffect*> transitionEffects;             // A8
		std::uint8_t                  selectedIndex;                 // B8
		hkRefPtr<hkbCustomIdSelector> indexSelector;                 // C0
		std::uint8_t                  currentTransitionEffectIndex;  // C8
		void*                         currentTransitionEffect;       // D0
		void*                         parentStateMachine;            // D8
		void*                         referenceBehavior;             // E0
	};
	static_assert(sizeof(hkbManualSelectorTransitionEffect) == 0xE8);
}
