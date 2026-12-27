#pragma once

#include "RE/Havok/hkArray.h"
#include "RE/Havok/hkMap.h"
#include "RE/Havok/hkRefPtr.h"
#include "RE/Havok/hkStringPtr.h"
#include "RE/Havok/hkbNode.h"

namespace RE
{
	class hkbContext;

	class hkbBehaviorGraphData;
	class hkbSymbolIdMap;
	class hkbVariableValueSet;

	/**
	 * A behavior graph: a character's whole behavior (hkbCharacter::behaviorGraph), or one that a node references. A
	 * character's graph runs on clones of its template's nodes.
	 */
	class __declspec(novtable) hkbBehaviorGraph :
		public hkbGenerator  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbBehaviorGraph };
		static constexpr auto VTABLE{ VTABLE::hkbBehaviorGraph };

		enum class VariableMode : std::int8_t
		{
			kDiscardWhenInactive = 0,
			kMaintainValuesWhenInactive = 1
		};

		class GlobalTransitionData;

		~hkbBehaviorGraph() override;  // 00

		/**
		 * The clone this graph runs of the template node a_nodeTemplate, null when it has none. A graph that keeps no
		 * template-to-clone map (nodeTemplateToCloneMap, a graph that isn't a clone) gives a_nodeTemplate back.
		 */
		[[nodiscard]] hkbNode* GetNodeClone(hkbNode* a_nodeTemplate)
		{
			using func_t = decltype(&hkbBehaviorGraph::GetNodeClone);
			static REL::Relocation<func_t> func{ REL::RelocationID(326555, 2260454) };  // VR: tested
			return func(this, a_nodeTemplate);
		}

		/**
		 * Moves an active generator of the graph to a_localTime seconds.
		 */
		void setActiveGeneratorLocalTime(const hkbContext& a_context, hkbGenerator* a_generator, float a_localTime)
		{
			using func_t = decltype(&hkbBehaviorGraph::setActiveGeneratorLocalTime);
			static REL::Relocation<func_t> func{ REL::RelocationID(992878, 2260451) };  // VR: tested
			return func(this, a_context, a_generator, a_localTime);
		}

		/**
		 * Takes the transitions that work from any state and wait for no event, when their conditions hold.
		 */
		void processEventlessGlobalTransitions(const hkbContext& a_context)
		{
			using func_t = decltype(&hkbBehaviorGraph::processEventlessGlobalTransitions);
			static REL::Relocation<func_t> func{ REL::RelocationID(919820, 2260478) };  // VR: checked
			return func(this, a_context);
		}

		// members
		std::int8_t                       variableMode;                               // 088
		hkArray<std::uint16_t>            uniqueIdPool;                               // 090
		void*                             idToStateMachineTemplateMap;                // 0A0 - an hkPointerMap
		hkArray<std::int32_t>             mirroredExternalIdMap;                      // 0A8
		void*                             pseudoRandomGenerator;                      // 0B8
		hkRefPtr<hkbGenerator>            rootGenerator;                              // 0C0
		hkRefPtr<hkbBehaviorGraphData>    data;                                       // 0C8
		hkRefPtr<hkbBehaviorGraph>        templateGraph;                              // 0D0 - Havok's m_template
		hkbGenerator*                     rootGeneratorClone;                         // 0D8
		void*                             activeNodes;                                // 0E0
		void*                             globalTransitionData;                       // 0E8 - an hkRefPtr
		hkRefPtr<hkbSymbolIdMap>          eventIdMap;                                 // 0F0
		hkRefPtr<hkbSymbolIdMap>          attributeIdMap;                             // 0F8
		hkRefPtr<hkbSymbolIdMap>          variableIdMap;                              // 100
		hkRefPtr<hkbSymbolIdMap>          characterPropertyIdMap;                     // 108
		hkbVariableValueSet*              variableValueSet;                           // 110
		hkPointerMap<hkbNode*, hkbNode*>* nodeTemplateToCloneMap;                     // 118 - null in a graph that isn't a clone
		void*                             stateListenerTemplateToCloneMap;            // 120
		hkArray<hkbNode*>                 recentlyCreatedClones;                      // 128
		void*                             nodePartitionInfo;                          // 138
		std::int32_t                      numIntermediateOutputs;                     // 140
		hkArray<std::int16_t>             intermediateOutputSizes;                    // 148
		hkArray<void*>                    jobs;                                       // 158
		hkArray<void*>                    allPartitionMemory;                         // 168
		hkArray<std::int32_t>             internalToRootVariableIdMap;                // 178
		hkArray<std::int32_t>             internalToCharacterCharacterPropertyIdMap;  // 188
		hkArray<std::int32_t>             internalToRootAttributeIdMap;               // 198
		std::uint16_t                     nextUniqueId;                               // 1A8
		bool                              isActive;                                   // 1AA
		bool                              isLinked;                                   // 1AB
		bool                              updateActiveNodes;                          // 1AC
		bool                              updateActiveNodesForEnable;                 // 1AD
		bool                              checkNodeValidity;                          // 1AE
		bool                              stateOrTransitionChanged;                   // 1AF
	};
	static_assert(sizeof(hkbBehaviorGraph) == 0x1B0);

	/**
	 * A node that runs another behavior graph, loaded by its file name.
	 */
	class __declspec(novtable) hkbBehaviorReferenceGenerator :
		public hkbGenerator  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbBehaviorReferenceGenerator };
		static constexpr auto VTABLE{ VTABLE::hkbBehaviorReferenceGenerator };

		~hkbBehaviorReferenceGenerator() override;  // 00

		// members
		hkStringPtr                behaviorName;  // 88
		hkRefPtr<hkbBehaviorGraph> behavior;      // 90
	};
	static_assert(sizeof(hkbBehaviorReferenceGenerator) == 0x98);

	/**
	 * A hkReferencedObject of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hkbBehaviorGraph::GlobalTransitionData :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbBehaviorGraph__GlobalTransitionData };
		static constexpr auto VTABLE{ VTABLE::hkbBehaviorGraph__GlobalTransitionData };

		// members
		std::uint8_t unk10[0x50];  // 10
	};
	static_assert(sizeof(hkbBehaviorGraph::GlobalTransitionData) == 0x60);

	/**
	 * A hkbBehaviorGraph::GlobalTransitionData of the engine's. It adds no fields to hkbBehaviorGraph::GlobalTransitionData.
	 */
	class __declspec(novtable) BShkbGlobalTransitionData :
		public hkbBehaviorGraph::GlobalTransitionData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BShkbGlobalTransitionData };
		static constexpr auto VTABLE{ VTABLE::BShkbGlobalTransitionData };
	};
	static_assert(sizeof(BShkbGlobalTransitionData) == 0x60);
}
