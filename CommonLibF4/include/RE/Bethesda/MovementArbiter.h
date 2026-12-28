#pragma once

#include "RE/Bethesda/BSLock.h"
#include "RE/Bethesda/BSTArray.h"
#include "RE/Bethesda/BSTSmartPointer.h"
#include "RE/Bethesda/IMovementInterface.h"
#include "RE/Bethesda/Movement.h"
#include "RE/NetImmerse/NiPoint.h"

namespace RE
{
	class BSActorPathingMessageQueue;
	class BSPathingRequest;
	class BSPathingSolution;
	class IMovementControllerRegisterInterface;
	struct IMovementState;
	struct IMovementHandlerAgent;
	struct IMovementPathManagerAgent;
	struct IMovementTweenerAgent;

	/**
	 * A BSIntrusiveRefCounted of the engine's.
	 */
	class __declspec(novtable) MovementArbiter :
		public BSIntrusiveRefCounted  // 08
	{
	public:
		static constexpr auto RTTI{ RTTI::MovementArbiter };
		static constexpr auto VTABLE{ VTABLE::MovementArbiter };

		// add
		virtual ~MovementArbiter();                                              // 00
		virtual void GetPipelineStage();                                         // 01 - PDB: MovementPostUpdateArbiter::GetPipelineStage(void)
		virtual void GetArbiterType();                                           // 02 - PDB: MovementHandlerArbiter::GetArbiterType(void)
		virtual void Unk_03();                                                   // 03
		virtual void RegisterWithController();                                   // 04 - PDB: MovementTweenerArbiter::RegisterWithController(IMovementControllerRegisterInterface&)
		virtual void Unk_05();                                                   // 05
		virtual void Activate();                                                 // 06 - PDB: MovementHandlerArbiter::Activate(void)
		virtual void Init();                                                     // 07 - PDB: MovementHandlerArbiter::Init(BSPathingStreamRead&)
		virtual void UpdateSmallDelta();                                         // 08 - PDB: MovementPostUpdateArbiter::UpdateSmallDelta(MovementUpdateDataSmallDelta&)
		virtual void UpdateLargeDelta();                                         // 09 - PDB: MovementPostUpdateArbiter::UpdateLargeDelta(MovementUpdateDataLargeDelta&)
		virtual void Unk_0A();                                                   // 0A
		virtual void Unk_0B();                                                   // 0B
		virtual void UnregisterWithController();                                 // 0C - PDB: MovementTweenerArbiter::UnregisterWithController(void)
		virtual void SaveGame();                                                 // 0D - PDB: MovementTweenerArbiter::SaveGame(BSPathingStreamWrite&)
		virtual void LoadGame();                                                 // 0E - PDB: MovementTweenerArbiter::LoadGame(BSPathingStreamRead&)
		virtual bool AddAgent(BSTSmartPointer<MovementAgent>& a_movementAgent);  // 0F
		virtual void RemoveAgent();                                              // 10 - PDB: MovementHandlerArbiter::RemoveAgent(BSTSmartPointer<MovementAgent,BSTSmartPointerIntrusiveRefCount>&)
		virtual void RemoveAllAgents();                                          // 11 - PDB: MovementPathManagerArbiter::RemoveAllAgents(void)

		// members
		std::uint32_t         pad0C;          // 0C
		const IMovementState* movementState;  // 10
	};
	static_assert(sizeof(MovementArbiter) == 0x18);

	/**
	 * A MovementArbiter of the engine's.
	 */
	class __declspec(novtable) MovementHandlerArbiter :
		public MovementArbiter  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::MovementHandlerArbiter };
		static constexpr auto VTABLE{ VTABLE::MovementHandlerArbiter };

		// members
		float                                 speed;              // 18 - what came in last
		float                                 movementAngle;      // 1C
		float                                 angle;              // 20
		float                                 timeDelta;          // 24
		float                                 outSpeed;           // 28 - what went out last
		NiPoint3                              outRotationSpeed;   // 2C
		NiPoint3                              outMovementAngle;   // 38
		std::uint32_t                         myID;               // 44
		BSTArray<IMovementHandlerAgent*>      agents;             // 48
		IMovementControllerRegisterInterface* registerInterface;  // 60
		std::uint64_t                         unk68;              // 68
		void*                                 inDataTracker;      // 70
		void*                                 outDataTracker;     // 78
	};
	static_assert(sizeof(MovementHandlerArbiter) == 0x80);

	/**
	 * A MovementArbiter of the engine's.
	 */
	class __declspec(novtable) MovementPathManagerArbiter :
		public MovementArbiter,            // 00
		public IMovementSetGoal,           // 18
		public IMovementQueryPathingState  // 20
	{
	public:
		static constexpr auto RTTI{ RTTI::MovementPathManagerArbiter };
		static constexpr auto VTABLE{ VTABLE::MovementPathManagerArbiter };

		// members
		BSTArray<IMovementPathManagerAgent*>        agents;             // 28
		IMovementControllerRegisterInterface*       registerInterface;  // 40
		std::uint32_t                               state;              // 48 - 0: no path, 1: one is being built, 2: following it, 3: at its end
		BSTSmartPointer<BSPathingRequest>           request;            // 50
		BSTSmartPointer<BSPathingSolution>          path;               // 58
		BSTSmartPointer<BSActorPathingMessageQueue> messageQueue;       // 60
		BSReadWriteLock                             lock;               // 68
		std::uint32_t                               myID;               // 70
		void*                                       dataTracker;        // 78
	};
	static_assert(sizeof(MovementPathManagerArbiter) == 0x80);

	/**
	 * A MovementArbiter of the engine's.
	 */
	class __declspec(novtable) MovementPostUpdateArbiter :
		public MovementArbiter,       // 00
		public IMovementQueryDeltas,  // 18
		public IMovementDeltaStore    // 20
	{
	public:
		static constexpr auto RTTI{ RTTI::MovementPostUpdateArbiter };
		static constexpr auto VTABLE{ VTABLE::MovementPostUpdateArbiter };

		// members
		std::uint64_t                         unk28;                     // 28
		NiPoint3A                             lastMovementAngle;         // 30
		NiPoint3A                             lastRotationSpeed;         // 40
		float                                 lastMovementSpeed;         // 50
		std::uint8_t                          unk54[0x1C];               // 54
		NiPoint3                              lastLocation;              // 70
		NiPoint3                              lastOrientation;           // 7C
		float                                 lastFrameDelta;            // 88
		std::uint32_t                         unk8C;                     // 8C
		NiPoint3                              lastDeltaRequested;        // 90 - used when lastDeltaRequestedStored says so
		bool                                  lastDeltaRequestedStored;  // 9C
		IMovementControllerRegisterInterface* registerInterface;         // A0
		std::uint64_t                         unkA8;                     // A8
	};
	static_assert(sizeof(MovementPostUpdateArbiter) == 0xB0);

	/**
	 * A MovementArbiter of the engine's.
	 */
	class __declspec(novtable) MovementTweenerArbiter :
		public MovementArbiter,       // 00
		public IMovementSetTweener,   // 18
		public IMovementQueryTweener  // 20
	{
	public:
		static constexpr auto RTTI{ RTTI::MovementTweenerArbiter };
		static constexpr auto VTABLE{ VTABLE::MovementTweenerArbiter };

		// members
		NiPoint3                              accumulatedTranslation;  // 28
		NiPoint3                              accumulatedRotation;     // 34
		NiPoint3                              lastFrameSpeed;          // 40
		float                                 lastFrameRotationSpeed;  // 4C
		MovementCorrection                    errorCorrection;         // 50
		std::uint32_t                         myID;                    // E0
		BSTArray<IMovementTweenerAgent*>      agents;                  // E8
		IMovementControllerRegisterInterface* registerInterface;       // 100
		void*                                 dataTracker;             // 108
	};
	static_assert(sizeof(MovementTweenerArbiter) == 0x110);

	template <class T>
	class WeightedModifierVisitor;

	/**
	 * The engine's scheme that arbitrates the weighted values (T) of a movement modifier: a reference-counted
	 * interface whose one pure function is Arbitrate(WeightedModifierVisitor<T>&, T&) by the 1.11.221 PDB.
	 */
	template <class T>
	class __declspec(novtable) MovementArbitrationScheme :
		public BSIntrusiveRefCounted  // 08
	{
	public:
		// add
		virtual ~MovementArbitrationScheme();  // 00
		virtual void Unk_01() = 0;             // 01 - Arbitrate
	};
	static_assert(sizeof(MovementArbitrationScheme<float>) == 0x10);
	static_assert(sizeof(MovementArbitrationScheme<NiPoint3>) == 0x10);
	static_assert(sizeof(MovementArbitrationScheme<BSTSmartPointer<IMovementParameters>>) == 0x10);
	static_assert(sizeof(MovementArbitrationScheme<MovementVector>) == 0x10);

	/**
	 * The scheme that averages the weighted values. It adds no member (its children are allocated 0x10 on every runtime).
	 */
	template <class T>
	class __declspec(novtable) MovementArbitrationAverage :
		public MovementArbitrationScheme<T>  // 00
	{
	public:
	};
	static_assert(sizeof(MovementArbitrationAverage<float>) == 0x10);

	/**
	 * The scheme that takes the value of the largest weight. It adds no member (its children are allocated 0x10 on
	 * every runtime).
	 */
	template <class T>
	class __declspec(novtable) MovementArbitrationMaxWeight :
		public MovementArbitrationScheme<T>  // 00
	{
	public:
	};
	static_assert(sizeof(MovementArbitrationMaxWeight<NiPoint3>) == 0x10);
	static_assert(sizeof(MovementArbitrationMaxWeight<BSTSmartPointer<IMovementParameters>>) == 0x10);

	/**
	 * A MovementArbitrationAverage of the engine's. It adds no fields to MovementArbitrationAverage<float>.
	 */
	class __declspec(novtable) MovementArbitrationAverageFloat :
		public MovementArbitrationAverage<float>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::MovementArbitrationAverageFloat };
		static constexpr auto VTABLE{ VTABLE::MovementArbitrationAverageFloat };
	};
	static_assert(sizeof(MovementArbitrationAverageFloat) == 0x10);

	/**
	 * A MovementArbitrationMaxWeight of the engine's. It adds no fields to MovementArbitrationMaxWeight<BSTSmartPointer<IMovementParameters>>.
	 */
	class __declspec(novtable) MovementArbitrationMaxWeightParameters :
		public MovementArbitrationMaxWeight<BSTSmartPointer<IMovementParameters>>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::MovementArbitrationMaxWeightParameters };
		static constexpr auto VTABLE{ VTABLE::MovementArbitrationMaxWeightParameters };
	};
	static_assert(sizeof(MovementArbitrationMaxWeightParameters) == 0x10);

	/**
	 * A MovementArbitrationMaxWeight of the engine's. It adds no fields to MovementArbitrationMaxWeight<NiPoint3>.
	 */
	class __declspec(novtable) MovementArbitrationMaxWeightPoint :
		public MovementArbitrationMaxWeight<NiPoint3>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::MovementArbitrationMaxWeightPoint };
		static constexpr auto VTABLE{ VTABLE::MovementArbitrationMaxWeightPoint };
	};
	static_assert(sizeof(MovementArbitrationMaxWeightPoint) == 0x10);

	/**
	 * A MovementArbitrationScheme of the engine's. It adds no fields to MovementArbitrationScheme<MovementVector>.
	 */
	class __declspec(novtable) MovementArbitrationVectorAdd :
		public MovementArbitrationScheme<MovementVector>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::MovementArbitrationVectorAdd };
		static constexpr auto VTABLE{ VTABLE::MovementArbitrationVectorAdd };
	};
	static_assert(sizeof(MovementArbitrationVectorAdd) == 0x10);
}
