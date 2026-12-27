#pragma once

#include "RE/Havok/hkAabb.h"
#include "RE/Havok/hkArray.h"
#include "RE/Havok/hkBaseTypes.h"
#include "RE/Havok/hkMatrix3.h"
#include "RE/Havok/hkRefPtr.h"
#include "RE/Havok/hkReferencedObject.h"
#include "RE/Havok/hkStringPtr.h"
#include "RE/Havok/hkVector4.h"
#include "RE/Havok/hkbBindableCollector.h"
#include "RE/Havok/hkbEventBase.h"
#include "RE/Havok/hkbWorldEnums.h"

namespace RE
{
	class BSBoneSwitchGeneratorBoneData;
	class hkbBehaviorGraph;
	class hkbBindableCollector;
	class hkbBlenderGeneratorChild;
	class hkbBoneIndexArray;
	class hkbBoneWeightArray;
	class hkbCharacter;
	class hkbCondition;
	class hkbContext;
	class hkbCustomIdSelector;
	class hkbEventPayload;
	class hkbGenerator;
	class hkbGeneratorOutput;
	class hkbGeneratorSyncInfo;
	class hkbLayer;
	class hkbModifier;
	class hkbNodeInfo;
	class hkbNodeInternalStateInfo;
	class hkbStateListener;
	class hkbSyncVariableSetup;
	class hkbTransitionEffect;
	class hkbVariableBindingSet;
	struct hkbEventProperty;
	struct hkbNodeChildInfo;

	/**
	 * An event in a behavior graph's queue: its ID in the graph's event map, an optional payload and the node that sent it.
	 */
	struct hkbEvent
	{
	public:
		// members
		std::int32_t     id;       // 00
		hkbEventPayload* payload;  // 08
		const void*      sender;   // 10 - the hkbNode that raised it, or null
	};
	static_assert(sizeof(hkbEvent) == 0x18);

	/**
	 * What a behavior node or modifier has in common: the variables bound to its members.
	 */
	class __declspec(novtable) hkbBindable :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbBindable };
		static constexpr auto VTABLE{ VTABLE::hkbBindable };
		class CacheBindablesCollector;

		~hkbBindable() override;  // 00

		// add
		virtual void CollectBindables();                                                                                 // 04 - PDB: hkbStateMachine::collectBindables(hkbBindableCollector&)
		virtual void CopyVariablesToMembers();                                                                           // 05 - PDB: hkbTransitionEffect::copyVariablesToMembers(hkbSyncVariableSetup&,hkbBehaviorGraph&,bool)
		virtual void CopyVariableToEnable(hkbSyncVariableSetup& a_syncVariableSetup, hkbBehaviorGraph& a_rootBehavior);  // 06

		// members
		hkRefPtr<hkbVariableBindingSet> variableBindingSet;  // 10
		hkArray<hkbBindable*>           cachedBindables;     // 18
		bool                            areBindablesCached;  // 28
		bool                            hasEnableChanged;    // 29
	};
	static_assert(sizeof(hkbBindable) == 0x30);

	/**
	 * A node of a behavior graph. A character's graph runs on clones of the project's template nodes:
	 * hkbBehaviorGraph::GetNodeClone finds a template's clone.
	 */
	class __declspec(novtable) hkbNode :
		public hkbBindable  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbNode };
		static constexpr auto VTABLE{ VTABLE::hkbNode };

		enum class GetChildrenFlagBits : std::uint32_t
		{
			kActiveOnly = 1u << 0,
			kGeneratorsOnly = 1u << 2,
			kIgnoreReferencedBehaviors = 1u << 3
		};

		enum class CloneState : std::int8_t
		{
			kDefault = 0,
			kTemplate = 1,
			kClone = 2
		};

		enum class TemplateOrClone : std::int32_t
		{
			kTemplate = 0,
			kClone = 1
		};

		class BoundVariablesCollector;

		~hkbNode() override;  // 00

		// add
		virtual void                Activate(const hkbContext& a_context);                                       // 07
		virtual void                Update(const hkbContext& a_context, float a_timestep);                       // 08
		virtual void                HandleEvent(const hkbContext& a_context, const hkbEvent a_event);            // 09
		virtual void                Deactivate(const hkbContext& a_context);                                     // 0A
		virtual void                GetMaxNumChildren();                                                         // 0B - PDB: hkbStateDependentModifier::getMaxNumChildren(int)
		virtual void                GetChildren(std::int32_t a_flags, void* a_childrenInfo);                     // 0C - a_childrenInfo is an hkbNode::ChildrenInfo
		virtual bool                IsValid(const hkbCharacter* a_character, hkStringPtr& a_errorString) const;  // 0D
		virtual void                Precompute();                                                                // 0E - PDB: hkbParametricMotionGenerator::precompute(hkbContext&)
		virtual hkbNode*            CloneNode(hkbBehaviorGraph& a_rootBehavior) const;                           // 0F
		virtual hkReferencedObject* CreateInternalState();                                                       // 10
		virtual void                GetInternalState(hkReferencedObject& a_internalState) const;                 // 11
		virtual void                GetInternalStateUser();                                                      // 12 - PDB: hkbStateMachine::getInternalStateUser(hkbBehaviorGraph&,hkReferencedObject&)
		virtual void                SetInternalState(const hkReferencedObject& a_internalState);                 // 13
		virtual void                SetInternalStateUser();                                                      // 14 - PDB: hkbEvaluateExpressionModifier::setInternalStateUser(hkbContext&,hkReferencedObject&,hkPointerMap<short,hkbNodeInternalStateInfo*,hkContainerHeapAllocator>&)
		virtual void                GetActiveEvents();                                                           // 15 - PDB: hkbStateMachine::getActiveEvents(hkPointerMap<int,bool,hkContainerHeapAllocator>&)
		virtual void                GetActiveVariablesSpecial();                                                 // 16 - PDB: hkbEvaluateExpressionModifier::getActiveVariablesSpecial(hkPointerMap<int,bool,hkContainerHeapAllocator>&)

		// members
		std::uintptr_t userData;    // 30
		hkStringPtr    name;        // 38
		std::uint16_t  id;          // 40
		std::int8_t    cloneState;  // 42
		std::uint8_t   type;        // 43
		hkbNodeInfo*   nodeInfo;    // 48
	};
	static_assert(sizeof(hkbNode) == 0x50);

	/**
	 * Which bones and partitions a generator writes.
	 */
	struct hkbGeneratorPartitionInfo
	{
	public:
		// members
		std::uint32_t boneMask[8];       // 00
		std::uint32_t partitionMask[1];  // 20
		std::int16_t  numBones;          // 24
		std::int16_t  numMaxPartitions;  // 26
	};
	static_assert(sizeof(hkbGeneratorPartitionInfo) == 0x28);

	/**
	 * A behavior node that makes a pose: a clip, a blend, a state machine, a whole graph.
	 */
	class __declspec(novtable) hkbGenerator :
		public hkbNode  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbGenerator };
		static constexpr auto VTABLE{ VTABLE::hkbGenerator };

		~hkbGenerator() override;  // 00

		// add
		virtual void Generate(const hkbContext& a_context, const hkbGeneratorOutput** a_activeChildrenOutput, hkbGeneratorOutput& a_output, float a_timeOffset) = 0;  // 17
		virtual bool canRecycleOutput() const;                                                                                                                        // 18 - false in hkbGenerator
		virtual void UpdateSync(const hkbContext& a_context);                                                                                                         // 19
		virtual void SetLocalTime(const hkbContext& a_context, float a_seconds);                                                                                      // 1A
		virtual void StartEcho(float a_echoDuration);                                                                                                                 // 1B
		virtual void PreUpdate(const hkbContext& a_context, float a_timestep);                                                                                        // 1C
		virtual void ComputePartitionInfo(hkArray<hkbNodeChildInfo>& a_childInfos, const hkbContext& a_context);                                                      // 1D

		// members
		hkbGeneratorPartitionInfo partitionInfo;  // 50
		hkbGeneratorSyncInfo*     syncInfo;       // 78
		std::int8_t               pad[4];         // 80
	};
	static_assert(sizeof(hkbGenerator) == 0x88);

	/**
	 * A hkbGenerator of the engine's.
	 */
	class __declspec(novtable) hkbProceduralBlenderGenerator :
		public hkbGenerator  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbProceduralBlenderGenerator };
		static constexpr auto VTABLE{ VTABLE::hkbProceduralBlenderGenerator };

		// add
		virtual void Unk_1E();                     // 1E
		virtual void Unk_1F();                     // 1F
		virtual void computeBlendWeights() const;  // 20 - PDB: hkbParametricMotionGenerator::computeBlendWeights(float *)const
		virtual void Cleanup();                    // 21 - PDB: hkbProceduralBlenderGenerator::cleanup

		// members
		void* blender;  // 88
	};
	static_assert(sizeof(hkbProceduralBlenderGenerator) == 0x90);

	/**
	 * A hkbProceduralBlenderGenerator of the engine's.
	 */
	class __declspec(novtable) hkbParametricMotionGenerator :
		public hkbProceduralBlenderGenerator  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbParametricMotionGenerator };
		static constexpr auto VTABLE{ VTABLE::hkbParametricMotionGenerator };

		enum class MotionSpaceType : std::int8_t
		{
			kUnknown = 0,
			kAngular = 1,
			kDirectional = 2
		};

		// members
		hkEnum<MotionSpaceType, std::int8_t> motionSpace;          // 90
		hkArray<hkbGenerator*>               generators;           // 98
		float                                xAxisParameterValue;  // A8
		float                                yAxisParameterValue;  // AC
		hkAabb                               paramsDomain;         // B0
		void*                                animationSpace;       // D0
		hkArray<std::byte>                   clipDurations;        // D8 - of what is not reflected
	};
	static_assert(sizeof(hkbParametricMotionGenerator) == 0xF0);

	/**
	 * A hkbGenerator of the engine's.
	 */
	class __declspec(novtable) BSBehaviorGraphSwapGenerator :
		public hkbGenerator  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSBehaviorGraphSwapGenerator };
		static constexpr auto VTABLE{ VTABLE::BSBehaviorGraphSwapGenerator };

		// members
		alignas(0x10) hkbGenerator* pDefaultGenerator;  // 90
	};
	static_assert(sizeof(BSBehaviorGraphSwapGenerator) == 0xA0);

	/**
	 * A hkbGenerator of the engine's.
	 */
	class __declspec(novtable) BSCyclicBlendTransitionGenerator :
		public hkbGenerator  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSCyclicBlendTransitionGenerator };
		static constexpr auto VTABLE{ VTABLE::BSCyclicBlendTransitionGenerator };

		enum class CurrentBlendMode : std::int8_t
		{
			kInactive = -1,
			kDefault = 0,
			kFrozen = 1,
			kBlending = 2,
			kWaitingforblending = 3,
			kLocked = 4,
			kLockedWaitingforblending = 5
		};

		// members
		alignas(0x10) hkbGenerator* pBlenderGenerator;                                      // 90
		hkbEventProperty                                    eventToFreezeBlendValue;        // 98
		hkbEventProperty                                    eventToCrossBlend;              // A8
		hkbEventProperty                                    transitionOutEvent;             // B8
		hkbEventProperty                                    transitionInEvent;              // C8
		float                                               fBlendParameter;                // D8
		float                                               fTransitionDuration;            // DC - default 0.4
		hkEnum<hkbBlendCurveUtils::BlendCurve, std::int8_t> eBlendCurve;                    // E0
		hkArray<void*>                                      pTransitionBlenderGeneratorsA;  // E8
		hkArray<std::byte>                                  sortedChildren;                 // F8 - of what is not reflected
		void*                                               pTempOutput;                    // 108
		hkEnum<CurrentBlendMode, std::int8_t>               currentMode;                    // 110
	};
	static_assert(sizeof(BSCyclicBlendTransitionGenerator) == 0x120);

	/**
	 * A hkbGenerator of the engine's.
	 */
	class __declspec(novtable) BSOffsetAnimationGenerator :
		public hkbGenerator  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSOffsetAnimationGenerator };
		static constexpr auto VTABLE{ VTABLE::BSOffsetAnimationGenerator };

		// members
		alignas(0x10) hkbGenerator* pDefaultGenerator;     // 90
		alignas(0x10) hkbGenerator* pOffsetClipGenerator;  // A0
		float              fOffsetVariable;                // A8
		float              fOffsetRangeStart;              // AC
		float              fOffsetRangeEnd;                // B0 - default 1
		hkArray<std::byte> boneOffsetA;                    // B8 - of what is not reflected
		hkArray<std::byte> boneIndexA;                     // C8 - of what is not reflected
		float              fCurrentPercentage;             // D8
		std::uint32_t      iCurrentFrame;                  // DC
		hkBool             bZeroOffset;                    // E0
		hkBool             bOffsetValid;                   // E1
	};
	static_assert(sizeof(BSOffsetAnimationGenerator) == 0xF0);

	/**
	 * A hkbGenerator of the engine's.
	 */
	class __declspec(novtable) BSiStateTaggingGenerator :
		public hkbGenerator  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSiStateTaggingGenerator };
		static constexpr auto VTABLE{ VTABLE::BSiStateTaggingGenerator };

		// members
		alignas(0x10) hkbGenerator* pDefaultGenerator;  // 90
		std::int32_t iStateToSetAs;                     // 98
		std::int32_t iPriority;                         // 9C
	};
	static_assert(sizeof(BSiStateTaggingGenerator) == 0xA0);

	/**
	 * A hkbGenerator of the engine's.
	 */
	class __declspec(novtable) hkbAnimatedSkeletonGenerator :
		public hkbGenerator  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbAnimatedSkeletonGenerator };
		static constexpr auto VTABLE{ VTABLE::hkbAnimatedSkeletonGenerator };

		// members
		void* animatedSkeleton;  // 88
	};
	static_assert(sizeof(hkbAnimatedSkeletonGenerator) == 0x90);

	/**
	 * A hkbGenerator of the engine's.
	 */
	class __declspec(novtable) hkbBlenderGenerator :
		public hkbGenerator  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbBlenderGenerator };
		static constexpr auto VTABLE{ VTABLE::hkbBlenderGenerator };

		enum class BlenderFlags : std::uint32_t
		{
			kSync = 1u << 0,
			kSmoothGeneratorWeights = 1u << 2,
			kDontDeactivateChildrenWithZeroWeights = 1u << 3,
			kParametricBlend = 1u << 4,
			kIsParametricBlendCyclic = 1u << 5,
			kForceDensePose = 1u << 6,
			kBlendMotionOfAdditiveAnimations = 1u << 7,
			kUseVelocitySynchronization = 1u << 8
		};

		struct ChildInternalState
		{
		public:
			// members
			hkBool isActive;       // 00
			hkBool syncNextFrame;  // 01
		};
		static_assert(sizeof(ChildInternalState) == 0x2);

		// members
		float                              referencePoseWeightThreshold;  // 88
		float                              blendParameter;                // 8C
		float                              minCyclicBlendParameter;       // 90
		float                              maxCyclicBlendParameter;       // 94 - default 1
		std::int16_t                       indexOfSyncMasterChild;        // 98 - default -1
		std::int16_t                       flags;                         // 9A
		hkBool                             subtractLastChild;             // 9C
		hkArray<hkbBlenderGeneratorChild*> children;                      // A0
		hkArray<ChildInternalState>        childrenInternalStates;        // B0
		hkArray<std::byte>                 sortedChildren;                // C0 - of what is not reflected
		float                              endIntervalWeight;             // D0
		std::int32_t                       numActiveChildren;             // D4
		std::int16_t                       beginIntervalIndex;            // D8
		std::int16_t                       endIntervalIndex;              // DA
		hkBool                             initSync;                      // DC
		hkBool                             doSubtractiveBlend;            // DD
	};
	static_assert(sizeof(hkbBlenderGenerator) == 0xE0);

	/**
	 * A hkbGenerator of the engine's.
	 */
	class __declspec(novtable) hkbDockingGenerator :
		public hkbGenerator  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbDockingGenerator };
		static constexpr auto VTABLE{ VTABLE::hkbDockingGenerator };

		enum class BlendType : std::int8_t
		{
			kBlendIn = 0,
			kFullOn = 1
		};

		enum class DockingFlagBits : std::uint16_t
		{
			kNone = 0,
			kDockToFuturePosition = 1u << 0,
			kOverrideMotion = 1u << 1
		};

		// members
		std::int16_t                            dockingBone;             // 88 - default -1
		hkVector4f                              translationOffset;       // 90
		hkQuaternionf                           rotationOffset;          // A0
		hkEnum<BlendType, std::int8_t>          blendType;               // B0
		hkFlags<DockingFlagBits, std::uint16_t> flags;                   // B2
		hkRefPtr<hkbGenerator>                  child;                   // B8
		std::int32_t                            intervalStart;           // C0 - default -1
		std::int32_t                            intervalEnd;             // C4 - default -1
		float                                   localTime;               // C8
		float                                   previousLocalTime;       // CC
		float                                   intervalStartLocalTime;  // D0
		float                                   intervalEndLocalTime;    // D4
	};
	static_assert(sizeof(hkbDockingGenerator) == 0xE0);

	/**
	 * A hkbGenerator of the engine's.
	 */
	class __declspec(novtable) hkbLayerGenerator :
		public hkbGenerator  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbLayerGenerator };
		static constexpr auto VTABLE{ VTABLE::hkbLayerGenerator };

		enum class LayerFlagBits : std::uint16_t
		{
			kFlagSync = 1
		};

		struct LayerInternalState
		{
		public:
			enum class FadingState : std::int8_t
			{
				kNone = 0,
				kIn = 1,
				kOut = 2
			};

			// members
			float                            weight;         // 00
			float                            timeElapsed;    // 04
			float                            onFraction;     // 08
			hkEnum<FadingState, std::int8_t> fadingState;    // 0C
			hkBool                           useMotion;      // 0D
			hkBool                           syncNextFrame;  // 0E
			hkBool                           isActive;       // 0F
		};
		static_assert(sizeof(LayerInternalState) == 0x10);

		// members
		hkArray<hkbLayer*>                    layers;                  // 88
		std::int16_t                          indexOfSyncMasterChild;  // 98 - default -1
		hkFlags<LayerFlagBits, std::uint16_t> flags;                   // 9A
		std::int32_t                          numActiveLayers;         // 9C
		hkArray<LayerInternalState>           layerInternalStates;     // A0
		hkBool                                initSync;                // B0
	};
	static_assert(sizeof(hkbLayerGenerator) == 0xB8);

	/**
	 * A hkbGenerator of the engine's.
	 */
	class __declspec(novtable) hkbManualSelectorGenerator :
		public hkbGenerator  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbManualSelectorGenerator };
		static constexpr auto VTABLE{ VTABLE::hkbManualSelectorGenerator };

		// members
		hkArray<hkbGenerator*>        generators;                           // 88
		std::int16_t                  selectedGeneratorIndex;               // 98
		hkRefPtr<hkbCustomIdSelector> indexSelector;                        // A0
		hkBool                        selectedIndexCanChangeAfterActivate;  // A8 - default true
		hkRefPtr<hkbTransitionEffect> generatorChangedTransitionEffect;     // B0
		std::int16_t                  currentGeneratorIndex;                // B8
		std::int16_t                  generatorIndexAtActivate;             // BA
		hkArray<std::byte>            activeTransitions;                    // C0 - of what is not reflected
	};
	static_assert(sizeof(hkbManualSelectorGenerator) == 0xD0);

	/**
	 * A hkbGenerator of the engine's.
	 */
	class __declspec(novtable) hkbModifierGenerator :
		public hkbGenerator  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbModifierGenerator };
		static constexpr auto VTABLE{ VTABLE::hkbModifierGenerator };

		// members
		hkRefPtr<hkbModifier>  modifier;   // 88
		hkRefPtr<hkbGenerator> generator;  // 90
	};
	static_assert(sizeof(hkbModifierGenerator) == 0x98);

	/**
	 * A hkbGenerator of the engine's.
	 */
	class __declspec(novtable) hkbPinBonesGenerator :
		public hkbGenerator  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbPinBonesGenerator };
		static constexpr auto VTABLE{ VTABLE::hkbPinBonesGenerator };

		// members
		hkRefPtr<hkbGenerator>      referenceFrameGenerator;  // 88
		hkRefPtr<hkbGenerator>      pinnedGenerator;          // 90
		hkRefPtr<hkbBoneIndexArray> boneIndices;              // 98
		float                       fraction;                 // A0
	};
	static_assert(sizeof(hkbPinBonesGenerator) == 0xA8);

	/**
	 * A hkbBlenderGenerator of the engine's.
	 */
	class __declspec(novtable) hkbPoseMatchingGenerator :
		public hkbBlenderGenerator  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbPoseMatchingGenerator };
		static constexpr auto VTABLE{ VTABLE::hkbPoseMatchingGenerator };

		enum class Mode : std::int8_t
		{
			kMatch = 0,
			kPlay = 1
		};

		// members
		hkQuaternionf             worldFromModelRotation;      // E0 - default 0, 0, 0, 1
		float                     blendSpeed;                  // F0 - default 1
		float                     minSpeedToSwitch;            // F4 - default 0.2
		float                     minSwitchTimeNoError;        // F8 - default 0.2
		float                     minSwitchTimeFullError;      // FC
		std::int32_t              startPlayingEventId;         // 100 - default -1
		std::int32_t              startMatchingEventId;        // 104 - default -1
		std::int16_t              rootBoneIndex;               // 108 - default -1
		std::int16_t              otherBoneIndex;              // 10A - default -1
		std::int16_t              anotherBoneIndex;            // 10C - default -1
		std::int16_t              pelvisIndex;                 // 10E - default -1
		hkEnum<Mode, std::int8_t> mode;                        // 110
		std::int32_t              currentMatch;                // 114
		std::int32_t              bestMatch;                   // 118
		float                     timeSinceBetterMatch;        // 11C
		float                     error;                       // 120
		hkBool                    resetCurrentMatchLocalTime;  // 124
		void*                     poseMatchingUtility;         // 128
	};
	static_assert(sizeof(hkbPoseMatchingGenerator) == 0x130);

	/**
	 * A hkbGenerator of the engine's.
	 */
	class __declspec(novtable) hkbRadialSelectorGenerator :
		public hkbGenerator  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbRadialSelectorGenerator };
		static constexpr auto VTABLE{ VTABLE::hkbRadialSelectorGenerator };

		struct GeneratorInfo
		{
		public:
			// members
			hkbGenerator* generator;    // 00
			float         angle;        // 08
			float         radialSpeed;  // 0C
		};
		static_assert(sizeof(GeneratorInfo) == 0x10);

		struct GeneratorPair
		{
		public:
			// members
			GeneratorInfo generators[2];  // 00
			float         minAngle;       // 20
			float         maxAngle;       // 24
		};
		static_assert(sizeof(GeneratorPair) == 0x28);

		// members
		hkArray<GeneratorPair> generatorPairs;             // 88
		float                  angle;                      // 98
		float                  radius;                     // 9C
		std::int32_t           currentGeneratorPairIndex;  // A0 - default -1
		std::int32_t           currentEndpointIndex;       // A4 - default -1
		float                  currentFraction;            // A8
		hkBool                 hasSetLocalTime;            // AC
		std::int8_t            pad[4];                     // AD
	};
	static_assert(sizeof(hkbRadialSelectorGenerator) == 0xB8);

	/**
	 * A hkbGenerator of the engine's.
	 */
	class __declspec(novtable) hkbScriptGenerator :
		public hkbGenerator  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbScriptGenerator };
		static constexpr auto VTABLE{ VTABLE::hkbScriptGenerator };

		// members
		hkRefPtr<hkbGenerator> child;                // 88
		hkStringPtr            onActivateScript;     // 90
		hkStringPtr            onPreUpdateScript;    // 98
		hkStringPtr            onGenerateScript;     // A0
		hkStringPtr            onHandleEventScript;  // A8
		hkStringPtr            onDeactivateScript;   // B0
		std::int32_t           refOnActivate;        // B8
		std::int32_t           refOnPreUpdate;       // BC
		std::int32_t           refOnGenerate;        // C0
		std::int32_t           refOnHandleEvent;     // C4
		std::int32_t           refOnDeactivate;      // C8
		float                  timeStep;             // CC
	};
	static_assert(sizeof(hkbScriptGenerator) == 0xD0);

	/**
	 * A hkbGenerator of the engine's.
	 */
	class __declspec(novtable) hkbStateMachine :
		public hkbGenerator  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbStateMachine };
		static constexpr auto VTABLE{ VTABLE::hkbStateMachine };

		enum class StartStateMode : std::int8_t
		{
			kDefault = 0,
			kSync = 1,
			kRandom = 2,
			kChooser = 3
		};

		enum class StateMachineSelfTransitionMode : std::int8_t
		{
			kNoTransition = 0,
			kTransitionToStartState = 1,
			kForceTransitionToStartState = 2
		};

		struct TransitionInfoReference
		{
		public:
			// members
			std::int16_t fromStateIndex;   // 00
			std::int16_t transitionIndex;  // 02
			std::int16_t stateMachineId;   // 04
		};
		static_assert(sizeof(TransitionInfoReference) == 0x6);

		struct NestedStateMachineData
		{
		public:
			// members
			void* nestedStateMachine;  // 00
			void* eventIdMap;          // 08
		};
		static_assert(sizeof(NestedStateMachineData) == 0x10);

		struct ProspectiveTransitionInfo
		{
		public:
			// members
			TransitionInfoReference transitionInfoReference;       // 00
			TransitionInfoReference transitionInfoReferenceForTE;  // 06
			std::int32_t            toStateId;                     // 0C
		};
		static_assert(sizeof(ProspectiveTransitionInfo) == 0x10);

		struct TimeInterval
		{
		public:
			// members
			std::int32_t enterEventId;  // 00
			std::int32_t exitEventId;   // 04
			float        enterTime;     // 08
			float        exitTime;      // 0C
		};
		static_assert(sizeof(TimeInterval) == 0x10);

		struct DelayedTransitionInfo
		{
		public:
			// members
			ProspectiveTransitionInfo delayedTransition;                         // 00
			float                     timeDelayed;                               // 10
			hkBool                    isDelayedTransitionReturnToPreviousState;  // 14
			hkBool                    wasInAbutRangeLastFrame;                   // 15
		};
		static_assert(sizeof(DelayedTransitionInfo) == 0x18);

		struct ActiveTransitionInfo
		{
		public:
			// members
			void*                     transitionEffect;                   // 00
			hkbNodeInternalStateInfo* transitionEffectInternalStateInfo;  // 08
			TransitionInfoReference   transitionInfoReference;            // 10
			TransitionInfoReference   transitionInfoReferenceForTE;       // 16
			std::int32_t              fromStateId;                        // 1C
			std::int32_t              toStateId;                          // 20
			hkBool                    isReturnToPreviousState;            // 24
		};
		static_assert(sizeof(ActiveTransitionInfo) == 0x28);

		struct TransitionInfo
		{
		public:
			enum class TransitionFlags : std::int16_t
			{
				kUseTriggerInterval = 1 << 0,
				kUseInitiateInterval = 1 << 1,
				kUninterruptibleWhilePlaying = 1 << 2,
				kUninterruptibleWhileDelayed = 1 << 3,
				kDelayStateChange = 1 << 4,
				kDisabled = 1 << 5,
				kDisallowReturnToPreviousState = 1 << 6,
				kDisallowRandomTransition = 1 << 7,
				kDisableCondition = 1 << 8,
				kAllowSelfTransitionByTransitionFromAnyState = 1 << 9,
				kIsGlobalWildcard = 1 << 10,
				kIsLocalWildcard = 1 << 11,
				kFromNestedStateIdIsValid = 1 << 12,
				kToNestedStateIdIsValid = 1 << 13,
				kAbutAtEndOfFromGenerator = 1 << 14
			};

			enum class InternalFlagBits : std::uint32_t
			{
				kTriggerInterval = 1u << 0,
				kInitiateInterval = 1u << 1
			};

			// members
			TimeInterval                           triggerInterval;    // 00
			TimeInterval                           initiateInterval;   // 10
			hkbTransitionEffect*                   transition;         // 20
			hkbCondition*                          condition;          // 28
			std::int32_t                           eventId;            // 30
			std::int32_t                           toStateId;          // 34
			std::int32_t                           fromNestedStateId;  // 38
			std::int32_t                           toNestedStateId;    // 3C
			std::int16_t                           priority;           // 40
			hkFlags<TransitionFlags, std::int16_t> flags;              // 42
		};
		static_assert(sizeof(TransitionInfo) == 0x48);

		class EventPropertyArray;
		class TransitionInfoArray;

		class StateInfo;

		/**
		 * Makes a_stateID the current state, without a transition.
		 */
		void setCurrentStateID(std::int32_t a_stateID)
		{
			using func_t = decltype(&hkbStateMachine::setCurrentStateID);
			static REL::Relocation<func_t> func{ REL::RelocationID(656742, 2260972) };  // VR: tested
			return func(this, a_stateID);
		}

		/**
		 * The place among the states of the one with this ID; -1 without one.
		 */
		[[nodiscard]] std::int32_t getStateIndex(std::int32_t a_stateID)
		{
			using func_t = decltype(&hkbStateMachine::getStateIndex);
			static REL::Relocation<func_t> func{ REL::RelocationID(648725, 2260936) };  // VR: tested
			return func(this, a_stateID);
		}

		// members
		hkbEvent                                            eventToSendWhenStateOrTransitionChanges;  // 88
		hkRefPtr<hkbCustomIdSelector>                       startStateIdSelector;                     // A0
		std::int32_t                                        startStateId;                             // A8
		std::int32_t                                        returnToPreviousStateEventId;             // AC
		std::int32_t                                        randomTransitionEventId;                  // B0
		std::int32_t                                        transitionToNextHigherStateEventId;       // B4 - default -1
		std::int32_t                                        transitionToNextLowerStateEventId;        // B8 - default -1
		std::int32_t                                        syncVariableIndex;                        // BC - default -1
		std::int32_t                                        currentStateId;                           // C0
		hkBool                                              wrapAroundStateId;                        // C4 - default true
		std::int8_t                                         maxSimultaneousTransitions;               // C5 - default 32
		hkEnum<StartStateMode, std::int8_t>                 startStateMode;                           // C6
		hkEnum<StateMachineSelfTransitionMode, std::int8_t> selfTransitionMode;                       // C7
		hkBool                                              isActive;                                 // C8
		hkArray<StateInfo*>                                 states;                                   // D0
		hkRefPtr<TransitionInfoArray>                       wildcardTransitions;                      // E0
		void*                                               stateIdToIndexMap;                        // E8
		hkArray<ActiveTransitionInfo>                       activeTransitions;                        // F0
		hkArray<std::byte>                                  transitionFlags;                          // 100 - of what is not reflected
		hkArray<std::byte>                                  wildcardTransitionFlags;                  // 110 - of what is not reflected
		hkArray<DelayedTransitionInfo>                      delayedTransitions;                       // 120
		float                                               timeInState;                              // 130
		float                                               lastLocalTime;                            // 134
		std::int32_t                                        previousStateId;                          // 138
		std::int32_t                                        nextStartStateIndexOverride;              // 13C
		hkBool                                              stateOrTransitionChanged;                 // 140
		hkBool                                              echoNextUpdate;                           // 141
		hkBool                                              hasEventlessWildcardTransitions;          // 142
		std::uint16_t                                       sCurrentStateIndexAndEntered;             // 144
	};
	static_assert(sizeof(hkbStateMachine) == 0x148);

	/**
	 * A hkbBindable of the engine's.
	 */
	class __declspec(novtable) hkbBlenderGeneratorChild :
		public hkbBindable  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbBlenderGeneratorChild };
		static constexpr auto VTABLE{ VTABLE::hkbBlenderGeneratorChild };

		// members
		alignas(0x10) hkbGenerator* generator;              // 30
		hkRefPtr<hkbBoneWeightArray> boneWeights;           // 38
		float                        weight;                // 40
		float                        worldFromModelWeight;  // 44 - default 1
	};
	static_assert(sizeof(hkbBlenderGeneratorChild) == 0x50);

	/**
	 * A hkbBindable of the engine's.
	 */
	class __declspec(novtable) hkbBoneIndexArray :
		public hkbBindable  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbBoneIndexArray };
		static constexpr auto VTABLE{ VTABLE::hkbBoneIndexArray };

		// members
		hkArray<std::int16_t> boneIndices;  // 30
	};
	static_assert(sizeof(hkbBoneIndexArray) == 0x40);

	/**
	 * A hkbBindable of the engine's.
	 */
	class __declspec(novtable) hkbBoneWeightArray :
		public hkbBindable  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbBoneWeightArray };
		static constexpr auto VTABLE{ VTABLE::hkbBoneWeightArray };

		// members
		hkArray<float> boneWeights;  // 30
	};
	static_assert(sizeof(hkbBoneWeightArray) == 0x40);

	/**
	 * A hkbBindable of the engine's.
	 */
	class __declspec(novtable) hkbJigglerGroup :
		public hkbBindable  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbJigglerGroup };
		static constexpr auto VTABLE{ VTABLE::hkbJigglerGroup };

		// members
		hkRefPtr<hkbBoneIndexArray> boneIndices;             // 30
		float                       mass;                    // 38 - default 1
		float                       stiffness;               // 3C - default 100
		float                       damping;                 // 40 - default 1
		float                       maxElongation;           // 44 - default 1
		float                       maxCompression;          // 48 - default 0.5
		hkBool                      propagateToChildren;     // 4C - default true
		hkBool                      affectSiblings;          // 4D
		hkBool                      rotateBonesForSkinning;  // 4E
		hkBool                      pad[5];                  // 4F
	};
	static_assert(sizeof(hkbJigglerGroup) == 0x58);

	/**
	 * A hkbBindable of the engine's.
	 */
	class __declspec(novtable) hkbLayer :
		public hkbBindable  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbLayer };
		static constexpr auto VTABLE{ VTABLE::hkbLayer };

		// members
		alignas(0x10) hkbGenerator* generator;                // 30
		float                        weight;                  // 38 - default 1
		hkRefPtr<hkbBoneWeightArray> boneWeights;             // 40
		float                        fadeInDuration;          // 48
		float                        fadeOutDuration;         // 4C
		std::int32_t                 onEventId;               // 50 - default -1
		std::int32_t                 offEventId;              // 54 - default -1
		hkBool                       onByDefault;             // 58
		hkBool                       useMotion;               // 59 - default true
		hkBool                       forceFullFadeDurations;  // 5A
	};
	static_assert(sizeof(hkbLayer) == 0x60);

	/**
	 * A hkbBindable of the engine's.
	 */
	class __declspec(novtable) hkbStateMachine::StateInfo :
		public hkbBindable  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbStateMachine__StateInfo };
		static constexpr auto VTABLE{ VTABLE::hkbStateMachine__StateInfo };

		// members
		hkArray<hkbStateListener*>    listeners;                // 30
		hkRefPtr<EventPropertyArray>  enterNotifyEvents;        // 40
		hkRefPtr<EventPropertyArray>  exitNotifyEvents;         // 48
		hkRefPtr<TransitionInfoArray> transitions;              // 50
		hkRefPtr<hkbGenerator>        generator;                // 58
		hkStringPtr                   name;                     // 60
		std::int32_t                  stateId;                  // 68
		float                         probability;              // 6C - default 1
		hkBool                        enable;                   // 70 - default true
		hkBool                        hasEventlessTransitions;  // 71
	};
	static_assert(sizeof(hkbStateMachine::StateInfo) == 0x78);

	/**
	 * A hkbGenerator of the engine's.
	 */
	class __declspec(novtable) BGSGamebryoSequenceGenerator :
		public hkbGenerator  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSGamebryoSequenceGenerator };
		static constexpr auto VTABLE{ VTABLE::BGSGamebryoSequenceGenerator };

		enum class BlendModeFunction : std::int8_t
		{
			kNone = 0,
			kPercent = 1,
			kOneMinusPercent = 2
		};

		enum class UseTimeVariable : std::int8_t
		{
			kNotUsingTimePercentage = 0,
			kUsingTimePercentage = 1
		};

		// members
		const char*                            pSequence;           // 88
		hkEnum<BlendModeFunction, std::int8_t> eBlendModeFunction;  // 90
		float                                  fPercent;            // 94
		hkEnum<UseTimeVariable, std::int8_t>   eUseTimePercentage;  // 98
		float                                  fTimePercent;        // 9C
		hkArray<std::byte>                     events;              // A0 - of what is not reflected
		float                                  fTime;               // B0
		hkBool                                 bDelayedActivate;    // B4
		hkBool                                 bLooping;            // B5
	};
	static_assert(sizeof(BGSGamebryoSequenceGenerator) == 0xB8);

	/**
	 * A hkbGenerator of the engine's.
	 */
	class __declspec(novtable) BSBoneSwitchGenerator :
		public hkbGenerator  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSBoneSwitchGenerator };
		static constexpr auto VTABLE{ VTABLE::BSBoneSwitchGenerator };

		// members
		alignas(0x10) hkbGenerator* pDefaultGenerator;      // 90
		hkArray<BSBoneSwitchGeneratorBoneData*> childrenA;  // 98
	};
	static_assert(sizeof(BSBoneSwitchGenerator) == 0xB0);

	/**
	 * A hkbBindable of the engine's.
	 */
	class __declspec(novtable) BSBoneSwitchGeneratorBoneData :
		public hkbBindable  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSBoneSwitchGeneratorBoneData };
		static constexpr auto VTABLE{ VTABLE::BSBoneSwitchGeneratorBoneData };

		// members
		alignas(0x10) hkbGenerator* pGenerator;     // 30
		hkRefPtr<hkbBoneWeightArray> spBoneWeight;  // 38
	};
	static_assert(sizeof(BSBoneSwitchGeneratorBoneData) == 0x40);

	/**
	 * A hkbGenerator of the engine's.
	 */
	class __declspec(novtable) BSRetargetBodyBlend :
		public hkbGenerator  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSRetargetBodyBlend };
		static constexpr auto VTABLE{ VTABLE::BSRetargetBodyBlend };

		// members
		alignas(0x10) hkbGenerator* pDefaultGenerator;  // 90
		alignas(0x10) hkbGenerator* pTargetGenerator;   // A0
	};
	static_assert(sizeof(BSRetargetBodyBlend) == 0xB0);

	/**
	 * A hkbGenerator of the engine's.
	 */
	class __declspec(novtable) DynamicAnimationTaggingGenerator :
		public hkbGenerator  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::DynamicAnimationTaggingGenerator };
		static constexpr auto VTABLE{ VTABLE::DynamicAnimationTaggingGenerator };

		// members
		alignas(0x10) hkbGenerator* pDefaultGenerator;  // 90
	};
	static_assert(sizeof(DynamicAnimationTaggingGenerator) == 0xA0);

	/**
	 * A hkbBindableCollector of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hkbBindable::CacheBindablesCollector :
		public hkbBindableCollector  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbBindable__CacheBindablesCollector };
		static constexpr auto VTABLE{ VTABLE::hkbBindable__CacheBindablesCollector };

		// members
		std::uint8_t unk08[0x8];  // 08
	};
	static_assert(sizeof(hkbBindable::CacheBindablesCollector) == 0x10);

	/**
	 * A hkbBindableCollector of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hkbNode::BoundVariablesCollector :
		public hkbBindableCollector  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbNode__BoundVariablesCollector };
		static constexpr auto VTABLE{ VTABLE::hkbNode__BoundVariablesCollector };

		// members
		std::uint8_t unk08[0x8];  // 08
	};
	static_assert(sizeof(hkbNode::BoundVariablesCollector) == 0x10);

	/**
	 * A hkReferencedObject of the engine's.
	 */
	class __declspec(novtable) hkbStateMachine::EventPropertyArray :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbStateMachine__EventPropertyArray };
		static constexpr auto VTABLE{ VTABLE::hkbStateMachine__EventPropertyArray };

		// members
		hkArray<hkbEventProperty> events;  // 10
	};
	static_assert(sizeof(hkbStateMachine::EventPropertyArray) == 0x20);

	/**
	 * A hkReferencedObject of the engine's.
	 */
	class __declspec(novtable) hkbStateMachine::TransitionInfoArray :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbStateMachine__TransitionInfoArray };
		static constexpr auto VTABLE{ VTABLE::hkbStateMachine__TransitionInfoArray };

		// members
		hkArray<TransitionInfo> transitions;                // 10
		hkBool                  hasEventlessTransitions;    // 20
		hkBool                  hasTimeBoundedTransitions;  // 21
	};
	static_assert(sizeof(hkbStateMachine::TransitionInfoArray) == 0x28);
}
