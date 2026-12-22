#pragma once

#include "RE/Havok/hkArray.h"
#include "RE/Havok/hkRefPtr.h"
#include "RE/Havok/hkReferencedObject.h"
#include "RE/Havok/hkStringPtr.h"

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

		~hkbBindable() override;  // 00

		// add
		virtual void Unk_04();                                                                                           // 04 - collectBindables
		virtual void Unk_05();                                                                                           // 05 - copyVariablesToMembers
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

		~hkbNode() override;  // 00

		// add
		virtual void                Activate(const hkbContext& a_context);                                       // 07
		virtual void                Update(const hkbContext& a_context, float a_timestep);                       // 08
		virtual void                HandleEvent(const hkbContext& a_context, const hkbEvent a_event);            // 09
		virtual void                Deactivate(const hkbContext& a_context);                                     // 0A
		virtual void                Unk_0B();                                                                    // 0B - getMaxNumChildren
		virtual void                GetChildren(std::int32_t a_flags, void* a_childrenInfo);                     // 0C - a_childrenInfo is an hkbNode::ChildrenInfo
		virtual bool                IsValid(const hkbCharacter* a_character, hkStringPtr& a_errorString) const;  // 0D
		virtual void                Unk_0E();                                                                    // 0E - precompute
		virtual hkbNode*            CloneNode(hkbBehaviorGraph& a_rootBehavior) const;                           // 0F
		virtual hkReferencedObject* CreateInternalState();                                                       // 10
		virtual void                GetInternalState(hkReferencedObject& a_internalState) const;                 // 11
		virtual void                Unk_12();                                                                    // 12 - getInternalStateUser
		virtual void                SetInternalState(const hkReferencedObject& a_internalState);                 // 13
		virtual void                Unk_14();                                                                    // 14 - setInternalStateUser
		virtual void                Unk_15();                                                                    // 15 - getActiveEvents
		virtual void                Unk_16();                                                                    // 16 - getActiveVariablesSpecial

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
}
