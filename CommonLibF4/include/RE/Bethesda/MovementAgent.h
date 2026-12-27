#pragma once

#include "RE/Bethesda/BSTSmartPointer.h"
#include "RE/Bethesda/IMovementInterface.h"
#include "RE/Bethesda/IPipelineStageInterface.h"

namespace RE
{
	/**
	 * A BSIntrusiveRefCounted of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) MovementAgent :
		public BSIntrusiveRefCounted  // 08
	{
	public:
		static constexpr auto RTTI{ RTTI::MovementAgent };
		static constexpr auto VTABLE{ VTABLE::MovementAgent };

		// add
		virtual ~MovementAgent();                 // 00
		virtual void GetAgentType();              // 01 - PDB: MovementHandlerAgentAnimationDriven::GetAgentType(void)
		virtual void Unk_02();                    // 02
		virtual void Unk_03();                    // 03
		virtual void RegisterWithController();    // 04 - PDB: MovementHandlerAgentPlayerControls::RegisterWithController(IMovementControllerRegisterInterface&)
		virtual void Unk_05();                    // 05
		virtual void Activate();                  // 06 - PDB: MovementHandlerAgentAnimationDriven::Activate(void)
		virtual void Init();                      // 07 - PDB: MovementHandlerAgentPlayerControls::Init(BSPathingStreamRead&)
		virtual void Unk_08();                    // 08
		virtual void Deactivate();                // 09 - PDB: MovementHandlerAgentAnimationDriven::Deactivate(void)
		virtual void UnregisterWithController();  // 0A - PDB: MovementHandlerAgentPlayerControls::UnregisterWithController(void)
		virtual void SaveGame();                  // 0B - PDB: MovementHandlerAgentAnimationDriven::SaveGame(BSPathingStreamWrite&)
		virtual void LoadGame();                  // 0C - PDB: MovementHandlerAgentAnimationDriven::LoadGame(BSPathingStreamRead&)
		virtual void FinishLoadGame();            // 0D

		// members
		std::uint8_t unk0C[0xC];  // 0C
	};
	static_assert(sizeof(MovementAgent) == 0x18);

	/**
	 * A MovementAgent of the engine's. It adds no fields to MovementAgent.
	 */
	class __declspec(novtable) MovementHandlerAgent :
		public MovementAgent,         // 00
		public IMovementHandlerAgent  // 18
	{
	public:
		static constexpr auto RTTI{ RTTI::MovementHandlerAgent };
		static constexpr auto VTABLE{ VTABLE::MovementHandlerAgent };
	};
	static_assert(sizeof(MovementHandlerAgent) == 0x20);

	/**
	 * A MovementHandlerAgent of the engine's. It adds no fields to MovementHandlerAgent.
	 */
	class __declspec(novtable) MovementHandlerAgentAngleGain :
		public MovementHandlerAgent  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::MovementHandlerAgentAngleGain };
		static constexpr auto VTABLE{ VTABLE::MovementHandlerAgentAngleGain };
	};
	static_assert(sizeof(MovementHandlerAgentAngleGain) == 0x20);

	/**
	 * A MovementHandlerAgent of the engine's. It adds no fields to MovementHandlerAgent.
	 */
	class __declspec(novtable) MovementHandlerAgentAnglePassThrough :
		public MovementHandlerAgent  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::MovementHandlerAgentAnglePassThrough };
		static constexpr auto VTABLE{ VTABLE::MovementHandlerAgentAnglePassThrough };
	};
	static_assert(sizeof(MovementHandlerAgentAnglePassThrough) == 0x20);

	/**
	 * A MovementHandlerAgent of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) MovementHandlerAgentAnimationDriven :
		public MovementHandlerAgent  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::MovementHandlerAgentAnimationDriven };
		static constexpr auto VTABLE{ VTABLE::MovementHandlerAgentAnimationDriven };

		// members
		std::uint8_t unk20[0x48];  // 20
	};
	static_assert(sizeof(MovementHandlerAgentAnimationDriven) == 0x68);

	/**
	 * A MovementHandlerAgent of the engine's. It adds no fields to MovementHandlerAgent.
	 */
	class __declspec(novtable) MovementHandlerAgentDirectionPassThrough :
		public MovementHandlerAgent  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::MovementHandlerAgentDirectionPassThrough };
		static constexpr auto VTABLE{ VTABLE::MovementHandlerAgentDirectionPassThrough };
	};
	static_assert(sizeof(MovementHandlerAgentDirectionPassThrough) == 0x20);

	/**
	 * A MovementHandlerAgent of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) MovementHandlerAgentGraphDrivenAnimationDriven :
		public MovementHandlerAgent  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::MovementHandlerAgentGraphDrivenAnimationDriven };
		static constexpr auto VTABLE{ VTABLE::MovementHandlerAgentGraphDrivenAnimationDriven };

		// members
		std::uint8_t unk20[0x18];  // 20
	};
	static_assert(sizeof(MovementHandlerAgentGraphDrivenAnimationDriven) == 0x38);

	/**
	 * A MovementHandlerAgent of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) MovementHandlerAgentPlayerControls :
		public MovementHandlerAgent,         // 00
		public IMovementSetPlayerControls,   // 20
		public IMovementQueryDesiredDeltas,  // 28
		public IMovementTweenerAgent         // 30
	{
	public:
		static constexpr auto RTTI{ RTTI::MovementHandlerAgentPlayerControls };
		static constexpr auto VTABLE{ VTABLE::MovementHandlerAgentPlayerControls };

		// members
		std::uint8_t unk38[0x58];  // 38
	};
	static_assert(sizeof(MovementHandlerAgentPlayerControls) == 0x90);

	/**
	 * A MovementHandlerAgent of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) MovementHandlerAgentPlayerControlsActionTrigger :
		public MovementHandlerAgent  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::MovementHandlerAgentPlayerControlsActionTrigger };
		static constexpr auto VTABLE{ VTABLE::MovementHandlerAgentPlayerControlsActionTrigger };

		// members
		std::uint8_t unk20[0x8];  // 20
	};
	static_assert(sizeof(MovementHandlerAgentPlayerControlsActionTrigger) == 0x28);

	/**
	 * A MovementHandlerAgent of the engine's. It adds no fields to MovementHandlerAgent.
	 */
	class __declspec(novtable) MovementHandlerAgentSpeedPassThrough :
		public MovementHandlerAgent  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::MovementHandlerAgentSpeedPassThrough };
		static constexpr auto VTABLE{ VTABLE::MovementHandlerAgentSpeedPassThrough };
	};
	static_assert(sizeof(MovementHandlerAgentSpeedPassThrough) == 0x20);

	/**
	 * A MovementHandlerAgent of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) MovementHandlerAgentSprintActionTrigger :
		public MovementHandlerAgent,  // 00
		public IMovementSetSprinting  // 20
	{
	public:
		static constexpr auto RTTI{ RTTI::MovementHandlerAgentSprintActionTrigger };
		static constexpr auto VTABLE{ VTABLE::MovementHandlerAgentSprintActionTrigger };

		// members
		std::uint8_t unk28[0x18];  // 28
	};
	static_assert(sizeof(MovementHandlerAgentSprintActionTrigger) == 0x40);

	/**
	 * A MovementHandlerAgent of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) MovementHandlerAgentStairsHelper :
		public MovementHandlerAgent  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::MovementHandlerAgentStairsHelper };
		static constexpr auto VTABLE{ VTABLE::MovementHandlerAgentStairsHelper };

		// members
		std::uint8_t unk20[0x10];  // 20
	};
	static_assert(sizeof(MovementHandlerAgentStairsHelper) == 0x30);

	/**
	 * A MovementAgent of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) MovementHandlerAgentStandard :
		public MovementAgent,          // 00
		public IMovementHandlerAgent,  // 18
		public IMovementTweenerAgent   // 20
	{
	public:
		static constexpr auto RTTI{ RTTI::MovementHandlerAgentStandard };
		static constexpr auto VTABLE{ VTABLE::MovementHandlerAgentStandard };

		// members
		std::uint8_t unk28[0x68];  // 28
	};
	static_assert(sizeof(MovementHandlerAgentStandard) == 0x90);

	/**
	 * A MovementHandlerAgent of the engine's. It adds no fields to MovementHandlerAgent.
	 */
	class __declspec(novtable) MovementHandlerAgentStrafing :
		public MovementHandlerAgent  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::MovementHandlerAgentStrafing };
		static constexpr auto VTABLE{ VTABLE::MovementHandlerAgentStrafing };
	};
	static_assert(sizeof(MovementHandlerAgentStrafing) == 0x20);

	/**
	 * A MovementAgent of the engine's. It adds no fields to MovementAgent.
	 */
	class __declspec(novtable) MovementPathManagerAgent :
		public MovementAgent,             // 00
		public IMovementPathManagerAgent  // 18
	{
	public:
		static constexpr auto RTTI{ RTTI::MovementPathManagerAgent };
		static constexpr auto VTABLE{ VTABLE::MovementPathManagerAgent };
	};
	static_assert(sizeof(MovementPathManagerAgent) == 0x20);

	/**
	 * A MovementPathManagerAgent of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) MovementPathManagerAgentAvoidBox :
		public MovementPathManagerAgent  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::MovementPathManagerAgentAvoidBox };
		static constexpr auto VTABLE{ VTABLE::MovementPathManagerAgentAvoidBox };

		// members
		std::uint8_t unk20[0x98];  // 20
	};
	static_assert(sizeof(MovementPathManagerAgentAvoidBox) == 0xB8);

	/**
	 * A MovementPathManagerAgent of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) MovementPathManagerAgentLoadedAreaMonitor :
		public MovementPathManagerAgent  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::MovementPathManagerAgentLoadedAreaMonitor };
		static constexpr auto VTABLE{ VTABLE::MovementPathManagerAgentLoadedAreaMonitor };

		// members
		std::uint8_t unk20[0x18];  // 20
	};
	static_assert(sizeof(MovementPathManagerAgentLoadedAreaMonitor) == 0x38);

	/**
	 * A MovementPathManagerAgent of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) MovementPathManagerAgentStaticAvoider :
		public MovementPathManagerAgent,     // 00
		public IMovementQueryStaticAvoider,  // 20
		public IMovementSetStaticAvoider     // 28
	{
	public:
		static constexpr auto RTTI{ RTTI::MovementPathManagerAgentStaticAvoider };
		static constexpr auto VTABLE{ VTABLE::MovementPathManagerAgentStaticAvoider };

		// members
		std::uint8_t unk30[0x98];  // 30
	};
	static_assert(sizeof(MovementPathManagerAgentStaticAvoider) == 0xC8);

	/**
	 * A MovementAgent of the engine's. It adds no fields to MovementAgent.
	 */
	class __declspec(novtable) MovementPlannerAgent :
		public MovementAgent,         // 00
		public IMovementPlannerAgent  // 18
	{
	public:
		static constexpr auto RTTI{ RTTI::MovementPlannerAgent };
		static constexpr auto VTABLE{ VTABLE::MovementPlannerAgent };
	};
	static_assert(sizeof(MovementPlannerAgent) == 0x20);

	/**
	 * A MovementPlannerAgent of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) MovementPlannerAgentDirectControl :
		public MovementPlannerAgent,  // 00
		public IMovementQueryState    // 20
	{
	public:
		static constexpr auto RTTI{ RTTI::MovementPlannerAgentDirectControl };
		static constexpr auto VTABLE{ VTABLE::MovementPlannerAgentDirectControl };

		// members
		std::uint8_t unk28[0x58];  // 28
	};
	static_assert(sizeof(MovementPlannerAgentDirectControl) == 0x80);

	/**
	 * A MovementAgent of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) MovementPlannerAgentNavmeshBounds :
		public MovementAgent,             // 00
		public IMovementPlannerAgent,     // 18
		public IMovementPathManagerAgent  // 20
	{
	public:
		static constexpr auto RTTI{ RTTI::MovementPlannerAgentNavmeshBounds };
		static constexpr auto VTABLE{ VTABLE::MovementPlannerAgentNavmeshBounds };

		// members
		std::uint8_t unk28[0x2F0];  // 28
	};
	static_assert(sizeof(MovementPlannerAgentNavmeshBounds) == 0x318);

	/**
	 * A MovementPlannerAgent of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) MovementPlannerAgentWarp :
		public MovementPlannerAgent,  // 00
		public IMovementSetWarp       // 20
	{
	public:
		static constexpr auto RTTI{ RTTI::MovementPlannerAgentWarp };
		static constexpr auto VTABLE{ VTABLE::MovementPlannerAgentWarp };

		// members
		std::uint8_t unk28[0xA0];  // 28
	};
	static_assert(sizeof(MovementPlannerAgentWarp) == 0xC8);

	/**
	 * A MovementAgent of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) MovementStateFollowPath :
		public MovementAgent,                  // 00
		public MovementStateTransformOverride  // 18
	{
	public:
		static constexpr auto RTTI{ RTTI::MovementStateFollowPath };
		static constexpr auto VTABLE{ VTABLE::MovementStateFollowPath };

		// members
		std::uint8_t unk20[0x8];  // 20
	};
	static_assert(sizeof(MovementStateFollowPath) == 0x28);

	/**
	 * A MovementAgent of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) MovementStateTweener :
		public MovementAgent,                  // 00
		public MovementStateTransformOverride  // 18
	{
	public:
		static constexpr auto RTTI{ RTTI::MovementStateTweener };
		static constexpr auto VTABLE{ VTABLE::MovementStateTweener };

		// members
		std::uint8_t unk20[0x8];  // 20
	};
	static_assert(sizeof(MovementStateTweener) == 0x28);

	/**
	 * A MovementAgent of the engine's. It adds no fields to MovementAgent.
	 */
	class __declspec(novtable) MovementTweenerAgent :
		public MovementAgent,         // 00
		public IMovementTweenerAgent  // 18
	{
	public:
		static constexpr auto RTTI{ RTTI::MovementTweenerAgent };
		static constexpr auto VTABLE{ VTABLE::MovementTweenerAgent };
	};
	static_assert(sizeof(MovementTweenerAgent) == 0x20);

	/**
	 * A MovementTweenerAgent of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) MovementTweenerAgentFixedDelta :
		public MovementTweenerAgent,        // 00
		public IMovementSetCorrectionData,  // 20
		public IMovementQueryTweenerState   // 28
	{
	public:
		static constexpr auto RTTI{ RTTI::MovementTweenerAgentFixedDelta };
		static constexpr auto VTABLE{ VTABLE::MovementTweenerAgentFixedDelta };

		// members
		std::uint8_t unk30[0x70];  // 30
	};
	static_assert(sizeof(MovementTweenerAgentFixedDelta) == 0xA0);

	/**
	 * A MovementTweenerAgent of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) MovementTweenerAgentNodeFollower :
		public MovementTweenerAgent,      // 00
		public ITweenerNodeFollowerSetup  // 20
	{
	public:
		static constexpr auto RTTI{ RTTI::MovementTweenerAgentNodeFollower };
		static constexpr auto VTABLE{ VTABLE::MovementTweenerAgentNodeFollower };

		// members
		std::uint8_t unk28[0x20];  // 28
	};
	static_assert(sizeof(MovementTweenerAgentNodeFollower) == 0x48);

	/**
	 * A MovementTweenerAgent of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) MovementTweenerAgentTargetPosAndVel :
		public MovementTweenerAgent,        // 00
		public IMovementSetCorrectionData,  // 20
		public IMovementQueryTweenerState   // 28
	{
	public:
		static constexpr auto RTTI{ RTTI::MovementTweenerAgentTargetPosAndVel };
		static constexpr auto VTABLE{ VTABLE::MovementTweenerAgentTargetPosAndVel };

		// members
		std::uint8_t unk30[0x70];  // 30
	};
	static_assert(sizeof(MovementTweenerAgentTargetPosAndVel) == 0xA0);

	/**
	 * A MovementHandlerAgent of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) MovementHandlerAgentDirectControl :
		public MovementHandlerAgent  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::MovementHandlerAgentDirectControl };
		static constexpr auto VTABLE{ VTABLE::MovementHandlerAgentDirectControl };

		// members
		std::uint8_t unk20[0x58];  // 20
	};
	static_assert(sizeof(MovementHandlerAgentDirectControl) == 0x78);

	/**
	 * A MovementHandlerAgent of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) MovementHandlerAgentStorePlannerOutput :
		public MovementHandlerAgent,        // 00
		public IMovementQueryDesiredDeltas  // 20
	{
	public:
		static constexpr auto RTTI{ RTTI::MovementHandlerAgentStorePlannerOutput };
		static constexpr auto VTABLE{ VTABLE::MovementHandlerAgentStorePlannerOutput };

		// override (MovementHandlerAgent)
		~MovementHandlerAgentStorePlannerOutput() override;  // 00
		void GetAgentType() override;                        // 01
		void Unk_02() override;                              // 02
		void RegisterWithController() override;              // 04
		void UnregisterWithController() override;            // 0A
		void SaveGame() override;                            // 0B
		void LoadGame() override;                            // 0C

		// members
		std::uint8_t unk28[0x48];  // 28
	};
	static_assert(sizeof(MovementHandlerAgentStorePlannerOutput) == 0x70);
}
