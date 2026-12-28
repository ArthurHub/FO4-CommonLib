#pragma once

#include "RE/Bethesda/BSFixedString.h"
#include "RE/Bethesda/BSLock.h"
#include "RE/Bethesda/BSTArray.h"
#include "RE/Bethesda/BSTSmartPointer.h"
#include "RE/Bethesda/BSTTuple.h"
#include "RE/Bethesda/IMovementInterface.h"
#include "RE/Bethesda/MemoryManager.h"

namespace RE
{
	class MovementMessagePlayIdle;

	class BSPathingAvoidNodeArray;
	class NiPoint3;
	class TESObjectCELL;
	class TESObjectREFR;
	class TESWorldSpace;

	class Actor;
	class MovementControllerNullDataTracker;
	struct MovementHandlerOutputDataLargeDelta;
	struct MovementHandlerOutputDataSmallDelta;
	class MovementMessage;
	struct MovementTweenerOutputData;

	// The part of an actor's movement controller that keeps its movement interfaces by name. The engine makes it
	// (MovementControllerAI(uint), 1.10.163 ID 921422) only as the base of MovementControllerNPC.
	class __declspec(novtable) MovementControllerAI :
		public IMovementControllerRegisterInterface,  // 000
		public BSIntrusiveRefCounted                  // 008
	{
	public:
		static constexpr auto RTTI{ RTTI::MovementControllerAI };
		static constexpr auto VTABLE{ VTABLE::MovementControllerAI };

		~MovementControllerAI() override;  // 00

		// override (IMovementControllerRegisterInterface)
		bool                      RegisterInterface(const BSFixedString& a_name, IMovementInterface& a_interface) override;  // 01
		const IMovementInterface* GetInterface(const BSFixedString& a_name) const override;                                  // 03
		IMovementInterface*       GetInterface(const BSFixedString& a_name) override;                                        // 02
		void                      UnregisterInterface(const BSFixedString& a_name) override;                                 // 04

		// add
		virtual IMovementState* QCurrentState();                                                                                                              // 05
		virtual void            Init();                                                                                                                       // 06
		virtual void            UpdateSmallDelta(float a_deltaSeconds, MovementHandlerOutputDataSmallDelta& a_output, MovementTweenerOutputData& a_tweener);  // 07
		virtual void            UpdateLargeDelta(float a_deltaSeconds, MovementHandlerOutputDataLargeDelta& a_output);                                        // 08
		virtual void            Unk_09();                                                                                                                     // 09
		virtual void            PostUpdateSmallDelta();                                                                                                       // 0A

		F4_HEAP_REDEFINE_NEW(MovementControllerAI);

		// members
		std::uint32_t                                                   pad0C;          // 00C
		std::byte                                                       unk010[0x20];   // 010 - a small array, 16 bytes of its own storage
		std::byte                                                       unk030[0x18];   // 030 - a small array, 8 bytes of its own storage
		BSTSmallArray<BSTTuple<BSFixedString, IMovementInterface*>, 11> interfaces;     // 048 - what RegisterInterface adds
		BSReadWriteLock                                                 interfaceLock;  // 108 - RegisterInterface writes under it
		std::uint32_t                                                   actorFormID;    // 110 - the form ID the constructor gets (the actor's)
		MovementControllerNullDataTracker*                              nullTracker;    // 118 - the tracker's singleton, from the constructor
	};
	static_assert(sizeof(MovementControllerAI) == 0x120);
	static_assert(offsetof(MovementControllerAI, unk010) == 0x10);
	static_assert(offsetof(MovementControllerAI, interfaces) == 0x48);
	static_assert(offsetof(MovementControllerAI, interfaceLock) == 0x108);

	// The movement controller of an NPC (Actor::movementController, made by Actor::CreateMovementController). The same
	// layout on all four runtimes: constructor 1.10.163 ID 958639 (VR 0xFA4B70), allocation 0x1A8.
	class __declspec(novtable) MovementControllerNPC :
		public MovementControllerAI,           // 000
		public IMovementMessageInterface,      // 120
		public IMovementMotionDrivenControl,   // 128
		public IMovementSelectIdle,            // 130
		public IMovementDirectControl,         // 138
		public IMovementPlannerDirectControl,  // 140
		public IMovementQueryAnimDeltas        // 148
	{
	public:
		static constexpr auto RTTI{ RTTI::MovementControllerNPC };
		static constexpr auto VTABLE{ VTABLE::MovementControllerNPC };

		~MovementControllerNPC() override;  // 00

		// override (MovementControllerAI)
		void Init() override;                  // 06
		void Unk_09() override;                // 09
		void PostUpdateSmallDelta() override;  // 0A

		// Hands the messages queued in `messages` (MovementMessage: new paths, path events, warps) to the agents. The
		// controller's update calls it each frame.
		void ProcessMessages()
		{
			using func_t = decltype(&MovementControllerNPC::ProcessMessages);
			static REL::Relocation<func_t> func{ REL::RelocationID(79815, 2234395) };  // VR: tested
			return func(this);
		}

		// What IMovementMotionDrivenControl's switch to animation-driven movement runs.
		void DoSetAnimationDriven()
		{
			using func_t = decltype(&MovementControllerNPC::DoSetAnimationDriven);
			static REL::Relocation<func_t> func{ REL::RelocationID(1323993, 2234414) };  // VR: tested
			return func(this);
		}

		// What IMovementPlannerDirectControl::SetPlannerDirectControl runs.
		void DoSetPlannerDirectControl()
		{
			using func_t = decltype(&MovementControllerNPC::DoSetPlannerDirectControl);
			static REL::Relocation<func_t> func{ REL::RelocationID(232795, 2234422) };  // VR: tested
			return func(this);
		}

		F4_HEAP_REDEFINE_NEW(MovementControllerNPC);

		/**
		 * Has the player's controls move the actor and sets controlsDriven.
		 */
		void SetControlsDriven()
		{
			using func_t = decltype(&MovementControllerNPC::SetControlsDriven);
			static REL::Relocation<func_t> func{ REL::RelocationID(842620, 2234387) };  // VR: tested
			return func(this);
		}

		[[nodiscard]] bool GetControlsDriven()
		{
			using func_t = decltype(&MovementControllerNPC::GetControlsDriven);
			static REL::Relocation<func_t> func{ REL::RelocationID(1360499, 2234389) };  // VR: tested
			return func(this);
		}

		// members
		BSSpinLock                                 messagesLock;          // 150 - ProcessMessages holds it while it takes the queue
		BSTArray<BSTSmartPointer<MovementMessage>> messages;              // 158 - the queue ProcessMessages empties
		std::byte                                  warpToMessages[0x18];  // 170 - a BSTArray of 0x40-byte entries that ProcessMessages empties too
		MovementMessagePlayIdle*                   idleMessage;           // 188
		Actor*                                     actor;                 // 190 - the constructor's argument
		std::uint32_t                              movementType;          // 198 - 2 from the constructor
		std::int32_t                               queuedChange;          // 19C - PostUpdateSmallDelta switches on it
		bool                                       flying;                // 1A0
		bool                                       controlsDriven;        // 1A1 - the player's controls move the actor (GetControlsDriven)
		bool                                       directControl;         // 1A2
		bool                                       plannerDirectControl;  // 1A3
		bool                                       setLoaded;             // 1A4
		bool                                       fullSetLoaded;         // 1A5
		bool                                       staticPath;            // 1A6
		bool                                       inSmallDeltaUpdate;    // 1A7 - Unk_09 sets it, PostUpdateSmallDelta clears it
	};
	static_assert(offsetof(MovementControllerNPC, messagesLock) == 0x150);
	static_assert(offsetof(MovementControllerNPC, messages) == 0x158);
	static_assert(offsetof(MovementControllerNPC, actor) == 0x190);
	static_assert(offsetof(MovementControllerNPC, controlsDriven) == 0x1A1);
	static_assert(sizeof(MovementControllerNPC) == 0x1A8);

	// What moves an actor along its paths (Actor::GetCurrentActorMover). Constructor 1.10.163 ID 70125 (this, actor);
	// Actor::CreateActorMover allocates 0x10 on all four runtimes.
	class __declspec(novtable) ActorMover
	{
	public:
		static constexpr auto RTTI{ RTTI::ActorMover };
		static constexpr auto VTABLE{ VTABLE::ActorMover };

		virtual ~ActorMover();  // 00

		F4_HEAP_REDEFINE_NEW(ActorMover);

		/**
		 * Paths to within a_radius of a reference. Returns whether the movement controller took the request.
		 */
		bool SetGoal(TESObjectREFR* a_goal, float a_radius, BSPathingAvoidNodeArray* a_avoidNodes)
		{
			using func_t = bool (*)(ActorMover*, TESObjectREFR*, float, BSPathingAvoidNodeArray*);
			static REL::Relocation<func_t> func{ REL::RelocationID(1438155, 2234291) };  // VR: verified
			return func(this, a_goal, a_radius, a_avoidNodes);
		}

		/**
		 * Paths to within a_radius of a place. Returns whether the movement controller took the request.
		 */
		bool SetGoal(const NiPoint3& a_goal, TESObjectCELL* a_cell, TESWorldSpace* a_worldSpace, float a_radius, BSPathingAvoidNodeArray* a_avoidNodes)
		{
			using func_t = bool (*)(ActorMover*, const NiPoint3&, TESObjectCELL*, TESWorldSpace*, float, BSPathingAvoidNodeArray*);
			static REL::Relocation<func_t> func{ REL::RelocationID(1026812, 2234290) };  // VR: tested
			return func(this, a_goal, a_cell, a_worldSpace, a_radius, a_avoidNodes);
		}

		/**
		 * Drops the actor's path.
		 */
		void ClearPath()
		{
			using func_t = decltype(&ActorMover::ClearPath);
			static REL::Relocation<func_t> func{ REL::RelocationID(903222, 2234297) };  // VR: checked
			return func(this);
		}

		[[nodiscard]] bool IsPathing()
		{
			using func_t = decltype(&ActorMover::IsPathing);
			static REL::Relocation<func_t> func{ REL::RelocationID(203246, 2234312) };  // VR: verified
			return func(this);
		}

		[[nodiscard]] bool IsPathValid()
		{
			using func_t = decltype(&ActorMover::IsPathValid);
			static REL::Relocation<func_t> func{ REL::RelocationID(800997, 2234314) };  // VR: checked
			return func(this);
		}

		// members
		Actor* actor;  // 08
	};
	static_assert(sizeof(ActorMover) == 0x10);
}
