#pragma once

#include "RE/Bethesda/BSLock.h"
#include "RE/Bethesda/BSTSmartPointer.h"

namespace RE
{
	namespace BSScript
	{
		class IVirtualMachine;
	}

	class BGSStoryManagerBranchNode;
	class BGSStoryManagerQuestFinder;
	class BSLog;

	class bhkNPCollisionObject;
	class TESObjectREFR;

	template <class T>
	class BSTSingletonImplicit
	{
	public:
		using value_type = T;
	};

	template <class T>
	class BSTSingletonExplicit
	{
	public:
		using value_type = T;
	};

	template <class T>
	struct BSTSingletonSDMOpStaticBuffer
	{
	public:
		using value_type = T;
	};

	template <class Traits>
	struct BSTSingletonSDMBase :
		public Traits,
		public BSTSingletonSDMOpStaticBuffer<typename Traits::value_type>
	{
	public:
	};

	template <class T, class Buffer>
	struct BSTSDMTraits
	{
	public:
		using value_type = T;
	};

#ifdef __EDG__

	template <class T, template <class> class Buffer = BSTSingletonSDMOpStaticBuffer>
	struct BSTSingletonSDM
	{
	public:
		std::uint8_t padding;
	};

#else

	template <class T, template <class> class Buffer = BSTSingletonSDMOpStaticBuffer>
	struct BSTSingletonSDM :
		public BSTSingletonSDMBase<BSTSDMTraits<T, Buffer<T>>>
	{
	public:
		using value_type = T;
	};

#endif

	/**
	 * A BSTSingletonExplicit of the engine's. It adds no fields to BSTSingletonExplicit<bhkCharacterCollisionHandler>.
	 */
	class __declspec(novtable) bhkCharacterCollisionHandler :
		public BSTSingletonExplicit<bhkCharacterCollisionHandler>  // 08
	{
	public:
		static constexpr auto RTTI{ RTTI::bhkCharacterCollisionHandler };
		static constexpr auto VTABLE{ VTABLE::bhkCharacterCollisionHandler };

		// add
		virtual ~bhkCharacterCollisionHandler();  // 00
		virtual void HandleCharacterCollision();  // 01 - PDB: CharacterCollisionHandler::HandleCharacterCollision(bhkCharacterController&,bhkCharacterController&)
	};
	static_assert(sizeof(bhkCharacterCollisionHandler) == 0x8);

	/**
	 * A bhkCharacterCollisionHandler of the engine's.
	 */
	class __declspec(novtable) CharacterCollisionHandler :
		public bhkCharacterCollisionHandler,               // 00
		public BSTSingletonSDM<CharacterCollisionHandler>  // 09
	{
	public:
		static constexpr auto RTTI{ RTTI::CharacterCollisionHandler };
		static constexpr auto VTABLE{ VTABLE::CharacterCollisionHandler };

		// members
		bool sendMessages;  // 0A - tells the two actors' movement controllers of the collision
	};
	static_assert(sizeof(CharacterCollisionHandler) == 0x10);

	/**
	 * A BSTSingletonExplicit of the engine's. It adds no fields to BSTSingletonExplicit<IMovementAvoidanceManager>.
	 */
	class MovementAvoidancePriority;

	class __declspec(novtable) IMovementAvoidanceManager :
		public BSTSingletonExplicit<IMovementAvoidanceManager>  // 08
	{
	public:
		static constexpr auto RTTI{ RTTI::IMovementAvoidanceManager };
		static constexpr auto VTABLE{ VTABLE::IMovementAvoidanceManager };

		// add
		virtual ~IMovementAvoidanceManager();                                                                                                               // 00
		virtual void GetNClosestActorsWithinRangeOfPoint();                                                                                                 // 01 - PDB: MovementAvoidanceManager::GetNClosestActorsWithinRangeOfPoint(NiPoint3&,float,IMovementAvoidanceManager::AvoidanceData*,uint)
		virtual void GetAvoidancePriority(std::uint32_t a_number, MovementAvoidancePriority& a_movementAvoidancePriority);                                  // 03 - result unproven (void kept)
		virtual void GetAvoidancePriority(std::uint32_t a_number, float a_value1, float a_value2, MovementAvoidancePriority& a_movementAvoidancePriority);  // 02 - result unproven (void kept)
		virtual bool CanActorDetectActorForAvoidance(std::uint32_t a_number1, std::uint32_t a_number2);                                                     // 04
	};
	static_assert(sizeof(IMovementAvoidanceManager) == 0x8);

	/**
	 * A IMovementAvoidanceManager of the engine's.
	 */
	class __declspec(novtable) MovementAvoidanceManager :
		public IMovementAvoidanceManager,                 // 00
		public BSTSingletonSDM<MovementAvoidanceManager>  // 09
	{
	public:
		static constexpr auto RTTI{ RTTI::MovementAvoidanceManager };
		static constexpr auto VTABLE{ VTABLE::MovementAvoidanceManager };

		// members
		BSSpinLock    lock;              // 0C
		std::uint32_t pad14;             // 14
		std::uint8_t  highActors[0x18];  // 18 - a BSTArray: the places of the actors in high process
	};
	static_assert(sizeof(MovementAvoidanceManager) == 0x30);

	/**
	 * A BSTSingletonExplicit of the engine's. It adds no fields to BSTSingletonExplicit<IMovementFormIDManager>.
	 */
	class __declspec(novtable) IMovementFormIDManager :
		public BSTSingletonExplicit<IMovementFormIDManager>  // 08
	{
	public:
		static constexpr auto RTTI{ RTTI::IMovementFormIDManager };
		static constexpr auto VTABLE{ VTABLE::IMovementFormIDManager };

		// add
		virtual ~IMovementFormIDManager();         // 00
		virtual void GetMovementState();           // 01 - PDB: ProcessListMovementInterface::GetMovementState(uint)
		virtual void Unk_02();                     // 02
		virtual void ForEachMovementController();  // 03 - PDB: ProcessListMovementInterface::ForEachMovementController(IMovementControllerFunctor&)
		virtual void Unk_04();                     // 04
	};
	static_assert(sizeof(IMovementFormIDManager) == 0x8);

	/**
	 * A IMovementFormIDManager of the engine's. It adds no fields to IMovementFormIDManager.
	 */
	class __declspec(novtable) ProcessListMovementInterface :
		public IMovementFormIDManager  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ProcessListMovementInterface };
		static constexpr auto VTABLE{ VTABLE::ProcessListMovementInterface };
	};
	static_assert(sizeof(ProcessListMovementInterface) == 0x8);

	/**
	 * A BSTSingletonSDM of the engine's.
	 */
	class __declspec(novtable) BGSStoryManager :
		public BSTSingletonSDM<BGSStoryManager>  // 08
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSStoryManager };
		static constexpr auto VTABLE{ VTABLE::BGSStoryManager };

		// add
		virtual ~BGSStoryManager();  // 00

		// members
		BGSStoryManagerBranchNode*  root;              // 10
		std::uint8_t                eventNodes[0x30];  // 18 - a BSTHashMap: the BGSStoryManagerEventNode of each registered event
		BGSStoryManagerQuestFinder* visitor;           // 48
		std::uint32_t               nextQueryID;       // 50
		BSLog*                      log;               // 58
	};
	static_assert(sizeof(BGSStoryManager) == 0x60);

	/**
	 * A BSTSingletonSDM of the engine's.
	 */
	class __declspec(novtable) FOCollisionListener :
		public BSTSingletonSDM<FOCollisionListener>  // 08
	{
	public:
		static constexpr auto RTTI{ RTTI::FOCollisionListener };
		static constexpr auto VTABLE{ VTABLE::FOCollisionListener };

		// add
		virtual ~FOCollisionListener();  // 00

		/**
		 * Keeps a collision's damage to a reference until after the physics step. The first argument isn't read.
		 */
		static void StoreObjectDamageHelper(void* a_unused, float a_damage, bhkNPCollisionObject* a_object, bhkNPCollisionObject* a_other, TESObjectREFR* a_ref, TESObjectREFR* a_otherRef)
		{
			using func_t = decltype(&FOCollisionListener::StoreObjectDamageHelper);
			static REL::Relocation<func_t> func{ REL::RelocationID(803500, 2208570) };  // VR: checked
			return func(a_unused, a_damage, a_object, a_other, a_ref, a_otherRef);
		}

		// members
		std::uint8_t pad09[0x7];           // 09
		std::uint8_t damageImpacts[0x18];  // 10 - a BSTArray: what DealObjectDamage damages
	};
	static_assert(sizeof(FOCollisionListener) == 0x28);

	namespace GameScript
	{
		/**
		 * A BSTSingletonSDM of the engine's.
		 */
		class __declspec(novtable) CustomEventHandler :
			public BSTSingletonSDM<GameScript::CustomEventHandler>  // 08
		{
		public:
			static constexpr auto RTTI{ RTTI::GameScript__CustomEventHandler };
			static constexpr auto VTABLE{ VTABLE::GameScript__CustomEventHandler };

			// add
			virtual ~CustomEventHandler();  // 00

			// members
			BSTSmartPointer<BSScript::IVirtualMachine> vm;                       // 10
			BSSpinLock                                 customEventLock;          // 18
			std::uint8_t                               customEventRelays[0x30];  // 20 - a BSTHashMap
		};
		static_assert(sizeof(CustomEventHandler) == 0x50);
	}

	namespace GameScript
	{
		/**
		 * A BSTSingletonSDM of the engine's.
		 */
		class __declspec(novtable) SoundCallbackMgr :
			public BSTSingletonSDM<GameScript::SoundCallbackMgr>  // 08
		{
		public:
			static constexpr auto RTTI{ RTTI::GameScript__SoundCallbackMgr };
			static constexpr auto VTABLE{ VTABLE::GameScript__SoundCallbackMgr };

			// add
			virtual ~SoundCallbackMgr();  // 00

			// members
			BSSpinLock    lock;                 // 0C
			std::uint32_t pad14;                // 14
			std::uint8_t  waitingSounds[0x30];  // 18 - a BSTHashMap: who waits for a sound to end
		};
		static_assert(sizeof(SoundCallbackMgr) == 0x48);
	}
}
