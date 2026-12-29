#pragma once

#include "RE/Bethesda/BSAnimGraphVisit.h"
#include "RE/Bethesda/BSAnimationGraph.h"
#include "RE/Bethesda/BSFixedString.h"
#include "RE/Bethesda/BSFlattenedBoneTree.h"
#include "RE/Bethesda/BSLock.h"
#include "RE/Bethesda/BSTArray.h"
#include "RE/Bethesda/BSTEvent.h"
#include "RE/Bethesda/BSTObjectArena.h"
#include "RE/Bethesda/BSTSmartPointer.h"
#include "RE/Bethesda/BSTTuple.h"
#include "RE/Havok/hkbCharacter.h"
#include "RE/NetImmerse/NiSmartPointer.h"

namespace RE
{
	class BShkbAnimationGraphSwapData;
	class hkbStateMachine;
	struct SubgraphHandle;

	class NiPoint3;
	class NiQuaternion;

	class hkbBehaviorGraph;
	class hkbGeneratorOutput;

	class BSAnimationGraphChannel;
	class hkbContext;
	class hkbNode;

	class hkbAnimationBindingWithTriggers;

	class bhkWorld;
	class hkaAnimationBinding;
	class hkaSkeleton;
	class hkAabb;
	class hknpBSWorld;
	class hkRootLevelContainer;
	class NiAVObject;
	class TESObjectREFR;

	struct BSActiveGraphIfInactiveEvent;
	struct BSAnimationUpdateData;
	struct BSMovementDataChangedEvent;
	struct BSSubGraphActivationUpdate;
	struct BSTransformDeltaEvent;

	/**
	 * The ragdoll side of an animation graph. Every function is pure here; BShkbAnimationGraph implements them, and the
	 * RagdollSystemUtils functors call them through BSAnimationGraphManager::ForEachAnimationGraph. The names the 1.11.221
	 * PDB doesn't give are the functors' that call them.
	 */
	class __declspec(novtable) BSIRagdollDriver
	{
	public:
		static constexpr auto RTTI{ RTTI::BSIRagdollDriver };
		static constexpr auto VTABLE{ VTABLE::BSIRagdollDriver };

		virtual ~BSIRagdollDriver();  // 00

		// add
		virtual bool HasRagdollImpl() = 0;                                                          // 01 - the graph's character has a ragdoll interface
		virtual bool Unk_02() = 0;                                                                  // 02
		virtual bool AddRagdollToPhysicsWorldImpl() = 0;                                            // 03
		virtual bool RemoveRagdollFromPhysicsWorldImpl() = 0;                                       // 04
		virtual void SetPhysicsWorldImpl(bhkWorld* a_world) = 0;                                    // 05
		virtual void ResetDriversImpl() = 0;                                                        // 06 - hkbRagdollDriver::reset
		virtual void InitRagdollImpl() = 0;                                                         // 07
		virtual void UpdateRagdollConstraintsImpl() = 0;                                            // 08 - nothing in BShkbAnimationGraph
		virtual void ChangeMotionOnAttachmentsImpl() = 0;                                           // 09 - PDB: BShkbAnimationGraph::ChangeMotionOnAttachmentsImpl(hknpMotionPropertiesId::Preset)
		virtual void RemoveAttachmentsFromWorldImpl() = 0;                                          // 0A - nothing in BShkbAnimationGraph
		virtual void RestoreOriginalMassInRagdollImpl() = 0;                                        // 0B
		virtual void Unk_0C() = 0;                                                                  // 0C
		virtual void EaseInConstraintsImpl(float a_time) = 0;                                       // 0D
		virtual void Unk_0E() = 0;                                                                  // 0E
		virtual void Unk_0F() = 0;                                                                  // 0F
		virtual bool GetRagdollPoseAABBImpl(hkAabb& a_aabb) = 0;                                    // 10
		virtual void GetRagdollPhysicsWorldImpl(hknpBSWorld*& a_world, bhkWorld*& a_bhkWorld) = 0;  // 11
		virtual void RagdollInstanceCreatedImpl(hknpBSWorld* a_world) = 0;                          // 12
		virtual bool IsPhysicsDrivenImpl() = 0;                                                     // 13
		virtual void ReleaseRagdollImpl() = 0;                                                      // 14
		virtual void SetRagdollInWorldCacheValueImpl(bool a_inWorld) = 0;                           // 15
	};
	static_assert(sizeof(BSIRagdollDriver) == 0x8);

	/**
	 * The engine's animation graph: one Havok Behavior character (character, inline), the 3D it animates (target), its
	 * bones in that 3D, and the ragdoll it drives. The same layout on every runtime. A BSAnimationGraphManager holds its
	 * graphs in graph[]; Havok's objects are reached through character.
	 */
	class __declspec(novtable) BShkbAnimationGraph :
		public BSIRagdollDriver,                              // 000
		public BSIntrusiveRefCounted,                         // 008
		public BSTEventSource<BSActiveGraphIfInactiveEvent>,  // 010
		public BSTEventSource<BSAnimationGraphEvent>,         // 068
		public BSTEventSource<BSMovementDataChangedEvent>,    // 0C0
		public BSTEventSource<BSSubGraphActivationUpdate>,    // 118
		public BSTEventSource<BSTransformDeltaEvent>          // 170
	{
	public:
		static constexpr auto RTTI{ RTTI::BShkbAnimationGraph };
		static constexpr auto VTABLE{ VTABLE::BShkbAnimationGraph };

		struct DeferredMove;

		~BShkbAnimationGraph() override;  // 00

		// override (BSIRagdollDriver)
		bool HasRagdollImpl() override;                                                          // 01
		bool Unk_02() override;                                                                  // 02
		bool AddRagdollToPhysicsWorldImpl() override;                                            // 03
		bool RemoveRagdollFromPhysicsWorldImpl() override;                                       // 04
		void SetPhysicsWorldImpl(bhkWorld* a_world) override;                                    // 05
		void ResetDriversImpl() override;                                                        // 06
		void InitRagdollImpl() override;                                                         // 07
		void UpdateRagdollConstraintsImpl() override;                                            // 08
		void ChangeMotionOnAttachmentsImpl() override;                                           // 09 - PDB: BShkbAnimationGraph::ChangeMotionOnAttachmentsImpl(hknpMotionPropertiesId::Preset)
		void RemoveAttachmentsFromWorldImpl() override;                                          // 0A
		void RestoreOriginalMassInRagdollImpl() override;                                        // 0B
		void Unk_0C() override;                                                                  // 0C
		void EaseInConstraintsImpl(float a_time) override;                                       // 0D
		void Unk_0E() override;                                                                  // 0E
		void Unk_0F() override;                                                                  // 0F
		bool GetRagdollPoseAABBImpl(hkAabb& a_aabb) override;                                    // 10
		void GetRagdollPhysicsWorldImpl(hknpBSWorld*& a_world, bhkWorld*& a_bhkWorld) override;  // 11
		void RagdollInstanceCreatedImpl(hknpBSWorld* a_world) override;                          // 12
		bool IsPhysicsDrivenImpl() override;                                                     // 13
		void ReleaseRagdollImpl() override;                                                      // 14
		void SetRagdollInWorldCacheValueImpl(bool a_inWorld) override;                           // 15

		/**
		 * The physics step listener's part before the step: drives the ragdoll toward the graph's pose
		 * (hkbRagdollDriver::driveToPose) when the graph has a physics world.
		 */
		void BeforeWholePhysicsUpdate(void* a_buffer)
		{
			using func_t = decltype(&BShkbAnimationGraph::BeforeWholePhysicsUpdate);
			static REL::Relocation<func_t> func{ REL::RelocationID(1348502, 2256836) };  // VR: checked
			return func(this, a_buffer);
		}

		/**
		 * The physics step listener's part after the step: maps the ragdoll's pose back onto the graph's
		 * (hkbRagdollDriver::postPhysics).
		 */
		void AfterWholePhysicsUpdate(void* a_buffer, DeferredMove* a_move)
		{
			using func_t = decltype(&BShkbAnimationGraph::AfterWholePhysicsUpdate);
			static REL::Relocation<func_t> func{ REL::RelocationID(1414229, 2256837) };  // VR: checked
			return func(this, a_buffer, a_move);
		}

		/**
		 * Writes the graph's pose to its bones when no ragdoll drives it; runs the foot IK only when the INI setting
		 * bFootIK:Animation is set.
		 */
		void InterpPose(std::uint16_t a_bones, DeferredMove* a_move)
		{
			using func_t = decltype(&BShkbAnimationGraph::InterpPose);
			static REL::Relocation<func_t> func{ REL::RelocationID(1273937, 2256850) };  // VR: checked
			return func(this, a_bones, a_move);
		}

		/**
		 * Takes the events that Havok queued in a_context's event queue during an update; a_events may be null.
		 */
		void UseContextEventQueue(hkbContext& a_context, BSScrapArray<BSTTuple<BSFixedString, BSFixedString>>* a_events)
		{
			using func_t = decltype(&BShkbAnimationGraph::UseContextEventQueue);
			static REL::Relocation<func_t> func{ REL::RelocationID(777324, 2256852) };  // VR: checked
			return func(this, a_context, a_events);
		}

		/**
		 * Updates the graph by the update data's time step (its first float).
		 */
		void UpdateImpl(BSAnimationUpdateData& a_data)
		{
			using func_t = decltype(&BShkbAnimationGraph::UpdateImpl);
			static REL::Relocation<func_t> func{ REL::RelocationID(800317, 2256858) };  // VR: checked
			return func(this, a_data);
		}

		/**
		 * Sets a float variable of the graph. False when it has none of that name.
		 */
		[[nodiscard]] bool SetVariableImpl(const BSFixedString& a_name, float a_value)
		{
			using func_t = bool (*)(BShkbAnimationGraph*, const BSFixedString&, float);
			static REL::Relocation<func_t> func{ REL::RelocationID(1002088, 2256876) };  // VR: tested
			return func(this, a_name, a_value);
		}

		/**
		 * Sets a whole number.
		 */
		[[nodiscard]] bool SetVariableImpl(const BSFixedString& a_name, std::int32_t a_value)
		{
			using func_t = bool (*)(BShkbAnimationGraph*, const BSFixedString&, std::int32_t);
			static REL::Relocation<func_t> func{ REL::RelocationID(1440898, 2256877) };  // VR: tested
			return func(this, a_name, a_value);
		}

		/**
		 * Sets a bool.
		 */
		[[nodiscard]] bool SetVariableImpl(const BSFixedString& a_name, bool a_value)
		{
			using func_t = bool (*)(BShkbAnimationGraph*, const BSFixedString&, bool);
			static REL::Relocation<func_t> func{ REL::RelocationID(563624, 2256875) };  // VR: verified
			return func(this, a_name, a_value);
		}

		/**
		 * Starts the behavior graph. BSIAnimationGraph's Activate calls it under the graph's lock.
		 */
		[[nodiscard]] bool ActivateImpl()
		{
			using func_t = decltype(&BShkbAnimationGraph::ActivateImpl);
			static REL::Relocation<func_t> func{ REL::RelocationID(109203, 2256856) };  // VR: tested
			return func(this);
		}

		/**
		 * Stops the behavior graph. a_events, which may be null, gets the events it sent.
		 */
		[[nodiscard]] bool DeactivateImpl(BSScrapArray<BSTTuple<BSFixedString, BSFixedString>>* a_events)
		{
			using func_t = decltype(&BShkbAnimationGraph::DeactivateImpl);
			static REL::Relocation<func_t> func{ REL::RelocationID(1281964, 2256872) };  // VR: tested
			return func(this, a_events);
		}

		/**
		 * Computes the graph's pose of this frame. a_events, which may be null, gets the events it sent.
		 */
		void GenerateImpl(BSScrapArray<BSTTuple<BSFixedString, BSFixedString>>* a_events)
		{
			using func_t = decltype(&BShkbAnimationGraph::GenerateImpl);
			static REL::Relocation<func_t> func{ REL::RelocationID(997127, 2256860) };  // VR: checked
			return func(this, a_events);
		}

		/**
		 * Copies the values of the graph variables the game polls (speed, direction, turning) into the graph.
		 */
		void ReceiveChannelsImpl(BSTArray<BSTSmartPointer<BSAnimationGraphChannel>>& a_channels)
		{
			using func_t = decltype(&BShkbAnimationGraph::ReceiveChannelsImpl);
			static REL::Relocation<func_t> func{ REL::RelocationID(12398, 2256861) };  // VR: checked
			return func(this, a_channels);
		}

		/**
		 * Sends an event to the graph. True when it started a transition: false for one the graph doesn't know or has nothing to do for,
		 * and while the graph isn't active or waits to link its global transitions again.
		 */
		[[nodiscard]] bool ReceiveRequestImpl(const BSFixedString& a_event, BSScrapArray<BSTTuple<BSFixedString, BSFixedString>>* a_events)
		{
			using func_t = decltype(&BShkbAnimationGraph::ReceiveRequestImpl);
			static REL::Relocation<func_t> func{ REL::RelocationID(876457, 2256862) };  // VR: checked
			return func(this, a_event, a_events);
		}

		/**
		 * Copies the local rotation and place of the nodes the graph moves into its character's pose. The scale isn't copied.
		 */
		void SyncFromTargetImpl()
		{
			using func_t = decltype(&BShkbAnimationGraph::SyncFromTargetImpl);
			static REL::Relocation<func_t> func{ REL::RelocationID(1537207, 2256868) };  // VR: tested
			return func(this);
		}

		/**
		 * Calls a visitor for every node of the graph.
		 */
		void VisitGraph(BSAnimGraphVisit::BShkbVisitor& a_visitor)
		{
			using func_t = decltype(&BShkbAnimationGraph::VisitGraph);
			static REL::Relocation<func_t> func{ REL::RelocationID(194777, 2256830) };  // VR: checked
			return func(this, a_visitor);
		}

		/**
		 * Sets a vector.
		 */
		[[nodiscard]] bool SetVariableImpl(const BSFixedString& a_name, const NiPoint3& a_value)
		{
			using func_t = bool (*)(BShkbAnimationGraph*, const BSFixedString&, const NiPoint3&);
			static REL::Relocation<func_t> func{ REL::RelocationID(297320, 2256878) };  // VR: checked
			return func(this, a_name, a_value);
		}

		/**
		 * Sets a rotation.
		 */
		[[nodiscard]] bool SetVariableImpl(const BSFixedString& a_name, const NiQuaternion& a_value)
		{
			using func_t = bool (*)(BShkbAnimationGraph*, const BSFixedString&, const NiQuaternion&);
			static REL::Relocation<func_t> func{ REL::VariantID(909048, 2256879, 0x16AE440) };  // VR: checked
			return func(this, a_name, a_value);
		}

		/**
		 * Reads a bool. False when the graph has none of that name.
		 */
		[[nodiscard]] bool GetVariableImpl(const BSFixedString& a_name, bool& a_value) const
		{
			using func_t = bool (*)(const BShkbAnimationGraph*, const BSFixedString&, bool&);
			static REL::Relocation<func_t> func{ REL::VariantID(815875, 2256880, 0x16AE4B0) };  // VR: verified
			return func(this, a_name, a_value);
		}

		/**
		 * Reads a float.
		 */
		[[nodiscard]] bool GetVariableImpl(const BSFixedString& a_name, float& a_value) const
		{
			using func_t = bool (*)(const BShkbAnimationGraph*, const BSFixedString&, float&);
			static REL::Relocation<func_t> func{ REL::VariantID(1254547, 2256881, 0x16AE4C0) };  // VR: tested
			return func(this, a_name, a_value);
		}

		/**
		 * Reads a whole number.
		 */
		[[nodiscard]] bool GetVariableImpl(const BSFixedString& a_name, std::int32_t& a_value) const
		{
			using func_t = bool (*)(const BShkbAnimationGraph*, const BSFixedString&, std::int32_t&);
			static REL::Relocation<func_t> func{ REL::VariantID(110974, 2256882, 0x16AE4D0) };  // VR: tested
			return func(this, a_name, a_value);
		}

		// members
		hkbCharacter                 character;                      // 1C8
		BSTArray<BSFlattenedBoneRef> boneNodes;                      // 2A0 - the character's animation skeleton's bones in target (BShkbUtils::CreateBoneMapping)
		BSTArray<void*>              nonTransformControllers;        // 2B8 - BShkNonTransformControllers: what the graph animates besides bones
		BSTArray<void*>              boneLODs;                       // 2D0 - a bone count for each distance; the elements aren't pointers
		BSTSmallArray<void*, 1>      loadedEventPayloads;            // 2E8 - counted hkbEventPayloads
		BSTSmallArray<void*, 3>      stateQueue;                     // 300 - the states PopiState takes from; the elements aren't pointers
		BSTSmallArray<void*, 3>      speedContourQueue;              // 328 - what PushSpeedContour was given; the elements aren't pointers
		float                        interpolationTimeOffsets[2];    // 350 - how far output and lastOutput are away; -FLT_MAX at first, counted down by UpdateImpl's step
		BSSpinLock                   swapDataLock;                   // 358
		BSFixedString                projectName;                    // 360
		void*                        projectHandle;                  // 368 - a handle into BShkbHkxDB
		void*                        projectDBData;                  // 370 - a BShkbHkxDB::ProjectDBData
		hkbBehaviorGraph*            behaviorGraph;                  // 378 - counted
		TESObjectREFR*               holder;                         // 380 - the reference whose graph it is; null for a SimpleAnimationGraphManagerHolder's
		NiAVObject*                  target;                         // 388 - the 3D it animates (SetTargetImpl / GetTargetImpl)
		hkbGeneratorOutput*          output;                         // 390
		hkbGeneratorOutput*          lastOutput;                     // 398
		BShkbAnimationGraphSwapData* swapData;                       // 3A0 - under swapDataLock
		float                        timestep;                       // 3A8
		float                        currentOutputWeight;            // 3AC
		float                        previousOutputWeight;           // 3B0
		bhkWorld*                    physicsWorld;                   // 3B8 - SetPhysicsWorldImpl's
		std::uint16_t                numBones;                       // 3C0 - that the last pose has, fewer than the skeleton for a far actor
		bool                         dirtyNonTransformTargets;       // 3C2
		bool                         inLoad;                         // 3C3
		bool                         inActivate;                     // 3C4
		bool                         update;                         // 3C5
		bool                         generate;                       // 3C6
		bool                         useBoneLOD;                     // 3C7 - the constructor's third argument
		bool                         controlsGamebryoAnimation;      // 3C8
		bool                         footIKEnabled;                  // 3C9
		bool                         queuedRelinkGlobalTransitions;  // 3CA
	};
	static_assert(offsetof(BShkbAnimationGraph, character) == 0x1C8);
	static_assert(sizeof(BShkbAnimationGraph) == 0x3D0);

	namespace BShkbUtils
	{
		/**
		 * Finds the bones of a_skeleton by name in a_root (as BShkbAnimationGraph::boneNodes): a_bones gets one entry per
		 * bone, in the skeleton's order, with a null node for a bone a_root doesn't have. a_projectName isn't read.
		 */
		inline void CreateBoneMapping(const BSFixedString& a_projectName, const hkaSkeleton& a_skeleton, NiAVObject& a_root, BSTArray<BSFlattenedBoneRef>& a_bones)
		{
			using func_t = decltype(&CreateBoneMapping);
			static REL::Relocation<func_t> func{ REL::RelocationID(167752, 2258068) };  // VR: tested
			return func(a_projectName, a_skeleton, a_root, a_bones);
		}

		/**
		 * The first animation binding of the hkaAnimationContainer in a loaded .hkx's container (BShkbHkxDB::hkxDBData::
		 * rootLevelContainer), in a_binding (null when there is none). Returns the container's number of bindings, 0
		 * without an animation container. a_name isn't read.
		 */
		inline std::int32_t RetrieveBindingFromContainer(hkRootLevelContainer& a_container, hkaAnimationBinding*& a_binding, const char* a_name)
		{
			using func_t = decltype(&RetrieveBindingFromContainer);
			static REL::Relocation<func_t> func{ REL::RelocationID(517701, 2258079) };  // VR: checked
			return func(a_container, a_binding, a_name);
		}

		/**
		* Turns the animation's annotation tracks into the binding's triggers ("Event.payload" split at the dot).
		*/
		inline void ConvertAnimationAnnotations(const BSTHashMap<BSFixedString, std::int32_t>& a_eventIDs, hkbAnimationBindingWithTriggers& a_binding, const char* a_clip, const char* a_graph)
		{
			using func_t = decltype(&ConvertAnimationAnnotations);
			static REL::Relocation<func_t> func{ REL::RelocationID(1225653, 2258077) };  // VR: checked
			return func(a_eventIDs, a_binding, a_clip, a_graph);
		}

		/**
		 * Walks the nodes of a behavior graph, each once, breadth first.
		 */
		class GraphTraverser
		{
		public:
			/**
			 * The next node, null after the last. Its children wait in the queue then.
			 */
			[[nodiscard]] hkbNode* Next()
			{
				using func_t = decltype(&GraphTraverser::Next);
				static REL::Relocation<func_t> func{ REL::RelocationID(849404, 2258082) };  // VR: tested
				return func(this);
			}

			// members
			BSTObjectArena<hkbNode*, BSTObjectArenaScrapAlloc, 32> visitQueue;       // 00
			std::uint8_t                                           seenNodes[0x20];  // 40 - a set in the thread's scrap heap
			std::uint32_t                                          flags;            // 60
		};
	}

	/**
	 * Adds every state machine of a_templates to a_map, Havok's own map, by its 16-bit ID: the behavior graph loader's
	 * step. The engine's own is in an anonymous namespace.
	 */
	inline void AddStateMachineTemplateToMap(BSTHashMap<std::uint16_t, hkbStateMachine*>& a_templates, hkPointerMap<std::uint16_t, hkbStateMachine*>& a_map)
	{
		using func_t = decltype(&AddStateMachineTemplateToMap);
		static REL::Relocation<func_t> func{ REL::RelocationID(1160523, 2257984) };  // VR: checked
		return func(a_templates, a_map);
	}

	/**
	 * Loads the idle animation named a_name into a_handle, the address of a BSResource::RHandleType of BShkbHkxDB's
	 * entries (a type FO4-CommonLib doesn't declare). False when it got none; the callers test it.
	 * The engine's own is in an anonymous namespace.
	 */
	inline bool LoadIdle(const BSFixedString& a_name, void* a_handle)
	{
		using func_t = decltype(&LoadIdle);
		static REL::Relocation<func_t> func{ REL::RelocationID(1500522, 2257464) };  // VR: checked
		return func(a_name, a_handle);
	}

	/**
	 * Ways from a behavior's own objects to the game's.
	 */
	namespace BShkbAnimationGraphHelpers
	{
		/**
		 * The graph a behavior's context belongs to. 1.10.984 and later have it inlined.
		 */
		[[nodiscard]] inline BShkbAnimationGraph* GetGraphFromContext(const hkbContext& a_context)
		{
			using func_t = decltype(&GetGraphFromContext);
			static REL::Relocation<func_t> func{ REL::RelocationID(675502, 0) };  // VR: tested
			return func(a_context);
		}
	}

	/**
	 * The sub-graphs a BShkbAnimationGraph has swapped in or waits for: its swapData, changed under the graph's swapDataLock.
	 */
	class BShkbAnimationGraphSwapData
	{
	public:
		/**
		 * One sub-graph.
		 */
		struct Entry
		{
		public:
			// members
			std::uint64_t handle;       // 00 - a SubgraphHandle
			void*         sharedData;   // 08 - null until it is loaded
			std::uint8_t  unk10[0x30];  // 10 - an array of 0x20-byte elements, one of them in place: the names' numbers for each behavior
			std::uint8_t  useCount;     // 40
			bool          remove;       // 41 - nobody uses it any more
		};
		static_assert(sizeof(Entry) == 0x48);

		// members
		BSTArray<Entry>   entries;       // 00
		hkbStateMachine*  stateMachine;  // 18 - counted; the entry i plays in its state i + 1
		hkbBehaviorGraph* behavior;      // 20 - counted; the context's
		BSSpinLock*       lock;          // 28 - the graph's swapDataLock
	};
	static_assert(sizeof(BShkbAnimationGraphSwapData) == 0x30);
}
