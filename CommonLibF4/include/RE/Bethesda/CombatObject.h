#pragma once

#include "RE/Bethesda/AITimeStamp.h"
#include "RE/Bethesda/Actor.h"
#include "RE/Bethesda/BSFixedString.h"
#include "RE/Bethesda/BSLock.h"
#include "RE/Bethesda/BSPointerHandle.h"
#include "RE/Bethesda/BSTArray.h"
#include "RE/Bethesda/BSTSmartPointer.h"
#include "RE/Bethesda/CombatBehavior.h"
#include "RE/Bethesda/TESObjectREFRs.h"
#include "RE/NetImmerse/NiPoint.h"
#include "RE/NetImmerse/NiRefObject.h"
#include "RE/NetImmerse/NiSmartPointer.h"

namespace RE
{
	class BSPathingRequest;
	class CombatPathingDebugData;

	class ActorValueInfo;
	class BGSEquipSlot;
	class CombatAimController;
	class BGSProjectile;
	class BSPathingSolution;
	class CombatCoverEdge;
	class CombatCoverEdgeLocation;
	class CombatCoverEdgeSegment;
	class CombatCoverSearch;
	class CombatCoverSearchResult;
	class CombatInventoryItemMagic;
	class CombatPathController;
	class CombatPathingRequest;
	class CombatPathingSearchArea;
	class CombatPathingTweener;
	class CombatProjectileAimController;
	class CombatSuppressiveFireBehavior;
	class CombatTargetLocation;
	class CombatTargetLocationSearch;
	class CombatTargetLocationSearchResult;
	class CombatTargetSelector;
	class EffectItem;
	class MagicItem;

	class BGSWorldLocation;
	class BSPathingLocation;

	class Actor;
	class CombatController;
	class NiPoint3;

	class BGSLoadFormBuffer;
	class BGSLoadGameBuffer;
	class BGSSaveFormBuffer;
	class BGSSaveGameBuffer;
	class CombatObjectSaveLoadManager;
	class CombatObjectSharedSaveLoadManager;
	class TESForm;

	/**
	 * The root of the engine's combat objects (paths, aim and path controllers, threats, inventory items, ...).
	 * Its fields are not mapped; it adds none to NiRefObject.
	 */
	class __declspec(novtable) CombatObjectBase :
		public NiRefObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::CombatObjectBase };
		static constexpr auto VTABLE{ VTABLE::CombatObjectBase };

		// add
		virtual void GetObjectType() = 0;  // 02 - PDB: CombatChargingSearchData::GetObjectType(void)
	};
	static_assert(sizeof(CombatObjectBase) == 0x10);

	/**
	 * The engine's save/load layer of a combat object: T is the class built on it, Manager the save/load manager
	 * that tracks it, SaveBuffer/LoadBuffer the buffers its SaveGame/LoadGame take. Both functions are pure here.
	 * Its RTTI and vtable are RTTI::/VTABLE::CombatObjectT_<T>_<Manager>_<SaveBuffer>_<LoadBuffer>_.
	 */
	template <class T, class Manager, class SaveBuffer, class LoadBuffer>
	class __declspec(novtable) CombatObjectT :
		public CombatObjectBase  // 00
	{
	public:
		// add
		virtual void Unk_03() = 0;  // 03 - SaveGame(SaveBuffer*)
		virtual void Unk_04() = 0;  // 04 - LoadGame(LoadBuffer*)
	};

	/**
	 * A CombatObjectT of the engine's. It adds no fields to CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>.
	 */
	class __declspec(novtable) CombatObject :
		public CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::CombatObject };
		static constexpr auto VTABLE{ VTABLE::CombatObject };
	};
	static_assert(sizeof(CombatObject) == 0x10);

	/**
	 * A place in cover along a navmesh edge, for one actor against one threat.
	 */
	class __declspec(novtable) CombatCoverLocation :
		public CombatObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::CombatCoverLocation };
		static constexpr auto VTABLE{ VTABLE::CombatCoverLocation };

		// members
		std::uint8_t  coverEdge[0x58];         // 10 - a CombatCoverEdge: the navmesh edge, its two corners and what covers it
		std::uint8_t  coverEdgeSegment[0x18];  // 68 - a CombatCoverEdgeSegment, the part of the edge
		NiPoint3      coverLocation;           // 80 - where the actor stands covered
		NiPoint3      attackLocation;          // 8C - where it stands to shoot
		NiPoint3      threatLocation;          // 98 - what the cover is from
		ActorHandle   actor;                   // A4
		std::int32_t  actorStance;             // A8 - an ACTOR_STANCE
		std::uint32_t flags;                   // AC
		float         coverOffset;             // B0 - along the edge
		float         attackOffset;            // B4 - along the edge
		std::uint8_t  minHeight;               // B8 - of the cover
		std::uint8_t  maxHeight;               // B9
	};
	static_assert(sizeof(CombatCoverLocation) == 0xC0);

	/**
	 * One path a combat behavior has its actor walk: asks for it, follows it and tries again when it breaks off.
	 */
	class __declspec(novtable) CombatPath :
		public CombatObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::CombatPath };
		static constexpr auto VTABLE{ VTABLE::CombatPath };

		// add
		virtual void Update();                                                  // 05
		virtual void Queue();                                                   // 06 - PDB: CombatPath::Queue(void)
		virtual void Start();                                                   // 07 - PDB: CombatPath::Start(void)
		virtual bool GetPathDestination(BSPathingLocation& a_pathingLocation);  // 09
		// The path's destination object when it is of a class (CombatObject::GetObjectType's number), else null
		virtual void* GetPathDestination(std::uint32_t a_type);                 // 08
		virtual bool  GetPathDistance(float& a_value);                          // 0A
		virtual bool  CheckFinalPathSegment();                                  // 0B
		virtual bool  CalculatePathLocation(float a_value, NiPoint3& a_point);  // 0C
		virtual void  SetSpeed(std::uint32_t a_speed);                          // 0E
		virtual void  SetSpeed(float a_speed);                                  // 0D
		virtual void  SetAccelerationDecelerationMult();                        // 0F - PDB: CombatPath::SetAccelerationDecelerationMult(float,float)
		virtual void  GetPathRequest();                                         // 10 - PDB: CombatPathT<CombatSharedPathT<CombatCoveredPath>,CombatPathRequestGeneric<CombatPathingGoalPolicyCharge,CombatPathingSearchPolicyCharge>,CombatPathDestinationActor>::GetPathRequest(uint)
		virtual void  Unk_11();                                                 // 11
		virtual void  Unk_12();                                                 // 12
		virtual void  GetPathType();                                            // 13 - PDB: CombatPathT<CombatCoveredPath,CombatPathRequestGeneric<CombatPathingGoalPolicyCharge,CombatPathingSearchPolicyCharge>,CombatPathDestinationActor>::GetPathType(void)
		virtual void  GetRequestType();                                         // 14 - PDB: CombatPathT<CombatPath,CombatPathRequestCovered,CombatPathDestinationNone>::GetRequestType(void)
		virtual void  BuildRequest();                                           // 15 - PDB: CombatPath::BuildRequest(CombatFlagsT<__int64>)
		virtual void  UpdateDestination();                                      // 16
		virtual void  Unk_17();                                                 // 17
		virtual void  Unk_18();                                                 // 18
		virtual void  Unk_19();                                                 // 19
		virtual bool  QueueRequest();                                           // 1A
		virtual void  Unk_1B();                                                 // 1B
		virtual void  Unk_1C();                                                 // 1C
		virtual void  CloneRequest();                                           // 1D - PDB: CombatPathT<CombatSharedPathT<CombatCoveredPath>,CombatPathRequestGeneric<CombatPathingGoalPolicyFollow,CombatPathingSearchPolicyStandard>,CombatPathDestinationFollowActor>::CloneRequest(void)

		// members
		ActorHandle                     actor;           // 10
		std::uint32_t                   state;           // 14 - 5: stopped, 6: interrupted, 8: waits for its next try, 9: is starting
		std::uint32_t                   lastState;       // 18
		std::uint32_t                   speed;           // 1C - what SetSpeed was given
		AITimer                         retryTimer;      // 20
		AITimer                         waitTimer;       // 28
		NiPointer<CombatPathController> pathController;  // 30 - the first of the list
		std::uint32_t                   flags;           // 38
	};
	static_assert(sizeof(CombatPath) == 0x40);

	/**
	 * A CombatPath that an animation moves the actor along.
	 */
	class __declspec(novtable) CombatAnimatedPath :
		public CombatPath  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::CombatAnimatedPath };
		static constexpr auto VTABLE{ VTABLE::CombatAnimatedPath };

		// members
		NiPoint3 destination;  // 40
	};
	static_assert(sizeof(CombatAnimatedPath) == 0x50);

	/**
	 * A CombatPath that goes from cover to cover.
	 */
	class __declspec(novtable) CombatCoveredPath :
		public CombatPath  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::CombatCoveredPath };
		static constexpr auto VTABLE{ VTABLE::CombatCoveredPath };

		// members
		std::int32_t                             coveredState;             // 40
		NiPointer<CombatPath>                    coveredPath;              // 48
		NiPointer<CombatCoverLocation>           coverLocation;            // 50
		NiPointer<CombatCoverSearchResult>       coverSearchResult;        // 58
		NiPointer<CombatAimController>           aimController;            // 60
		NiPointer<CombatSuppressiveFireBehavior> suppressiveFireBehavior;  // 68
		AITimer                                  coverTimer;               // 70
	};
	static_assert(sizeof(CombatCoveredPath) == 0x78);

	/**
	 * A CombatObjectT of the engine's. It adds no fields to CombatObjectT<CombatFormObject, CombatObjectSaveLoadManager, BGSSaveFormBuffer, BGSLoadFormBuffer>.
	 */
	class __declspec(novtable) CombatFormObject :
		public CombatObjectT<CombatFormObject, CombatObjectSaveLoadManager, BGSSaveFormBuffer, BGSLoadFormBuffer>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::CombatFormObject };
		static constexpr auto VTABLE{ VTABLE::CombatFormObject };
	};
	static_assert(sizeof(CombatFormObject) == 0x10);

	/**
	 * A weapon, spell or other item a combat actor may use, with how well it suits the fight.
	 */
	class __declspec(novtable) CombatInventoryItem :
		public CombatFormObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::CombatInventoryItem };
		static constexpr auto VTABLE{ VTABLE::CombatInventoryItem };

		// add
		virtual void  Unk_05();                                          // 05
		virtual void  Unk_06();                                          // 06
		virtual void  Unk_07();                                          // 07
		virtual void  Unk_08();                                          // 08
		virtual float CalculateScore(CombatController* a_controller);    // 09
		virtual void  Clone();                                           // 0A - PDB: CombatInventoryItemMelee::Clone(void)
		virtual bool  CheckBusy(CombatController* a_controller);         // 0B
		virtual bool  CheckShouldEquip(CombatController* a_controller);  // 0C
		virtual void  GetResource();                                     // 0D - PDB: CombatInventoryItemMagic::GetResource(CombatController*,CombatInventoryItemResource&)
		virtual void  Unk_0E();                                          // 0E
		virtual void  Unequip();                                         // 0F - PDB: CombatInventoryItemMagicT<CombatInventoryItemScroll,CombatMagicCasterRestore>::Unequip(CombatController*)
		virtual void  Unk_10();                                          // 10
		virtual void  GetDescription();                                  // 11 - PDB: CombatInventoryItem::GetDescription(char*,uint)
		virtual void  Unk_12();                                          // 12
		virtual void  GetEquipType();                                    // 13 - PDB: CombatInventoryItemMelee::GetEquipType(uint)
		virtual void  GetCategory();                                     // 14 - PDB: CombatInventoryItemMelee::GetCategory(void)

		// members
		BGSObjectInstance   item;       // 10
		float               score;      // 20 - what CalculateScore gave
		std::uint32_t       flags;      // 24 - bits 4 to 7 are a number, slot 13's virtual gives it
		const BGSEquipSlot* equipSlot;  // 28
		std::uint32_t       slots;      // 30 - the combat inventory's own slots it takes
	};
	static_assert(sizeof(CombatInventoryItem) == 0x38);

	/**
	 * A CombatInventoryItem that casts: a spell, staff, scroll or potion.
	 */
	class __declspec(novtable) CombatInventoryItemMagic :
		public CombatInventoryItem  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::CombatInventoryItemMagic };
		static constexpr auto VTABLE{ VTABLE::CombatInventoryItemMagic };

		// add
		virtual void CreateCaster();  // 15 - PDB: CombatInventoryItemMagicT<CombatInventoryItemScroll,CombatMagicCasterScript>::CreateCaster(void)
		virtual void GetMagic();      // 16 - PDB: CombatInventoryItemMagic::GetMagic(void)

		// members
		EffectItem* effect;     // 38 - the effect the item is judged by
		float       duration;   // 40 - of the effect
		float       magnitude;  // 44
		float       cost;       // 48 - what a cast takes of its resource
		CombatRange range;      // 4C
	};
	static_assert(sizeof(CombatInventoryItemMagic) == 0x58);

	/**
	 * A CombatInventoryItemMagic of the engine's. It adds no fields to CombatInventoryItemMagic.
	 */
	class __declspec(novtable) CombatInventoryItemPotion :
		public CombatInventoryItemMagic  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::CombatInventoryItemPotion };
		static constexpr auto VTABLE{ VTABLE::CombatInventoryItemPotion };
	};
	static_assert(sizeof(CombatInventoryItemPotion) == 0x58);

	/**
	 * A CombatInventoryItemMagic of the engine's. It adds no fields to CombatInventoryItemMagic.
	 */
	class __declspec(novtable) CombatInventoryItemScroll :
		public CombatInventoryItemMagic  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::CombatInventoryItemScroll };
		static constexpr auto VTABLE{ VTABLE::CombatInventoryItemScroll };
	};
	static_assert(sizeof(CombatInventoryItemScroll) == 0x58);

	/**
	 * A CombatInventoryItemMagic of the engine's. It adds no fields to CombatInventoryItemMagic.
	 */
	class __declspec(novtable) CombatInventoryItemStaff :
		public CombatInventoryItemMagic  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::CombatInventoryItemStaff };
		static constexpr auto VTABLE{ VTABLE::CombatInventoryItemStaff };
	};
	static_assert(sizeof(CombatInventoryItemStaff) == 0x58);

	/**
	 * A CombatInventoryItem of two items.
	 */
	class __declspec(novtable) CombatInventoryItemComposite :
		public CombatInventoryItem  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::CombatInventoryItemComposite };
		static constexpr auto VTABLE{ VTABLE::CombatInventoryItemComposite };

		// members
		TESForm* secondaryItem;  // 38 - the ammunition of a ranged weapon
	};
	static_assert(sizeof(CombatInventoryItemComposite) == 0x40);

	/**
	 * A gun or bow with its ammunition.
	 */
	class __declspec(novtable) CombatInventoryItemRanged :
		public CombatInventoryItemComposite  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::CombatInventoryItemRanged };
		static constexpr auto VTABLE{ VTABLE::CombatInventoryItemRanged };

		// members
		CombatRange range;         // 40
		float       optimalRange;  // 48
	};
	static_assert(sizeof(CombatInventoryItemRanged) == 0x50);

	/**
	 * A CombatInventoryItemRanged of the engine's. It adds no fields to CombatInventoryItemRanged.
	 */
	class __declspec(novtable) CombatInventoryItemThrown :
		public CombatInventoryItemRanged  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::CombatInventoryItemThrown };
		static constexpr auto VTABLE{ VTABLE::CombatInventoryItemThrown };
	};
	static_assert(sizeof(CombatInventoryItemThrown) == 0x50);

	/**
	 * A CombatInventoryItemThrown of the engine's. It adds no fields to CombatInventoryItemThrown.
	 */
	class __declspec(novtable) CombatInventoryItemGrenade :
		public CombatInventoryItemThrown  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::CombatInventoryItemGrenade };
		static constexpr auto VTABLE{ VTABLE::CombatInventoryItemGrenade };
	};
	static_assert(sizeof(CombatInventoryItemGrenade) == 0x50);

	/**
	 * A melee weapon.
	 */
	class __declspec(novtable) CombatInventoryItemMelee :
		public CombatInventoryItem  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::CombatInventoryItemMelee };
		static constexpr auto VTABLE{ VTABLE::CombatInventoryItemMelee };

		// members
		float maxRange;  // 38
	};
	static_assert(sizeof(CombatInventoryItemMelee) == 0x40);

	/**
	 * A shield.
	 */
	class __declspec(novtable) CombatInventoryItemShield :
		public CombatInventoryItem  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::CombatInventoryItemShield };
		static constexpr auto VTABLE{ VTABLE::CombatInventoryItemShield };

		// members
		float maxRange;  // 38
	};
	static_assert(sizeof(CombatInventoryItemShield) == 0x40);

	/**
	 * A CombatInventoryItemShield of the engine's. It adds no fields to CombatInventoryItemShield.
	 */
	class __declspec(novtable) CombatInventoryItemOneHandedBlock :
		public CombatInventoryItemShield  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::CombatInventoryItemOneHandedBlock };
		static constexpr auto VTABLE{ VTABLE::CombatInventoryItemOneHandedBlock };
	};
	static_assert(sizeof(CombatInventoryItemOneHandedBlock) == 0x40);

	/**
	 * A torch.
	 */
	class __declspec(novtable) CombatInventoryItemTorch :
		public CombatInventoryItem  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::CombatInventoryItemTorch };
		static constexpr auto VTABLE{ VTABLE::CombatInventoryItemTorch };

		// members
		float maxRange;  // 38
	};
	static_assert(sizeof(CombatInventoryItemTorch) == 0x40);

	/**
	 * A CombatObject of the engine's. It adds no fields to CombatObject.
	 */
	class __declspec(novtable) CombatAimControllerBase :
		public CombatObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::CombatAimControllerBase };
		static constexpr auto VTABLE{ VTABLE::CombatAimControllerBase };
	};
	static_assert(sizeof(CombatAimControllerBase) == 0x10);

	/**
	 * One reason for an actor to aim somewhere; the controller with the highest priority wins.
	 */
	class __declspec(novtable) CombatAimController :
		public CombatAimControllerBase  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::CombatAimController };
		static constexpr auto VTABLE{ VTABLE::CombatAimController };

		// add
		virtual bool                 CheckAim(float a_value);                                                                                // 0A
		virtual bool                 CheckAim(NiPoint3& a_point);                                                                            // 09
		virtual bool                 CheckAim(NiPoint3& a_point1, NiPoint3& a_point2);                                                       // 08
		virtual bool                 CheckAim(ActorStance& a_actorStance, NiPoint3& a_point);                                                // 07
		virtual bool                 CheckAim(ActorStance& a_actorStance, NiPoint3& a_point1, NiPoint3& a_point2);                           // 06
		virtual bool                 CheckAim(ActorStance& a_actorStance, NiPoint3& a_point, TESObjectREFR& a_ref);                          // 05
		virtual bool                 CheckExactAim(ActorStance& a_actorStance, NiPoint3& a_point1, NiPoint3& a_point2, NiPoint3& a_point3);  // 0B
		virtual void                 Unk_0C();                                                                                               // 0C
		virtual void                 Update();                                                                                               // 0D - PDB: CombatTrackTargetAimController::Update(void)
		virtual void                 Unk_0E();                                                                                               // 0E
		virtual CombatAimController* Clone();                                                                                                // 0F
		virtual void                 Unk_10();                                                                                               // 10

		/**
		 * Points the controller at a world position from now on; what updates the controller may set another.
		 */
		void SetAim(const NiPoint3& a_point)
		{
			using func_t = decltype(&CombatAimController::SetAim);
			static REL::Relocation<func_t> func{ REL::RelocationID(864030, 2237321) };  // VR: checked
			return func(this, a_point);
		}

		/**
		 * Which of an actor's aim controllers has the say: the one with the higher priority. Its values are not mapped.
		 */
		enum class PRIORITY : std::uint32_t;

		/**
		 * The constructor, which adds the controller to its combat controller.
		 */
		[[nodiscard]] CombatAimController* ctor(CombatController* a_controller, PRIORITY a_priority)
		{
			using func_t = decltype(&CombatAimController::ctor);
			static REL::Relocation<func_t> func{ REL::RelocationID(998485, 2237311) };  // VR: checked
			return func(this, a_controller, a_priority);
		}

		// members
		CombatController* controller;       // 10
		NiPoint3          aimPoint;         // 18 - set by SetAim
		ObjectRefHandle   target;           // 24 - what is aimed at, 0 for a place
		std::uint32_t     priority;         // 28
		std::uint32_t     defaultPriority;  // 2C - what the constructor was given
		std::uint32_t     ownerID;          // 30
		std::uint32_t     flags;            // 34 - bit 0: aimPoint is set
		AITimer           aimTimer;         // 38 - started by SetAim
	};
	static_assert(sizeof(CombatAimController) == 0x40);

	/**
	 * A CombatAimController of the engine's. It adds no fields to CombatAimController.
	 */
	class __declspec(novtable) CombatDisableAimController :
		public CombatAimController  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::CombatDisableAimController };
		static constexpr auto VTABLE{ VTABLE::CombatDisableAimController };
	};
	static_assert(sizeof(CombatDisableAimController) == 0x40);

	/**
	 * A CombatAimController of the engine's. It adds no fields to CombatAimController.
	 */
	class __declspec(novtable) CombatMatchTargetAimController :
		public CombatAimController  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::CombatMatchTargetAimController };
		static constexpr auto VTABLE{ VTABLE::CombatMatchTargetAimController };
	};
	static_assert(sizeof(CombatMatchTargetAimController) == 0x40);

	/**
	 * Keeps the aim on the target.
	 */
	class __declspec(novtable) CombatTrackTargetAimController :
		public CombatAimController  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::CombatTrackTargetAimController };
		static constexpr auto VTABLE{ VTABLE::CombatTrackTargetAimController };

		// members
		float maxDistance;    // 40
		bool  trackLastSeen;  // 44 - aims at where the target was last seen
	};
	static_assert(sizeof(CombatTrackTargetAimController) == 0x48);

	/**
	 * Keeps the aim on the target of a melee attack.
	 */
	class __declspec(novtable) CombatMeleeAimController :
		public CombatTrackTargetAimController  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::CombatMeleeAimController };
		static constexpr auto VTABLE{ VTABLE::CombatMeleeAimController };

		// members
		float minDistance;  // 48
	};
	static_assert(sizeof(CombatMeleeAimController) == 0x50);

	/**
	 * Aims a weapon that shoots: leads the target by the projectile's flight.
	 */
	class __declspec(novtable) CombatProjectileAimController :
		public CombatAimController  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::CombatProjectileAimController };
		static constexpr auto VTABLE{ VTABLE::CombatProjectileAimController };

		/**
		 * Tells the controller that the actor begins to shoot, which starts its time on the target again.
		 */
		void StartFiring()
		{
			using func_t = decltype(&CombatProjectileAimController::StartFiring);
			static REL::Relocation<func_t> func{ REL::RelocationID(601580, 2237371) };  // VR: checked
			return func(this);
		}

		// members
		BGSProjectile*        projectile;               // 40
		float                 projectileSpeed;          // 48
		float                 projectileRadius;         // 4C
		float                 projectileDelay;          // 50 - seconds from the trigger to the shot
		NiPoint3              anticipatedLocation;      // 54 - of the shooter, when the shot leaves
		NiPoint3              anticipatedRotation;      // 60
		NiPoint2              anticipatedAimAngles;     // 6C
		NiPoint3              anticipatedFireLocation;  // 74
		NiPoint3              targetLocation;           // 80
		NiPoint3              targetLocationOffset;     // 8C
		NiPoint3              aimOffset;                // 98 - what misses the target on purpose
		float                 impactTime;               // A4
		float                 fireTime;                 // A8
		CombatRange           range;                    // AC
		float                 aimVariance;              // B4
		NiPointer<NiAVObject> fireNode;                 // B8
		AITimeStamp           blockedTime;              // C0
		BSFixedString         fireNodeName;             // C8
	};
	static_assert(sizeof(CombatProjectileAimController) == 0xD0);

	/**
	 * An area an actor fights in. Its shape is the derived class's.
	 */
	class __declspec(novtable) CombatArea :
		public CombatObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::CombatArea };
		static constexpr auto VTABLE{ VTABLE::CombatArea };

		// add
		// Whether a place lies inside the area, a_margin further in. The first two take a place in the area's world space or cell only
		virtual bool CheckLocation(const NiPoint3& a_location, float a_margin);           // 07
		virtual bool CheckLocation(const BGSWorldLocation& a_location, float a_margin);   // 06
		virtual bool CheckLocation(const BSPathingLocation& a_location, float a_margin);  // 05
		virtual bool CheckStraightLine(NiPoint3& a_point1, NiPoint3& a_point2);           // 08
		virtual void GetWorldLocation();                                                  // 09 - PDB: CombatAreaShape::GetWorldLocation(void)
		virtual void SetupPathingRequest();                                               // 0A - PDB: CombatAreaShape::SetupPathingRequest(CombatPathingRequest*)
		virtual void CalculateDistance();                                                 // 0B - PDB: CombatAreaShape::CalculateDistance(NiPoint3&)
		virtual void Update();                                                            // 0C - PDB: CombatAreaHoldPosition::Update(void)
		virtual void ClearCombatController();                                             // 0D - PDB: CombatAreaHoldPosition::ClearCombatController(void)
		virtual void FinishLoadGame();                                                    // 0E - PDB: CombatAreaHoldPosition::FinishLoadGame(BGSLoadGameBuffer*)

		// members
		CombatController* controller;   // 10
		TESForm*          owner;        // 18 - what made the area, saved as a form ID
		AITimer           updateTimer;  // 20 - Update runs when it is over
		std::int32_t      priority;     // 28 - the highest one is CombatController::combatArea
		bool              enabled;      // 2C - neither updated nor used while false
		bool              active;       // 2D - whether it bounds the actor now
	};
	static_assert(sizeof(CombatArea) == 0x30);

	/**
	 * A CombatArea with a shape.
	 */
	class __declspec(novtable) CombatAreaShape :
		public CombatArea  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::CombatAreaShape };
		static constexpr auto VTABLE{ VTABLE::CombatAreaShape };

		// members
		std::uint8_t shape[0xA0];  // 30 - a CombatMathUtilities::GenericShape: a sphere, box or other, by its type
		TESForm*     space;        // D0 - the cell or worldspace it is in
	};
	static_assert(sizeof(CombatAreaShape) == 0xD8);

	/**
	 * A CombatArea around a reference.
	 */
	class __declspec(novtable) CombatAreaReference :
		public CombatAreaShape  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::CombatAreaReference };
		static constexpr auto VTABLE{ VTABLE::CombatAreaReference };

		// members
		ObjectRefHandle ref;             // D8 - the area moves with it
		AITimer         updateRefTimer;  // DC
	};
	static_assert(sizeof(CombatAreaReference) == 0xE8);

	/**
	 * The area a hold position package gives an actor.
	 */
	class __declspec(novtable) CombatAreaHoldPosition :
		public CombatAreaReference  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::CombatAreaHoldPosition };
		static constexpr auto VTABLE{ VTABLE::CombatAreaHoldPosition };

		// members
		std::uint8_t holdAreas[0x18];  // E8 - a BSTArray: the places to hold, up to three
		AITimer      invalidateTimer;  // 100
		std::int32_t activeArea;       // 108 - in holdAreas, below 0 for none
	};
	static_assert(sizeof(CombatAreaHoldPosition) == 0x110);

	/**
	 * The area around the fight that an actor stays in without one of its own.
	 */
	class __declspec(novtable) CombatAreaStandard :
		public CombatAreaShape  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::CombatAreaStandard };
		static constexpr auto VTABLE{ VTABLE::CombatAreaStandard };

		// members
		float baseRadius;  // D8
	};
	static_assert(sizeof(CombatAreaStandard) == 0xE0);

	/**
	 * Decides when an actor casts one spell or uses one magic item in a fight.
	 */
	class __declspec(novtable) CombatMagicCaster :
		public CombatFormObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::CombatMagicCaster };
		static constexpr auto VTABLE{ VTABLE::CombatMagicCaster };

		// add
		virtual std::uint32_t GetCategory() const;                                                    // 05
		virtual bool          CheckStartCast(CombatController* a_controller);                         // 06
		virtual bool          CheckStopCast(CombatController* a_controller);                          // 07
		virtual float         CalcCastMagicChance(const CombatController* a_combatController) const;  // 08
		virtual float         CalcMagicHoldTime(CombatController* a_controller);                      // 09
		virtual void          GetMagicTarget();                                                       // 0A - PDB: CombatMagicCaster::GetMagicTarget(CombatController*)
		virtual void          NotifyStartCast();                                                      // 0B - PDB: CombatMagicCasterOffensive::NotifyStartCast(CombatController*)
		virtual void          NotifyStopCast();                                                       // 0C - PDB: CombatMagicCasterOffensive::NotifyStopCast(CombatController*)
		virtual void          SetupAimController();                                                   // 0D - PDB: CombatMagicCasterReanimate::SetupAimController(CombatProjectileAimController*)

		// members
		NiPointer<CombatInventoryItemMagic> inventoryItem;  // 10
		MagicItem*                          magicItem;      // 18
	};
	static_assert(sizeof(CombatMagicCaster) == 0x20);

	/**
	 * A CombatMagicCaster of the engine's. It adds no fields to CombatMagicCaster.
	 */
	class __declspec(novtable) CombatMagicCasterArmor :
		public CombatMagicCaster  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::CombatMagicCasterArmor };
		static constexpr auto VTABLE{ VTABLE::CombatMagicCasterArmor };
	};
	static_assert(sizeof(CombatMagicCasterArmor) == 0x20);

	/**
	 * A CombatMagicCaster of the engine's. It adds no fields to CombatMagicCaster.
	 */
	class __declspec(novtable) CombatMagicCasterBoundItem :
		public CombatMagicCaster  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::CombatMagicCasterBoundItem };
		static constexpr auto VTABLE{ VTABLE::CombatMagicCasterBoundItem };
	};
	static_assert(sizeof(CombatMagicCasterBoundItem) == 0x20);

	/**
	 * A CombatMagicCaster of the engine's. It adds no fields to CombatMagicCaster.
	 */
	class __declspec(novtable) CombatMagicCasterChameleon :
		public CombatMagicCaster  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::CombatMagicCasterChameleon };
		static constexpr auto VTABLE{ VTABLE::CombatMagicCasterChameleon };
	};
	static_assert(sizeof(CombatMagicCasterChameleon) == 0x20);

	/**
	 * A CombatMagicCaster of the engine's. It adds no fields to CombatMagicCaster.
	 */
	class __declspec(novtable) CombatMagicCasterCloak :
		public CombatMagicCaster  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::CombatMagicCasterCloak };
		static constexpr auto VTABLE{ VTABLE::CombatMagicCasterCloak };
	};
	static_assert(sizeof(CombatMagicCasterCloak) == 0x20);

	/**
	 * A CombatMagicCaster of the engine's. It adds no fields to CombatMagicCaster.
	 */
	class __declspec(novtable) CombatMagicCasterDisarm :
		public CombatMagicCaster  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::CombatMagicCasterDisarm };
		static constexpr auto VTABLE{ VTABLE::CombatMagicCasterDisarm };
	};
	static_assert(sizeof(CombatMagicCasterDisarm) == 0x20);

	/**
	 * A CombatMagicCaster of the engine's. It adds no fields to CombatMagicCaster.
	 */
	class __declspec(novtable) CombatMagicCasterInvisibility :
		public CombatMagicCaster  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::CombatMagicCasterInvisibility };
		static constexpr auto VTABLE{ VTABLE::CombatMagicCasterInvisibility };
	};
	static_assert(sizeof(CombatMagicCasterInvisibility) == 0x20);

	/**
	 * A CombatMagicCaster of the engine's. It adds no fields to CombatMagicCaster.
	 */
	class __declspec(novtable) CombatMagicCasterLight :
		public CombatMagicCaster  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::CombatMagicCasterLight };
		static constexpr auto VTABLE{ VTABLE::CombatMagicCasterLight };
	};
	static_assert(sizeof(CombatMagicCasterLight) == 0x20);

	/**
	 * A CombatMagicCaster of attack spells.
	 */
	class __declspec(novtable) CombatMagicCasterOffensive :
		public CombatMagicCaster  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::CombatMagicCasterOffensive };
		static constexpr auto VTABLE{ VTABLE::CombatMagicCasterOffensive };

		// members
		AITimer castTimer;  // 20
		AITimer waitTimer;  // 28
	};
	static_assert(sizeof(CombatMagicCasterOffensive) == 0x30);

	/**
	 * A CombatMagicCaster of the engine's. It adds no fields to CombatMagicCaster.
	 */
	class __declspec(novtable) CombatMagicCasterParalyze :
		public CombatMagicCaster  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::CombatMagicCasterParalyze };
		static constexpr auto VTABLE{ VTABLE::CombatMagicCasterParalyze };
	};
	static_assert(sizeof(CombatMagicCasterParalyze) == 0x20);

	/**
	 * A CombatMagicCaster of spells that raise the dead.
	 */
	class __declspec(novtable) CombatMagicCasterReanimate :
		public CombatMagicCaster  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::CombatMagicCasterReanimate };
		static constexpr auto VTABLE{ VTABLE::CombatMagicCasterReanimate };

		// members
		NiPointer<CombatProjectileAimController> aimController;  // 20
		ActorHandle                              target;         // 28 - the dead actor
	};
	static_assert(sizeof(CombatMagicCasterReanimate) == 0x30);

	/**
	 * A CombatMagicCaster of items that restore an actor value.
	 */
	class __declspec(novtable) CombatMagicCasterRestore :
		public CombatMagicCaster  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::CombatMagicCasterRestore };
		static constexpr auto VTABLE{ VTABLE::CombatMagicCasterRestore };

		// members
		AITimeStamp     castStartTime;   // 20
		float           totalMagnitude;  // 24
		ActorValueInfo* actorValue;      // 28 - what the item restores
	};
	static_assert(sizeof(CombatMagicCasterRestore) == 0x30);

	/**
	 * A CombatMagicCaster of the engine's. It adds no fields to CombatMagicCaster.
	 */
	class __declspec(novtable) CombatMagicCasterScript :
		public CombatMagicCaster  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::CombatMagicCasterScript };
		static constexpr auto VTABLE{ VTABLE::CombatMagicCasterScript };
	};
	static_assert(sizeof(CombatMagicCasterScript) == 0x20);

	/**
	 * A CombatMagicCaster of the engine's. It adds no fields to CombatMagicCaster.
	 */
	class __declspec(novtable) CombatMagicCasterStagger :
		public CombatMagicCaster  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::CombatMagicCasterStagger };
		static constexpr auto VTABLE{ VTABLE::CombatMagicCasterStagger };
	};
	static_assert(sizeof(CombatMagicCasterStagger) == 0x20);

	/**
	 * A CombatMagicCaster of the engine's. It adds no fields to CombatMagicCaster.
	 */
	class __declspec(novtable) CombatMagicCasterSummon :
		public CombatMagicCaster  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::CombatMagicCasterSummon };
		static constexpr auto VTABLE{ VTABLE::CombatMagicCasterSummon };
	};
	static_assert(sizeof(CombatMagicCasterSummon) == 0x20);

	/**
	 * A CombatMagicCaster of the engine's. It adds no fields to CombatMagicCaster.
	 */
	class __declspec(novtable) CombatMagicCasterTargetEffect :
		public CombatMagicCaster  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::CombatMagicCasterTargetEffect };
		static constexpr auto VTABLE{ VTABLE::CombatMagicCasterTargetEffect };
	};
	static_assert(sizeof(CombatMagicCasterTargetEffect) == 0x20);

	/**
	 * A CombatMagicCaster of wards.
	 */
	class __declspec(novtable) CombatMagicCasterWard :
		public CombatMagicCaster  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::CombatMagicCasterWard };
		static constexpr auto VTABLE{ VTABLE::CombatMagicCasterWard };

		// members
		AITimer cooldownTimer;  // 20
	};
	static_assert(sizeof(CombatMagicCasterWard) == 0x28);

	/**
	 * A CombatObject of the engine's: what steers an actor along a combat path. Its own SaveGame and LoadGame write
	 * and read one reference-counted object at 0x10 (LoadGame releases the one it replaces).
	 */
	class __declspec(novtable) CombatPathController :
		public CombatObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::CombatPathController };
		static constexpr auto VTABLE{ VTABLE::CombatPathController };

		// add
		virtual void Init();    // 05 - PDB: CombatTunnelPathController::Init(CombatPath*)
		virtual void Start();   // 06 - PDB: CombatTunnelPathController::Start(CombatPath*)
		virtual void Update();  // 07 - PDB: CombatChangePositionPathController::Update(CombatPath*)
		virtual void Finish();  // 08 - PDB: CombatEnterCoverPathController::Finish(CombatPath*)
		virtual void Fail();    // 09 - PDB: CombatEnterCoverPathController::Fail(CombatPath*)
		virtual void Unk_0A();  // 0A

		// members
		NiPointer<CombatPathController> nextController;  // 10 - the path's next one
	};
	static_assert(sizeof(CombatPathController) == 0x18);

	/**
	 * Changes the speed of a CombatPath as it nears its target.
	 */
	class __declspec(novtable) CombatApproachTargetPathController :
		public CombatPathController  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::CombatApproachTargetPathController };
		static constexpr auto VTABLE{ VTABLE::CombatApproachTargetPathController };

		// members
		ActorHandle   target;           // 18
		float         innerRadius;      // 1C
		float         outerRadius;      // 20
		float         pathingDistance;  // 24
		std::uint32_t speed;            // 28
		float         distanceMin;      // 2C
		float         distanceMax;      // 30
		std::uint32_t flags;            // 34
	};
	static_assert(sizeof(CombatApproachTargetPathController) == 0x38);

	/**
	 * A CombatPathController of the engine's.
	 */
	class __declspec(novtable) CombatChangePositionPathController :
		public CombatPathController  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::CombatChangePositionPathController };
		static constexpr auto VTABLE{ VTABLE::CombatChangePositionPathController };

		// members
		std::uint32_t direction;  // 18
	};
	static_assert(sizeof(CombatChangePositionPathController) == 0x20);

	/**
	 * Takes an actor into cover at the end of a CombatPath.
	 */
	class __declspec(novtable) CombatEnterCoverPathController :
		public CombatPathController  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::CombatEnterCoverPathController };
		static constexpr auto VTABLE{ VTABLE::CombatEnterCoverPathController };

		// members
		NiPointer<CombatCoverLocation>  coverLocation;           // 18
		NiPointer<CombatAimController>  disableAimController;    // 20
		NiPointer<CombatPathingTweener> tweener;                 // 28
		float                           enterCoverDistance;      // 30
		float                           enterCoverTweenTime;     // 34
		float                           coverSprintDistanceMin;  // 38
		float                           coverSprintDistanceMax;  // 3C
	};
	static_assert(sizeof(CombatEnterCoverPathController) == 0x40);

	/**
	 * A CombatPathController of the engine's. It adds no fields to CombatPathController.
	 */
	class __declspec(novtable) CombatFindCoverPathSpeedController :
		public CombatPathController  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::CombatFindCoverPathSpeedController };
		static constexpr auto VTABLE{ VTABLE::CombatFindCoverPathSpeedController };
	};
	static_assert(sizeof(CombatFindCoverPathSpeedController) == 0x18);

	/**
	 * Keeps a CombatPath at a distance behind its target.
	 */
	class __declspec(novtable) CombatFollowTargetPathController :
		public CombatPathController  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::CombatFollowTargetPathController };
		static constexpr auto VTABLE{ VTABLE::CombatFollowTargetPathController };

		// members
		ActorHandle                    target;         // 18
		float                          distance;       // 1C
		AITimer                        updateTimer;    // 20
		NiPointer<CombatAimController> aimController;  // 28
		std::uint32_t                  flags;          // 30
	};
	static_assert(sizeof(CombatFollowTargetPathController) == 0x38);

	/**
	 * Has an actor climb over its cover.
	 */
	class __declspec(novtable) CombatMantlePathController :
		public CombatPathController  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::CombatMantlePathController };
		static constexpr auto VTABLE{ VTABLE::CombatMantlePathController };

		// members
		std::uint8_t                   collisionQueries[0x18];  // 18 - a BSTArray of the queries that look for a way over
		NiPointer<CombatCoverLocation> coverLocation;           // 30
	};
	static_assert(sizeof(CombatMantlePathController) == 0x38);

	/**
	 * Takes a burrowing creature under the ground along a CombatPath.
	 */
	class __declspec(novtable) CombatTunnelPathController :
		public CombatPathController  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::CombatTunnelPathController };
		static constexpr auto VTABLE{ VTABLE::CombatTunnelPathController };

		// members
		ActorHandle                     actor;           // 18
		BSPathingSolution*              path;            // 20 - counted
		NiPointer<CombatTargetSelector> targetSelector;  // 28
		AITimer                         tunnelTimer;     // 30
		AITimer                         updateTimer;     // 38
		std::uint32_t                   flags;           // 40
	};
	static_assert(sizeof(CombatTunnelPathController) == 0x48);

	/**
	 * A CombatObject of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) CombatTargetSelector :
		public CombatObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::CombatTargetSelector };
		static constexpr auto VTABLE{ VTABLE::CombatTargetSelector };

		// add
		virtual void        Update();                 // 05 - PDB: CombatTargetSelectorFixed::Update(void)
		virtual ActorHandle SelectTarget();           // 06
		virtual void        ClearCombatController();  // 07 - PDB: CombatTargetSelectorStandard::ClearCombatController(void)
		virtual void        FinishLoadGame();         // 08 - PDB: CombatTargetSelectorStandard::FinishLoadGame(BGSLoadGameBuffer*)

		/**
		 * Whether a_attacker may take a_target as its target: valid for its group, in the same space and, for an actor kept to an
		 * encounter zone, inside it.
		 */
		[[nodiscard]] static bool IsValidTarget(Actor* a_attacker, Actor* a_target)
		{
			using func_t = decltype(&CombatTargetSelector::IsValidTarget);
			static REL::Relocation<func_t> func{ REL::RelocationID(491731, 2240416) };  // VR: tested
			return func(a_attacker, a_target);
		}

		/**
		 * Which of a controller's target selectors is asked first. Its values are not mapped.
		 */
		enum class PRIORITY : std::uint32_t;

		// members
		CombatController* controller;  // 10
		ActorHandle       target;      // 18
		std::uint32_t     priority;    // 1C
		std::uint32_t     flags;       // 20 - bit 0 set by the constructor
	};
	static_assert(sizeof(CombatTargetSelector) == 0x28);

	/**
	 * The CombatTargetSelector that scores the group's targets.
	 */
	class __declspec(novtable) CombatTargetSelectorStandard :
		public CombatTargetSelector  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::CombatTargetSelectorStandard };
		static constexpr auto VTABLE{ VTABLE::CombatTargetSelectorStandard };

		// add
		virtual void CalculateTargetScore();  // 09 - PDB: CombatTargetSelectorStandard::CalculateTargetScore(Actor*,CombatTarget*,CombatTargetSelectorData&)

		/**
		 * The constructor of the default selector, which every controller has.
		 */
		[[nodiscard]] CombatTargetSelectorStandard* ctor(CombatController* a_controller, CombatTargetSelector::PRIORITY a_priority)
		{
			using func_t = decltype(&CombatTargetSelectorStandard::ctor);
			static REL::Relocation<func_t> func{ REL::RelocationID(730724, 2240421) };  // VR: checked
			return func(this, a_controller, a_priority);
		}

		// members
		AITimer updateTimer;  // 28
	};
	static_assert(sizeof(CombatTargetSelectorStandard) == 0x30);

	/**
	 * A CombatTargetSelectorStandard with one actor it prefers.
	 */
	class __declspec(novtable) CombatTargetSelectorPreferred :
		public CombatTargetSelectorStandard  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::CombatTargetSelectorPreferred };
		static constexpr auto VTABLE{ VTABLE::CombatTargetSelectorPreferred };

		// members
		ActorHandle preferredTarget;  // 30
	};
	static_assert(sizeof(CombatTargetSelectorPreferred) == 0x38);

	/**
	 * A CombatTargetSelector of the engine's. It adds no fields to CombatTargetSelector.
	 */
	class __declspec(novtable) CombatTargetSelectorFixed :
		public CombatTargetSelector  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::CombatTargetSelectorFixed };
		static constexpr auto VTABLE{ VTABLE::CombatTargetSelectorFixed };

		/**
		 * The constructor: a selector that always picks one target.
		 */
		[[nodiscard]] CombatTargetSelectorFixed* ctor(CombatController* a_controller, Actor* a_target, CombatTargetSelector::PRIORITY a_priority)
		{
			using func_t = decltype(&CombatTargetSelectorFixed::ctor);
			static REL::Relocation<func_t> func{ REL::RelocationID(1121685, 2240438) };  // VR: checked
			return func(this, a_controller, a_target, a_priority);
		}
	};
	static_assert(sizeof(CombatTargetSelectorFixed) == 0x28);

	/**
	 * Now and then picks a target by chance.
	 */
	class __declspec(novtable) CombatTargetSelectorRandom :
		public CombatTargetSelector  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::CombatTargetSelectorRandom };
		static constexpr auto VTABLE{ VTABLE::CombatTargetSelectorRandom };

		// members
		AITimer updateTimer;  // 28
		float   chance;       // 30 - 0.01 to 1
		float   interval;     // 34 - in seconds, at least 0.03
	};
	static_assert(sizeof(CombatTargetSelectorRandom) == 0x38);

	/**
	 * A CombatObjectT of the engine's. It adds no fields to CombatObjectT<CombatSharedObject, CombatObjectSharedSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>.
	 */
	class __declspec(novtable) CombatSharedObject :
		public CombatObjectT<CombatSharedObject, CombatObjectSharedSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::CombatSharedObject };
		static constexpr auto VTABLE{ VTABLE::CombatSharedObject };
	};
	static_assert(sizeof(CombatSharedObject) == 0x10);

	/**
	 * A CombatSharedObject of the engine's: a movement a combat actor asks for. Its own SaveGame and LoadGame write
	 * and read its flags at 0x10 (a CombatFlagsT<int>).
	 */
	class __declspec(novtable) CombatMovementRequest :
		public CombatSharedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::CombatMovementRequest };
		static constexpr auto VTABLE{ VTABLE::CombatMovementRequest };

		// add
		virtual void Start();   // 05
		virtual void Update();  // 06 - PDB: CombatMovementRequestFollowActor::Update(void)
		virtual void Unk_07();  // 07

		// members
		std::uint32_t flags;  // 10
	};
	static_assert(sizeof(CombatMovementRequest) == 0x18);

	/**
	 * Asks an actor to follow another in a fight.
	 */
	class __declspec(novtable) CombatMovementRequestFollowActor :
		public CombatMovementRequest  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::CombatMovementRequestFollowActor };
		static constexpr auto VTABLE{ VTABLE::CombatMovementRequestFollowActor };

		// members
		NiPointer<CombatPath> path;      // 18
		ActorHandle           actor;     // 20
		ActorHandle           target;    // 24
		float                 distance;  // 28
	};
	static_assert(sizeof(CombatMovementRequestFollowActor) == 0x30);

	/**
	 * One reason for a combat actor to look somewhere; the controller with the highest priority wins.
	 */
	class __declspec(novtable) CombatViewController :
		public CombatObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::CombatViewController };
		static constexpr auto VTABLE{ VTABLE::CombatViewController };

		// add
		virtual void Update();                 // 05 - PDB: CombatViewControllerStandard::Update(void)
		virtual void ClearCombatController();  // 06 - PDB: CombatViewControllerPath::ClearCombatController(void)
		virtual void FinishLoadGame();         // 07 - PDB: CombatViewControllerPath::FinishLoadGame(BGSLoadGameBuffer*)

		// members
		NiPoint3          viewLocation;  // 10
		CombatController* controller;    // 20
		std::int32_t      priority;      // 28 - the highest one turns the head, from 3 on also the body
		std::uint32_t     flags;         // 2C - bit 0: enabled, bit 1: finished
	};
	static_assert(sizeof(CombatViewController) == 0x30);

	/**
	 * Looks at a reference for a moment.
	 */
	class __declspec(novtable) CombatViewControllerGlance :
		public CombatViewController  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::CombatViewControllerGlance };
		static constexpr auto VTABLE{ VTABLE::CombatViewControllerGlance };

		// members
		ObjectRefHandle target;  // 30
		AITimer         timer;   // 34
	};
	static_assert(sizeof(CombatViewControllerGlance) == 0x40);

	/**
	 * Looks along the actor's path.
	 */
	class __declspec(novtable) CombatViewControllerPath :
		public CombatViewController  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::CombatViewControllerPath };
		static constexpr auto VTABLE{ VTABLE::CombatViewControllerPath };

		// members
		AITimer timer;  // 30
	};
	static_assert(sizeof(CombatViewControllerPath) == 0x38);

	/**
	 * A CombatViewController of the engine's. It adds no fields to CombatViewController.
	 */
	class __declspec(novtable) CombatViewControllerStandard :
		public CombatViewController  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::CombatViewControllerStandard };
		static constexpr auto VTABLE{ VTABLE::CombatViewControllerStandard };
	};
	static_assert(sizeof(CombatViewControllerStandard) == 0x30);

	/**
	 * A CombatObject of the engine's.
	 */
	class __declspec(novtable) CombatAcquireSearchDebugData :
		public CombatObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::CombatAcquireSearchDebugData };
		static constexpr auto VTABLE{ VTABLE::CombatAcquireSearchDebugData };

		// members
		std::uint8_t objects[0x18];     // 10 - a BSTArray: what was looked at, with its score and the result
		NiPoint3     attackerLocation;  // 28
		NiPoint3     targetLocation;    // 34
		float        minRange;          // 40
		float        maxRange;          // 44
	};
	static_assert(sizeof(CombatAcquireSearchDebugData) == 0x48);

	/**
	 * What the search for a charge's path goes by.
	 */
	class __declspec(novtable) CombatChargingSearchData :
		public CombatObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::CombatChargingSearchData };
		static constexpr auto VTABLE{ VTABLE::CombatChargingSearchData };

		// members
		NiPoint3      startLocation;       // 10
		NiPoint3      goalLocation;        // 1C
		NiPoint3      startDirection;      // 28
		NiPoint3      chosenLocation;      // 34
		float         startAngle;          // 40
		float         goalAngle;           // 44
		float         currentAngle;        // 48
		float         startDistance;       // 4C
		float         chargeDistance;      // 50
		float         range;               // 54
		std::uint32_t direction;           // 58
		bool          considerDirectPath;  // 5C
		bool          sideChosen;          // 5D
		bool          sidePreference;      // 5E
	};
	static_assert(sizeof(CombatChargingSearchData) == 0x60);

	/**
	 * Members of a combat group that stand together.
	 */
	class __declspec(novtable) CombatCluster :
		public CombatObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::CombatCluster };
		static constexpr auto VTABLE{ VTABLE::CombatCluster };

		// members
		BSTArray<ActorHandle> members;     // 10
		std::uint64_t         pad28;       // 28
		std::uint8_t          box[0x60];   // 30 - a CombatMathUtilities::Box around them
		float                 heading;     // 90
		std::uint8_t          pad94[0xC];  // 94
	};
	static_assert(sizeof(CombatCluster) == 0xA0);

	/**
	 * A search for cover along a path to come.
	 */
	class __declspec(novtable) CombatCoverSearch :
		public CombatObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::CombatCoverSearch };
		static constexpr auto VTABLE{ VTABLE::CombatCoverSearch };

		// members
		std::uint8_t                      searchData[0x70];         // 10 - a CombatCoverSearchData: what the search was asked for
		NiPointer<CombatAimController>    aimController;            // 80 - of the search data
		BSTArray<CombatCoverEdge>         coverEdges;               // 88
		BSTArray<CombatCoverEdgeSegment>  coverEdgeSegments;        // A0
		BSTArray<CombatCoverEdgeLocation> coverEdgeLocations;       // B8
		std::uint8_t                      coverKeys[0x30];          // D0 - a BSTSet
		std::uint8_t                      coverLocationKeys[0x30];  // 100 - a BSTSet
		CombatCoverSearchResult*          coverSearchResult;        // 130
		const CombatPathingRequest*       request;                  // 138
		CombatPathingSearchArea*          searchArea;               // 140 - counted
		std::int32_t                      state;                    // 148
		NiPoint3                          goalLocation;             // 14C
		NiPoint3                          currentLocation;          // 158
		float                             currentDistance;          // 164
		float                             currentCoverOffset;       // 168
		BSSpinLock                        resultLock;               // 16C
	};
	static_assert(sizeof(CombatCoverSearch) == 0x178);

	/**
	 * A CombatObject of the engine's.
	 */
	class __declspec(novtable) CombatCoverSearchDebugData :
		public CombatObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::CombatCoverSearchDebugData };
		static constexpr auto VTABLE{ VTABLE::CombatCoverSearchDebugData };

		// members
		NiPointer<CombatCoverSearch>       coverSearch;        // 10
		NiPointer<CombatPathingDebugData>  pathingDebugData;   // 18
		NiPointer<CombatPathingSearchArea> searchArea;         // 20
		std::uint8_t                       results[0x18];      // 28 - a BSTArray: the cover edges with their scores, 0x24 each
		NiPoint3                           threatLocation;     // 40
		NiPoint3                           threatAimLocation;  // 4C
	};
	static_assert(sizeof(CombatCoverSearchDebugData) == 0x58);

	/**
	 * Where a CombatCoverSearch leaves the cover it found.
	 */
	class __declspec(novtable) CombatCoverSearchResult :
		public CombatObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::CombatCoverSearchResult };
		static constexpr auto VTABLE{ VTABLE::CombatCoverSearchResult };

		// members
		NiPointer<CombatCoverSearch>   coverSearch;    // 10
		NiPointer<CombatCoverLocation> coverLocation;  // 18 - what was found
	};
	static_assert(sizeof(CombatCoverSearchResult) == 0x20);

	/**
	 * A CombatObject of the engine's.
	 */
	class __declspec(novtable) CombatCoveredPathDebugData :
		public CombatObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::CombatCoveredPathDebugData };
		static constexpr auto VTABLE{ VTABLE::CombatCoveredPathDebugData };

		// members
		BSTSmartPointer<BSPathingSolution> path;                 // 10
		std::uint8_t                       coverSearches[0x18];  // 18 - a BSTArray of a number and a counted CombatCoverSearchDebugData
		BSFixedString                      name;                 // 30
	};
	static_assert(sizeof(CombatCoveredPathDebugData) == 0x38);

	/**
	 * What the search for a path around the target goes by.
	 */
	class __declspec(novtable) CombatFlankingSearchData :
		public CombatObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::CombatFlankingSearchData };
		static constexpr auto VTABLE{ VTABLE::CombatFlankingSearchData };

		// members
		NiPoint3      startLocation;   // 10
		NiPoint3      goalLocation;    // 1C
		NiPoint3      startDirection;  // 28
		NiPoint3      chosenLocation;  // 34
		float         startAngle;      // 40
		float         goalAngle;       // 44
		float         currentAngle;    // 48
		float         startDistance;   // 4C
		float         flankDistance;   // 50
		float         range;           // 54
		std::uint32_t direction;       // 58
	};
	static_assert(sizeof(CombatFlankingSearchData) == 0x60);

	/**
	 * A CombatObject of the engine's.
	 */
	class __declspec(novtable) CombatMeleeDebugData :
		public CombatObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::CombatMeleeDebugData };
		static constexpr auto VTABLE{ VTABLE::CombatMeleeDebugData };

		// members
		NiPoint3     attackerLocation;  // 10
		NiPoint3     attackerRotation;  // 1C
		NiPoint3     targetLocation;    // 28
		ActorHandle  target;            // 34
		std::uint8_t results[0x18];     // 38 - a BSTArray: the attacks with their limits, places and scores
	};
	static_assert(sizeof(CombatMeleeDebugData) == 0x50);

	/**
	 * A CombatObject of the engine's.
	 */
	class __declspec(novtable) CombatPathingDebugData :
		public CombatObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::CombatPathingDebugData };
		static constexpr auto VTABLE{ VTABLE::CombatPathingDebugData };

		// members
		std::uint8_t                      paths[0x18];  // 10 - a BSTArray of pointers: the paths that were tried
		BSTSmartPointer<BSPathingRequest> request;      // 28
		std::uint32_t                     flags;        // 30
		BSFixedString                     name;         // 38
	};
	static_assert(sizeof(CombatPathingDebugData) == 0x40);

	/**
	 * Slides an actor to a place in a given time.
	 */
	class __declspec(novtable) CombatPathingTweener :
		public CombatObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::CombatPathingTweener };
		static constexpr auto VTABLE{ VTABLE::CombatPathingTweener };

		// members
		ActorHandle actor;           // 10
		NiPoint3    targetLocation;  // 14
		float       targetAngle;     // 20
		float       startTime;       // 24
		float       endTime;         // 28
		float       currentTime;     // 2C
	};
	static_assert(sizeof(CombatPathingTweener) == 0x30);

	/**
	 * A CombatObject that tracks where an actor stood.
	 */
	class __declspec(novtable) CombatPositionTracker :
		public CombatObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::CombatPositionTracker };
		static constexpr auto VTABLE{ VTABLE::CombatPositionTracker };

		// members
		ActorHandle actor;  // 10
	};
	static_assert(sizeof(CombatPositionTracker) == 0x18);

	/**
	 * A CombatObject of the engine's.
	 */
	class __declspec(novtable) CombatProjectileDebugData :
		public CombatObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::CombatProjectileDebugData };
		static constexpr auto VTABLE{ VTABLE::CombatProjectileDebugData };

		// members
		std::uint8_t    projectiles[0x18];             // 10 - a BSTArray of pointers
		NiPoint3        attackerLocation;              // 28
		NiPoint3        anticipatedAttackerLocation;   // 34 - from here on: what the aim expected, then what came of it
		NiPoint3        anticipatedFireLocation;       // 40
		NiPoint3        actualAttackerLocation;        // 4C
		NiPoint3        actualFireLocation;            // 58
		NiPoint3        targetLocation;                // 64
		NiPoint3        anticipatedTargetLocation;     // 70
		NiPoint3        actualTargetLocation;          // 7C
		NiPoint3        aimLocation;                   // 88
		NiPoint3        impactLocation;                // 94
		NiPoint3        attackerRotation;              // A0
		NiPoint3        anticipatedAttackerRotation;   // AC
		NiPoint3        actualAttackerRotation;        // B8
		NiPoint2        attackerAimAngles;             // C4
		NiPoint2        anticipatedAttackerAimAngles;  // CC
		NiPoint2        actualAttackerAimAngles;       // D4
		float           anticipatedFireTime;           // DC
		float           anticipatedImpactTime;         // E0
		float           actualFireTime;                // E4
		float           actualImpactTime;              // E8
		ObjectRefHandle target;                        // EC
		AITimeStamp     timeStamp;                     // F0
	};
	static_assert(sizeof(CombatProjectileDebugData) == 0xF8);

	/**
	 * Has an actor keep an enemy down while another moves.
	 */
	class __declspec(novtable) CombatSuppressiveFireBehavior :
		public CombatSharedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::CombatSuppressiveFireBehavior };
		static constexpr auto VTABLE{ VTABLE::CombatSuppressiveFireBehavior };

		// members
		NiPoint3      threatLocation;  // 10
		ActorHandle   suppressor;      // 1C - who shoots
		ActorHandle   requester;       // 20 - who asked for it
		AITimer       waitTimer;       // 24
		std::uint32_t type;            // 2C
		std::uint32_t flags;           // 30
	};
	static_assert(sizeof(CombatSuppressiveFireBehavior) == 0x38);

	/**
	 * A place around a target that one actor has taken.
	 */
	class __declspec(novtable) CombatTargetLocation :
		public CombatObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::CombatTargetLocation };
		static constexpr auto VTABLE{ VTABLE::CombatTargetLocation };

		// members
		ActorHandle   owner;           // 10
		std::uint32_t targetID;        // 14
		float         angle;           // 18 - around the target
		float         angleWidth;      // 1C
		float         angleStart;      // 20
		float         angleEnd;        // 24
		NiPoint3      locationOffset;  // 28 - from the target
	};
	static_assert(sizeof(CombatTargetLocation) == 0x38);

	/**
	 * A search for a free place around a target.
	 */
	class __declspec(novtable) CombatTargetLocationSearch :
		public CombatObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::CombatTargetLocationSearch };
		static constexpr auto VTABLE{ VTABLE::CombatTargetLocationSearch };

		// members
		CombatTargetLocationSearchResult* searchResult;         // 10
		BSTArray<std::uint32_t>           goalTriangleKeys;     // 18
		std::uint8_t                      goalLocations[0x18];  // 30 - a BSTArray of the places found
		ActorHandle                       actor;                // 48
		ActorHandle                       target;               // 4C
		std::uint32_t                     targetID;             // 50
		NiPoint3                          targetLocation;       // 54
		float                             distance;             // 60
		float                             actorSize;            // 64
		std::uint32_t                     state;                // 68
		std::uint32_t                     goalLocationIndex;    // 6C - -1 for none
		BSSpinLock                        lock;                 // 70
	};
	static_assert(sizeof(CombatTargetLocationSearch) == 0x78);

	/**
	 * Where a CombatTargetLocationSearch leaves the place it found.
	 */
	class __declspec(novtable) CombatTargetLocationSearchResult :
		public CombatObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::CombatTargetLocationSearchResult };
		static constexpr auto VTABLE{ VTABLE::CombatTargetLocationSearchResult };

		// members
		NiPointer<CombatTargetLocationSearch> targetLocationSearch;  // 10
		NiPointer<CombatTargetLocation>       targetLocation;        // 18 - what was found
	};
	static_assert(sizeof(CombatTargetLocationSearchResult) == 0x20);

	/**
	 * A CombatPathController of the engine's.
	 */
	class __declspec(novtable) DiveBombPathController :
		public CombatPathController  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::DiveBombPathController };
		static constexpr auto VTABLE{ VTABLE::DiveBombPathController };

		// members
		ActorHandle target;  // 18
	};
	static_assert(sizeof(DiveBombPathController) == 0x20);

	/**
	 * Something that is about to hurt: a projectile, an explosion, a line of fire or a melee attack.
	 */
	class __declspec(novtable) CombatThreat :
		public CombatObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::CombatThreat };
		static constexpr auto VTABLE{ VTABLE::CombatThreat };

		// add
		virtual void Initialize();                                      // 05 - PDB: CombatThreat::Initialize(CombatThreatData&)
		virtual void Unk_06();                                          // 06
		virtual void Unk_07();                                          // 07
		virtual bool CheckDetection(NiPoint3& a_point, float a_value);  // 08
		virtual void CalculateLocationData();                           // 09 - PDB: CombatThreatLOF::CalculateLocationData(TESObjectREFR*)
		virtual void CalculateCachedLinearVelocity();                   // 0A - PDB: CombatThreatProjectile::CalculateCachedLinearVelocity(TESObjectREFR*)

		// members
		std::uint32_t   threatID;                   // 10 - the reference's form ID, 0 once the threat is over
		ObjectRefHandle threatRef;                  // 14
		NiPoint3        threatLocation;             // 18
		NiPoint3        threatAngle;                // 24
		float           radius;                     // 30
		float           damage;                     // 34
		float           length;                     // 38
		float           height;                     // 3C
		float           angle;                      // 40
		float           gravity;                    // 44
		AITimeStamp     startTime;                  // 48
		AITimeStamp     endTime;                    // 4C
		std::uint32_t   flags;                      // 50
		ObjectRefHandle owner;                      // 54
		ObjectRefHandle target;                     // 58
		NiPoint3        cachedLinearVelocity;       // 5C
		AITimer         cachedLinearVelocityTimer;  // 68
	};
	static_assert(sizeof(CombatThreat) == 0x70);

	/**
	 * A CombatThreat of the engine's. It adds no fields to CombatThreat.
	 */
	class __declspec(novtable) CombatThreatExplosion :
		public CombatThreat  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::CombatThreatExplosion };
		static constexpr auto VTABLE{ VTABLE::CombatThreatExplosion };
	};
	static_assert(sizeof(CombatThreatExplosion) == 0x70);

	/**
	 * A CombatThreat of the engine's. It adds no fields to CombatThreat.
	 */
	class __declspec(novtable) CombatThreatLOF :
		public CombatThreat  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::CombatThreatLOF };
		static constexpr auto VTABLE{ VTABLE::CombatThreatLOF };
	};
	static_assert(sizeof(CombatThreatLOF) == 0x70);

	/**
	 * A CombatThreat of the engine's. It adds no fields to CombatThreat.
	 */
	class __declspec(novtable) CombatThreatMelee :
		public CombatThreat  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::CombatThreatMelee };
		static constexpr auto VTABLE{ VTABLE::CombatThreatMelee };
	};
	static_assert(sizeof(CombatThreatMelee) == 0x70);

	/**
	 * A CombatThreat of the engine's. It adds no fields to CombatThreat.
	 */
	class __declspec(novtable) CombatThreatProjectile :
		public CombatThreat  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::CombatThreatProjectile };
		static constexpr auto VTABLE{ VTABLE::CombatThreatProjectile };
	};
	static_assert(sizeof(CombatThreatProjectile) == 0x70);

	/**
	 * Keeps an actor's actions disabled while it lives: the constructor (1.10.163 844089) takes the actor's handle and
	 * sets bits 0x300000 of its flags at 0x43C, the destructor (312018) clears them. 0x18 on every runtime (allocation).
	 */
	class __declspec(novtable) CombatDisableActionController :
		public CombatObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::CombatDisableActionController };
		static constexpr auto VTABLE{ VTABLE::CombatDisableActionController };

		// members
		ActorHandle actor;  // 10
	};
	static_assert(sizeof(CombatDisableActionController) == 0x18);
}
