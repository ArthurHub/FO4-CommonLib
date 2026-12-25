#pragma once

#include "RE/Havok/hkArray.h"
#include "RE/Havok/hkRefPtr.h"
#include "RE/Havok/hkReferencedObject.h"
#include "RE/Havok/hkStringPtr.h"
#include "RE/Havok/hkbBindableCollector.h"

namespace RE
{
	class hkbBehaviorGraph;
	class hkbBindableCollector;
	class hkbCharacter;
	class hkbContext;
	class hkbEventPayload;
	class hkbGeneratorOutput;
	class hkbGeneratorSyncInfo;
	class hkbNodeInfo;
	class hkbSyncVariableSetup;
	class hkbVariableBindingSet;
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
		virtual bool Unk_18() const;                                                                                                                                  // 18 - false in hkbGenerator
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
	 * A hkbGenerator of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hkbProceduralBlenderGenerator :
		public hkbGenerator  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbProceduralBlenderGenerator };
		static constexpr auto VTABLE{ VTABLE::hkbProceduralBlenderGenerator };

		// add
		virtual void Unk_1E();   // 1E
		virtual void Unk_1F();   // 1F
		virtual void Unk_20();   // 20
		virtual void Cleanup();  // 21 - PDB: hkbProceduralBlenderGenerator::cleanup

		// members
		std::uint8_t unk88[0x8];  // 88
	};
	static_assert(sizeof(hkbProceduralBlenderGenerator) == 0x90);

	/**
	 * A hkbProceduralBlenderGenerator of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hkbParametricMotionGenerator :
		public hkbProceduralBlenderGenerator  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbParametricMotionGenerator };
		static constexpr auto VTABLE{ VTABLE::hkbParametricMotionGenerator };

		// members
		std::uint8_t unk90[0x60];  // 90
	};
	static_assert(sizeof(hkbParametricMotionGenerator) == 0xF0);

	/**
	 * A hkbGenerator of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) BSBehaviorGraphSwapGenerator :
		public hkbGenerator  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSBehaviorGraphSwapGenerator };
		static constexpr auto VTABLE{ VTABLE::BSBehaviorGraphSwapGenerator };

		// members
		std::uint8_t unk88[0x18];  // 88
	};
	static_assert(sizeof(BSBehaviorGraphSwapGenerator) == 0xA0);

	/**
	 * A hkbGenerator of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) BSCyclicBlendTransitionGenerator :
		public hkbGenerator  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSCyclicBlendTransitionGenerator };
		static constexpr auto VTABLE{ VTABLE::BSCyclicBlendTransitionGenerator };

		// members
		std::uint8_t unk88[0x98];  // 88
	};
	static_assert(sizeof(BSCyclicBlendTransitionGenerator) == 0x120);

	/**
	 * A hkbGenerator of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) BSOffsetAnimationGenerator :
		public hkbGenerator  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSOffsetAnimationGenerator };
		static constexpr auto VTABLE{ VTABLE::BSOffsetAnimationGenerator };

		// members
		std::uint8_t unk88[0x68];  // 88
	};
	static_assert(sizeof(BSOffsetAnimationGenerator) == 0xF0);

	/**
	 * A hkbGenerator of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) BSiStateTaggingGenerator :
		public hkbGenerator  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSiStateTaggingGenerator };
		static constexpr auto VTABLE{ VTABLE::BSiStateTaggingGenerator };

		// members
		std::uint8_t unk88[0x18];  // 88
	};
	static_assert(sizeof(BSiStateTaggingGenerator) == 0xA0);

	/**
	 * A hkbGenerator of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hkbAnimatedSkeletonGenerator :
		public hkbGenerator  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbAnimatedSkeletonGenerator };
		static constexpr auto VTABLE{ VTABLE::hkbAnimatedSkeletonGenerator };

		// members
		std::uint8_t unk88[0x8];  // 88
	};
	static_assert(sizeof(hkbAnimatedSkeletonGenerator) == 0x90);

	/**
	 * A hkbGenerator of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hkbBlenderGenerator :
		public hkbGenerator  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbBlenderGenerator };
		static constexpr auto VTABLE{ VTABLE::hkbBlenderGenerator };

		// members
		std::uint8_t unk88[0x58];  // 88
	};
	static_assert(sizeof(hkbBlenderGenerator) == 0xE0);

	/**
	 * A hkbGenerator of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hkbDockingGenerator :
		public hkbGenerator  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbDockingGenerator };
		static constexpr auto VTABLE{ VTABLE::hkbDockingGenerator };

		// members
		std::uint8_t unk88[0x58];  // 88
	};
	static_assert(sizeof(hkbDockingGenerator) == 0xE0);

	/**
	 * A hkbGenerator of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hkbLayerGenerator :
		public hkbGenerator  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbLayerGenerator };
		static constexpr auto VTABLE{ VTABLE::hkbLayerGenerator };

		// members
		std::uint8_t unk88[0x30];  // 88
	};
	static_assert(sizeof(hkbLayerGenerator) == 0xB8);

	/**
	 * A hkbGenerator of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hkbManualSelectorGenerator :
		public hkbGenerator  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbManualSelectorGenerator };
		static constexpr auto VTABLE{ VTABLE::hkbManualSelectorGenerator };

		// members
		std::uint8_t unk88[0x48];  // 88
	};
	static_assert(sizeof(hkbManualSelectorGenerator) == 0xD0);

	/**
	 * A hkbGenerator of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hkbModifierGenerator :
		public hkbGenerator  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbModifierGenerator };
		static constexpr auto VTABLE{ VTABLE::hkbModifierGenerator };

		// members
		std::uint8_t unk88[0x10];  // 88
	};
	static_assert(sizeof(hkbModifierGenerator) == 0x98);

	/**
	 * A hkbGenerator of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hkbPinBonesGenerator :
		public hkbGenerator  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbPinBonesGenerator };
		static constexpr auto VTABLE{ VTABLE::hkbPinBonesGenerator };

		// members
		std::uint8_t unk88[0x20];  // 88
	};
	static_assert(sizeof(hkbPinBonesGenerator) == 0xA8);

	/**
	 * A hkbBlenderGenerator of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hkbPoseMatchingGenerator :
		public hkbBlenderGenerator  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbPoseMatchingGenerator };
		static constexpr auto VTABLE{ VTABLE::hkbPoseMatchingGenerator };

		// members
		std::uint8_t unkE0[0x50];  // E0
	};
	static_assert(sizeof(hkbPoseMatchingGenerator) == 0x130);

	/**
	 * A hkbGenerator of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hkbRadialSelectorGenerator :
		public hkbGenerator  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbRadialSelectorGenerator };
		static constexpr auto VTABLE{ VTABLE::hkbRadialSelectorGenerator };

		// members
		std::uint8_t unk88[0x30];  // 88
	};
	static_assert(sizeof(hkbRadialSelectorGenerator) == 0xB8);

	/**
	 * A hkbGenerator of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hkbScriptGenerator :
		public hkbGenerator  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbScriptGenerator };
		static constexpr auto VTABLE{ VTABLE::hkbScriptGenerator };

		// members
		std::uint8_t unk88[0x48];  // 88
	};
	static_assert(sizeof(hkbScriptGenerator) == 0xD0);

	/**
	 * A hkbGenerator of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hkbStateMachine :
		public hkbGenerator  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbStateMachine };
		static constexpr auto VTABLE{ VTABLE::hkbStateMachine };
		class EventPropertyArray;
		class TransitionInfoArray;

		class StateInfo;

		/**
		 * Makes a_stateID the current state, without a transition.
		 */
		void setCurrentStateID(std::int32_t a_stateID)
		{
			using func_t = decltype(&hkbStateMachine::setCurrentStateID);
			static REL::Relocation<func_t> func{ REL::RelocationID(656742, 2260972) };  // VR: checked
			return func(this, a_stateID);
		}

		/**
		 * The place among the states of the one with this ID; -1 without one.
		 */
		[[nodiscard]] std::int32_t getStateIndex(std::int32_t a_stateID)
		{
			using func_t = decltype(&hkbStateMachine::getStateIndex);
			static REL::Relocation<func_t> func{ REL::RelocationID(648725, 2260936) };  // VR: checked
			return func(this, a_stateID);
		}

		// members
		std::uint8_t unk88[0xC0];  // 88
	};
	static_assert(sizeof(hkbStateMachine) == 0x148);

	/**
	 * A hkbBindable of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hkbBlenderGeneratorChild :
		public hkbBindable  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbBlenderGeneratorChild };
		static constexpr auto VTABLE{ VTABLE::hkbBlenderGeneratorChild };

		// members
		std::uint8_t unk30[0x20];  // 30
	};
	static_assert(sizeof(hkbBlenderGeneratorChild) == 0x50);

	/**
	 * A hkbBindable of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hkbBoneIndexArray :
		public hkbBindable  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbBoneIndexArray };
		static constexpr auto VTABLE{ VTABLE::hkbBoneIndexArray };

		// members
		std::uint8_t unk30[0x10];  // 30
	};
	static_assert(sizeof(hkbBoneIndexArray) == 0x40);

	/**
	 * A hkbBindable of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hkbBoneWeightArray :
		public hkbBindable  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbBoneWeightArray };
		static constexpr auto VTABLE{ VTABLE::hkbBoneWeightArray };

		// members
		std::uint8_t unk30[0x10];  // 30
	};
	static_assert(sizeof(hkbBoneWeightArray) == 0x40);

	/**
	 * A hkbBindable of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hkbJigglerGroup :
		public hkbBindable  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbJigglerGroup };
		static constexpr auto VTABLE{ VTABLE::hkbJigglerGroup };

		// members
		std::uint8_t unk30[0x28];  // 30
	};
	static_assert(sizeof(hkbJigglerGroup) == 0x58);

	/**
	 * A hkbBindable of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hkbLayer :
		public hkbBindable  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbLayer };
		static constexpr auto VTABLE{ VTABLE::hkbLayer };

		// members
		std::uint8_t unk30[0x30];  // 30
	};
	static_assert(sizeof(hkbLayer) == 0x60);

	/**
	 * A hkbBindable of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hkbStateMachine::StateInfo :
		public hkbBindable  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbStateMachine__StateInfo };
		static constexpr auto VTABLE{ VTABLE::hkbStateMachine__StateInfo };

		// members
		std::uint8_t unk30[0x48];  // 30
	};
	static_assert(sizeof(hkbStateMachine::StateInfo) == 0x78);

	/**
	 * A hkbGenerator of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) BGSGamebryoSequenceGenerator :
		public hkbGenerator  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSGamebryoSequenceGenerator };
		static constexpr auto VTABLE{ VTABLE::BGSGamebryoSequenceGenerator };

		// members
		std::uint8_t unk88[0x30];  // 88
	};
	static_assert(sizeof(BGSGamebryoSequenceGenerator) == 0xB8);

	/**
	 * A hkbGenerator of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) BSBoneSwitchGenerator :
		public hkbGenerator  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSBoneSwitchGenerator };
		static constexpr auto VTABLE{ VTABLE::BSBoneSwitchGenerator };

		// members
		std::uint8_t unk88[0x28];  // 88
	};
	static_assert(sizeof(BSBoneSwitchGenerator) == 0xB0);

	/**
	 * A hkbBindable of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) BSBoneSwitchGeneratorBoneData :
		public hkbBindable  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSBoneSwitchGeneratorBoneData };
		static constexpr auto VTABLE{ VTABLE::BSBoneSwitchGeneratorBoneData };

		// members
		std::uint8_t unk30[0x10];  // 30
	};
	static_assert(sizeof(BSBoneSwitchGeneratorBoneData) == 0x40);

	/**
	 * A hkbGenerator of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) BSRetargetBodyBlend :
		public hkbGenerator  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSRetargetBodyBlend };
		static constexpr auto VTABLE{ VTABLE::BSRetargetBodyBlend };

		// members
		std::uint8_t unk88[0x28];  // 88
	};
	static_assert(sizeof(BSRetargetBodyBlend) == 0xB0);

	/**
	 * A hkbGenerator of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) DynamicAnimationTaggingGenerator :
		public hkbGenerator  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::DynamicAnimationTaggingGenerator };
		static constexpr auto VTABLE{ VTABLE::DynamicAnimationTaggingGenerator };

		// members
		std::uint8_t unk88[0x18];  // 88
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
	 * A hkReferencedObject of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hkbStateMachine::EventPropertyArray :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbStateMachine__EventPropertyArray };
		static constexpr auto VTABLE{ VTABLE::hkbStateMachine__EventPropertyArray };

		// members
		std::uint8_t unk10[0x10];  // 10
	};
	static_assert(sizeof(hkbStateMachine::EventPropertyArray) == 0x20);

	/**
	 * A hkReferencedObject of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hkbStateMachine::TransitionInfoArray :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbStateMachine__TransitionInfoArray };
		static constexpr auto VTABLE{ VTABLE::hkbStateMachine__TransitionInfoArray };

		// members
		std::uint8_t unk10[0x18];  // 10
	};
	static_assert(sizeof(hkbStateMachine::TransitionInfoArray) == 0x28);
}
