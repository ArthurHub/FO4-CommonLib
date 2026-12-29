#pragma once

#include "RE/Bethesda/BGSBodyPartDefs.h"
#include "RE/Bethesda/BGSInventoryItem.h"
#include "RE/Bethesda/BGSWorldLocation.h"
#include "RE/Bethesda/BSContainer.h"
#include "RE/Bethesda/BSFixedString.h"
#include "RE/Bethesda/BSModelDB.h"
#include "RE/Bethesda/BSPointerHandle.h"
#include "RE/Bethesda/BSSoundHandle.h"
#include "RE/Bethesda/BSStringT.h"
#include "RE/Bethesda/BSTArray.h"
#include "RE/Bethesda/BSTEvent.h"
#include "RE/Bethesda/BSTSmartPointer.h"
#include "RE/Bethesda/MemoryManager.h"
#include "RE/Bethesda/TESForms.h"
#include "RE/Bethesda/UserEvents.h"
#include "RE/Havok/hknpBodyId.h"
#include "RE/Havok/hknpClosestUniqueBodyIdHitCollector.h"
#include "RE/NetImmerse/NiMatrix3.h"
#include "RE/NetImmerse/NiPoint.h"
#include "RE/NetImmerse/NiRefObject.h"

namespace RE::BSProceduralGeometry::BendableSpline
{
	struct GenerationParams;
}

namespace RE
{
	enum class COMBAT_WEAPON_TYPE : std::int32_t;

	class BGSInventoryItem;

	class EffectItem;
	class MagicItem;
	class BGSExplosion;
	class RefrInteraction;
	struct SpawnExplosionData;
	struct CALCED_OBJECT;
	class BGSOutfit;
	class TESFile;

	class TESWorldSpace;
	class TESObjectCELL;

	enum class BIPED_OBJECT;
	enum class IO_TASK_PRIORITY;

	namespace MagicSystem
	{
		enum class CastingSource;
	}

	namespace BGSBodyPartDefs
	{
		enum class LIMB_ENUM;
	}

	class ActorCause;
	class BGSAnimationSequencer;
	class BGSDecalGroup;
	class BGSInventoryList;
	class BGSObjectInstance;
	class BGSObjectInstanceExtra;
	class BSAnimationGraphChannel;
	class BSAnimationGraphManager;
	class BSFaceGenNiNode;
	class BShkbAnimationGraph;
	class DialogueResponse;
	class Hazard;
	class hkVector4f;
	class MagicCaster;
	class MagicTarget;
	class ModelReferenceEffect;
	class NiAVObject;
	class NiLight;
	class NiNode;
	class NiTransform;
	class NonActorMagicCaster;
	class ShaderReferenceEffect;
	class SimpleAnimationGraphManagerLoadingTask;
	class TargetEntry;
	class TBO_InstanceData;
	class TrapData;
	class TrapEntry;
	class WeaponAnimationGraphManagerHolder;

	struct BSActiveGraphIfInactiveEvent;
	struct BSAnimationGraphEvent;
	struct BSAnimationUpdateData;
	struct MapMarkerData;

	namespace ActorValueEvents
	{
		struct ActorValueChangedEvent
		{
		public:
			// members
			const ActorValueInfo& actorValue;  // 00
			TESObjectREFR*        owner;       // 08
		};
		static_assert(sizeof(ActorValueChangedEvent) == 0x10);
	}

	namespace BGSInventoryListEvent
	{
		enum class Type
		{
			kAddStack,
			kChangedStack,
			kAddNewItem,
			kRemoveItem,
			kClear,
			UpdateWeight
		};

		struct Event
		{
		public:
			// members
			REX::EnumSet<Type, std::uint16_t> changeType;   // 00
			ObjectRefHandle                   owner;        // 04
			TESBoundObject*                   objAffected;  // 08
			std::uint32_t                     count;        // 10
			std::uint32_t                     stackID;      // 14
		};
		static_assert(sizeof(Event) == 0x18);
	}

	enum class ITEM_REMOVE_REASON
	{
		kNone = 0,
		kStealing = 1,
		kSelling = 2,
		KDropping = 3,
		kStoreContainer = 4,
		kStoreTeammate = 5
	};

	enum class RESET_3D_FLAGS
	{
		kModel = 1u << 0,
		kSkin = 1u << 1,
		kHead = 1u << 2,
		kFace = 1u << 3,
		kScale = 1u << 4,
		kSkeleton = 1u << 5,
		kInitDefault = 1u << 6,
		kSkyCellSkin = 1u << 7,
		kHavok = 1u << 8,
		kDontAddOutfit = 1u << 9,
		kKeepHead = 1u << 10,
		kDismemberment = 1u << 11
	};

	// The inherited refCount is shared with the object's handle: bits 0-9 are the count that DecRefCount and
	// QRefCount mask for, bit 10 says that the object has a handle, and bits 11-31 hold its index - the handle
	// lookup checks it with `mov ecx, [rax + 0x28]; shr ecx, 0xB; cmp ecx, <index from the handle>`.
	//
	// So a reference taken and never given back is not merely a leak. Increments run over the whole field:
	// 1024 of them carry out of the count into bit 10, and 2048 increment the handle index, after which
	// the object fails its own identity check - lookups against it return nothing, and the game dies in
	// Actor::~Actor with nothing of the mod's on the stack. Resolve a handle, read from it, and release it;
	// BSPointerHandleManagerInterface::GetSmartPointer hands back a counted reference for you to own.
	class __declspec(novtable) BSHandleRefObject :
		public NiRefObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSHandleRefObject };
		static constexpr auto VTABLE{ VTABLE::BSHandleRefObject };

		std::uint32_t DecRefCount()
		{
			stl::atomic_ref myRefCount{ refCount };
			const auto      newRefCount = --myRefCount & 0x3FF;
			if (newRefCount == 0) {
				DeleteThis();
			}
			return newRefCount;
		}

		void IncRefCount()
		{
			stl::atomic_ref myRefCount{ refCount };
			++myRefCount;
		}

		[[nodiscard]] std::uint32_t QRefCount() const noexcept { return refCount & 0x3FF; }
	};
	static_assert(sizeof(BSHandleRefObject) == 0x10);

	class __declspec(novtable) IAnimationGraphManagerHolder
	{
	public:
		static constexpr auto RTTI{ RTTI::IAnimationGraphManagerHolder };
		static constexpr auto VTABLE{ VTABLE::IAnimationGraphManagerHolder };

		virtual ~IAnimationGraphManagerHolder() = default;  // 00

		// add
		virtual bool          NotifyAnimationGraphImpl(const BSFixedString& a_eventName);                                                                                                                                                     // 01
		virtual void          EventSuccessfullyProcessed() { return; }                                                                                                                                                                        // 02
		virtual void          ModifyInitialAnimationStateImpl(const bool) { return; }                                                                                                                                                         // 03
		virtual bool          GetAnimationGraphManagerImpl(BSTSmartPointer<BSAnimationGraphManager>& a_animGraphMgr) const = 0;                                                                                                               // 04
		virtual bool          SetAnimationGraphManagerImpl(const BSTSmartPointer<BSAnimationGraphManager>& a_animGraphMgr) = 0;                                                                                                               // 05
		virtual bool          PopulateGraphNodesToTarget([[maybe_unused]] BSScrapArray<NiAVObject*>& a_nodesToAnimate) const { return false; }                                                                                                // 06
		virtual bool          ConstructAnimationGraph(BSTSmartPointer<BShkbAnimationGraph>& a_animGraph) = 0;                                                                                                                                 // 07
		virtual bool          InitializeAnimationGraphVariables([[maybe_unused]] const BSTSmartPointer<BShkbAnimationGraph>& a_newGraph) const { return true; }                                                                               // 08
		virtual bool          SetupAnimEventSinks([[maybe_unused]] const BSTSmartPointer<BShkbAnimationGraph>& a_newGraph) { return true; }                                                                                                   // 09
		virtual void          DoFailedToLoadGraph() const { return; }                                                                                                                                                                         // 0A
		virtual bool          CreateAnimationChannels([[maybe_unused]] BSScrapArray<BSTSmartPointer<BSAnimationGraphChannel>>& a_channels) { return false; }                                                                                  // 0B
		virtual void          PostCreateAnimationGraphManager([[maybe_unused]] BSTSmartPointer<BSAnimationGraphManager>& a_animGraphMgr) { return; }                                                                                          // 0C
		virtual void          PostChangeAnimationManager([[maybe_unused]] const BSTSmartPointer<BSAnimationGraphManager>& a_newAnimGraphMgr, [[maybe_unused]] const BSTSmartPointer<BSAnimationGraphManager>& a_oldAnimGraphMgr) { return; }  // 0D
		virtual bool          ShouldUpdateAnimation() { return true; }                                                                                                                                                                        // 0E
		virtual std::uint32_t GetGraphVariableCacheSize() const { return 0; }                                                                                                                                                                 // 0F
		// MSVC lays overloads out in the reverse of their order here, which is the game's
		virtual bool GetGraphVariableImpl([[maybe_unused]] std::uint32_t a_graphVarID, [[maybe_unused]] std::int32_t& a_out) const { return false; }     // 12
		virtual bool GetGraphVariableImpl([[maybe_unused]] std::uint32_t a_graphVarID, [[maybe_unused]] bool& a_out) const { return false; }             // 11
		virtual bool GetGraphVariableImpl([[maybe_unused]] std::uint32_t a_graphVarID, [[maybe_unused]] float& a_out) const { return false; }            // 10
		virtual bool GetGraphVariableImplFloat(const BSFixedString& a_variable, float& a_out) const;                                                     // 13
		virtual bool GetGraphVariableImplInt(const BSFixedString& a_variable, std::int32_t& a_out) const;                                                // 14
		virtual bool GetGraphVariableImplBool(const BSFixedString& a_variable, bool& a_out) const;                                                       // 15
		virtual void PreUpdateAnimationGraphManager([[maybe_unused]] const BSTSmartPointer<BSAnimationGraphManager>& a_animGraphMgr) const { return; }   // 16
		virtual void PostUpdateAnimationGraphManager([[maybe_unused]] const BSTSmartPointer<BSAnimationGraphManager>& a_animGraphMgr) const { return; }  // 17
		virtual void PreLoadAnimationGraphManager([[maybe_unused]] const BSTSmartPointer<BSAnimationGraphManager>& a_animGraphMgr) { return; }           // 18
		virtual void PostLoadAnimationGraphManager([[maybe_unused]] const BSTSmartPointer<BSAnimationGraphManager>& a_animGraphMgr) { return; }          // 19

		bool SetGraphVariableBool(const BSFixedString& a_variable, bool a_var)
		{
			using func_t = decltype(&IAnimationGraphManagerHolder::SetGraphVariableBool);
			static REL::Relocation<func_t> func{ REL::RelocationID(1437197, 2214543) };
			return func(this, a_variable, a_var);
		};

		bool SetGraphVariableFloat(const BSFixedString& a_variable, float a_var)
		{
			using func_t = decltype(&IAnimationGraphManagerHolder::SetGraphVariableFloat);
			static REL::Relocation<func_t> func{ REL::RelocationID(27400, 2214545) };
			return func(this, a_variable, a_var);
		};

		bool SetGraphVariableInt(const BSFixedString& a_variable, int a_var)
		{
			using func_t = decltype(&IAnimationGraphManagerHolder::SetGraphVariableInt);
			static REL::Relocation<func_t> func{ REL::RelocationID(732926, 2214544) };
			return func(this, a_variable, a_var);
		};

		bool RevertAnimationGraphManager(bool a_performModifyInitialAnimationStateC = true)
		{
			using func_t = decltype(&IAnimationGraphManagerHolder::RevertAnimationGraphManager);
			static REL::Relocation<func_t> func{ REL::RelocationID(41382, 2214541) };
			return func(this, a_performModifyInitialAnimationStateC);
		}

		[[nodiscard]] bool HasAnimationGraphManager() const;

		// Updates the holder's graph manager by a_delta seconds, between the Pre- and PostUpdateAnimationGraphManager
		// virtuals. False when ShouldUpdateAnimation says no or there is no manager.
		bool UpdateAnimationGraphManager(float a_delta)
		{
			using func_t = bool (IAnimationGraphManagerHolder::*)(float);
			static REL::Relocation<func_t> func{ REL::RelocationID(973903, 2214535) };  // VR: tested
			return func(this, a_delta);
		}

		/**
		 * The same update with the caller's own update data.
		 */
		[[nodiscard]] bool UpdateAnimationGraphManager(BSAnimationUpdateData& a_data)
		{
			using func_t = bool (IAnimationGraphManagerHolder::*)(BSAnimationUpdateData&);
			static REL::Relocation<func_t> func{ REL::RelocationID(1492656, 2214536) };  // VR: checked
			return func(this, a_data);
		}

		/**
		 * Loads a behavior project and makes the holder's graph manager from it; false when it didn't.
		 */
		[[nodiscard]] bool CreateAnimationGraphManager(const char* a_projectName)
		{
			using func_t = decltype(&IAnimationGraphManagerHolder::CreateAnimationGraphManager);
			static REL::Relocation<func_t> func{ REL::RelocationID(532453, 2214553) };  // VR: tested
			return func(this, a_projectName);
		}

		/**
		 * Makes the holder's graph move the nodes under a_root. False without a manager, for one that hasn't exactly one graph, and when the
		 * graph moves another root already.
		 */
		[[nodiscard]] bool SetAnimationGraphTargets(NiAVObject& a_root, bool a_mapBones)
		{
			using func_t = decltype(&IAnimationGraphManagerHolder::SetAnimationGraphTargets);
			static REL::Relocation<func_t> func{ REL::RelocationID(1340816, 2214556) };  // VR: tested
			return func(this, a_root, a_mapBones);
		}
	};
	static_assert(sizeof(IAnimationGraphManagerHolder) == 0x8);

	class __declspec(novtable) SimpleAnimationGraphManagerHolder :
		public IAnimationGraphManagerHolder
	{
	public:
		static constexpr auto RTTI{ RTTI::SimpleAnimationGraphManagerHolder };
		static constexpr auto VTABLE{ VTABLE::SimpleAnimationGraphManagerHolder };

		virtual ~SimpleAnimationGraphManagerHolder() = default;  // 00

		// add
		virtual void BackgroundTaskFinishedLoading() { return; }  // 01

		// Makes one in a_storage (0x18 bytes, 8-aligned) with the engine's constructor; the class is abstract here.
		// Undo it with Destruct, which leaves the storage to its owner.
		static SimpleAnimationGraphManagerHolder* Construct(void* a_storage)
		{
			using func_t = SimpleAnimationGraphManagerHolder* (*)(void*);
			static REL::Relocation<func_t> func{ REL::RelocationID(705730, 2214626) };  // VR: tested
			return func(a_storage);
		}

		// The engine's destructor, without freeing the memory: releases the manager and the loading task.
		void Destruct()
		{
			using func_t = void (*)(SimpleAnimationGraphManagerHolder*);
			static REL::Relocation<func_t> func{ REL::RelocationID(877940, 2214627) };  // VR: tested
			return func(this);
		}

		// Starts loading a manager for the behavior projects (TESObjectREFR::PopulateGraphProjectsToLoad gives a
		// reference's) on a background task. False when a_projects is empty or the task wasn't made.
		bool CreateBackgroundSimpleManager(BSScrapArray<BSStaticStringT<260>>& a_projects, IO_TASK_PRIORITY a_priority)
		{
			using func_t = decltype(&SimpleAnimationGraphManagerHolder::CreateBackgroundSimpleManager);
			static REL::Relocation<func_t> func{ REL::RelocationID(80085, 2214628) };  // VR: tested
			return func(this, a_projects, a_priority);
		}

		// True when no loading task is left or it has finished; animationGraphManager is set then if it loaded.
		[[nodiscard]] bool IsAnimationLoadingComplete()
		{
			using func_t = decltype(&SimpleAnimationGraphManagerHolder::IsAnimationLoadingComplete);
			static REL::Relocation<func_t> func{ REL::RelocationID(1275535, 2214631) };  // VR: tested
			return func(this);
		}

		// members
		BSTSmartPointer<BSAnimationGraphManager>          animationGraphManager;  // 08
		NiPointer<SimpleAnimationGraphManagerLoadingTask> loadingTask;            // 10
	};
	static_assert(sizeof(SimpleAnimationGraphManagerHolder) == 0x18);

	// The animation graph of an equipped weapon (BIPOBJECT::objectGraphManager), and who carries it.
	class __declspec(novtable) WeaponAnimationGraphManagerHolder :
		public IAnimationGraphManagerHolder,         // 00
		public BSTEventSink<BSAnimationGraphEvent>,  // 08
		public BSIntrusiveRefCounted                 // 10
	{
	public:
		static constexpr auto RTTI{ RTTI::WeaponAnimationGraphManagerHolder };
		static constexpr auto VTABLE{ VTABLE::WeaponAnimationGraphManagerHolder };

		virtual ~WeaponAnimationGraphManagerHolder() = default;  // 00

		// add
		virtual void SetManagerAsDependent(IAnimationGraphManagerHolder& a_holder);    // 1A
		virtual void DetachWeaponManagerImpl(IAnimationGraphManagerHolder& a_holder);  // 1B

		// members
		BSTSmartPointer<BSAnimationGraphManager> animationGraphManager;  // 18
		ObjectRefHandle                          owner;                  // 20
	};
	static_assert(sizeof(WeaponAnimationGraphManagerHolder) == 0x28);

	class BGSEquipIndex
	{
	public:
		~BGSEquipIndex() noexcept {}  // NOLINT(modernize-use-equals-default)

		/**
		 * The index the engine takes where nothing says another: 0, the right hand.
		 */
		[[nodiscard]] static BGSEquipIndex& GetDefault()
		{
			static REL::Relocation<BGSEquipIndex*> data{ REL::VariantID(1148511, 2690436, 0x59444C8, 4797725) };  // VR: tested
			return *data;
		}

		// members
		std::uint32_t index;  // 0
	};
	static_assert(sizeof(BGSEquipIndex) == 0x4);

	struct SubgraphIdentifier
	{
	public:
		// members
		std::size_t identifier;  // 0
	};
	static_assert(sizeof(SubgraphIdentifier) == 0x8);

	struct BGSBehaviorRootData
	{
	public:
		// members
		BSFixedString      idleManagerRootToUse;  // 00
		BSFixedString      behaviorRootFilename;  // 08
		SubgraphIdentifier identifier;            // 10
		bool               firstPerson;           // 18
	};
	static_assert(sizeof(BGSBehaviorRootData) == 0x20);

	class BGSObjectInstance
	{
	public:
		BGSObjectInstance(TESForm* a_object, TBO_InstanceData* a_instanceData)
		{
			ctor(a_object, a_instanceData);
		}

		/**
		 * Writes the instance to a save: the object's form ID, then the index of instanceData's stack in a_owner's
		 * inventory (4 bytes, -1 without instance data, owner or such a stack; a missing stack logs a save warning).
		 * a_unk isn't read.
		 */
		void SaveGame(BGSSaveGameBuffer* a_buffer, TESObjectREFR* a_owner, bool a_unk) const
		{
			using func_t = void (BGSObjectInstance::*)(BGSSaveGameBuffer*, TESObjectREFR*, bool) const;
			static REL::Relocation<func_t> func{ REL::RelocationID(191013, 2197568) };  // VR: tested
			return func(this, a_buffer, a_owner, a_unk);
		}

		/**
		 * SaveGame with the reference of a_owner (none when it doesn't resolve).
		 */
		void SaveGame(BGSSaveGameBuffer* a_buffer, const ObjectRefHandle& a_owner) const
		{
			using func_t = void (BGSObjectInstance::*)(BGSSaveGameBuffer*, const ObjectRefHandle&) const;
			static REL::Relocation<func_t> func{ REL::RelocationID(1081914, 2197566) };  // VR: tested
			return func(this, a_buffer, a_owner);
		}

		/**
		 * SaveGame with the form buffer's reference (BGSSaveGameBuffer::GetReference) as the owner.
		 */
		void SaveGame(BGSSaveFormBuffer* a_buffer) const
		{
			using func_t = void (BGSObjectInstance::*)(BGSSaveFormBuffer*) const;
			static REL::Relocation<func_t> func{ REL::RelocationID(1292918, 2197570) };  // VR: tested
			return func(this, a_buffer);
		}

		/**
		 * Reads what SaveGame wrote: object becomes the saved form (null when it is gone); with a stack index and
		 * a_owner, instanceData becomes that stack's instance data in a_owner's inventory (a missing one logs a warning).
		 */
		void LoadGame(BGSLoadGameBuffer* a_buffer, TESObjectREFR* a_owner)
		{
			using func_t = void (BGSObjectInstance::*)(BGSLoadGameBuffer*, TESObjectREFR*);
			static REL::Relocation<func_t> func{ REL::RelocationID(83780, 2197569) };  // VR: tested
			return func(this, a_buffer, a_owner);
		}

		/**
		 * LoadGame with the reference of a_owner (none when it doesn't resolve).
		 */
		void LoadGame(BGSLoadGameBuffer* a_buffer, const ObjectRefHandle& a_owner)
		{
			using func_t = void (BGSObjectInstance::*)(BGSLoadGameBuffer*, const ObjectRefHandle&);
			static REL::Relocation<func_t> func{ REL::RelocationID(1427217, 2197567) };  // VR: tested
			return func(this, a_buffer, a_owner);
		}

		/**
		 * LoadGame with the reference of the form being loaded (BGSLoadFormData::GetReference) as the owner.
		 */
		void LoadGame(BGSLoadFormBuffer* a_buffer)
		{
			using func_t = void (BGSObjectInstance::*)(BGSLoadFormBuffer*);
			static REL::Relocation<func_t> func{ REL::RelocationID(1465849, 2197571) };  // VR: checked
			return func(this, a_buffer);
		}

		// members
		TESForm*                          object{ nullptr };  // 00
		BSTSmartPointer<TBO_InstanceData> instanceData;       // 08

	private:
		BGSObjectInstance* ctor(TESForm* a_object, TBO_InstanceData* a_instanceData)
		{
			using func_t = decltype(&BGSObjectInstance::ctor);
			static REL::Relocation<func_t> func{ REL::RelocationID(1095748, 2197563) };
			return func(this, a_object, a_instanceData);
		}
	};
	static_assert(sizeof(BGSObjectInstance) == 0x10);

	template <class T>
	class BGSObjectInstanceT :
		public BGSObjectInstance
	{
	public:
		BGSObjectInstanceT(T* a_object, TBO_InstanceData* a_instanceData) :
			BGSObjectInstance(a_object, a_instanceData)
		{
		}
	};

	struct OBJ_REFR
	{
	public:
		// members
		NiPoint3A       angle;            // 00
		NiPoint3A       location;         // 10
		TESBoundObject* objectReference;  // 20
	};
	static_assert(sizeof(OBJ_REFR) == 0x30);

	struct LOADED_REF_DATA
	{
	public:
		// f4sevr-port: SDK GameReferences.h declares only `kFlag_PhysicsInitialized = 1`
		// on this `flags` field. FO4-CommonLib had the field but no named bits.
		enum LoadedDataFlags : std::uint16_t
		{
			kLoadedDataFlag_PhysicsInitialized = 1u << 0,
		};

		// members
		void*                 handleList;           // 00 - TODO
		NiPointer<NiAVObject> data3D;               // 08
		TESWaterForm*         currentWaterType;     // 10
		float                 relevantWaterHeight;  // 18
		float                 cachedRadius;         // 1C
		std::uint16_t         flags;                // 20
		std::int16_t          underwaterCount;      // 22
	};
	static_assert(sizeof(LOADED_REF_DATA) == 0x28);

	class BGSInventoryList :
		public BSTEventSource<BGSInventoryListEvent::Event>  // 00
	{
	public:
		class InventoryWeightFunctor;
		BGSInventoryList(const TESContainer* a_container, ObjectRefHandle a_owner)
		{
			auto native_handle = a_owner.native_handle();
			ctor(a_container, &native_handle);
		}

		F4_HEAP_REDEFINE_NEW(BGSInventoryList)

		[[nodiscard]] static bool StandardObjectCompareCallbackFn(TESBoundObject* a_lhs, TESBoundObject* a_rhs)
		{
			return a_lhs == a_rhs;
		}

		// Adds to the list alone, which keeps a_extra. That must not be null: `new ExtraDataList()` for a plain item.
		// a_flags are Stack::Flag's. TESObjectREFR::AddInventoryItem is the whole of adding an item.
		void AddItem(TESBoundObject* a_object, std::uint32_t a_count, ExtraDataList* a_extra, std::uint16_t a_flags = 0)
		{
			using func_t = void (*)(BGSInventoryList*, TESBoundObject*, std::uint32_t, ExtraDataList*, std::uint16_t);
			static REL::Relocation<func_t> func{ REL::RelocationID(98986, 2194160) };  // VR: tested
			return func(this, a_object, a_count, a_extra, a_flags);
		}

		// Adds a copy of the stack, and gives the count of the stack it went to, before and after.
		void AddItem(TESBoundObject* a_object, const BGSInventoryItem::Stack& a_stack, std::uint32_t* a_oldCount = nullptr, std::uint32_t* a_newCount = nullptr)
		{
			using func_t = void (*)(BGSInventoryList*, TESBoundObject*, const BGSInventoryItem::Stack&, std::uint32_t*, std::uint32_t*);
			static REL::Relocation<func_t> func{ REL::RelocationID(19103, 2194159) };  // VR: tested
			return func(this, a_object, a_stack, a_oldCount, a_newCount);
		}

		// AddItem for a caller that holds rwLock for writing.
		void AddItem_PostLock(TESBoundObject* a_object, const BGSInventoryItem::Stack& a_stack, std::uint32_t* a_oldCount = nullptr, std::uint32_t* a_newCount = nullptr)
		{
			using func_t = decltype(&BGSInventoryList::AddItem_PostLock);
			static REL::Relocation<func_t> func{ REL::RelocationID(564032, 2194191) };  // VR: tested
			return func(this, a_object, a_stack, a_oldCount, a_newCount);
		}

		// Removes every item, equipped ones too, from the list alone.
		void Clear()
		{
			using func_t = decltype(&BGSInventoryList::Clear);
			static REL::Relocation<func_t> func{ REL::RelocationID(1080446, 2194162) };  // VR: tested
			return func(this);
		}

		// Marks a stack as equipped in the owner's slot of a_equipIndex. ActorEquipManager::EquipObject is what equips.
		// a_extra is the stack's own list (BGSInventoryItem::GetExtraDataAt) and must not be null: merging the stacks reads it.
		void EquipItem(TESBoundObject* a_object, std::uint32_t a_count, ExtraDataList* a_extra, BGSEquipIndex a_equipIndex, bool a_locked)
		{
			using func_t = decltype(&BGSInventoryList::EquipItem);
			static REL::Relocation<func_t> func{ REL::RelocationID(348096, 2194166) };  // VR: tested
			return func(this, a_object, a_count, a_extra, a_equipIndex, a_locked);
		}

		void FindAndWriteStackDataForItem(
			TESBoundObject*                            a_object,
			BGSInventoryItem::StackDataCompareFunctor& a_compareFunc,
			BGSInventoryItem::StackDataWriteFunctor&   a_writeFunc,
			bool (*a_objCompFn)(TESBoundObject*, TESBoundObject*) = StandardObjectCompareCallbackFn,
			bool a_alwaysContinue = false)
		{
			using func_t = decltype(&BGSInventoryList::FindAndWriteStackDataForItem);
			static REL::Relocation<func_t> func{ REL::RelocationID(1354005, 2194179) };
			return func(this, a_object, a_compareFunc, a_writeFunc, a_objCompFn, a_alwaysContinue);
		}

		// The object's index in data, -1 when the list has none.
		[[nodiscard]] std::uint32_t FindItemIndex(const TESBoundObject* a_object) const
		{
			using func_t = decltype(&BGSInventoryList::FindItemIndex);
			static REL::Relocation<func_t> func{ REL::RelocationID(2111, 2194165) };  // VR: tested
			return func(this, a_object);
		}

		// DOES NOT LOCK
		void ForEachStack(
			std::function<bool(BGSInventoryItem&)>                           a_filter,   // return true to iterate stacks
			std::function<bool(BGSInventoryItem&, BGSInventoryItem::Stack&)> a_continue  // return false to return control from function
		)
		{
			for (auto& elem : data) {
				if (a_filter(elem)) {
					for (auto stack = elem.stackData.get(); stack; stack = stack->nextStack.get()) {
						if (!a_continue(elem, *stack)) {
							return;
						}
					}
				}
			}
		}

		// How many of the object the list has, over all its stacks.
		[[nodiscard]] std::uint32_t GetCount(const TESBoundObject* a_object) const
		{
			using func_t = decltype(&BGSInventoryList::GetCount);
			static REL::Relocation<func_t> func{ REL::RelocationID(894081, 2194163) };  // VR: tested
			return func(this, a_object);
		}

		// How many of them a quest holds.
		[[nodiscard]] std::uint32_t GetQuestItemCount(const TESBoundObject* a_object) const
		{
			using func_t = decltype(&BGSInventoryList::GetQuestItemCount);
			static REL::Relocation<func_t> func{ REL::RelocationID(800903, 2194164) };  // VR: tested
			return func(this, a_object);
		}

		// Takes a_count off a stack, and drops the item with its last stack. Returns how many it took. It doesn't lock the
		// list: hold rwLock for writing.
		std::uint32_t RemoveFromItem(TESBoundObject* a_object, std::uint32_t a_stackID, std::uint32_t a_count, bool a_manualMerge = false)
		{
			using func_t = decltype(&BGSInventoryList::RemoveFromItem);
			static REL::Relocation<func_t> func{ REL::VariantID(400062, 2194169, 0x1B4010) };  // VR: tested
			return func(this, a_object, a_stackID, a_count, a_manualMerge);
		}

		void BuildFromContainer(const TESContainer* a_container)
		{
			using func_t = decltype(&BGSInventoryList::BuildFromContainer);
			static REL::Relocation<func_t> func{ REL::RelocationID(551792, 2194158) };
			return func(this, a_container);
		}

		/**
		 * The display name of stack a_stackID of a_object's first item that gives one, null when none does. Takes the
		 * list's read lock.
		 */
		[[nodiscard]] const char* GetDisplayFullName(TESBoundObject* a_object, std::uint32_t a_stackID)
		{
			using func_t = decltype(&BGSInventoryList::GetDisplayFullName);
			static REL::Relocation<func_t> func{ REL::RelocationID(849679, 2194176) };  // VR: tested
			return func(this, a_object, a_stackID);
		}

		/**
		 * The time left (ExtraTimeLeft) of the first equipped light after adding a_delta to it; -1 when no light is
		 * equipped.
		 */
		float ModTorchTimer(float a_delta)
		{
			using func_t = decltype(&BGSInventoryList::ModTorchTimer);
			static REL::Relocation<func_t> func{ REL::RelocationID(1315876, 2194174) };  // VR: tested
			return func(this, a_delta);
		}

		/**
		 * Clears kInvShouldEquip on every stack and appends (item index, stack index) to a_toEquip for each of those
		 * stacks that isn't equipped.
		 */
		void ProcessShouldEquipItems(BSScrapArray<BSTTuple<std::uint32_t, std::uint32_t>>& a_toEquip)
		{
			using func_t = decltype(&BGSInventoryList::ProcessShouldEquipItems);
			static REL::Relocation<func_t> func{ REL::RelocationID(1118634, 2194168) };  // VR: verified
			return func(this, a_toEquip);
		}

		/**
		 * The enchantment and poison a strike with a_weapon applies, from its stacks (a ProcessWeaponStrikeMagicFunctor);
		 * each null when there is none.
		 */
		void ProcessWeaponStrikeMagic(TESBoundObject* a_weapon, EnchantmentItem*& a_enchantment, AlchemyItem*& a_poison)
		{
			using func_t = decltype(&BGSInventoryList::ProcessWeaponStrikeMagic);
			static REL::Relocation<func_t> func{ REL::VariantID(158844, 2194175, 0x1B4570) };  // VR: tested
			return func(this, a_weapon, a_enchantment, a_poison);
		}

		/**
		 * Drops every stack whose extra data has kLevelItem (a leveled list's item), and an item with all its stacks.
		 */
		void RemoveDefaultLeveledItems()
		{
			using func_t = decltype(&BGSInventoryList::RemoveDefaultLeveledItems);
			static REL::Relocation<func_t> func{ REL::RelocationID(13019, 2194171) };  // VR: verified
			return func(this);
		}

		/**
		 * Drops the item at a_index of data, sends the kRemoveItem event and updates BGSInventoryInterface's handles.
		 * Takes the list's write lock.
		 */
		void RemoveItem(std::uint32_t a_index)
		{
			using func_t = decltype(&BGSInventoryList::RemoveItem);
			static REL::Relocation<func_t> func{ REL::RelocationID(1189168, 2194190) };  // VR: tested
			return func(this, a_index);
		}

		/**
		 * Drops every stack that didn't come from a quest alias (no kFromAlias, and no original reference with an
		 * ExtraAliasInstanceArray), and an item with all its stacks.
		 */
		void RemoveNonAliasItems()
		{
			using func_t = decltype(&BGSInventoryList::RemoveNonAliasItems);
			static REL::Relocation<func_t> func{ REL::RelocationID(891020, 2194172) };  // VR: tested
			return func(this);
		}

		/**
		 * Takes a_alias off the stacks whose original reference is a_ref (the first item that has one).
		 */
		void RemoveQuestAlias(const ObjectRefHandle& a_ref, BGSRefAlias& a_alias)
		{
			using func_t = decltype(&BGSInventoryList::RemoveQuestAlias);
			static REL::Relocation<func_t> func{ REL::RelocationID(232222, 2194189) };  // VR: tested
			return func(this, a_ref, a_alias);
		}

		/**
		 * Drops every stack flagged kTemporary, and an item with all its stacks. Not on 1.10.984 and later: the
		 * function is there but has no Address Library ID.
		 */
		void RemoveTemporaryItems()
		{
			using func_t = decltype(&BGSInventoryList::RemoveTemporaryItems);
			static REL::Relocation<func_t> func{ REL::VariantID(718611, 0, 0x1B42D0) };  // VR: tested
			return func(this);
		}

		/**
		 * BGSInventoryItem::SetEquipStateLocked on a_object's item. Takes the list's read lock.
		 */
		void SetEquipStateLocked(TESBoundObject* a_object, bool a_locked)
		{
			using func_t = decltype(&BGSInventoryList::SetEquipStateLocked);
			static REL::Relocation<func_t> func{ REL::VariantID(334496, 2194167, 0x1B3E40) };  // VR: tested
			return func(this, a_object, a_locked);
		}

		/**
		 * Makes a_ref the original reference (ExtraDataList::SetOriginalReferenceExtra) of the stacks of a_object's items
		 * (every item's for null) that have none, or of all of them with a_overwrite. Takes the list's read lock.
		 */
		void SetItemOriginalReference(const ObjectRefHandle& a_ref, bool a_overwrite, TESForm* a_object)
		{
			using func_t = decltype(&BGSInventoryList::SetItemOriginalReference);
			static REL::Relocation<func_t> func{ REL::VariantID(1233504, 2194184, 0x1B4B00) };  // VR: tested
			return func(this, a_ref, a_overwrite, a_object);
		}

		/**
		 * Gives stack a_stackID of a_object's item the owner a_owner (a SetItemOwnershipFunctor, which splits stacks).
		 */
		void SetItemOwnership(TESBoundObject* a_object, std::uint32_t a_stackID, TESForm* a_owner)
		{
			using func_t = decltype(&BGSInventoryList::SetItemOwnership);
			static REL::Relocation<func_t> func{ REL::VariantID(448891, 2194183, 0x1B4A70) };  // VR: tested
			return func(this, a_object, a_stackID, a_owner);
		}

		/**
		* Adds a whole inventory item (its object and stacks) to the list.
		*/
		void AddItem(BGSInventoryItem& a_item)
		{
			using func_t = void (BGSInventoryList::*)(BGSInventoryItem&);
			static REL::Relocation<func_t> func{ REL::RelocationID(29892, 2194161) };  // VR: checked
			return func(this, a_item);
		}

		using StackPredicate_t = bool (*)(BGSInventoryItem::Stack*);

		/**
		 * Removes every stack a_predicate says yes to, and the items left with none, from the list alone; under rwLock, for writing,
		 * so a_predicate must not touch the inventory.
		 */
		void RemoveStacksIf(StackPredicate_t a_predicate)
		{
			using func_t = decltype(&BGSInventoryList::RemoveStacksIf);
			static REL::Relocation<func_t> func{ REL::VariantID(652694, 2194170, 0x1B4100) };  // VR: tested
			return func(this, a_predicate);
		}

		/**
		 * Has the next question for the list's weight count it again.
		 */
		void SetCachedWeightDirty()
		{
			using func_t = decltype(&BGSInventoryList::SetCachedWeightDirty);
			static REL::Relocation<func_t> func{ REL::RelocationID(715607, 2194182) };  // VR: tested
			return func(this);
		}

		// members
		BSTArray<BGSInventoryItem> data;          // 58
		float                      cachedWeight;  // 70
		ObjectRefHandle            owner;         // 74
		BSReadWriteLock            rwLock;        // 78

	private:
		void ctor(const TESContainer* a_container, std::uint32_t* a_owner)
		{
			using func_t = decltype(&BGSInventoryList::ctor);
			static REL::Relocation<func_t> func{ REL::RelocationID(845050, 2194153) };
			return func(this, a_container, a_owner);
		}
	};
	static_assert(sizeof(BGSInventoryList) == 0x80);

	// The slots of an actor's worn gear: an index up to kFX is the Creation Kit's biped slot less 30
	enum class BIPED_OBJECT
	{
		kNone = static_cast<std::underlying_type_t<BIPED_OBJECT>>(-1),

		kHairTop = 0,
		kHairLong = 1,
		kFaceGenHead = 2,
		kBody = 3,
		kLeftHand = 4,
		kRightHand = 5,
		kUnderTorso = 6,
		kUnderLeftArm = 7,
		kUnderRightArm = 8,
		kUnderLeftLeg = 9,
		kUnderRightLeg = 10,
		kAboveTorso = 11,
		kAboveLeftArm = 12,
		kAboveRightArm = 13,
		kAboveLeftLeg = 14,
		kAboveRightLeg = 15,
		kHeadband = 16,
		kEyes = 17,
		kBeard = 18,
		kMouth = 19,
		kNeck = 20,
		kRing = 21,
		kScalp = 22,
		kDecapitation = 23,
		kUnnamed1 = 24,
		kUnnamed2 = 25,
		kUnnamed3 = 26,
		kUnnamed4 = 27,
		kUnnamed5 = 28,
		kShield = 29,
		kPipboy = 30,
		kFX = 31,

		kEditorCount = 32,
		kEditorTotal = kEditorCount,

		kWeaponHand = kEditorCount,
		kWeaponSword,
		kWeaponDagger,
		kWeaponAxe,
		kWeaponMace,
		kWeaponTwoHandMelee,
		kWeaponBow,
		kWeaponStaff,
		kQuiver,
		kWeaponGun,
		kWeaponGrenade,
		kWeaponMine,

		kTotal
	};

	struct BIPOBJECT
	{
	public:
		~BIPOBJECT();

		// members
		BGSObjectInstance       parent;      // 00
		BGSObjectInstanceExtra* modExtra;    // 10
		TESObjectARMA*          armorAddon;  // 18
		// f4sevr-port: refined from TESModel* → BGSModelMaterialSwap* per f4sevr SDK
		// GameFormComponents.h:1441 (named `modelMatSwap` there). BGSModelMaterialSwap
		// inherits TESModel, so existing TESModel-typed access still works through the
		// base; this just exposes the swapForm + colorRemappingIndex fields.
		BGSModelMaterialSwap* part;         // 20
		BGSTextureSet*        skinTexture;  // 28
		NiPointer<NiAVObject> partClone;    // 30
		// RETYPED: was void*, which held the list's first node: read handleList.head where code read handleList.
		BSModelDB::HandleListHead handleList;  // 38
		union
		{
			std::byte                                          spare40;
			BSTSmartPointer<WeaponAnimationGraphManagerHolder> objectGraphManager;
		};  // 40 - TODO
		union
		{
			std::byte                       spare48;
			NiPointer<ModelReferenceEffect> hitEffect;
		};             // 48 - TODO
		bool skinned;  // 50

	private:
		void Dtor()
		{
			using func_t = decltype(&BIPOBJECT::Dtor);
			static REL::Relocation<func_t> func{ REL::RelocationID(765242, 2194330) };
			return func(this);
		}
	};
	static_assert(sizeof(BIPOBJECT) == 0x58);

	class BipedAnim :
		public BSIntrusiveRefCounted  // 0000
	{
	public:
		F4_HEAP_REDEFINE_NEW(BipedAnim);

		/**
		 * As the engine's: every part comes off its reference's 3D before the slots go.
		 */
		~BipedAnim()
		{
			root = nullptr;
			RemoveAllParts();
		}

		[[nodiscard]] BIPOBJECT* GetBipObject(BIPED_OBJECT a_bipedObject) { return std::addressof(object[std::to_underlying(a_bipedObject)]); }

		[[nodiscard]] const BIPOBJECT* GetBipObject(BIPED_OBJECT a_bipedObject) const { return std::addressof(object[std::to_underlying(a_bipedObject)]); }

		// The slot a weapon's 3D goes in at an equip index.
		[[nodiscard]] static BIPED_OBJECT GetBipedObject(TESObjectREFR* a_ref, TESForm* a_form, BGSEquipIndex a_equipIndex)
		{
			using func_t = decltype(&BipedAnim::GetBipedObject);
			static REL::Relocation<func_t> func{ REL::RelocationID(1022008, 2194379) };  // VR: tested
			return func(a_ref, a_form, a_equipIndex);
		}

		/**
		 * Attaches a skinned model (a_objectRoot) under a_parent for a_bipedObject's slot, binding its skin to this
		 * biped's skeleton (the first-person one when a_firstPerson), as F4SE's skin attach does. a_parent may be null:
		 * the engine passes null when it attaches a fade node root's children.
		 */
		NiNode* AttachSkinnedObject(NiNode* a_objectRoot, NiNode* a_parent, BIPED_OBJECT a_bipedObject, bool a_firstPerson)
		{
			using func_t = decltype(&BipedAnim::AttachSkinnedObject);
			static REL::Relocation<func_t> func{ REL::RelocationID(1575810, 2194388) };  // VR: tested
			return func(this, a_objectRoot, a_parent, a_bipedObject, a_firstPerson);
		}

		/**
		 * Loads a_model for a_ref's a_bipedObject slot of a_biped and attaches it under a_parent: the add-on's root,
		 * or null when a_model or a_ref is null or nothing loaded. AttachBipedWeapon's step; the callers keep the
		 * result in a NiPointer.
		 */
		static NiAVObject* LoadAndAttachAddOn(TESModel* a_model, BIPED_OBJECT a_bipedObject, TESObjectREFR* a_ref, BSTSmartPointer<BipedAnim>& a_biped, NiAVObject* a_parent)
		{
			using func_t = decltype(&BipedAnim::LoadAndAttachAddOn);
			static REL::Relocation<func_t> func{ REL::RelocationID(243985, 2194371) };  // VR: checked
			return func(a_model, a_bipedObject, a_ref, a_biped, a_parent);
		}

		// The reference whose biped this is.
		[[nodiscard]] ObjectRefHandle GetRequester() const { return actorRef; }

		[[nodiscard]] NiNode* GetRoot() const { return root; }

		// Takes one slot's 3D off and empties it, as unequipping does. a_queueDetach leaves the detach of the 3D to the task queue.
		void RemovePart(BIPOBJECT* a_part, bool a_queueDetach)
		{
			using func_t = decltype(&BipedAnim::RemovePart);
			static REL::Relocation<func_t> func{ REL::RelocationID(575576, 2194342) };  // VR: tested
			return func(this, a_part, a_queueDetach);
		}

		/**
		 * RemovePart for every slot and every buffered one, with the detach of the 3D left to the task queue. While the game takes
		 * an outfit off a reference, only the buffered ones.
		 */
		void RemoveAllParts()
		{
			using func_t = decltype(&BipedAnim::RemoveAllParts);
			static REL::Relocation<func_t> func{ REL::RelocationID(509763, 2194340) };  // VR: checked
			return func(this);
		}

		// Takes a piece of a biped's 3D out of the scene.
		static void RunBiped3DDetach(const ObjectRefHandle& a_ref, NiAVObject* a_object, bool a_updateGraph)
		{
			using func_t = decltype(&BipedAnim::RunBiped3DDetach);
			static REL::Relocation<func_t> func{ REL::RelocationID(589483, 2194341) };  // VR: tested
			return func(a_ref, a_object, a_updateGraph);
		}

		// Sets a variable of the animation graph of an equipped weapon. False when the slot has no graph; true for a variable the
		// graph lacks as well.
		bool SetObjectGraphVariableInt(BIPED_OBJECT a_bipedObject, const BSFixedString& a_variable, std::int32_t a_value)
		{
			using func_t = decltype(&BipedAnim::SetObjectGraphVariableInt);
			static REL::Relocation<func_t> func{ REL::RelocationID(831035, 2194367) };  // VR: tested
			return func(this, a_bipedObject, a_variable, a_value);
		}

		/**
		* Removes the weapon in a biped slot, with its buffered objects.
		*/
		void RemoveBipedWeapon(BIPED_OBJECT a_slot, bool a_queue3DTasks)
		{
			using func_t = decltype(&BipedAnim::RemoveBipedWeapon);
			static REL::Relocation<func_t> func{ REL::RelocationID(919473, 2194354) };  // VR: tested
			return func(this, a_slot, a_queue3DTasks);
		}

		/**
		 * Loads and attaches the models of the biped's filled slots.
		 */
		void LoadBipedParts()
		{
			using func_t = decltype(&BipedAnim::LoadBipedParts);
			static REL::Relocation<func_t> func{ REL::RelocationID(1115125, 2194348) };  // VR: checked
			return func(this);
		}

		/**
		 * Hides or shows the segments of a skinned part that the armour in other slots covers. a_firstPerson: the first-person model's part,
		 * for which the race's first-person slots count.
		 */
		void HideShowSkinParts(BSTriShape* a_skin, BIPED_OBJECT a_slot, bool a_firstPerson)
		{
			using func_t = decltype(&BipedAnim::HideShowSkinParts);
			static REL::Relocation<func_t> func{ REL::RelocationID(580514, 2194385) };  // VR: checked
			return func(this, a_skin, a_slot, a_firstPerson);
		}

		/**
		 * Hides the extra geometry of the head that a_slot covers.
		 */
		void HideHeadExtraGeometry(BIPED_OBJECT a_slot)
		{
			using func_t = decltype(&BipedAnim::HideHeadExtraGeometry);
			static REL::Relocation<func_t> func{ REL::RelocationID(445574, 2194386) };  // VR: checked
			return func(this, a_slot);
		}

		/**
		 * The slot that holds the requester's shield; null when it wears none.
		 */
		[[nodiscard]] BIPOBJECT* GetShieldObject()
		{
			using func_t = decltype(&BipedAnim::GetShieldObject);
			static REL::Relocation<func_t> func{ REL::RelocationID(965451, 2194364) };  // VR: tested
			return func(this);
		}

		/**
		 * The part in the slot the race names as its body's, or null when no armor is in it.
		 */
		[[nodiscard]] BIPOBJECT* GetBodyObject()
		{
			using func_t = decltype(&BipedAnim::GetBodyObject);
			static REL::Relocation<func_t> func{ REL::VariantID(606377, 2194365, 0x1C9760) };  // VR: tested
			return func(this);
		}

		/**
		 * Gives the 3D of the torch or light held at an equip index, or null.
		 */
		void GetTorchObject(BGSEquipIndex a_equipIndex, NiPointer<NiAVObject>& a_object)
		{
			using func_t = decltype(&BipedAnim::GetTorchObject);
			static REL::Relocation<func_t> func{ REL::RelocationID(367686, 2194363) };  // VR: tested
			return func(this, a_equipIndex, a_object);
		}

		/**
		 * GetBipedObject the other way: index 1 for the slot of a_ref's race's shield, else 0. The form isn't read.
		 */
		[[nodiscard]] static BGSEquipIndex GetBipedObjectEquipIndex(TESObjectREFR* a_ref, TESForm* a_form, BIPED_OBJECT a_bipedObject)
		{
			using func_t = decltype(&BipedAnim::GetBipedObjectEquipIndex);
			static REL::Relocation<func_t> func{ REL::RelocationID(51303, 2194380) };  // VR: checked
			return func(a_ref, a_form, a_bipedObject);
		}

		// members
		NiNode*         root;                                                       // 0008
		BIPOBJECT       object[std::to_underlying(BIPED_OBJECT::kTotal)];           // 0010
		BIPOBJECT       bufferedObjects[std::to_underlying(BIPED_OBJECT::kTotal)];  // 0F30
		ObjectRefHandle actorRef;                                                   // 1E50
	};
	static_assert(sizeof(BipedAnim) == 0x1E58);

	enum class LOCK_LEVEL
	{
		kUnlocked = static_cast<std::underlying_type_t<BIPED_OBJECT>>(-1),
		kEasy = 0,
		kAverage = 1,
		kHard = 2,
		kVeryHard = 3,
		kRequiresKey = 4,
		kInaccessible = 5,
		kTerminal = 6,
		kBarred = 7,
		kChained = 8,
	};

	struct REFR_LOCK
	{
	public:
		// The bits of flags
		enum class Flags : std::uint8_t
		{
			kLocked = 1 << 0,
			kLeveled = 1 << 2
		};

		// The step its level falls in, whether it is locked or not: kLocked in flags says that.
		[[nodiscard]] LOCK_LEVEL GetLockLevel(TESObjectREFR* a_owner)
		{
			using func_t = decltype(&REFR_LOCK::GetLockLevel);
			static REL::Relocation<func_t> func{ REL::RelocationID(782953, 2191018) };  // VR: tested
			return func(this, a_owner);
		}

		void SetLocked(bool a_locked)
		{
			using func_t = decltype(&REFR_LOCK::SetLocked);
			static REL::Relocation<func_t> func{ REL::RelocationID(157617, 2191020) };  // VR: tested
			return func(this, a_locked);
		}

		// The lock's level as a number: its base level, which a leveled lock raises with the level of a_owner's place, 99 at
		// most. A null a_owner takes the player's level, and a lock that needs a key keeps its base level. GetLockLevel gives
		// the step it falls in.
		[[nodiscard]] std::int32_t GetLevel(TESObjectREFR* a_owner)
		{
			using func_t = decltype(&REFR_LOCK::GetLevel);
			static REL::Relocation<func_t> func{ REL::RelocationID(689812, 2191019) };  // VR: verified
			return func(this, a_owner);
		}

		// Whether the player's failed tries broke it, so that it can't be picked again; a perk allows one more.
		[[nodiscard]] bool IsBroken()
		{
			using func_t = decltype(&REFR_LOCK::IsBroken);
			static REL::Relocation<func_t> func{ REL::RelocationID(1034859, 2191021) };  // VR: tested
			return func(this);
		}

		// Whether the player can do nothing with a lock of that level: inaccessible, barred or chained.
		[[nodiscard]] static bool IsInaccessible(LOCK_LEVEL a_level)
		{
			using func_t = decltype(&REFR_LOCK::IsInaccessible);
			static REL::Relocation<func_t> func{ REL::RelocationID(502938, 2191022) };  // VR: tested
			return func(a_level);
		}

		// The step a level as a number falls in, by the game settings of the lock levels; never kUnlocked.
		[[nodiscard]] static LOCK_LEVEL NumericValueToEnum(std::int32_t a_value)
		{
			using func_t = decltype(&REFR_LOCK::NumericValueToEnum);
			static REL::Relocation<func_t> func{ REL::RelocationID(1380232, 2191023) };  // VR: tested
			return func(a_value);
		}

		// members
		std::uint8_t  baseLevel;  // 00
		TESKey*       key;        // 08
		std::uint8_t  flags;      // 10
		std::uint32_t numTries;   // 14
	};
	static_assert(sizeof(REFR_LOCK) == 0x18);

	namespace TESObjectREFRDef
	{
		/**
		 * Visits the reference aliases that hold a reference (TESObjectREFR::ForEachAlias). Visit returns 1 to go on to the
		 * next alias and anything else to stop; the engine compares the whole 32-bit value, so it is not a bool.
		 */
		class IAliasFunctor
		{
		public:
			static constexpr auto RTTI{ RTTI::TESObjectREFRDef__IAliasFunctor };
			static constexpr auto VTABLE{ VTABLE::TESObjectREFRDef__IAliasFunctor };

			virtual ~IAliasFunctor() = default;  // 00

			// add
			virtual std::uint32_t Visit(BGSRefAlias* a_alias) = 0;  // 01
		};
		static_assert(sizeof(IAliasFunctor) == 0x8);

		/**
		 * Visits the references linked to one (ExtraDataList::ForEachLinkedRefChild) with the link's keyword. The game's
		 * functors return 1 to go on, but every runtime's walk visits all children whatever Visit returns.
		 */
		class ILinkedReferenceFunctor
		{
		public:
			static constexpr auto RTTI{ RTTI::TESObjectREFRDef__ILinkedReferenceFunctor };
			static constexpr auto VTABLE{ VTABLE::TESObjectREFRDef__ILinkedReferenceFunctor };

			virtual ~ILinkedReferenceFunctor() = default;  // 00

			// add
			virtual std::uint32_t Visit(BGSKeyword* a_keyword, TESObjectREFR* a_child) = 0;  // 01
		};
		static_assert(sizeof(ILinkedReferenceFunctor) == 0x8);
	}

	class __declspec(novtable) TESObjectREFR :
		public TESForm,                                                  // 000
		public BSHandleRefObject,                                        // 020
		public BSTEventSink<BSActiveGraphIfInactiveEvent>,               // 030
		public BSTEventSink<BSAnimationGraphEvent>,                      // 038
		public BSTEventSink<BGSInventoryListEvent::Event>,               // 040
		public IAnimationGraphManagerHolder,                             // 048
		public IKeywordFormBase,                                         // 050
		public ActorValueOwner,                                          // 058
		public BSTEventSource<ActorValueEvents::ActorValueChangedEvent>  // 060
	{
	public:
		static constexpr auto RTTI{ RTTI::TESObjectREFR };
		static constexpr auto VTABLE{ VTABLE::TESObjectREFR };
		static constexpr auto FORM_ID{ ENUM_FORM_ID::kREFR };

		class HandleOutfitItemsFunctor;

		struct RemoveItemData
		{
		public:
			RemoveItemData(TESForm* a_form, std::int32_t a_count) :
				RemoveItemData(a_form->As<TESBoundObject>(), a_count)
			{}

			RemoveItemData(TESBoundObject* a_object, std::int32_t a_count) :
				object(a_object), count(a_count)
			{}

			// members
			BSTSmallArray<std::uint32_t, 4> stackData;                            // 00
			TESBoundObject*                 object{ nullptr };                    // 20
			std::int32_t                    count{ 0 };                           // 28
			ITEM_REMOVE_REASON              reason{ ITEM_REMOVE_REASON::kNone };  // 2C
			TESObjectREFR*                  a_otherContainer{ nullptr };          // 30
			const NiPoint3*                 dropLoc{ nullptr };                   // 38
			const NiPoint3*                 rotate{ nullptr };                    // 40
		};
		static_assert(sizeof(RemoveItemData) == 0x48);

		F4_HEAP_REDEFINE_NEW(TESObjectREFR);

		// add
		virtual void Predestroy();                         // 4A
		virtual void PreModelLoaderQueueing() { return; }  // 4B
		// MSVC lays overloads out in the reverse of their order here, which is the game's
		virtual bool                   GetEditorLocation(NiPoint3& a_originalLocation, NiPoint3& a_originalAngle, TESForm*& a_locationFormOut, TESForm* a_locationForm);                                                                                                // 4D
		virtual BGSLocation*           GetEditorLocation() const;                                                                                                                                                                                                       // 4C
		virtual bool                   IsTalking() const;                                                                                                                                                                                                               // 4E
		virtual void                   ForceEditorLocation(BGSLocation* a_location);                                                                                                                                                                                    // 4F
		virtual void                   Update3DPosition(bool a_warp);                                                                                                                                                                                                   // 50
		virtual void                   UpdateSoundCallBack(bool a_endSceneAction);                                                                                                                                                                                      // 51
		virtual bool                   SetDialoguewithPlayer(bool a_flag, bool a_forceGreet, TESTopicInfo* a_topicInfo);                                                                                                                                                // 52
		virtual void                   AddDynamicIdleCRC([[maybe_unused]] std::uint32_t a_crc) { return; }                                                                                                                                                              // 53
		virtual void                   GetPreviousDynamicIdleCRCS(std::uint32_t* a_crcs, std::uint32_t a_requestSize) const;                                                                                                                                            // 54
		virtual bool                   GetFullLODRef() const;                                                                                                                                                                                                           // 55
		virtual void                   SetFullLODRef(bool a_val);                                                                                                                                                                                                       // 56
		virtual BGSAnimationSequencer* GetSequencer() const;                                                                                                                                                                                                            // 57
		virtual bool                   QCanUpdateSync() const { return true; }                                                                                                                                                                                          // 58
		virtual bool                   GetAllowPromoteToPersistent() const { return true; }                                                                                                                                                                             // 59
		virtual bool                   DoesFloat() const { return false; }                                                                                                                                                                                              // 5A
		virtual TESPackage*            CheckForCurrentAliasPackage() { return nullptr; }                                                                                                                                                                                // 5B
		virtual BGSScene*              GetCurrentScene() const;                                                                                                                                                                                                         // 5C
		virtual void                   SetCurrentScene(BGSScene* a_scene);                                                                                                                                                                                              // 5D
		virtual bool                   UpdateInDialogue(DialogueResponse* a_response, bool);                                                                                                                                                                            // 5E
		virtual BGSDialogueBranch*     GetExclusiveBranch() const;                                                                                                                                                                                                      // 5F
		virtual void                   SetExclusiveBranch(BGSDialogueBranch* a_exclusiveBranch);                                                                                                                                                                        // 60
		virtual void                   StopCurrentDialogue(bool a_force);                                                                                                                                                                                               // 61
		virtual void                   FadeCurrentDialogue();                                                                                                                                                                                                           // 62
		virtual void                   PauseCurrentDialogue();                                                                                                                                                                                                          // 63
		virtual void                   ResumeCurrentDialogue();                                                                                                                                                                                                         // 64
		virtual void                   SetActorCause(ActorCause* a_actorCause);                                                                                                                                                                                         // 65
		virtual ActorCause*            GetActorCause() const;                                                                                                                                                                                                           // 66
		virtual float                  GetActorWidthOrRefDiameter() const;                                                                                                                                                                                              // 67
		virtual float                  GetActorHeightOrRefBound() const;                                                                                                                                                                                                // 68
		virtual NiPoint3               GetStartingAngle();                                                                                                                                                                                                              // 69
		virtual NiPoint3               GetStartingLocation();                                                                                                                                                                                                           // 6A
		virtual void                   SetStartingPosition(const NiPoint3& a_position);                                                                                                                                                                                 // 6B
		virtual void                   UpdateRefLight(float a_delta);                                                                                                                                                                                                   // 6C
		virtual ObjectRefHandle        RemoveItem(RemoveItemData& a_data);                                                                                                                                                                                              // 6D
		virtual void                   AddWornOutfitImpl([[maybe_unused]] BGSOutfit* a_outfit, [[maybe_unused]] bool a_queueItem) { return; }                                                                                                                           // 6E
		virtual bool                   AddWornItem(TESBoundObject* a_object, BSTSmartPointer<ExtraDataList> a_extra, std::int32_t a_number, bool a_forceEquip, BGSEquipIndex a_equipIndex);                                                                             // 6F
		virtual void                   DoTrap([[maybe_unused]] TrapEntry* a_trap, [[maybe_unused]] TargetEntry* a_target) { return; }                                                                                                                                   // 71
		virtual void                   DoTrap([[maybe_unused]] TrapData& a_trapData) { return; }                                                                                                                                                                        // 70
		virtual void                   SetEquipStateLocked(TESBoundObject* a_object, bool a_lock);                                                                                                                                                                      // 72
		virtual void                   SendContainerChangedEvent(const TESObjectREFR* a_oldContainer, const TESObjectREFR* apNewContainer, const TESBoundObject* a_baseObject, std::int32_t a_count, std::uint32_t a_referenceFormID, std::uint16_t a_uniqueID) const;  // 73
		virtual void                   UnequipArmorFromSlot([[maybe_unused]] BIPED_OBJECT a_bipedObject, [[maybe_unused]] bool a_markAsReequippable) { return; }                                                                                                        // 74
		virtual void                   RemoveAllObjectsWorn();                                                                                                                                                                                                          // 75
		virtual void                   PostRemoveWornObject(const BGSObjectInstance& a_object, const BGSEquipSlot* a_equipSlot);                                                                                                                                        // 76
		virtual void                   Set3DUpdateFlag([[maybe_unused]] RESET_3D_FLAGS a_flag) { return; }                                                                                                                                                              // 77
		virtual void                   ClearAll3DUpdateFlags() { return; }                                                                                                                                                                                              // 78
		virtual float                  AdjustItemWeight([[maybe_unused]] TESBoundObject& a_object, [[maybe_unused]] const BGSInventoryItem::Stack& a_stack, float a_weight, [[maybe_unused]] bool* a_shouldModifyWholeStackOut) { return a_weight; }                    // 79
		virtual void                   AddObjectToContainer(TESBoundObject* a_obj, BSTSmartPointer<ExtraDataList> a_extra, std::int32_t a_count, TESObjectREFR* a_oldContainer, ITEM_REMOVE_REASON a_reason);                                                           // 7A
		virtual NiPoint3               GetLookingAtLocation() const;                                                                                                                                                                                                    // 7B
		virtual MagicCaster*           GetMagicCaster(MagicSystem::CastingSource a_source);                                                                                                                                                                             // 7C
		virtual MagicTarget*           GetMagicTarget();                                                                                                                                                                                                                // 7D
		virtual bool                   IsChild() const { return false; }                                                                                                                                                                                                // 7E
		virtual TESActorBase*          GetTemplateActorBase() { return nullptr; }                                                                                                                                                                                       // 7F
		virtual void                   SetTemplateActorBase(TESActorBase*) { return; }                                                                                                                                                                                  // 80
		virtual BSFaceGenNiNode*       GetFaceNodeSkinned() { return nullptr; }                                                                                                                                                                                         // 81
		virtual BSFaceGenNiNode*       GetFaceNode() { return GetFaceNodeSkinned(); }                                                                                                                                                                                   // 82
		virtual bool                   ClampToGround();                                                                                                                                                                                                                 // 83
		virtual bool                   DetachHavok(NiAVObject* a_obj3D);                                                                                                                                                                                                // 84
		virtual void                   InitHavok();                                                                                                                                                                                                                     // 85
		virtual NiAVObject*            Load3D(bool a_backgroundLoading);                                                                                                                                                                                                // 86
		virtual void                   Release3DRelatedData();                                                                                                                                                                                                          // 87
		virtual void                   Set3D(NiAVObject* a_object, bool a_queue3DTasks);                                                                                                                                                                                // 88
		virtual bool                   ShouldBackgroundClone() const;                                                                                                                                                                                                   // 89
		virtual bool                   IsReadyForAttach([[maybe_unused]] const IO_TASK_PRIORITY& a_priority) const { return true; }                                                                                                                                     // 8A
		virtual NiAVObject*            Get3D() const;                                                                                                                                                                                                                   // 8C
		virtual NiAVObject*            Get3D([[maybe_unused]] bool a_firstPerson) const { return Get3D(); }                                                                                                                                                             // 8B
		virtual NiAVObject*            GetFullyLoaded3D() const;                                                                                                                                                                                                        // 8D
		virtual bool                   Is3rdPersonVisible() const { return true; }                                                                                                                                                                                      // 8E
		virtual bool                   PopulateGraphProjectsToLoad(const NiAVObject* a_obj3D, BSScrapArray<BSStaticStringT<260>>& a_projectFilenames) const;                                                                                                            // 8F
		virtual TESModel*              GetTESModel() const;                                                                                                                                                                                                             // 90
		virtual TESRace*               GetVisualsRace() const;                                                                                                                                                                                                          // 91
		virtual void                   GetPhysicsTransform(NiTransform& a_outTransform) const;                                                                                                                                                                          // 92
		virtual NiPoint3               GetBoundMin() const;                                                                                                                                                                                                             // 93
		virtual NiPoint3               GetBoundMax() const;                                                                                                                                                                                                             // 94
		virtual bool                   GetBehaviorRootNameOverrides([[maybe_unused]] BSScrapArray<BSFixedString>& a_behaviorRoots) const { return false; }                                                                                                              // 95
		virtual bool                   GetBehaviorRootNameReplacement([[maybe_unused]] BSFixedString& a_rootNameReplacement) const { return false; }                                                                                                                    // 96
		virtual bool                   GetBehaviorRootData(bool a_onlyCollectActiveRoots, BSScrapArray<BGSBehaviorRootData>& a_behaviorRoots) const;                                                                                                                    // 97
		virtual void                   OnHeadInitialized() { return; }                                                                                                                                                                                                  // 98
		virtual bool                   InitNonNPCAnimation(NiNode& a_nodeForAnim);                                                                                                                                                                                      // 99
		virtual bool                   CheckAndFixSkinAndBoneOrder(NiNode& a_nodeToTest);                                                                                                                                                                               // 9A
		virtual void                   ModifyAnimationUpdateData([[maybe_unused]] BSAnimationUpdateData& a_updateData) { return; }                                                                                                                                      // 9B
		virtual bool                   ShouldSaveAnimationOnUnloading() const;                                                                                                                                                                                          // 9C
		virtual bool                   ShouldSaveAnimationOnSaving() const;                                                                                                                                                                                             // 9D
		virtual bool                   ShouldPerformRevert() const { return true; }                                                                                                                                                                                     // 9E
		virtual void                   UpdateAnimation(float a_delta);                                                                                                                                                                                                  // 9F
		// CHANGED: was GetEquipData(bool) returning BSTSmartPointer<BipedAnim>*. The slot takes no argument and returns
		// nothing: Actor's collects the pick nodes from its 3D, TESObjectREFR's is empty. GetBiped (A1, A2) gives the biped.
		virtual void                              CollectPickNodes();                                                                                                                                                              // A0
		virtual const BSTSmartPointer<BipedAnim>& GetBiped() const;                                                                                                                                                                // A2
		virtual const BSTSmartPointer<BipedAnim>& GetBiped(bool a_firstPerson) const;                                                                                                                                              // A1
		virtual const BSTSmartPointer<BipedAnim>& GetCurrentBiped() const { return GetBiped(); }                                                                                                                                   // A3
		virtual void                              SetBiped([[maybe_unused]] const BSTSmartPointer<BipedAnim>& a_biped) { return; }                                                                                                 // A4
		virtual void                              AttachWeapon(const BGSObjectInstanceT<TESObjectWEAP>& a_weapon, BGSEquipIndex a_equipIndex);                                                                                     // A5
		virtual void                              RemoveWeapon([[maybe_unused]] const BGSObjectInstanceT<TESObjectWEAP>& a_weapon, [[maybe_unused]] BGSEquipIndex a_equipIndex, [[maybe_unused]] bool a_queue3DTasks) { return; }  // A6
		virtual void                              CreateInventoryList(const TESContainer* a_container);                                                                                                                            // A7
		virtual void                              DestroyInventoryList();                                                                                                                                                          // A8
		virtual void                              SetRunsInLow(bool) { return; }                                                                                                                                                   // A9
		virtual void                              SetObjectReference(TESBoundObject* a_object);                                                                                                                                    // AA
		virtual void                              MoveHavok(bool a_forceRec);                                                                                                                                                      // AB
		virtual void                              GetLinearVelocity(NiPoint3& a_velocity) const;                                                                                                                                   // AC
		virtual void                              ApplyMovementDelta(float a_timeDelta, const NiPoint3A& a_delta, const NiPoint3& a_angleDelta);                                                                                   // AD
		virtual void                              SetActionComplete([[maybe_unused]] bool a_value) { return; }                                                                                                                     // AE
		virtual void                              SetMovementComplete(bool) { return; }                                                                                                                                            // AF
		virtual void                              Disable();                                                                                                                                                                       // B0 - at once, but an actor's is queued (TaskQueueInterface): IsDisabled turns true on a later frame
		virtual void                              ResetInventory(bool a_leveledOnly);                                                                                                                                              // B1
		virtual NiAVObject*                       GetCurrent3D() const { return Get3D(); }                                                                                                                                         // B2
		virtual Explosion*                        IsExplosion() { return nullptr; }                                                                                                                                                // B4
		virtual const Explosion*                  IsExplosion() const { return nullptr; }                                                                                                                                          // B3
		virtual Projectile*                       IsProjectile() { return nullptr; }                                                                                                                                               // B6
		virtual const Projectile*                 IsProjectile() const { return nullptr; }                                                                                                                                         // B5
		virtual bool                              OnAddCellPerformQueueReference([[maybe_unused]] TESObjectCELL& a_cell) const { return true; }                                                                                    // B7
		virtual void                              DoMoveToHigh() { return; }                                                                                                                                                       // B8
		virtual void                              TryMoveToMiddleLow() { return; }                                                                                                                                                 // B9
		virtual bool                              TryChangeSkyCellActorsProcessLevel() { return false; }                                                                                                                           // BA
		virtual void                              SetDisplayGeometry(bool) { return; }                                                                                                                                             // BB
		virtual void                              TryUpdateActorLastSeenTime() { return; }                                                                                                                                         // BC
		virtual void                              SaveGameTest();                                                                                                                                                                  // BD
		virtual TESObjectCELL*                    GetSaveParentCell() const;                                                                                                                                                       // BE
		virtual void                              SetParentCell(TESObjectCELL* a_cell);                                                                                                                                            // BF
		virtual bool                              IsDead(bool a_notEssential) const;                                                                                                                                               // C0
		virtual bool                              ProcessInWater(hknpBodyId a_bodyID, float a_waterHeight, float a_deltaTime);                                                                                                     // C1
		virtual bool                              ApplyCurrent([[maybe_unused]] float a_deltaTime, [[maybe_unused]] const hkVector4f& a_linVel, const hkVector4f&) { return false; }                                               // C2
		virtual BGSDecalGroup*                    GetDecalGroup() const;                                                                                                                                                           // C3
		virtual void                              InitDefaultWornImpl(bool a_weapon, bool a_allowChanges);                                                                                                                         // C4
		virtual bool                              HasKeywordHelper(const BGSKeyword* a_keyword, const TBO_InstanceData* a_data) const;                                                                                             // C5

		static TESObjectREFR* FindReferenceFor3D(NiAVObject* a_object3D);

		bool ActivateRef(TESObjectREFR* a_actionRef, TESBoundObject* a_objectToGet, std::int32_t a_count, bool a_defaultProcessingOnly, bool a_fromScript, bool a_looping)
		{
			using func_t = decltype(&TESObjectREFR::ActivateRef);
			static REL::Relocation<func_t> func{ REL::RelocationID(753531, 2201147) };
			return func(this, a_actionRef, a_objectToGet, a_count, a_defaultProcessingOnly, a_fromScript, a_looping);
		}

		void AddInventoryItem(TESBoundObject* a_object, BSTSmartPointer<ExtraDataList> a_extra, std::uint32_t a_count, TESObjectREFR* a_oldContainer, const INSTANCE_FILTER* a_filter, TESObjectREFR* a_overrideRef)
		{
			using func_t = decltype(&TESObjectREFR::AddInventoryItem);
			static REL::Relocation<func_t> func{ REL::RelocationID(78185, 2200949) };
			return func(this, a_object, a_extra, a_count, a_oldContainer, a_filter, a_overrideRef);
		}

		/**
		 * Attaches each child's 3D (ExtraAttachRefChildren) to this reference's REF_ATTACH_NODE, as
		 * AttachToParentRef3D does; nothing without that node. A child already attached to it keeps its controller.
		 */
		void AttachAllChildRef3D()
		{
			using func_t = decltype(&TESObjectREFR::AttachAllChildRef3D);
			static REL::Relocation<func_t> func{ REL::RelocationID(1047133, 2202699) };  // VR: checked
			return func(this);
		}

		/**
		 * Attaches this reference's 3D to the REF_ATTACH_NODE of the reference ExtraAttachRef names: with the INI
		 * setting bUseAttachRefController:Animation (on by default) through a BSAttachRefController on its 3D, else as
		 * that node's child. Nothing without both 3Ds and the node.
		 */
		void AttachToParentRef3D()
		{
			using func_t = decltype(&TESObjectREFR::AttachToParentRef3D);
			static REL::Relocation<func_t> func{ REL::RelocationID(145114, 2202697) };  // VR: checked
			return func(this);
		}

		void AddKeyword(BGSKeyword* kwd)
		{
			using func_t = decltype(&TESObjectREFR::AddKeyword);
			static REL::Relocation<func_t> func{ REL::RelocationID(640674, 2200860) };
			return func(this, kwd);
		}

		void AddLockChange()
		{
			using func_t = decltype(&TESObjectREFR::AddLockChange);
			static REL::Relocation<func_t> func{ REL::RelocationID(1578706, 2200731) };
			return func(this);
		}

		ModelReferenceEffect* ApplyArtObject(
			BGSArtObject*  a_art,
			float          a_time = -1.0f,
			TESObjectREFR* a_facingRef = nullptr,
			bool           a_attachToCamera = false,
			bool           a_inheritRotation = false,
			NiAVObject*    a_3D = nullptr,
			bool           a_interfaceEffect = false)
		{
			using func_t = decltype(&TESObjectREFR::ApplyArtObject);
			static REL::Relocation<func_t> func{ REL::RelocationID(357908, 2205200) };
			return func(this, a_art, a_time, a_facingRef, a_attachToCamera, a_inheritRotation, a_3D, a_interfaceEffect);
		}

		ShaderReferenceEffect* ApplyEffectShader(
			TESEffectShader* a_art,
			float            a_time = -1.0f,
			TESObjectREFR*   a_facingRef = nullptr,
			bool             a_attachToCamera = false,
			bool             a_inheritRotation = false,
			NiAVObject*      a_3D = nullptr,
			bool             a_interfaceEffect = false)
		{
			using func_t = decltype(&TESObjectREFR::ApplyEffectShader);
			static REL::Relocation<func_t> func{ REL::RelocationID(652173, 2205201) };
			return func(this, a_art, a_time, a_facingRef, a_attachToCamera, a_inheritRotation, a_3D, a_interfaceEffect);
		}

		/**
		 * Makes a_object, an actor's add-on fade node (NiAVObject flags bit 14), this reference's 3D in its parent
		 * cell, with its world transform as its local one; nothing for any other object.
		 */
		void DropAddOn3DReplacement(NiAVObject* a_object)
		{
			using func_t = decltype(&TESObjectREFR::DropAddOn3DReplacement);
			static REL::Relocation<func_t> func{ REL::RelocationID(66286, 2201030) };  // VR: checked
			return func(this, a_object);
		}

		void Enable(bool a_resetInventory)
		{
			using func_t = decltype(&TESObjectREFR::Enable);
			static REL::Relocation<func_t> func{ REL::RelocationID(1396707, 2201150) };  // VR: tested
			return func(this, a_resetInventory);
		}

		void FindAndWriteStackDataForInventoryItem(
			TESBoundObject*                            a_object,
			BGSInventoryItem::StackDataCompareFunctor& a_compareFunc,
			BGSInventoryItem::StackDataWriteFunctor&   a_writeFunc,
			bool (*a_objCompFn)(TESBoundObject*, TESBoundObject*) = BGSInventoryList::StandardObjectCompareCallbackFn,
			bool a_alwaysContinue = false)
		{
			if (inventoryList) {
				inventoryList->FindAndWriteStackDataForItem(a_object, a_compareFunc, a_writeFunc, a_objCompFn, a_alwaysContinue);
			}
		}

		[[nodiscard]] BGSLocation* GetCurrentLocation() const
		{
			using func_t = decltype(&TESObjectREFR::GetCurrentLocation);
			static REL::Relocation<func_t> func{ REL::RelocationID(1135470, 2201163) };
			return func(this);
		}

		[[nodiscard]] const char* GetDisplayFullName()
		{
			using func_t = decltype(&TESObjectREFR::GetDisplayFullName);
			static REL::Relocation<func_t> func{ REL::RelocationID(1212056, 2201126) };
			return func(this);
		}

		[[nodiscard]] TESBoundObject* GetObjectReference() const noexcept { return data.objectReference; }

		// An ID for ExtraDataList::SetUniqueID that no item of this inventory has.
		[[nodiscard]] std::uint16_t GetNextUniqueID()
		{
			using func_t = decltype(&TESObjectREFR::GetNextUniqueID);
			static REL::Relocation<func_t> func{ REL::VariantID(651603, 2200945, 0x3E3A10) };  // VR: tested
			return func(this);
		}

		[[nodiscard]] TESForm* GetOwner()
		{
			using func_t = decltype(&TESObjectREFR::GetOwner);
			static REL::Relocation<func_t> func{ REL::RelocationID(1323437, 2202616) };
			return func(this);
		}

		[[nodiscard]] TESObjectCELL* GetParentCell() const noexcept { return parentCell; }

		[[nodiscard]] NiPoint3 GetPosition() const noexcept { return data.location; }

		[[nodiscard]] float GetPositionX() const noexcept { return data.location.x; }

		[[nodiscard]] float GetPositionY() const noexcept { return data.location.y; }

		[[nodiscard]] float GetPositionZ() const noexcept { return data.location.z; }

		[[nodiscard]] std::int64_t GetGoldAmount()
		{
			using func_t = decltype(&TESObjectREFR::GetGoldAmount);
			static REL::Relocation<func_t> func{ REL::RelocationID(564356, 2200923) };
			return func(this);
		}

		[[nodiscard]] ObjectRefHandle GetHandle()
		{
			using func_t = decltype(&TESObjectREFR::GetHandle);
			static REL::Relocation<func_t> func{ REL::RelocationID(1573130, 2201196) };
			return func(this);
		}

		[[nodiscard]] bool GetHasOwner()
		{
			using func_t = decltype(&TESObjectREFR::GetHasOwner);
			static REL::Relocation<func_t> func{ REL::RelocationID(1016277, 2202622) };
			return func(this);
		}

		[[nodiscard]] std::uint32_t GetInventoryObjectCount(const TESBoundObject* a_object)
		{
			using func_t = decltype(&TESObjectREFR::GetInventoryObjectCount);
			static REL::Relocation<func_t> func{ REL::RelocationID(333415, 2200939) };
			return func(this, a_object);
		}

		[[nodiscard]] TESObjectREFR* GetLinkedRef(BGSKeyword* a_keyword)
		{
			using func_t = decltype(&TESObjectREFR::GetLinkedRef);
			static REL::Relocation<func_t> func{ REL::RelocationID(897287, 2202683) };
			return func(this, a_keyword);
		}

		/**
		 * The reference that uses furniture marker a_marker of this furniture, an empty handle when none does or this is no
		 * furniture. With a_ignoreReserved a marker only reserved for someone counts as free.
		 */
		[[nodiscard]] ObjectRefHandle GetMarkerUser(std::uint32_t a_marker, bool a_ignoreReserved)
		{
			using func_t = decltype(&TESObjectREFR::GetMarkerUser);
			static REL::Relocation<func_t> func{ REL::RelocationID(1289825, 2202566) };  // VR: tested
			return func(this, a_marker, a_ignoreReserved);
		}

		/**
		 * Opens the reference's lock, if it has one (REFR_LOCK::SetLocked(false) on it).
		 */
		void UnLock()
		{
			using func_t = decltype(&TESObjectREFR::UnLock);
			static REL::Relocation<func_t> func{ REL::RelocationID(39358, 2202651) };  // VR: tested
			return func(this);
		}

		// The reference's lock, which it gets if it has none: open and of level 0 until REFR_LOCK says otherwise.
		REFR_LOCK* AddLock()
		{
			using func_t = decltype(&TESObjectREFR::AddLock);
			static REL::Relocation<func_t> func{ REL::RelocationID(1303717, 2202646) };  // VR: tested
			return func(this);
		}

		[[nodiscard]] REFR_LOCK* GetLock()
		{
			using func_t = decltype(&TESObjectREFR::GetLock);
			static REL::Relocation<func_t> func{ REL::RelocationID(930785, 2202648) };
			return func(this);
		}

		// The map marker data of a map marker reference (its ExtraMapMarker's), null for any other reference.
		[[nodiscard]] MapMarkerData* GetMapMarkerData()
		{
			using func_t = decltype(&TESObjectREFR::GetMapMarkerData);
			static REL::Relocation<func_t> func{ REL::RelocationID(253640, 2202644) };  // VR: tested
			return func(this);
		}

		[[nodiscard]] float GetWeightInContainer()
		{
			using func_t = decltype(&TESObjectREFR::GetWeightInContainer);
			static REL::Relocation<func_t> func{ REL::RelocationID(1377567, 2201001) };
			return func(this);
		}

		[[nodiscard]] bool IsAnOwner(Actor* a_testOwner, bool a_useFaction, bool a_requiresOwner)
		{
			using func_t = decltype(&TESObjectREFR::IsAnOwner);
			static REL::Relocation<func_t> func{ REL::RelocationID(933798, 2202635) };
			return func(this, a_testOwner, a_useFaction, a_requiresOwner);
		}

		[[nodiscard]] bool IsCrimeToActivate()
		{
			using func_t = decltype(&TESObjectREFR::IsCrimeToActivate);
			static REL::Relocation<func_t> func{ REL::RelocationID(836011, 2201180) };
			return func(this);
		}

		/**
		 * Whether the water here is above the reference's position, as the game's 1.10.163 315318 asks. Written here:
		 * 1.10.984 and 1.11.x inline it and have no function to call.
		 */
		[[nodiscard]] bool IsInWater() { return GetRelevantWaterHeight() > data.location.z; }

		[[nodiscard]] bool IsLeveledCreature()
		{
			using func_t = decltype(&TESObjectREFR::IsLeveledCreature);
			static REL::Relocation<func_t> func{ REL::RelocationID(1341859, 2202655) };
			return func(this);
		}

		float GetRelevantWaterHeight()
		{
			using func_t = decltype(&TESObjectREFR::GetRelevantWaterHeight);
			static REL::Relocation<func_t> func{ REL::RelocationID(6866, 2201189) };
			return func(this);
		}

		[[nodiscard]] TESWorldSpace* GetWorldSpace()
		{
			using func_t = decltype(&TESObjectREFR::GetWorldSpace);
			static REL::Relocation<func_t> func{ REL::RelocationID(576133, 2201167) };  // VR: checked
			return func(this);
		}

		void InitHavokForCollisionObject()
		{
			using func_t = decltype(&TESObjectREFR::InitHavokForCollisionObject);
			static REL::Relocation<func_t> func{ REL::VariantID(471391, 2201067, 0x3EEE60) };  // VR: checked
			return func(this);
		}

		void MarkAsDeleted()
		{
			using func_t = decltype(&TESObjectREFR::MarkAsDeleted);
			static REL::Relocation<func_t> func{ REL::RelocationID(192661, 2201156) };
			return func(this);
		}

		// Whether it may be moved: one made at run time always, else not a static (but a marker), a static collection, a tree, a
		// flora, a terminal, or a furniture (but a power armor frame).
		[[nodiscard]] bool CanBeMoved()
		{
			using func_t = decltype(&TESObjectREFR::CanBeMoved);
			static REL::Relocation<func_t> func{ REL::RelocationID(683719, 2200898) };  // VR: tested
			return func(this);
		}

		/**
		 * Whether a_object may be taken off: false when it can't be held in a container, or when its stack equipped in
		 * a_slot's index is locked (BGSInventoryItem::Stack::Flag::kEquipStateLocked). The stack is found by a_object's
		 * instance data and the index: pass the equipped stack's own instance data (a weapon's isn't null) and the item's
		 * own slot (BGSEquipType::GetEquipSlotForForm), or no stack matches and the answer is true.
		 */
		[[nodiscard]] bool CanUnequipObject(const BGSObjectInstance& a_object, const BGSEquipSlot* a_slot)
		{
			using func_t = decltype(&TESObjectREFR::CanUnequipObject);
			static REL::Relocation<func_t> func{ REL::RelocationID(1542743, 2200942) };  // VR: tested
			return func(this, a_object, a_slot);
		}

		// The container of its base form, null when that has none.
		[[nodiscard]] TESContainer* HasContainer()
		{
			using func_t = decltype(&TESObjectREFR::HasContainer);
			static REL::Relocation<func_t> func{ REL::RelocationID(1213017, 2201022) };  // VR: verified
			return func(this);
		}

		[[nodiscard]] float GetDistanceFromPoint(const NiPoint3& a_point) const
		{
			using func_t = decltype(&TESObjectREFR::GetDistanceFromPoint);
			static REL::Relocation<func_t> func{ REL::RelocationID(1332593, 2201172) };  // VR: tested
			return func(this, a_point);
		}

		[[nodiscard]] float GetDistanceSqFromPoint(const NiPoint3& a_point) const
		{
			using func_t = decltype(&TESObjectREFR::GetDistanceSqFromPoint);
			static REL::Relocation<func_t> func{ REL::RelocationID(361891, 2201173) };  // VR: tested
			return func(this, a_point);
		}

		// The distance to a_ref. FLT_MAX for none, a deleted one, a disabled one unless a_allowDisabled, and one in another
		// cell or worldspace unless a_ignoreSpace.
		[[nodiscard]] float GetDistanceFromReference(const TESObjectREFR* a_ref, bool a_allowDisabled, bool a_ignoreSpace) const
		{
			using func_t = decltype(&TESObjectREFR::GetDistanceFromReference);
			static REL::Relocation<func_t> func{ REL::RelocationID(268887, 2201174) };  // VR: tested
			return func(this, a_ref, a_allowDisabled, a_ignoreSpace);
		}

		// The same squared; without a_useHeight only over x and y.
		[[nodiscard]] float GetDistanceSqFromReference(const TESObjectREFR* a_ref, bool a_allowDisabled, bool a_ignoreSpace, bool a_useHeight) const
		{
			using func_t = decltype(&TESObjectREFR::GetDistanceSqFromReference);
			static REL::Relocation<func_t> func{ REL::RelocationID(1225962, 2201175) };  // VR: tested
			return func(this, a_ref, a_allowDisabled, a_ignoreSpace, a_useHeight);
		}

		// Whether an actor starts dead by its record; false for what isn't an actor.
		[[nodiscard]] bool GetEditorDead() const
		{
			using func_t = decltype(&TESObjectREFR::GetEditorDead);
			static REL::Relocation<func_t> func{ REL::RelocationID(941388, 2200781) };  // VR: verified
			return func(this);
		}

		// The index a_slot has for this reference's race; -1 for a slot it lacks.
		[[nodiscard]] BGSEquipIndex GetEquipIndex(const BGSEquipSlot* a_slot)
		{
			using func_t = decltype(&TESObjectREFR::GetEquipIndex);
			static REL::Relocation<func_t> func{ REL::RelocationID(792417, 2200981) };  // VR: tested
			return func(this, a_slot);
		}

		// The item of a_object in its inventory, null without one. Adding or removing any item may move it.
		[[nodiscard]] BGSInventoryItem* GetInventoryItem(const TESBoundObject* a_object)
		{
			using func_t = decltype(&TESObjectREFR::GetInventoryItem);
			static REL::Relocation<func_t> func{ REL::RelocationID(1126857, 2200971) };  // VR: tested
			return func(this, a_object);
		}

		// How many different items it holds: its inventory list's, else its base container's.
		[[nodiscard]] std::uint32_t GetInventoryItemCount()
		{
			using func_t = decltype(&TESObjectREFR::GetInventoryItemCount);
			static REL::Relocation<func_t> func{ REL::RelocationID(931133, 2200941) };  // VR: tested
			return func(this);
		}

		// Its lock's level as a number (REFR_LOCK::GetLevel), 0 without a lock.
		[[nodiscard]] std::int32_t GetLockLevel()
		{
			using func_t = decltype(&TESObjectREFR::GetLockLevel);
			static REL::Relocation<func_t> func{ REL::RelocationID(305507, 2202650) };  // VR: verified
			return func(this);
		}

		// Whether someone uses that marker of a furniture or idle marker, or, unless a_ignoreReserved, is on the way to it.
		[[nodiscard]] bool GetMarkerUsed(std::uint32_t a_marker, bool a_ignoreReserved)
		{
			using func_t = decltype(&TESObjectREFR::GetMarkerUsed);
			static REL::Relocation<func_t> func{ REL::RelocationID(1303490, 2202565) };  // VR: tested
			return func(this, a_marker, a_ignoreReserved);
		}

		// Whether its base form forces that location reference type on it, or its own data names it.
		[[nodiscard]] bool HasLocationRefType(BGSLocationRefType* a_type)
		{
			using func_t = decltype(&TESObjectREFR::HasLocationRefType);
			static REL::Relocation<func_t> func{ REL::RelocationID(845267, 2202676) };  // VR: tested
			return func(this, a_type);
		}

		// Whether activating it runs only scripts: Papyrus BlockActivation, or the keyword for it.
		[[nodiscard]] bool IsActivationBlocked()
		{
			using func_t = decltype(&TESObjectREFR::IsActivationBlocked);
			static REL::Relocation<func_t> func{ REL::RelocationID(407609, 2201146) };  // VR: tested
			return func(this);
		}

		[[nodiscard]] bool IsDecalRef() const
		{
			using func_t = decltype(&TESObjectREFR::IsDecalRef);
			static REL::Relocation<func_t> func{ REL::RelocationID(686485, 2200794) };  // VR: tested
			return func(this);
		}

		// Whether its base form is one the player never sees, as an XMarker.
		[[nodiscard]] bool IsMarker()
		{
			using func_t = decltype(&TESObjectREFR::IsMarker);
			static REL::Relocation<func_t> func{ REL::RelocationID(364958, 2201157) };  // VR: verified
			return func(this);
		}

		// Puts it back where it was placed, if it has that on record.
		void MoveToStartingLocation()
		{
			using func_t = decltype(&TESObjectREFR::MoveToStartingLocation);
			static REL::Relocation<func_t> func{ REL::RelocationID(883250, 2201161) };  // VR: tested
			return func(this);
		}

		void MoveRefToNewSpace(TESObjectCELL* a_interior, TESWorldSpace* a_world)
		{
			using func_t = decltype(&TESObjectREFR::MoveRefToNewSpace);
			static REL::Relocation<func_t> func{ REL::RelocationID(629658, 2201149) };
			return func(this, a_interior, a_world);
		}

		void RemoveKeyword(BGSKeyword* kwd)
		{
			using func_t = decltype(&TESObjectREFR::RemoveKeyword);
			static REL::Relocation<func_t> func{ REL::RelocationID(281170, 2200861) };
			return func(this, kwd);
		}

		void SetAngleOnReference(const NiPoint3& a_point)
		{
			using func_t = decltype(&TESObjectREFR::SetAngleOnReference);
			static REL::Relocation<func_t> func{ REL::RelocationID(1049748, 2201134) };
			return func(this, a_point);
		}

		// Links this reference to another by a keyword, as Papyrus ObjectReference.SetLinkedRef; none unlinks it.
		void SetLinkedRef(TESObjectREFR* a_ref, BGSKeyword* a_keyword)
		{
			using func_t = decltype(&TESObjectREFR::SetLinkedRef);
			static REL::Relocation<func_t> func{ REL::RelocationID(192840, 2202684) };  // VR: tested
			return func(this, a_ref, a_keyword);
		}

		// Moves this reference to a_position and a_angle (radians) in a_cell, or a_worldSpace's for an exterior, as Papyrus
		// ObjectReference.MoveTo does once its target is loaded (GameScript's MoveObjectTo): an actor stops what it does,
		// drops its path and warps there; the player is queued to move to a_target, the reference moved to; any other
		// reference is placed and moved to the new cell. A cell that is not loaded is left for the reference to load in.
		void MoveTo(ObjectRefHandle& a_target, TESObjectCELL* a_cell, TESWorldSpace* a_worldSpace, NiPoint3 a_position, NiPoint3 a_angle)
		{
			using func_t = void(TESObjectREFR&, ObjectRefHandle&, TESObjectCELL*, TESWorldSpace*, NiPoint3&, NiPoint3&);
			static REL::Relocation<func_t*> func{ REL::RelocationID(1332434, 2254251) };  // VR: tested
			return func(*this, a_target, a_cell, a_worldSpace, a_position, a_angle);
		}

		// Sets the reference's 3D without the extra work of the Set3D virtual (queued 3D tasks).
		void Set3DSimple(NiAVObject* a_object, bool a_queue3DTasks)
		{
			using func_t = decltype(&TESObjectREFR::Set3DSimple);
			static REL::Relocation<func_t> func{ REL::RelocationID(1409981, 2201056) };  // VR: checked
			return func(this, a_object, a_queue3DTasks);
		}

		void SetLocationOnReference(const NiPoint3& a_point)
		{
			using func_t = decltype(&TESObjectREFR::SetLocationOnReference);
			static REL::Relocation<func_t> func{ REL::RelocationID(1101832, 2201138) };
			return func(this, a_point);
		}

		// Fills the animation update data for this reference (its mandatory-update flag, then the
		// ModifyAnimationUpdateData virtual) and returns it. The player's per-frame animation update calls it with
		// the frame's delta time already in the data.
		BSAnimationUpdateData* SetupAnimationUpdateDataForReference(BSAnimationUpdateData& a_data)
		{
			using func_t = decltype(&TESObjectREFR::SetupAnimationUpdateDataForReference);
			static REL::Relocation<func_t> func{ REL::RelocationID(1556434, 2201478) };  // VR: tested
			return func(this, a_data);
		}

		// Marks the reference for deletion, as the console's markfordelete does; the game deletes it when it can.
		void SetWantsDelete(bool a_delete)
		{
			using func_t = decltype(&TESObjectREFR::SetWantsDelete);
			static REL::Relocation<func_t> func{ REL::RelocationID(761346, 2201199) };  // VR: tested
			return func(this, a_delete);
		}

		void RebuildBendableSpline(bool rebuildCollision, NiAVObject* target)
		{
			using func_t = decltype(&TESObjectREFR::RebuildBendableSpline);
			static REL::Relocation<func_t> func{ REL::VariantID(340319, 2201119, 0x3F2B70) };
			return func(this, rebuildCollision, target);
		}

		bool GetItemCount(uint32_t& count, TESForm* item, bool countComponent)
		{
			using func_t = decltype(&TESObjectREFR::GetItemCount);
			static REL::Relocation<func_t> func{ REL::RelocationID(635042, 2200996) };
			return func(this, count, item, countComponent);
		}

		void UpdateReference3D()
		{
			using func_t = decltype(&TESObjectREFR::UpdateReference3D);
			static REL::Relocation<func_t> func{ REL::RelocationID(1568075, 2201071) };
			return func(this);
		}

		/**
		 * Writes the middle of the reference's bounds in the world to center, and returns center.
		 */
		NiPoint3& GetObjectCenter(NiPoint3& center)
		{
			using func_t = decltype(&TESObjectREFR::GetObjectCenter);
			static REL::Relocation<func_t> func{ REL::RelocationID(777738, 2201092) };  // VR: checked
			return func(this, center);
		}

		void SetScale(float scale)
		{
			using func_t = decltype(&TESObjectREFR::SetScale);
			static REL::Relocation<func_t> func{ REL::RelocationID(817930, 2200893) };
			return func(this, scale);
		}

		/**
		 * Sets or clears the loaded reference's no-collision flag (bit 0x800 of its loaded data's flags); does nothing while
		 * the reference has no loaded data.
		 */
		void SetNoCollision(bool a_set)
		{
			using func_t = decltype(&TESObjectREFR::SetNoCollision);
			static REL::Relocation<func_t> func{ REL::RelocationID(660095, 2200734) };  // VR: tested
			return func(this, a_set);
		}

		void UpdateDynamicNavmesh(bool a_active)
		{
			using func_t = decltype(&RE::TESObjectREFR::UpdateDynamicNavmesh);
			static REL::Relocation<func_t> func{ REL::RelocationID(1518094, 2201206) };
			return func(this, a_active);
		}

		/**
		 * Whether an item the reference wears has a_keyword, as Papyrus ObjectReference.WornHasKeyword.
		 */
		[[nodiscard]] bool WornHasKeyword(BGSKeyword* a_keyword)
		{
			using func_t = decltype(&TESObjectREFR::WornHasKeyword);
			static REL::Relocation<func_t> func{ REL::RelocationID(900857, 2200995) };  // VR: tested
			return func(this, a_keyword);
		}

		/**
		 * Takes every item out of the inventory: into a_target's, or gone when a_target is null (a reason other than
		 * kStoreContainer then empties the list at once). Does nothing when a_target is the reference itself.
		 */
		void RemoveAllItems(TESObjectREFR* a_target, ITEM_REMOVE_REASON a_reason)
		{
			using func_t = decltype(&TESObjectREFR::RemoveAllItems);
			static REL::Relocation<func_t> func{ REL::RelocationID(685531, 2200985) };  // VR: tested
			return func(this, a_target, a_reason);
		}

		/**
		 * Calls a_functor for each reference alias of a quest that holds the reference (its ExtraAliasInstanceArray).
		 */
		void ForEachAlias(TESObjectREFRDef::IAliasFunctor& a_functor)
		{
			using func_t = decltype(&TESObjectREFR::ForEachAlias);
			static REL::Relocation<func_t> func{ REL::RelocationID(1407688, 2200880) };  // VR: tested
			return func(this, a_functor);
		}

		/**
		 * Whether any quest alias holds the reference.
		 */
		[[nodiscard]] bool HasAlias() const
		{
			using func_t = decltype(&TESObjectREFR::HasAlias);
			static REL::Relocation<func_t> func{ REL::RelocationID(91684, 2200879) };  // VR: tested
			return func(this);
		}

		[[nodiscard]] bool IsFurniture() const
		{
			using func_t = decltype(&TESObjectREFR::IsFurniture);
			static REL::Relocation<func_t> func{ REL::RelocationID(527147, 2202576) };  // VR: tested
			return func(this);
		}

		/**
		 * Whether the reference is a bendable spline (a workshop wire).
		 */
		[[nodiscard]] bool IsSpline() const
		{
			using func_t = decltype(&TESObjectREFR::IsSpline);
			static REL::Relocation<func_t> func{ REL::RelocationID(433608, 2200790) };  // VR: tested
			return func(this);
		}

		/**
		 * Writes the reference's rotation (data.angle) as a matrix, Z * Y * X of its angles. An actor's is its heading only
		 * (data.angle.z), unless bit 9 of its form flags is set or OG 1200091 says so (VR 0x3F0AA0). The 3D's world rotation
		 * can differ. Returns a_out.
		 */
		NiMatrix3& GetOrientation(NiMatrix3& a_out) const
		{
			using func_t = decltype(&TESObjectREFR::GetOrientation);
			static REL::Relocation<func_t> func{ REL::RelocationID(1005080, 2201085) };  // VR: tested
			return func(this, a_out);
		}

		/**
		 * The object the reference was placed with: ExtraOriginalReference's when it has one, else its base object.
		 */
		[[nodiscard]] TESBoundObject* GetOriginalObjectReference() const
		{
			using func_t = decltype(&TESObjectREFR::GetOriginalObjectReference);
			static REL::Relocation<func_t> func{ REL::RelocationID(797758, 2201131) };  // VR: tested
			return func(this);
		}

		/**
		 * Sets one angle of data.angle (radians), as SetAngleOnReference does for all three.
		 */
		void SetAngleOnReferenceX(float a_angle)
		{
			using func_t = decltype(&TESObjectREFR::SetAngleOnReferenceX);
			static REL::Relocation<func_t> func{ REL::RelocationID(158656, 2201135) };  // VR: tested
			return func(this, a_angle);
		}

		/**
		 * Sets one angle of data.angle (radians), as SetAngleOnReference does for all three.
		 */
		void SetAngleOnReferenceZ(float a_angle)
		{
			using func_t = decltype(&TESObjectREFR::SetAngleOnReferenceZ);
			static REL::Relocation<func_t> func{ REL::RelocationID(144721, 2201137) };  // VR: tested
			return func(this, a_angle);
		}

		/**
		 * The base object's bound size (TESBoundObject::GetBoundSize), 1 when the reference has no base.
		 */
		[[nodiscard]] float GetModelBoundSize() const
		{
			using func_t = decltype(&TESObjectREFR::GetModelBoundSize);
			static REL::Relocation<func_t> func{ REL::RelocationID(1405580, 2201077) };  // VR: tested
			return func(this);
		}

		/**
		 * The base object's bound size on the ground plane (TESBoundObject::GetBoundXYSize).
		 */
		[[nodiscard]] float GetModelBoundXYSize() const
		{
			using func_t = decltype(&TESObjectREFR::GetModelBoundXYSize);
			static REL::Relocation<func_t> func{ REL::RelocationID(701478, 2201078) };  // VR: tested
			return func(this);
		}

		/**
		 * The reference's radius, in units.
		 */
		[[nodiscard]] float GetRadius()
		{
			using func_t = decltype(&TESObjectREFR::GetRadius);
			static REL::Relocation<func_t> func{ REL::RelocationID(794892, 2202606) };  // VR: tested
			return func(this);
		}

		/**
		 * Whether the reference comes back when its cell resets.
		 */
		[[nodiscard]] bool GetRefRespawns() const
		{
			using func_t = decltype(&TESObjectREFR::GetRefRespawns);
			static REL::Relocation<func_t> func{ REL::RelocationID(1442807, 2201154) };  // VR: tested
			return func(this);
		}

		/**
		 * Makes the reference's inventory list (inventoryList) when it has none yet; true when it has one after.
		 */
		[[nodiscard]] bool MakeInventoryChanges()
		{
			using func_t = decltype(&TESObjectREFR::MakeInventoryChanges);
			static REL::Relocation<func_t> func{ REL::RelocationID(1042757, 2200952) };  // VR: verified
			return func(this);
		}

		/**
		 * Whether the reference persists for good (the record's persistent flag).
		 */
		[[nodiscard]] bool GetPermanentlyPersistent() const
		{
			using func_t = decltype(&TESObjectREFR::GetPermanentlyPersistent);
			static REL::Relocation<func_t> func{ REL::RelocationID(268956, 2200815) };  // VR: tested
			return func(this);
		}

		/**
		 * Whether the reference persists: its form flag kPersistent (0x400).
		 */
		[[nodiscard]] bool GetRefPersists() const
		{
			using func_t = decltype(&TESObjectREFR::GetRefPersists);
			static REL::Relocation<func_t> func{ REL::RelocationID(1239795, 2200812) };  // VR: tested
			return func(this);
		}

		/**
		 * Makes the reference persist, or not (the engine's change for a script's SetPersist).
		 */
		void SetRefPersists(bool a_persists)
		{
			using func_t = decltype(&TESObjectREFR::SetRefPersists);
			static REL::Relocation<func_t> func{ REL::RelocationID(708055, 2200816) };  // VR: tested
			return func(this, a_persists);
		}

		/**
		 * The location ref type the base object forces on its references ('CFLR'), null without one. The reference's own
		 * ExtraLocationRefType isn't read.
		 */
		[[nodiscard]] BGSLocationRefType* GetBaseLocationRefType() const
		{
			using func_t = decltype(&TESObjectREFR::GetBaseLocationRefType);
			static REL::Relocation<func_t> func{ REL::RelocationID(1470705, 2202674) };  // VR: tested
			return func(this);
		}

		/**
		 * Whether a limb of the actor or corpse is cut off (its ExtraDismemberedLimbs).
		 */
		[[nodiscard]] bool GetDismembered(BGSBodyPartDefs::LIMB_ENUM a_limb) const
		{
			using func_t = decltype(&TESObjectREFR::GetDismembered);
			static REL::Relocation<func_t> func{ REL::RelocationID(957917, 2201105) };  // VR: tested
			return func(this, a_limb);
		}

		/**
		 * Marks a limb cut off or whole again in ExtraDismemberedLimbs; the 3D is not changed. Does nothing when the reference
		 * has no ExtraDismemberedLimbs: it doesn't make one.
		 */
		void SetLimbRemoved(BGSBodyPartDefs::LIMB_ENUM a_limb, bool a_removed)
		{
			using func_t = decltype(&TESObjectREFR::SetLimbRemoved);
			static REL::Relocation<func_t> func{ REL::RelocationID(785412, 2201104) };  // VR: tested
			return func(this, a_limb, a_removed);
		}

		/**
		 * Whether the reference's animation must be updated even when it isn't seen: an automatic door's, or that of a base whose form flag
		 * 1 << 8 is set (the reference's own flag doesn't count).
		 */
		[[nodiscard]] bool GetHasMandatoryAnimUpdate() const
		{
			using func_t = decltype(&TESObjectREFR::GetHasMandatoryAnimUpdate);
			static REL::Relocation<func_t> func{ REL::RelocationID(1326090, 2201074) };  // VR: tested
			return func(this);
		}

		/**
		 * The inventory item at an index of inventoryList, or null past its end or without a list. Hold the list's lock
		 * while the pointer is used.
		 */
		[[nodiscard]] BGSInventoryItem* GetInventoryItemAt(std::uint32_t a_index) const
		{
			using func_t = decltype(&TESObjectREFR::GetInventoryItemAt);
			static REL::Relocation<func_t> func{ REL::RelocationID(1392712, 2200970) };  // VR: tested
			return func(this, a_index);
		}

		/**
		 * The owner (GetOwner) when it is an NPC, else null.
		 */
		[[nodiscard]] TESNPC* GetOwnerAsNPC() const
		{
			using func_t = decltype(&TESObjectREFR::GetOwnerAsNPC);
			static REL::Relocation<func_t> func{ REL::RelocationID(1496731, 2202617) };  // VR: tested
			return func(this);
		}

		/**
		 * The owner (GetOwner) when it is a faction, else null.
		 */
		[[nodiscard]] TESFaction* GetOwnerAsFaction() const
		{
			using func_t = decltype(&TESObjectREFR::GetOwnerAsFaction);
			static REL::Relocation<func_t> func{ REL::RelocationID(791856, 2202618) };  // VR: tested
			return func(this);
		}

		/**
		 * The carry weight: the CarryWeight actor value through the perk entry point that modifies it.
		 */
		[[nodiscard]] float GetCarryWeight()
		{
			using func_t = decltype(&TESObjectREFR::GetCarryWeight);
			static REL::Relocation<func_t> func{ REL::RelocationID(362323, 2229868) };  // VR: tested
			return func(this);
		}

		/**
		 * Disables a_userEvents for the player through the reference's own input layer (its ExtraInputEnableLayer, made
		 * on first use with a_debugName). ReenableInputForPlayer lifts it.
		 */
		void DisableInputForPlayer(const char* a_debugName, UEFlag a_userEvents)
		{
			using func_t = decltype(&TESObjectREFR::DisableInputForPlayer);
			static REL::Relocation<func_t> func{ REL::RelocationID(53346, 2200872) };  // VR: tested
			return func(this, a_debugName, a_userEvents);
		}

		/**
		 * Releases the input layer DisableInputForPlayer gave the reference, and its ExtraInputEnableLayer.
		 */
		void ReenableInputForPlayer()
		{
			using func_t = decltype(&TESObjectREFR::ReenableInputForPlayer);
			static REL::Relocation<func_t> func{ REL::RelocationID(478350, 2200873) };  // VR: tested
			return func(this);
		}

		/**
		 * Adds a_count of the item a_item stands for to the inventory: its base object with a copy of its extra data (a
		 * weapon's loaded ammo too). Needs a container; a_item stays in the world (MarkAsPickedUp takes it out).
		 */
		void AddReferenceItem(TESObjectREFR* a_item, std::int32_t a_count)
		{
			using func_t = decltype(&TESObjectREFR::AddReferenceItem);
			static REL::Relocation<func_t> func{ REL::RelocationID(1264370, 2200917) };  // VR: tested
			return func(this, a_item, a_count);
		}

		/**
		 * Sends the reference's TESInitScriptEvent, which initializes its scripts; nothing for a deleted reference.
		 */
		void InitScripts()
		{
			using func_t = decltype(&TESObjectREFR::InitScripts);
			static REL::Relocation<func_t> func{ REL::RelocationID(929696, 2200962) };  // VR: tested
			return func(this);
		}

		/**
		 * Gives a movable reference that isn't an actor an ExtraStartingPosition (SetStartingPosition) when it has none.
		 */
		void EnsureStartingPosition()
		{
			using func_t = decltype(&TESObjectREFR::EnsureStartingPosition);
			static REL::Relocation<func_t> func{ REL::RelocationID(1042536, 2200897) };  // VR: tested
			return func(this);
		}

		/**
		 * The index, in its inventory item, of the stack whose instance data is a_object's; -1 when the inventory list
		 * has no such stack.
		 */
		[[nodiscard]] std::uint32_t GetInventoryItemStack(const BGSObjectInstance& a_object) const
		{
			using func_t = decltype(&TESObjectREFR::GetInventoryItemStack);
			static REL::Relocation<func_t> func{ REL::RelocationID(156363, 2200972) };  // VR: verified
			return func(this, a_object);
		}

		/**
		 * Whether the inventory holds a_object: a stack of it (GetInventoryItemStack), or without an inventory list, an
		 * entry of the base container (only for an object without instance data).
		 */
		[[nodiscard]] bool HasInventoryItem(const BGSObjectInstance& a_object) const
		{
			using func_t = decltype(&TESObjectREFR::HasInventoryItem);
			static REL::Relocation<func_t> func{ REL::RelocationID(501661, 2200973) };  // VR: tested
			return func(this, a_object);
		}

		/**
		 * The instance data of the stack at a_stackIndex of a_object's inventory item, null without one.
		 */
		[[nodiscard]] TBO_InstanceData* GetInventoryItemInstanceData(TESBoundObject* a_object, std::uint32_t a_stackIndex) const
		{
			using func_t = decltype(&TESObjectREFR::GetInventoryItemInstanceData);
			static REL::Relocation<func_t> func{ REL::RelocationID(142432, 2200974) };  // VR: verified
			return func(this, a_object, a_stackIndex);
		}

		/**
		 * Sets the owner of the stack at a_stackIndex of a_object's inventory item. A stack of several items gives one
		 * up: the owner goes to a new stack of one, linked after it.
		 */
		void SetItemOwnership(TESBoundObject* a_object, std::uint32_t a_stackIndex, TESForm* a_owner)
		{
			using func_t = decltype(&TESObjectREFR::SetItemOwnership);
			static REL::Relocation<func_t> func{ REL::RelocationID(1486548, 2200967) };  // VR: verified
			return func(this, a_object, a_stackIndex, a_owner);
		}

		/**
		 * Copies the inventory into a_target's (made from its base container when it has none; emptied first with
		 * a_clearTarget), equipped stacks only with a_includeEquipped. Without a list, the base container's entries go.
		 */
		void CopyInventoryList(TESObjectREFR* a_target, bool a_clearTarget, bool a_includeEquipped) const
		{
			using func_t = decltype(&TESObjectREFR::CopyInventoryList);
			static REL::Relocation<func_t> func{ REL::RelocationID(58209, 2200955) };  // VR: tested
			return func(this, a_target, a_clearTarget, a_includeEquipped);
		}

		/**
		 * When the base container has leveled or templated entries: makes the inventory list if there is none, adds the
		 * leveled items (InitLeveledItems), applies ExtraContainer's changes unless a_skipContainerExtra, and inits the
		 * scripts. True when the base needed it; an actor's power armor is seen to as well.
		 */
		bool InitInventoryIfRequired(bool a_skipContainerExtra)
		{
			using func_t = decltype(&TESObjectREFR::InitInventoryIfRequired);
			static REL::Relocation<func_t> func{ REL::RelocationID(957249, 2200961) };  // VR: tested
			return func(this, a_skipContainerExtra);
		}

		/**
		 * Adds what the base container's leveled lists give at the reference's level (GetCalcLevel), and an actor's
		 * outfit items, to the inventory. Each call rolls and adds again.
		 */
		void InitLeveledItems()
		{
			using func_t = decltype(&TESObjectREFR::InitLeveledItems);
			static REL::Relocation<func_t> func{ REL::RelocationID(69131, 2200959) };  // VR: tested
			return func(this);
		}

		/**
		 * The reference's level: an actor's base actor data level (TESActorBaseData::GetLevel), the level the engine
		 * calculates for any other reference.
		 */
		[[nodiscard]] std::uint16_t GetCalcLevel() const
		{
			using func_t = decltype(&TESObjectREFR::GetCalcLevel);
			static REL::Relocation<func_t> func{ REL::RelocationID(902237, 2200965) };  // VR: tested
			return func(this);
		}

		/**
		 * Whether the reference is in an interior: its parent cell's interior flag; without a parent cell, whether
		 * GetSaveParentCell's cell is an interior or has no worldspace (true when there is no cell either).
		 */
		[[nodiscard]] bool GetInterior() const
		{
			using func_t = decltype(&TESObjectREFR::GetInterior);
			static REL::Relocation<func_t> func{ REL::RelocationID(1108031, 2201166) };  // VR: tested
			return func(this);
		}

		/**
		 * The radio the reference receives: its ExtraRadioReceiver's data, else a radio activator base's. False, and
		 * a_data untouched, for neither.
		 */
		bool GetCurrentReceiverData(TESObjectACTIDefs::RadioReceiverData& a_data) const
		{
			using func_t = decltype(&TESObjectREFR::GetCurrentReceiverData);
			static REL::Relocation<func_t> func{ REL::RelocationID(1546850, 2202588) };  // VR: tested
			return func(this, a_data);
		}

		/**
		 * Takes a picked-up item out of the world: off its dropper's dropped-item list, then deleted (SetDelete),
		 * altered and without 3D. AddReferenceItem is what puts it in the inventory.
		 */
		void MarkAsPickedUp()
		{
			using func_t = decltype(&TESObjectREFR::MarkAsPickedUp);
			static REL::Relocation<func_t> func{ REL::RelocationID(1349337, 2201155) };  // VR: tested
			return func(this);
		}

		/**
		 * Records the transform of the reference's attach node, composed up its 3D's parents, with
		 * ExtraDataList::SetAttachNodeInitialTransform; only for a reference flagged for it (inGameFormFlags bit 2).
		 */
		void StoreRefAttachNodeInitialPosition()
		{
			using func_t = decltype(&TESObjectREFR::StoreRefAttachNodeInitialPosition);
			static REL::Relocation<func_t> func{ REL::RelocationID(1192424, 2202701) };  // VR: checked
			return func(this);
		}

		/**
		 * Puts a_data (or, when null, the reference's ExtraRagDollData) on the loaded 3D's ragdoll; without 3D, keeps a
		 * copy of a_data in the extra data for later.
		 */
		void RestoreRagDollData(RagDollData* a_data)
		{
			using func_t = decltype(&TESObjectREFR::RestoreRagDollData);
			static REL::Relocation<func_t> func{ REL::RelocationID(1341982, 2200875) };  // VR: tested
			return func(this, a_data);
		}

		/**
		 * The half extents of the reference's primitive (ExtraPrimitive), else a multibound or room marker's of its
		 * multibound data, else the engine's default of (100, 100, 100): never null, so ask GetPrimitive whether it has any.
		 */
		[[nodiscard]] const NiPoint3* GetMultiBoundHalfExtent()
		{
			using func_t = decltype(&TESObjectREFR::GetMultiBoundHalfExtent);
			static REL::Relocation<func_t> func{ REL::RelocationID(648171, 2202666) };  // VR: tested
			return func(this);
		}

		/**
		 * Frees loadedData and its hold on the 3D, without taking the 3D out of the scene: the engine calls it once the
		 * 3D is unloaded.
		 */
		void FreeLoadedData()
		{
			using func_t = decltype(&TESObjectREFR::FreeLoadedData);
			static REL::Relocation<func_t> func{ REL::RelocationID(1487638, 2201211) };  // VR: tested
			return func(this);
		}

		/**
		 * Ends the reference's current actions of a type (a BGSSceneAction::SCENE_ACTION_TYPE) in its current scene, if
		 * it is in one (BGSScene::SetCurrentActionComplete).
		 */
		void SetCurrentSceneActionComplete(std::uint32_t a_actionType)
		{
			using func_t = decltype(&TESObjectREFR::SetCurrentSceneActionComplete);
			static REL::Relocation<func_t> func{ REL::RelocationID(1221698, 2200883) };  // VR: tested
			return func(this, a_actionType);
		}

		/**
		 * On an actor, attaches a_weapon's embedded weapon model to the node of a_3D its equip slot's body part names,
		 * unless it is there already. Does nothing for another reference.
		 */
		void AttachEmbeddedWeapon(TESObjectWEAP* a_weapon, NiAVObject* a_3D)
		{
			using func_t = decltype(&TESObjectREFR::AttachEmbeddedWeapon);
			static REL::Relocation<func_t> func{ REL::RelocationID(61752, 2201052) };  // VR: checked
			return func(this, a_weapon, a_3D);
		}

		/**
		 * Takes a reference made in game that has a location ref type and an ExtraLocation off that location's new special
		 * references (BGSLocation::AddNewSpecialRef with no type); nothing while the data loads.
		 */
		static void CleanUpNewSpecialRef(TESObjectREFR& a_ref)
		{
			using func_t = decltype(&TESObjectREFR::CleanUpNewSpecialRef);
			static REL::Relocation<func_t> func{ REL::RelocationID(220059, 2202678) };  // VR: tested
			return func(a_ref);
		}

		/**
		 * The height of the base object's bound (its bound max z less its min z), 1 without a base.
		 */
		[[nodiscard]] float GetModelBoundHeight() const
		{
			using func_t = decltype(&TESObjectREFR::GetModelBoundHeight);
			static REL::Relocation<func_t> func{ REL::RelocationID(1578647, 2201079) };  // VR: tested
			return func(this);
		}

		/**
		 * Whether the engine's rules make the reference persist: its base object's type (a teleport or random door, ...)
		 * or its extra data. The engine's bool argument is unused on every runtime.
		 */
		[[nodiscard]] bool MustRefPersist() const
		{
			using func_t = decltype(&TESObjectREFR::MustRefPersist);
			static REL::Relocation<func_t> func{ REL::RelocationID(521148, 2200817) };  // VR: tested
			return func(this);
		}

		/**
		 * Whether the reference was open when its record was loaded: its open state (ExtraDataList::GetAction(8)),
		 * inverted when the save records it changed (change flag 0x400000).
		 */
		[[nodiscard]] bool GetOriginalOpenByDefaultState() const
		{
			using func_t = decltype(&TESObjectREFR::GetOriginalOpenByDefaultState);
			static REL::Relocation<func_t> func{ REL::RelocationID(1493784, 2200851) };  // VR: tested
			return func(this);
		}

		/**
		 * The model path of the reference's model (GetTESModel), null without one.
		 */
		[[nodiscard]] const char* GetModel() const
		{
			using func_t = decltype(&TESObjectREFR::GetModel);
			static REL::Relocation<func_t> func{ REL::RelocationID(89545, 2201076) };  // VR: tested
			return func(this);
		}

		/**
		 * The length of the reference's model path (GetTESModel), 0 without a model.
		 */
		[[nodiscard]] std::uint32_t GetModelLength() const
		{
			using func_t = decltype(&TESObjectREFR::GetModelLength);
			static REL::Relocation<func_t> func{ REL::VariantID(355381, 2201075, 0x3F0640) };  // VR: tested
			return func(this);
		}

		/**
		 * The reference's scale: refScale / 100, times the NPC's height for its race (TESNPC::GetHeight) when the base
		 * is an NPC.
		 */
		[[nodiscard]] float GetScale() const
		{
			using func_t = decltype(&TESObjectREFR::GetScale);
			static REL::Relocation<func_t> func{ REL::RelocationID(911188, 2200892) };  // VR: tested
			return func(this);
		}

		/**
		 * The reference's transform from its data, not its 3D: GetOrientation, data.location and GetScale.
		 */
		void GetTransform(NiTransform& a_out) const
		{
			using func_t = decltype(&TESObjectREFR::GetTransform);
			static REL::Relocation<func_t> func{ REL::RelocationID(1523726, 2201086) };  // VR: tested
			return func(this, a_out);
		}

		/**
		 * Sets data.angle (radians) from a_rotation's Euler angles, in an actor's order for an actor. The 3D isn't moved.
		 */
		void SetOrientation(const NiMatrix3& a_rotation)
		{
			using func_t = decltype(&TESObjectREFR::SetOrientation);
			static REL::Relocation<func_t> func{ REL::RelocationID(221097, 2201084) };  // VR: tested
			return func(this, a_rotation);
		}

		/**
		 * The middle of the reference's bound, (GetBoundMin + GetBoundMax) / 2, in a_out. The game's function returns a_out,
		 * which isn't handed on here.
		 */
		void GetBoundCenter(NiPoint3& a_out) const
		{
			using func_t = decltype(&TESObjectREFR::GetBoundCenter);
			static REL::Relocation<func_t> func{ REL::VariantID(1575693, 2201091, 0x3F0E50) };  // VR: verified
			return func(this, a_out);
		}

		/**
		 * Whether a_location (world space) is inside the reference's primitive (ExtraPrimitive), placed by its
		 * transform; false without one.
		 */
		[[nodiscard]] bool IsLocationInsidePrimitive(const NiPoint3& a_location) const
		{
			using func_t = decltype(&TESObjectREFR::IsLocationInsidePrimitive);
			static REL::Relocation<func_t> func{ REL::RelocationID(1015897, 2201094) };  // VR: tested
			return func(this, a_location);
		}

		/**
		 * The space the reference is in: its interior cell, or its exterior cell's worldspace. Without a parent cell,
		 * the worldspace of its ExtraPersistentCell when that cell is exterior; null otherwise.
		 */
		[[nodiscard]] TESForm* GetSpace() const
		{
			using func_t = decltype(&TESObjectREFR::GetSpace);
			static REL::Relocation<func_t> func{ REL::RelocationID(57718, 2201165) };  // VR: tested
			return func(this);
		}

		/**
		 * Copies ExtraStartingPosition's location into a_out; a_out is left alone when the reference has none.
		 */
		void GetStartingPosition(NiPoint3& a_out) const
		{
			using func_t = decltype(&TESObjectREFR::GetStartingPosition);
			static REL::Relocation<func_t> func{ REL::VariantID(1228912, 2201162, 0x3F7290) };  // VR: tested
			return func(this, a_out);
		}

		/**
		 * The reference's encounter zone: its ExtraEncounterZone's, else its cell's, else the one of the worldspace
		 * location at its position, else the worldspace's.
		 */
		[[nodiscard]] BGSEncounterZone* GetEncounterZone() const
		{
			using func_t = decltype(&TESObjectREFR::GetEncounterZone);
			static REL::Relocation<func_t> func{ REL::RelocationID(1413642, 2202627) };  // VR: tested
			return func(this);
		}

		/**
		 * An actor's Health actor value (a fixed 100 in one life state); for another reference, the health its extra
		 * data gives its base object.
		 */
		[[nodiscard]] float GetHealth() const
		{
			using func_t = decltype(&TESObjectREFR::GetHealth);
			static REL::Relocation<func_t> func{ REL::RelocationID(715584, 2202603) };  // VR: tested
			return func(this);
		}

		/**
		 * Sets the health the reference's extra data holds for its base object (the item health GetHealth reads for a
		 * reference that isn't an actor).
		 */
		void SetHealth(float a_health)
		{
			using func_t = decltype(&TESObjectREFR::SetHealth);
			static REL::Relocation<func_t> func{ REL::RelocationID(621992, 2202604) };  // VR: tested
			return func(this, a_health);
		}

		/**
		 * A light reference's shadow depth bias from its extra light data; 0 for a reference whose base isn't a light.
		 */
		[[nodiscard]] float GetShadowDepthBias() const
		{
			using func_t = decltype(&TESObjectREFR::GetShadowDepthBias);
			static REL::Relocation<func_t> func{ REL::VariantID(1444351, 2202611, 0x467B90) };  // VR: tested
			return func(this);
		}

		/**
		 * Sets a light reference's shadow depth bias in its extra light data; nothing for a base that isn't a light.
		 */
		void SetShadowDepthBias(float a_bias)
		{
			using func_t = decltype(&TESObjectREFR::SetShadowDepthBias);
			static REL::Relocation<func_t> func{ REL::VariantID(1178414, 2202612, 0x467BC0) };  // VR: tested
			return func(this, a_bias);
		}

		/**
		 * A light reference's spot near clip: its extra light data's, or the base light's when that is 0; 0 for a base
		 * that isn't a light.
		 */
		[[nodiscard]] float GetLightSpotNearClip() const
		{
			using func_t = decltype(&TESObjectREFR::GetLightSpotNearClip);
			static REL::Relocation<func_t> func{ REL::VariantID(912397, 2202613, 0x467BF0) };  // VR: tested
			return func(this);
		}

		/**
		 * A light reference's end distance cap: its extra light data's, or its radius when that is 0; 0 for a base that
		 * isn't a light.
		 */
		[[nodiscard]] float GetEndDistanceCap() const
		{
			using func_t = decltype(&TESObjectREFR::GetEndDistanceCap);
			static REL::Relocation<func_t> func{ REL::VariantID(660433, 2202610, 0x467B00) };  // VR: tested
			return func(this);
		}

		/**
		 * A light reference's time left: ExtraTimeLeft's, else the base light's time; -1 for a base that isn't a light.
		 */
		[[nodiscard]] float GetTimeLeft() const
		{
			using func_t = decltype(&TESObjectREFR::GetTimeLeft);
			static REL::Relocation<func_t> func{ REL::VariantID(1164710, 2202614, 0x467CE0) };  // VR: tested
			return func(this);
		}

		/**
		 * Sets a light reference's time left in ExtraTimeLeft, which goes when a_time is the base light's time again;
		 * nothing for a base that isn't a light.
		 */
		void SetTimeLeft(float a_time)
		{
			using func_t = decltype(&TESObjectREFR::SetTimeLeft);
			static REL::Relocation<func_t> func{ REL::VariantID(366551, 2202615, 0x467D70) };  // VR: tested
			return func(this, a_time);
		}

		/**
		 * The volume of the radio the reference receives (GetCurrentReceiverData); 0 when it receives none.
		 */
		[[nodiscard]] float GetReceiverVolume() const
		{
			using func_t = decltype(&TESObjectREFR::GetReceiverVolume);
			static REL::Relocation<func_t> func{ REL::VariantID(1582102, 2202596, 0x467050) };  // VR: tested
			return func(this);
		}

		/**
		 * Whether the form's persistent flag (kFormFlag_Persistent) is set.
		 */
		[[nodiscard]] bool GetPersistFlagValue() const
		{
			using func_t = decltype(&TESObjectREFR::GetPersistFlagValue);
			static REL::Relocation<func_t> func{ REL::RelocationID(96063, 2200813) };  // VR: tested
			return func(this);
		}

		/**
		 * Whether the reference persists only for now: the persistent flag set, without inGameFormFlags bit 6.
		 */
		[[nodiscard]] bool GetTemporarilyPersistent() const
		{
			using func_t = decltype(&TESObjectREFR::GetTemporarilyPersistent);
			static REL::Relocation<func_t> func{ REL::RelocationID(535025, 2200814) };  // VR: tested
			return func(this);
		}

		/**
		 * Whether the reference can move: with 3D, an actor, a door that isn't a teleport, a reference with a primitive,
		 * or a 3D whose havok body is neither fixed nor keyframed. False without 3D.
		 */
		[[nodiscard]] bool IsDynamic() const
		{
			using func_t = decltype(&TESObjectREFR::IsDynamic);
			static REL::Relocation<func_t> func{ REL::VariantID(1201738, 2200899, 0x3E0CA0) };  // VR: tested
			return func(this);
		}

		/**
		 * The index of a_object's item in the inventory list (BGSInventoryList::FindItemIndex); -1 without a list.
		 */
		[[nodiscard]] std::uint32_t FindInventoryItemIndex(TESBoundObject* a_object) const
		{
			using func_t = decltype(&TESObjectREFR::FindInventoryItemIndex);
			static REL::Relocation<func_t> func{ REL::RelocationID(515457, 2200969) };  // VR: tested
			return func(this, a_object);
		}

		/**
		 * Sets a_originalRef as the original reference of a_object's inventory stacks (every item's when null): only of
		 * stacks without one, or of all of them with a_overwrite. Nothing without an inventory list.
		 */
		void SetItemOriginalReference(const ObjectRefHandle& a_originalRef, bool a_overwrite, TESForm* a_object)
		{
			using func_t = decltype(&TESObjectREFR::SetItemOriginalReference);
			static REL::Relocation<func_t> func{ REL::RelocationID(781701, 2200968) };  // VR: tested
			return func(this, a_originalRef, a_overwrite, a_object);
		}

		/**
		 * Adds the base container's entries that carry their own extra data (ContainerItemExtra: owner, condition, ...)
		 * to the inventory, each with that data. Each call adds them again.
		 */
		void InitFromContainerExtra()
		{
			using func_t = decltype(&TESObjectREFR::InitFromContainerExtra);
			static REL::Relocation<func_t> func{ REL::RelocationID(1074954, 2200966) };  // VR: tested
			return func(this);
		}

		/**
		 * Removes from the inventory the items that came from the leveled item list a_leveledItem.
		 */
		void RemoveAllFromLeveledItem(TESForm* a_leveledItem)
		{
			using func_t = decltype(&TESObjectREFR::RemoveAllFromLeveledItem);
			static REL::Relocation<func_t> func{ REL::RelocationID(279984, 2200960) };  // VR: tested
			return func(this, a_leveledItem);
		}

		/**
		 * Records a_alias of a_quest (with its alias packages, may be null) in the reference's alias instances
		 * (ExtraDataList::AddAliasToExtraInstanceArray) and marks the reference changed. It doesn't fill the alias.
		 */
		void AddQuestAlias(TESQuest* a_quest, BGSRefAlias* a_alias, BSTArray<TESPackage*>* a_packages)
		{
			using func_t = decltype(&TESObjectREFR::AddQuestAlias);
			static REL::Relocation<func_t> func{ REL::RelocationID(982718, 2200876) };  // VR: tested
			return func(this, a_quest, a_alias, a_packages);
		}

		/**
		 * Takes a_alias out of the reference's alias instances, and off its inventory items; nothing for null.
		 */
		void RemoveQuestAlias(BGSRefAlias* a_alias)
		{
			using func_t = decltype(&TESObjectREFR::RemoveQuestAlias);
			static REL::Relocation<func_t> func{ REL::RelocationID(450620, 2200877) };  // VR: checked
			return func(this, a_alias);
		}

		/**
		 * Whether a_limb's dismemberment has been applied to the 3D (the reference's dismembered-limbs extra data).
		 */
		[[nodiscard]] bool GetDismembermentAppliedTo3D(BGSBodyPartDefs::LIMB_ENUM a_limb) const
		{
			using func_t = decltype(&TESObjectREFR::GetDismembermentAppliedTo3D);
			static REL::Relocation<func_t> func{ REL::RelocationID(160069, 2201107) };  // VR: tested
			return func(this, a_limb);
		}

		/**
		 * Marks a_limb's dismemberment as applied to the 3D, when the reference has dismembered-limbs extra data.
		 */
		void SetDismembermentAppliedTo3D(BGSBodyPartDefs::LIMB_ENUM a_limb)
		{
			using func_t = decltype(&TESObjectREFR::SetDismembermentAppliedTo3D);
			static REL::Relocation<func_t> func{ REL::RelocationID(1569670, 2201106) };  // VR: tested
			return func(this, a_limb);
		}

		/**
		 * The cause of death the reference's dismembered-limbs extra data records; kCauseOfDeathNone without it.
		 */
		[[nodiscard]] BGSBodyPartDefs::CAUSE_OF_DEATH GetCauseofDeath() const
		{
			using func_t = decltype(&TESObjectREFR::GetCauseofDeath);
			static REL::Relocation<func_t> func{ REL::VariantID(771611, 2201108, 0x3F1DC0) };  // VR: tested
			return func(this);
		}

		/**
		 * With 3D, keeps the 3D's ragdoll state in ExtraRagDollData (ExtraDataList::SetRagDollData); RestoreRagDollData
		 * puts it back.
		 */
		void SaveRagDollData()
		{
			using func_t = decltype(&TESObjectREFR::SaveRagDollData);
			static REL::Relocation<func_t> func{ REL::VariantID(1169449, 2200874, 0x3DF9F0) };  // VR: tested
			return func(this);
		}

		/**
		 * Whether the lights of a_3D's reference (FindReferenceFor3D) can be attached now: true when it has 3D and its
		 * cell is attached; otherwise flags its loaded data to attach them later. False without a reference or 3D.
		 */
		static bool ShouldAttachLightsFor3D(NiAVObject* a_3D)
		{
			using func_t = decltype(&TESObjectREFR::ShouldAttachLightsFor3D);
			static REL::Relocation<func_t> func{ REL::RelocationID(580392, 2201083) };  // VR: tested
			return func(a_3D);
		}

		/**
		 * For a talking activator (base TACT), starts the "Talking" controller sequence of its 3D.
		 */
		void TalkingSequenceStart()
		{
			using func_t = decltype(&TESObjectREFR::TalkingSequenceStart);
			static REL::Relocation<func_t> func{ REL::RelocationID(55861, 2201097) };  // VR: checked
			return func(this);
		}

		/**
		 * Moves a talking activator's running "Talking" sequence along with the lip-sync phonemes of the voice it plays.
		 */
		void TalkingSequenceUpdate()
		{
			using func_t = decltype(&TESObjectREFR::TalkingSequenceUpdate);
			static REL::Relocation<func_t> func{ REL::RelocationID(42019, 2201098) };  // VR: checked
			return func(this);
		}

		/**
		 * Stops a talking activator's "Talking" sequence and updates its 3D.
		 */
		void TalkingSequenceStop()
		{
			using func_t = decltype(&TESObjectREFR::TalkingSequenceStop);
			static REL::Relocation<func_t> func{ REL::RelocationID(280651, 2201099) };  // VR: checked
			return func(this);
		}

		/**
		 * Reapplies the stencil setting to the 3D's nodes, when the 3D's BSXFlags ask for it (flag 2).
		 */
		void UpdateReference3DStencilRef()
		{
			using func_t = decltype(&TESObjectREFR::UpdateReference3DStencilRef);
			static REL::Relocation<func_t> func{ REL::RelocationID(196758, 2201072) };  // VR: checked
			return func(this);
		}

		/**
		 * On an actor with 3D, takes a_weapon's embedded weapon model off its 3D (AttachEmbeddedWeapon's undo); nothing
		 * for a weapon without an embedded model.
		 */
		void DetachEmbeddedWeapon(TESObjectWEAP* a_weapon)
		{
			using func_t = decltype(&TESObjectREFR::DetachEmbeddedWeapon);
			static REL::Relocation<func_t> func{ REL::VariantID(912970, 2200977, 0x3E6590) };  // VR: checked
			return func(this, a_weapon);
		}

		/**
		 * Records an animation sound under a_key in ExtraAnimSounds (made on first use), so StartSavedAnimSounds can
		 * start it again: a_nodeName is the 3D's node it plays from, a_descriptorID the sound descriptor's form ID.
		 */
		void AddAnimSound(const BSFixedString& a_key, const BSFixedString& a_nodeName, std::uint32_t a_descriptorID)
		{
			using func_t = decltype(&TESObjectREFR::AddAnimSound);
			static REL::Relocation<func_t> func{ REL::VariantID(1049923, 2202597, 0x4670B0) };  // VR: tested
			return func(this, a_key, a_nodeName, a_descriptorID);
		}

		/**
		 * Removes the animation sound under a_key from ExtraAnimSounds, and the extra once it is empty.
		 */
		void RemoveAnimSound(const BSFixedString& a_key)
		{
			using func_t = decltype(&TESObjectREFR::RemoveAnimSound);
			static REL::Relocation<func_t> func{ REL::VariantID(1461326, 2202598, 0x467300) };  // VR: tested
			return func(this, a_key);
		}

		/**
		 * Starts again every animation sound ExtraAnimSounds records (BGSAnimSoundStateManager::StartSavedSound).
		 */
		void StartSavedAnimSounds()
		{
			using func_t = decltype(&TESObjectREFR::StartSavedAnimSounds);
			static REL::Relocation<func_t> func{ REL::RelocationID(1540779, 2202599) };  // VR: checked
			return func(this);
		}

		/**
		 * Plays a weapon reference's fire sounds at its 3D (TESAudio::PlayWeaponFireSounds), setting up its
		 * ExtraWeaponAttackSound from the base weapon on first use; nothing without 3D.
		 */
		void PlayWeaponFireSounds()
		{
			using func_t = decltype(&TESObjectREFR::PlayWeaponFireSounds);
			static REL::Relocation<func_t> func{ REL::VariantID(210811, 2202600, 0x4674A0) };  // VR: tested
			return func(this);
		}

		/**
		 * The value of everything the reference holds: its inventory list's items (BGSInventoryItem::GetInventoryValue),
		 * or without a list, its base container's entries.
		 */
		[[nodiscard]] std::int32_t GetInventoryValue() const
		{
			using func_t = decltype(&TESObjectREFR::GetInventoryValue);
			static REL::Relocation<func_t> func{ REL::RelocationID(1192768, 2200975) };  // VR: tested
			return func(this);
		}

		/**
		 * Replaces the reference's model: for an NPC with a biped, TESNPC::ReplaceRefModel and true; otherwise the
		 * base's TESObject::ReplaceModel (slot 52) and its answer.
		 */
		bool ReplaceModel()
		{
			using func_t = decltype(&TESObjectREFR::ReplaceModel);
			static REL::Relocation<func_t> func{ REL::RelocationID(1419301, 2201073) };  // VR: tested
			return func(this);
		}

		/**
		 * False on every runtime: the game's editor-marker test is compiled out, and the engine's one caller still asks.
		 */
		[[nodiscard]] bool IsEditorMarker() const
		{
			using func_t = decltype(&TESObjectREFR::IsEditorMarker);
			static REL::Relocation<func_t> func{ REL::RelocationID(1199609, 2201096) };  // VR: tested
			return func(this);
		}

		/**
		 * The enchantment charge left: ExtraCharge's, or the base's full charge (TESEnchantableForm::GetFormBaseCharge)
		 * without one.
		 */
		[[nodiscard]] float GetCurrentCharge() const
		{
			using func_t = decltype(&TESObjectREFR::GetCurrentCharge);
			static REL::Relocation<func_t> func{ REL::VariantID(994715, 2202601, 0x467530) };  // VR: tested
			return func(this);
		}

		/**
		 * Sets the enchantment charge left in ExtraCharge, removing the extra when a_charge is the base's full charge;
		 * nothing when the base isn't a TESEnchantableForm.
		 */
		void SetCurrentCharge(float a_charge)
		{
			using func_t = decltype(&TESObjectREFR::SetCurrentCharge);
			static REL::Relocation<func_t> func{ REL::VariantID(23739, 2202602, 0x467580) };  // VR: tested
			return func(this, a_charge);
		}

		/**
		 * Adds the reference to the cell TESDataHandler::SelectCell gives for data.location, when that cell isn't
		 * parentCell; nothing when no cell is found there. SelectCell uses TES's worldspace, which stays the last
		 * exterior's while the player is in an interior: an interior reference then moves to that worldspace's cell.
		 */
		void UpdateParentCell()
		{
			using func_t = decltype(&TESObjectREFR::UpdateParentCell);
			static REL::Relocation<func_t> func{ REL::VariantID(1080481, 2201170, 0x3F7780) };  // VR: tested
			return func(this);
		}

		[[nodiscard]] Hazard* IsHazard();

		/**
		 * Gives the reference an owner, an NPC or a faction; null clears it, and a linked door's with it.
		 */
		void SetOwner(TESForm* a_owner)
		{
			using func_t = decltype(&TESObjectREFR::SetOwner);
			static REL::Relocation<func_t> func{ REL::RelocationID(750649, 2202623) };  // VR: tested
			return func(this, a_owner);
		}

		/**
		 * Locks the lock the reference has; does nothing without one.
		 */
		void Lock()
		{
			using func_t = decltype(&TESObjectREFR::Lock);
			static REL::Relocation<func_t> func{ REL::RelocationID(212444, 2202652) };  // VR: tested
			return func(this);
		}

		void RemoveLock()
		{
			using func_t = decltype(&TESObjectREFR::RemoveLock);
			static REL::Relocation<func_t> func{ REL::RelocationID(944514, 2202647) };  // VR: verified
			return func(this);
		}

		/**
		 * Takes a_damage off a destructible reference's health.
		 */
		void DamageObject(float a_damage, bool a_selfDamage)
		{
			using func_t = decltype(&TESObjectREFR::DamageObject);
			static REL::Relocation<func_t> func{ REL::RelocationID(771685, 2200750) };  // VR: tested
			return func(this, a_damage, a_selfDamage);
		}

		/**
		 * Whether the reference has the object equipped; a_stackID, when not null, gets its stack.
		 */
		[[nodiscard]] bool WearingObject(TESBoundObject* a_object, std::uint32_t* a_stackID)
		{
			using func_t = decltype(&TESObjectREFR::WearingObject);
			static REL::Relocation<func_t> func{ REL::RelocationID(1079367, 2200933) };  // VR: tested
			return func(this, a_object, a_stackID);
		}

		/**
		 * The activation text the HUD shows for the reference.
		 */
		void GetActivateText(BSStringT<char>& a_text)
		{
			using func_t = decltype(&TESObjectREFR::GetActivateText);
			static REL::Relocation<func_t> func{ REL::RelocationID(1077221, 2201128) };  // VR: tested
			return func(this, a_text);
		}

		/**
		 * Whether the furniture has a marker nobody uses.
		 */
		[[nodiscard]] bool HasFreeMarker(bool a_ignoreReservations)
		{
			using func_t = decltype(&TESObjectREFR::HasFreeMarker);
			static REL::Relocation<func_t> func{ REL::RelocationID(157232, 2202569) };  // VR: tested
			return func(this, a_ignoreReservations);
		}

		/**
		 * Marks a marker of the furniture as used by a_actor, or free again, unless another actor uses it. With
		 * a_ignoreReservations false a marker that another actor reserved is refused as well; the game passes true. The game's
		 * function answers whether it did it, which isn't handed on here.
		 */
		void SetMarkerUsed(std::uint32_t a_marker, Actor& a_actor, bool a_used, bool a_ignoreReservations)
		{
			using func_t = decltype(&TESObjectREFR::SetMarkerUsed);
			static REL::Relocation<func_t> func{ REL::RelocationID(132520, 2202567) };  // VR: tested
			return func(this, a_marker, a_actor, a_used, a_ignoreReservations);
		}

		/**
		 * Whether the reference is shown at a distance: by its own flag or its base object's.
		 */
		[[nodiscard]] bool GetVisibleDistant() const
		{
			using func_t = decltype(&TESObjectREFR::GetVisibleDistant);
			static REL::Relocation<func_t> func{ REL::RelocationID(109874, 2200805) };  // VR: tested
			return func(this);
		}

		void SetVisibleDistant(bool a_visible)
		{
			using func_t = decltype(&TESObjectREFR::SetVisibleDistant);
			static REL::Relocation<func_t> func{ REL::RelocationID(1425899, 2200806) };  // VR: tested
			return func(this, a_visible);
		}

		/**
		 * Takes the reference's light out of the scene and its extra data; with a_spellEffectLight, the spell effect's.
		 */
		void RemoveLight(bool a_spellEffectLight)
		{
			using func_t = decltype(&TESObjectREFR::RemoveLight);
			static REL::Relocation<func_t> func{ REL::RelocationID(162205, 2200909) };  // VR: verified
			return func(this, a_spellEffectLight);
		}

		/**
		 * Adds the water of a placed water reference to the water system.
		 */
		void AddWaterRefToWaterSystem()
		{
			using func_t = decltype(&TESObjectREFR::AddWaterRefToWaterSystem);
			static REL::Relocation<func_t> func{ REL::RelocationID(1524174, 2201187) };  // VR: tested
			return func(this);
		}

		void RemoveWaterRefFromWaterSystem()
		{
			using func_t = decltype(&TESObjectREFR::RemoveWaterRefFromWaterSystem);
			static REL::Relocation<func_t> func{ REL::RelocationID(805657, 2201188) };  // VR: tested
			return func(this);
		}

		/**
		 * Sets one angle of data.angle (radians), as SetAngleOnReference does for all three.
		 */
		void SetAngleOnReferenceY(float a_angle)
		{
			using func_t = decltype(&TESObjectREFR::SetAngleOnReferenceY);
			static REL::Relocation<func_t> func{ REL::RelocationID(942682, 2201136) };  // VR: tested
			return func(this, a_angle);
		}

		/**
		 * Whether the base object's flags ask for the reference to be seen at any distance (Is Full LOD).
		 */
		[[nodiscard]] bool MustBeVisibleDistant()
		{
			using func_t = decltype(&TESObjectREFR::MustBeVisibleDistant);
			static REL::Relocation<func_t> func{ REL::RelocationID(375876, 2200804) };  // VR: tested
			return func(this);
		}

		/**
		 * The reference's position with its worldspace, or its cell inside.
		 */
		[[nodiscard]] BGSWorldLocation GetWorldLocation()
		{
			using func_t = decltype(&TESObjectREFR::GetWorldLocation);
			static REL::Relocation<func_t> func{ REL::RelocationID(531693, 2201132) };  // VR: tested
			return func(this);
		}

		/**
		 * How many items of a_type with a_keyword the reference carries; a null a_keyword or a_type kNONE takes any. a_items, when
		 * given, gets each such form once. Takes the inventory's read lock, or counts the base container without a list.
		 */
		[[nodiscard]] std::uint32_t GetKeywordItemCount(BGSKeyword* a_keyword, ENUM_FORM_ID a_type, bool a_wornOnly, BSScrapArray<TESForm*>* a_items)
		{
			using func_t = decltype(&TESObjectREFR::GetKeywordItemCount);
			static REL::Relocation<func_t> func{ REL::RelocationID(130321, 2200994) };  // VR: verified
			return func(this, a_keyword, a_type, a_wornOnly, a_items);
		}

		/**
		 * Puts the reference's 3D at a_time seconds of a_sequence without playing it, clamped to the sequence; the manager's other
		 * sequences stop. False without 3D, a manager or such a sequence.
		 */
		bool SetSequencePosition(NiControllerManager* a_manager, const char* a_sequence, float a_time)
		{
			using func_t = decltype(&TESObjectREFR::SetSequencePosition);
			static REL::Relocation<func_t> func{ REL::RelocationID(854236, 2200766) };  // VR: checked
			return func(this, a_manager, a_sequence, a_time);
		}

		/**
		 * The biped slot the NPC's race has for a shield (a BIPED_OBJECT), -1 for a reference that isn't an NPC.
		 */
		[[nodiscard]] std::int32_t GetShieldObject() const
		{
			using func_t = decltype(&TESObjectREFR::GetShieldObject);
			static REL::Relocation<func_t> func{ REL::RelocationID(1378515, 2200837) };  // VR: tested
			return func(this);
		}

		/**
		 * The biped slot the NPC's race has for the body (a BIPED_OBJECT), -1 for a reference that isn't an NPC.
		 */
		[[nodiscard]] std::int32_t GetBodyObject() const
		{
			using func_t = decltype(&TESObjectREFR::GetBodyObject);
			static REL::Relocation<func_t> func{ REL::VariantID(846695, 2200839, 0x3DE200) };  // VR: tested
			return func(this);
		}

		/**
		 * A placed light's a_fade with its own fade offset added (ExtraLightFade); any other reference gives a_fade back.
		 */
		[[nodiscard]] float GetFade(float a_fade) const
		{
			using func_t = decltype(&TESObjectREFR::GetFade);
			static REL::Relocation<func_t> func{ REL::RelocationID(141848, 2202609) };  // VR: tested
			return func(this, a_fade);
		}

		/**
		 * Swaps the reference's 3D pointer for a_object (null: lets the old one go later and frees the loaded data), with the
		 * visibility lists and the loaded event told, but no collision, animation or attachment work.
		 */
		void Set3DVerySimple(NiAVObject* a_object)
		{
			using func_t = decltype(&TESObjectREFR::Set3DVerySimple);
			static REL::Relocation<func_t> func{ REL::RelocationID(678342, 2201057) };  // VR: tested
			return func(this, a_object);
		}

		/**
		 * Takes the stacks flagged temporary out of the inventory, under its lock; nothing without an inventory list.
		 */
		void RemoveTemporaryInventoryItems()
		{
			using func_t = decltype(&TESObjectREFR::RemoveTemporaryInventoryItems);
			static REL::Relocation<func_t> func{ REL::RelocationID(193158, 2200950) };  // VR: tested
			return func(this);
		}

		/**
		 * ExtraDataList::GetEnableStateParent of the reference's extra data: an empty handle without a parent.
		 */
		[[nodiscard]] ObjectRefHandle GetEnableStateParent()
		{
			using func_t = decltype(&TESObjectREFR::GetEnableStateParent);
			static REL::Relocation<func_t> func{ REL::RelocationID(1025526, 2202691) };  // VR: verified
			return func(this);
		}

		/**
		 * Whether the reference's cell is loaded and attached (TES::IsCellLoaded); false without a cell.
		 */
		[[nodiscard]] bool IsCellAttached() const
		{
			using func_t = decltype(&TESObjectREFR::IsCellAttached);
			static REL::Relocation<func_t> func{ REL::RelocationID(1505959, 2200811) };  // VR: tested
			return func(this);
		}

		/**
		 * Whether the reference is a placed light flagged to never fade out with distance.
		 */
		[[nodiscard]] bool GetNeverFades() const
		{
			using func_t = decltype(&TESObjectREFR::GetNeverFades);
			static REL::Relocation<func_t> func{ REL::VariantID(689506, 2200779, 0x3DBC90) };  // VR: tested
			return func(this);
		}

		/**
		 * Adds what a leveled list gave (TESLeveledList::CalculateCurrentFormList), with mods, names and extra data. a_leveledItem is
		 * the list, kept in the items' extra data, or null; a_suppressMessages hides the player's messages.
		 */
		void AddCalcedObjectsToInventory(BSScrapArray<CALCED_OBJECT>& a_objects, bool a_suppressMessages, TESForm* a_leveledItem)
		{
			using func_t = decltype(&TESObjectREFR::AddCalcedObjectsToInventory);
			static REL::Relocation<func_t> func{ REL::RelocationID(137743, 2200956) };  // VR: tested
			return func(this, a_objects, a_suppressMessages, a_leveledItem);
		}

		/**
		 * Keeps a_sequence in the extra data as the last animation that ended, which the save has the 3D put back to.
		 */
		void SetLastFinishedSequence(const char* a_sequence)
		{
			using func_t = decltype(&TESObjectREFR::SetLastFinishedSequence);
			static REL::Relocation<func_t> func{ REL::RelocationID(1032699, 2200732) };  // VR: tested
			return func(this, a_sequence);
		}

		/**
		 * Adds a_item and marks its stacks temporary (Stack::Flag::kTemporary).
		 */
		void AddTemporaryInventoryItem(BGSInventoryItem& a_item)
		{
			using func_t = decltype(&TESObjectREFR::AddTemporaryInventoryItem);
			static REL::Relocation<func_t> func{ REL::RelocationID(530779, 2200948) };  // VR: tested
			return func(this, a_item);
		}

		/**
		 * AddInventoryItem for a reference that has an inventory (a container component); does nothing for any other. The code
		 * reads a_from on no version.
		 */
		void AddBoundObjectItem(TESBoundObject* a_object, BSTSmartPointer<ExtraDataList> a_extra, std::int32_t a_count, TESObjectREFR* a_from)
		{
			using func_t = decltype(&TESObjectREFR::AddBoundObjectItem);
			static REL::Relocation<func_t> func{ REL::RelocationID(1129665, 2200918) };  // VR: tested
			return func(this, a_object, a_extra, a_count, a_from);
		}

		/**
		 * Whether the static or movable static is plain enough to be put with others of its kind in one draw: no animation, link,
		 * enable parent or location.
		 */
		[[nodiscard]] bool CanCollectObject()
		{
			using func_t = decltype(&TESObjectREFR::CanCollectObject);
			static REL::Relocation<func_t> func{ REL::RelocationID(55415, 2201025) };  // VR: tested
			return func(this);
		}

		/**
		 * Whether the 3D of the reference has its collision turned off.
		 */
		[[nodiscard]] bool GetNoCollision() const
		{
			using func_t = decltype(&TESObjectREFR::GetNoCollision);
			static REL::Relocation<func_t> func{ REL::RelocationID(393708, 2200735) };  // VR: tested
			return func(this);
		}

		/**
		 * Whether a quest alias holds the reference as a quest object.
		 */
		[[nodiscard]] bool GetQuestObject()
		{
			using func_t = decltype(&TESObjectREFR::GetQuestObject);
			static REL::Relocation<func_t> func{ REL::RelocationID(608378, 2200833) };  // VR: tested
			return func(this);
		}

		/**
		 * Whether someone but a_user sits, sleeps or works at the furniture or terminal; also who only reserved a marker, without
		 * a_ignoreReservations.
		 */
		[[nodiscard]] bool HasUsersOtherThan(Actor* a_user, bool a_ignoreReservations)
		{
			using func_t = decltype(&TESObjectREFR::HasUsersOtherThan);
			static REL::Relocation<func_t> func{ REL::RelocationID(195577, 2202574) };  // VR: tested
			return func(this, a_user, a_ignoreReservations);
		}

		/**
		 * Sets where the actor's packages count from, as near editor location ones do: a mod's own spawn has none.
		 */
		void SetPackageStartLocation(TESWorldSpace* a_world, TESObjectCELL* a_cell, const NiPoint3& a_position, float a_angle)
		{
			using func_t = decltype(&TESObjectREFR::SetPackageStartLocation);
			static REL::Relocation<func_t> func{ REL::RelocationID(1137261, 2202707) };  // VR: tested
			return func(this, a_world, a_cell, a_position, a_angle);
		}

		/**
		 * Makes the animation graph of the reference's 3D and starts it, for an object that has one. Not for a dead one or one
		 * without 3D.
		 */
		void InitAnimation()
		{
			using func_t = decltype(&TESObjectREFR::InitAnimation);
			static REL::Relocation<func_t> func{ REL::RelocationID(1314665, 2201485) };  // VR: checked
			return func(this);
		}

		/**
		 * The biped slot the reference's race wears a Pip-Boy in; kNone for one that is no character.
		 */
		[[nodiscard]] BIPED_OBJECT GetPipboyObject()
		{
			using func_t = decltype(&TESObjectREFR::GetPipboyObject);
			static REL::Relocation<func_t> func{ REL::RelocationID(1112767, 2200838) };  // VR: tested
			return func(this);
		}

		/**
		 * Tunes the radio receiver to a_frequency and keeps it in the reference's extra data. False for one that is no receiver.
		 */
		bool SetReceiverFrequency(float a_frequency)
		{
			using func_t = decltype(&TESObjectREFR::SetReceiverFrequency);
			static REL::Relocation<func_t> func{ REL::VariantID(1118615, 2202593, 0x466B10) };  // VR: tested
			return func(this, a_frequency);
		}

		/**
		 * Casts a_item on the reference at once, by a_caster and with a_source as what it comes from: queued for the main thread, as
		 * the game does for poison and food.
		 */
		void QuickRelease(MagicItem* a_item, TESObjectREFR* a_caster, TESBoundObject* a_source)
		{
			using func_t = decltype(&TESObjectREFR::QuickRelease);
			static REL::Relocation<func_t> func{ REL::RelocationID(833698, 2201036) };  // VR: checked
			return func(this, a_item, a_caster, a_source);
		}

		/**
		 * What a plugin's file says of a reference that is seen from afar.
		 */
		struct DISTANT_3D_REF_DATA
		{
		public:
			// members
			TESBoundObject* baseObject;   // 00
			float           position[3];  // 08 - whole game units; the fractions hold the land's normal there, packed
			float           scale;        // 14 - in whole percents, plus 0.97
			float           rotation[3];  // 18 - in radians
		};
		static_assert(sizeof(DISTANT_3D_REF_DATA) == 0x28);

		/**
		 * The interaction the reference takes part in, by its extra data (ExtraDataList::GetInteraction). False when
		 * there is none and a_interaction was null: it stays as it was then.
		 */
		[[nodiscard]] bool GetInteraction(BSTSmartPointer<RefrInteraction>& a_interaction)
		{
			using func_t = decltype(&TESObjectREFR::GetInteraction);
			static REL::Relocation<func_t> func{ REL::RelocationID(1290196, 2200870) };  // VR: checked
			return func(this, a_interaction);
		}

		/**
		 * Adds what leveled lists have picked to the reference's inventory. a_leveledItemID is the list's form ID, which is kept with each
		 * item; with an outfit it isn't read. An NPC given a weapon gets what the weapon's npcAddAmmoList picks too, and a reference
		 * without an inventory gets its container's items first.
		 */
		void AddObjectsAsLeveledItem(BSScrapArray<CALCED_OBJECT>& a_objects, std::int32_t a_leveledItemID, BGSOutfit* a_outfit)
		{
			using func_t = decltype(&TESObjectREFR::AddObjectsAsLeveledItem);
			static REL::Relocation<func_t> func{ REL::RelocationID(44391, 2200957) };  // VR: tested
			return func(this, a_objects, a_leveledItemID, a_outfit);
		}

		/**
		 * Makes an empty reference, an actor, a projectile or a hazard, by its form type (ENUM_FORM_ID). a_add is
		 * passed to an actor's constructor.
		 */
		[[nodiscard]] static ObjectRefHandle CreateReference(std::uint8_t a_formType, bool a_add)
		{
			using func_t = decltype(&TESObjectREFR::CreateReference);
			static REL::Relocation<func_t> func{ REL::RelocationID(744432, 2200771) };  // VR: tested
			return func(a_formType, a_add);
		}

		/**
		 * The level the engine calculates for the reference: its encounter zone's, the worldspace's for the place,
		 * else the player's. a_allowShift adds a small number that changes with each call. The engine's name is
		 * GetCalcLevel too; this one is ours.
		 */
		[[nodiscard]] std::uint16_t CalcLevel(bool a_allowShift)
		{
			using func_t = decltype(&TESObjectREFR::CalcLevel);
			static REL::Relocation<func_t> func{ REL::RelocationID(1134005, 2202630) };  // VR: tested
			return func(this, a_allowShift);
		}

		/**
		 * Reads the place and the scale of a reference that is seen from afar out of a plugin's file, without loading
		 * it. False when the file isn't at a reference.
		 */
		[[nodiscard]] static bool GetDistant3DDataFromFile(TESFile* a_file, DISTANT_3D_REF_DATA* a_data)
		{
			using func_t = decltype(&TESObjectREFR::GetDistant3DDataFromFile);
			static REL::Relocation<func_t> func{ REL::VariantID(1297504, 2201153, 0x3F6CF0) };  // VR: checked
			return func(a_file, a_data);
		}

		/**
		 * Whether the reference is of an NPC and has the extra data of a leveled one.
		 */
		[[nodiscard]] bool HasLeveledCreatureCalced()
		{
			using func_t = decltype(&TESObjectREFR::HasLeveledCreatureCalced);
			static REL::Relocation<func_t> func{ REL::RelocationID(544297, 2202656) };  // VR: tested
			return func(this);
		}

		/**
		 * Whether the reference makes a cell's precomputed visibility and combined meshes wrong. False for a cell of
		 * another plugin.
		 */
		[[nodiscard]] bool InvalidatesPreCalcDataForCell(TESObjectCELL* a_cell)
		{
			using func_t = decltype(&TESObjectREFR::InvalidatesPreCalcDataForCell);
			static REL::Relocation<func_t> func{ REL::RelocationID(332226, 2201029) };  // VR: tested
			return func(this, a_cell);
		}

		/**
		 * Whether the reference's 3D is loaded before the others'.
		 */
		[[nodiscard]] bool Is3DHighPriority()
		{
			using func_t = decltype(&TESObjectREFR::Is3DHighPriority);
			static REL::Relocation<func_t> func{ REL::RelocationID(1239016, 2201047) };  // VR: checked
			return func(this);
		}

		/**
		 * Notes in the extra data how a body died, and takes a limb off or blows it up unless a_limb is none. a_offset
		 * is where along the bone the cut is.
		 */
		void SetDismembered(BGSBodyPartDefs::LIMB_ENUM a_limb, BGSObjectInstance& a_weapon, BGSBodyPartDefs::CAUSE_OF_DEATH a_cause, BGSBodyPartDefs::LIMB_ENUM a_lastHitLimb, bool a_explode, BSFixedString& a_severRoot, float a_offset)
		{
			using func_t = decltype(&TESObjectREFR::SetDismembered);
			static REL::Relocation<func_t> func{ REL::RelocationID(706134, 2201103) };  // VR: tested
			return func(this, a_limb, a_weapon, a_cause, a_lastHitLimb, a_explode, a_severRoot, a_offset);
		}

		/**
		 * The reference's lock, or that of the door it teleports to.
		 */
		[[nodiscard]] const ExtraLock* GetExtraLock() const
		{
			using func_t = decltype(&TESObjectREFR::GetExtraLock);
			static REL::Relocation<func_t> func{ REL::RelocationID(823850, 2202654) };  // VR: tested
			return func(this);
		}

		/**
		 * The best weapon the reference carries, an empty instance without one. kNone takes any combat type and -1 any WEAPON_TYPE.
		 * a_score gets its score and may be null.
		 */
		[[nodiscard]] BGSObjectInstanceT<TESObjectWEAP> GetBestWeapon(COMBAT_WEAPON_TYPE a_combatType, std::int32_t a_weaponType, bool a_useCanNotWear, float* a_score) const
		{
			using func_t = decltype(&TESObjectREFR::GetBestWeapon);
			static REL::Relocation<func_t> func{ REL::RelocationID(731481, 2200992) };  // VR: tested
			return func(this, a_combatType, a_weaponType, a_useCanNotWear, a_score);
		}

		/**
		 * Moves a number of caps from this reference to another.
		 */
		void PayGoldToContainer(TESObjectREFR* a_container, std::int32_t a_amount)
		{
			using func_t = decltype(&TESObjectREFR::PayGoldToContainer);
			static REL::Relocation<func_t> func{ REL::RelocationID(816558, 2200924) };  // VR: verified
			return func(this, a_container, a_amount);
		}

		/**
		 * Moves the reference to where the editor placed it, and sets it to its angle there. a_allowUnloaded lets it leave the loaded area;
		 * without it the call can say false and do nothing. a_location is the cell or worldspace to look it up for, null for its own.
		 */
		bool MoveToEditorLocation(TESForm* a_location, bool a_allowUnloaded)
		{
			using func_t = decltype(&TESObjectREFR::MoveToEditorLocation);
			static REL::Relocation<func_t> func{ REL::RelocationID(1430102, 2200739) };  // VR: tested
			return func(this, a_location, a_allowUnloaded);
		}

		/**
		 * Whether the reference carries a quest item.
		 */
		[[nodiscard]] bool HasQuestObject() const
		{
			using func_t = decltype(&TESObjectREFR::HasQuestObject);
			static REL::Relocation<func_t> func{ REL::RelocationID(1486127, 2200834) };  // VR: tested
			return func(this);
		}

		/**
		 * Whether the reference carries an item that a quest's alias holds.
		 */
		[[nodiscard]] bool HasAliasedObject() const
		{
			using func_t = decltype(&TESObjectREFR::HasAliasedObject);
			static REL::Relocation<func_t> func{ REL::RelocationID(1392270, 2200835) };  // VR: tested
			return func(this);
		}

		/**
		 * What the reference has equipped in a biped slot, of one form type, from its inventory. An empty instance without one.
		 */
		[[nodiscard]] BGSObjectInstance GetEquippedObject(BIPED_OBJECT a_slot, ENUM_FORM_ID a_formType) const
		{
			using func_t = decltype(&TESObjectREFR::GetEquippedObject);
			static REL::Relocation<func_t> func{ REL::RelocationID(380889, 2200978) };  // VR: tested
			return func(this, a_slot, a_formType);
		}

		/**
		 * The name of the place the reference is in: its interior cell's, or the one its worldspace has for the position.
		 */
		[[nodiscard]] const BGSLocalizedString& GetMapNameForLocation() const
		{
			using func_t = decltype(&TESObjectREFR::GetMapNameForLocation);
			static REL::Relocation<func_t> func{ REL::RelocationID(522775, 2200852) };  // VR: tested
			return func(this);
		}

		/**
		 * The reference's location ref type: its base object's, or the first of its own.
		 */
		[[nodiscard]] BGSLocationRefType* GetFirstLocationRefType() const
		{
			using func_t = decltype(&TESObjectREFR::GetFirstLocationRefType);
			static REL::Relocation<func_t> func{ REL::RelocationID(1204713, 2202675) };  // VR: tested
			return func(this);
		}

		/**
		 * Whether a base object, or the base object of a reference, has the keyword of an ash or goo pile.
		 */
		[[nodiscard]] static bool IsAshPile(const TESForm* a_form)
		{
			using func_t = decltype(&TESObjectREFR::IsAshPile);
			static REL::Relocation<func_t> func{ REL::RelocationID(12825, 2201129) };  // VR: tested
			return func(a_form);
		}

		/**
		 * What the 3D of a wire is made with: its base form's values, and the reference's own ends, thickness and slack. Nothing for a
		 * reference of another kind.
		 */
		void GetSplineGenerationParams(BSProceduralGeometry::BendableSpline::GenerationParams& a_params) const
		{
			using func_t = decltype(&TESObjectREFR::GetSplineGenerationParams);
			static REL::Relocation<func_t> func{ REL::RelocationID(1187357, 2201120) };  // VR: tested
			return func(this, a_params);
		}

		// members
		TESObjectCELL*                 parentCell;     // 0B8
		OBJ_REFR                       data;           // 0C0
		LOADED_REF_DATA*               loadedData;     // 0F0
		BGSInventoryList*              inventoryList;  // 0F8
		BSTSmartPointer<ExtraDataList> extraList;      // 100
		std::uint16_t                  refScale;       // 108 (f4sevr-port: was commented `// 018`, fixed comment typo)
		std::int8_t                    modelState;     // 10A
		bool                           predestroyed;   // 10B
	};
	static_assert(sizeof(TESObjectREFR) == 0x110);
	// f4sevr-port: lock down field offsets confirmed against f4sevr Forms.h
	static_assert(offsetof(TESObjectREFR, parentCell) == 0xB8);
	static_assert(offsetof(TESObjectREFR, data) == 0xC0);
	static_assert(offsetof(TESObjectREFR, loadedData) == 0xF0);
	static_assert(offsetof(TESObjectREFR, inventoryList) == 0xF8);
	static_assert(offsetof(TESObjectREFR, extraList) == 0x100);

	// f4sevr-port: name aliases for callers migrating from F4SEVR::TESObjectREFR /
	// F4SEVR::Actor. These forward to the (already-virtual) FO4-CommonLib methods at the
	// matching vtable slot, so they dispatch to the same physical game function. Defined
	// as inline non-virtual to avoid changing the C++ source-level vtable layout.
	//
	//   f4sevr name (slot)     ↔ FO4-CommonLib name
	//   GetMarkerPosition (7B) ↔ GetLookingAtLocation
	//   GetActorRootNode  (8B) ↔ Get3D(bool)
	//   GetObjectRootNode (8C) ↔ Get3D()
	//   GetActorRace      (91) ↔ GetVisualsRace
	//
	// NiNode* returns use reinterpret_cast on the NiAVObject* that FO4-CommonLib exposes;
	// the runtime always returns a NiNode here per f4sevr's signature, and NiNode is
	// single-inheritance from NiAVObject so the bit-cast is correct.
	inline void GetMarkerPosition(const TESObjectREFR& a_ref, NiPoint3* a_outPos)
	{
		if (a_outPos) {
			*a_outPos = a_ref.GetLookingAtLocation();
		}
	}

	[[nodiscard]] inline NiNode* GetActorRootNode(const TESObjectREFR& a_ref, bool a_firstPerson)
	{
		return reinterpret_cast<NiNode*>(a_ref.Get3D(a_firstPerson));
	}

	[[nodiscard]] inline NiNode* GetObjectRootNode(const TESObjectREFR& a_ref)
	{
		return reinterpret_cast<NiNode*>(a_ref.Get3D());
	}

	[[nodiscard]] inline TESRace* GetActorRace(const TESObjectREFR& a_ref)
	{
		return a_ref.GetVisualsRace();
	}

	// f4sevr-port: SDK GameReferences.cpp:25 — returns the raw handle ID for a TESObjectREFR.
	// FO4-CommonLib has the equivalent functionality via `ObjectRefHandle{refr}` followed by
	// `.native_handle()` (the BSPointerHandle constructor calls the same game RVA internally).
	// This wrapper preserves the f4sevr API surface, including the refcount==0 → invalid-handle
	// short-circuit. Returns the default invalid handle value for null/dead refs.
	[[nodiscard]] inline std::uint32_t CreateRefHandle(TESObjectREFR* a_refr) noexcept
	{
		// TESObjectREFR inherits BSHandleRefObject, so QRefCount() is on the ref itself.
		if (!a_refr || a_refr->QRefCount() == 0) {
			return ObjectRefHandle{}.native_handle();
		}
		return ObjectRefHandle{ a_refr }.native_handle();
	}

	namespace ScriptUtil
	{
		// Places a_count new references of a_form, as Papyrus PlaceAtMe and the console's placeatme do: the first at
		// a_position facing a_angle (radians), each next one around it. a_target gives the cell or worldspace;
		// a_healthPercent is the new references' health (the console passes 1.0); a_snapToTargetZ takes the height
		// from a_target. Returns the last reference placed, scripts initialized and in the world.
		[[nodiscard]] inline ObjectRefHandle PlaceAtMeFunctionBase(TESObjectREFR* a_target, TESObject* a_form, std::uint32_t a_count, NiPoint3& a_position,
			NiPoint3& a_angle, float a_healthPercent, bool a_forcePersist, bool a_snapToTargetZ)
		{
			using func_t = decltype(&PlaceAtMeFunctionBase);
			static REL::Relocation<func_t> func{ REL::RelocationID(1492591, 2205194) };  // VR: tested
			return func(a_target, a_form, a_count, a_position, a_angle, a_healthPercent, a_forcePersist, a_snapToTargetZ);
		}

		/**
		 * PlaceAtMeFunctionBase at a_distance units from a_target, on the ground: a_direction 0 in front, 1 behind, 2 left,
		 * 3 right. It counts from the local transform of a_target's 3D, which for the player isn't where the player is.
		 */
		[[nodiscard]] inline ObjectRefHandle PlaceAtMeAtDistance(TESObjectREFR* a_target, TESObject* a_form, std::int32_t a_count, std::int32_t a_distance, std::int32_t a_direction, float a_healthPercent, bool a_forcePersist)
		{
			using func_t = decltype(&PlaceAtMeAtDistance);
			static REL::Relocation<func_t> func{ REL::RelocationID(1253853, 2205193) };  // VR: tested
			return func(a_target, a_form, a_count, a_distance, a_direction, a_healthPercent, a_forcePersist);
		}
	}

	/**
	 * What Explosion::SpawnExplosion makes an explosion from. The explosion and the cell are needed, the other
	 * pointers may be null.
	 */
	struct SpawnExplosionData
	{
	public:
		// members
		BGSExplosion*  explosion;  // 00
		TESObjectCELL* cell;       // 08
		TESObjectREFR* owner;      // 10
		TESObjectREFR* exploded;   // 18 - what blew up
		TESObjectREFR* spawner;    // 20 - what made it, such as a projectile
		MagicItem*     spell;      // 28
		EffectItem*    effect;     // 30 - its area takes the place of the explosion's outer radius
		MagicCaster*   caster;     // 38
		NiPoint3       origin;     // 40
		NiMatrix3      rotation;   // 50
		float          scale;      // 80
	};
	static_assert(sizeof(SpawnExplosionData) == 0x90);

	class __declspec(novtable) Explosion :
		public TESObjectREFR  // 000
	{
	public:
		static constexpr auto RTTI{ RTTI::Explosion };
		static constexpr auto VTABLE{ VTABLE::Explosion };
		static constexpr auto FORM_ID{ ENUM_FORM_ID::kREFR };

		enum class Flags : std::uint32_t
		{
			kDecalsPlaced = 1 << 0,
			kTargetsFound = 1 << 1,
			kTargetsProcessed = 1 << 2,
			kForcesApplied = 1 << 3,
			kIgnoreImageSpaceSwap = 1 << 4,
			kUnderwater = 1 << 5,
			kInitialized = 1 << 6,
			kNonHostile = 1 << 7,
			kWaterTestDone = 1 << 8,
			kSoundTestDone = 1 << 9
		};

		struct ExplodedLimb
		{
		public:
			// members
			REX::EnumSet<BGSBodyPartDefs::LIMB_ENUM, std::int32_t> limb;           // 00
			ActorValueInfo*                                        limbCondition;  // 08
			float                                                  distance;       // 10
		};
		static_assert(sizeof(ExplodedLimb) == 0x18);

		class ExplosionTarget
		{
		public:
			enum class Flags : std::uint32_t
			{
				kHitWeakPoint = 1 << 0,
				kMobile = 1 << 1,
				kProcessed = 1 << 2,
				kProcessedLimbs = 1 << 3
			};

			// members
			ObjectRefHandle        ref;                     // 00
			std::uint32_t          flags;                   // 04
			float                  hitFromExplosionSqrLen;  // 08
			BSTArray<ExplodedLimb> limbArray;               // 10
		};
		static_assert(sizeof(ExplosionTarget) == 0x28);

		// add
		virtual void Initialize();           // C6
		virtual void Update(float a_delta);  // C7
		virtual void FindTargets();          // C8

		// The actor its hits are credited to, or null when the owner is gone or no actor.
		[[nodiscard]] Actor* GetActorOwner()
		{
			using func_t = decltype(&Explosion::GetActorOwner);
			static REL::Relocation<func_t> func{ REL::RelocationID(551996, 2236659) };  // VR: verified
			return func(this);
		}

		// What it is worth, from its base, damageMult and its owner's skill multiplier: worked out once, then kept in
		// calculatedDamage.
		[[nodiscard]] float GetDamage()
		{
			using func_t = decltype(&Explosion::GetDamage);
			static REL::Relocation<func_t> func{ REL::RelocationID(1270292, 2236658) };  // VR: verified
			return func(this);
		}

		// Deals the damage to what FindTargets found.
		void ProcessTargets()
		{
			using func_t = decltype(&Explosion::ProcessTargets);
			static REL::Relocation<func_t> func{ REL::RelocationID(1146379, 2236664) };  // VR: tested
			return func(this);
		}

		/**
		* Starts the explosion's sounds and camera shake once its 3D is there. Returns whether that is done, now or before.
		*/
		bool CheckInit3D()
		{
			using func_t = decltype(&Explosion::CheckInit3D);
			static REL::Relocation<func_t> func{ REL::RelocationID(1166533, 2236681) };  // VR: tested
			return func(this);
		}

		/**
		 * Puts the explosion's decals on what is around it, after its forces when those are due.
		 */
		void ApplyImpactDecals()
		{
			using func_t = decltype(&Explosion::ApplyImpactDecals);
			static REL::Relocation<func_t> func{ REL::RelocationID(1540997, 2236666) };  // VR: tested
			return func(this);
		}

		/**
		 * Makes the explosion's light, on its 3D; nothing for one without a light or while frames are too slow for lights.
		 */
		void CreateLight()
		{
			using func_t = decltype(&Explosion::CreateLight);
			static REL::Relocation<func_t> func{ REL::VariantID(360666, 2236672, 0x1034440) };  // VR: tested
			return func(this);
		}

		/**
		 * Whether nothing stands between an explosion and a target. a_normal is that of the surface it went off at, which the ray starts a
		 * little off; it is only read.
		 */
		[[nodiscard]] static bool RunLOSPick(Explosion* a_explosion, const NiPoint3A& a_from, TESObjectREFR* a_target, const NiPoint3A& a_to, NiPoint3A& a_normal, ObjectRefHandle a_ignored)
		{
			using func_t = decltype(&Explosion::RunLOSPick);
			static REL::Relocation<func_t> func{ REL::RelocationID(456775, 2236667) };  // VR: checked
			return func(a_explosion, a_from, a_target, a_to, a_normal, a_ignored);
		}

		/**
		 * Makes an explosion and puts it in the world. Null without a base form or a cell.
		 */
		[[nodiscard]] static Explosion* SpawnExplosion(SpawnExplosionData& a_data)
		{
			using func_t = decltype(&Explosion::SpawnExplosion);
			static REL::Relocation<func_t> func{ REL::RelocationID(1013178, 2236642) };  // VR: tested
			return func(a_data);
		}

		// members
		hknpClosestUniqueBodyIdHitCollector collector;           // 110
		void*                               explosionDBHandle;   // 520 - TODO
		float                               age;                 // 528
		float                               obj3Dlifetime;       // 52C
		float                               audioLifetime;       // 530
		float                               buildTime;           // 534
		float                               innerRadius;         // 538
		float                               outerRadius;         // 53C
		float                               imageSpaceRadius;    // 540
		float                               damageMult;          // 544
		BSSimpleList<ExplosionTarget*>      targetList;          // 548
		BSTSmallArray<BSSoundHandle, 4>     soundHandles;        // 558
		NiPointer<NiLight>                  light;               // 588
		ObjectRefHandle                     owner;               // 590
		ObjectRefHandle                     explodedRef;         // 594
		ObjectRefHandle                     createdRef;          // 598
		BSTSmartPointer<ActorCause>         actorCause;          // 5A0
		NonActorMagicCaster*                caster;              // 5A8
		BGSObjectInstanceT<TESObjectWEAP>   weaponSource;        // 5B0
		std::int32_t                        frameCount;          // 5C0
		NiPoint3A                           closestPoint;        // 5D0
		NiPoint3A                           closestPointNormal;  // 5E0
		float                               calculatedDamage;    // 5F0
		float                               scale;               // 5F4
		std::uint32_t                       flags;               // 5F8
	};
	static_assert(sizeof(Explosion) == 0x600);

	class __declspec(novtable) Hazard :
		public TESObjectREFR  // 000
	{
	public:
		static constexpr auto RTTI{ RTTI::Hazard };
		static constexpr auto VTABLE{ VTABLE::Hazard };
		static constexpr auto FORM_ID{ ENUM_FORM_ID::kPHZD };

		// members
		void*              hazardDBHandle;  // 110 - TODO
		ActorHandle        ownerActor;      // 118
		float              age;             // 11C
		float              lifetime;        // 120
		float              targetTimer;     // 124
		float              radius;          // 128
		float              magnitude;       // 12C
		BGSHazard*         hazard;          // 130
		NiPointer<NiLight> light;           // 138
		BSSoundHandle      sound;           // 140
		std::uint32_t      flags;           // 148
	};
	static_assert(sizeof(Hazard) == 0x150);

	struct BeamProjectileImpactEvent;

	/**
	 * A Explosion of the engine's.
	 */
	class __declspec(novtable) ChainExplosion :
		public Explosion,                               // 00
		public BSTEventSink<BeamProjectileImpactEvent>  // 600
	{
	public:
		static constexpr auto RTTI{ RTTI::ChainExplosion };
		static constexpr auto VTABLE{ VTABLE::ChainExplosion };

		// members
		NiPoint3                    nextProjectileOrigin;    // 608
		BSTArray<ActorHandle>       pastTargets;             // 618 - the chain skips them
		ActorHandle                 currentTarget;           // 630
		BSPointerHandle<Projectile> projectile;              // 634
		BGSProjectile*              originalProjectileBase;  // 638
		MagicItem*                  spell;                   // 640
		BGSObjectInstance           sourceWeapon;            // 648
		std::int32_t                castingSource;           // 658
		float                       timer;                   // 65C - until the next jump
		float                       effectiveness;           // 660
		float                       projectilePower;         // 664
		bool                        waiting;                 // 668
	};
	static_assert(sizeof(ChainExplosion) == 0x670);

	namespace nsContainerMenu
	{
		/**
		 * A TESObjectREFRDef::IAliasFunctor of the engine's. Its fields are not mapped.
		 */
		class __declspec(novtable) CanPickPocketAliasChecker :
			public TESObjectREFRDef::IAliasFunctor  // 00
		{
		public:
			static constexpr auto RTTI{ RTTI::nsContainerMenu__CanPickPocketAliasChecker };
			static constexpr auto VTABLE{ VTABLE::nsContainerMenu__CanPickPocketAliasChecker };

			// members
			std::uint8_t unk08[0x8];  // 08
		};
		static_assert(sizeof(CanPickPocketAliasChecker) == 0x10);
	}

	/**
	 * Adds up the weight of an inventory.
	 */
	class __declspec(novtable) BGSInventoryList::InventoryWeightFunctor
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSInventoryList__InventoryWeightFunctor };
		static constexpr auto VTABLE{ VTABLE::BGSInventoryList__InventoryWeightFunctor };

		// add
		virtual BSContainer::ForEachResult operator()(BGSInventoryItem& a_item);          // 00
		virtual float                      CalcItemWeight(BGSInventoryItem& a_item) = 0;  // 01

		// members
		float weight;  // 08
	};
	static_assert(sizeof(BGSInventoryList::InventoryWeightFunctor) == 0x10);

	/**
	 * Collects an outfit's items from an inventory; what derives from it does something with them.
	 */
	class __declspec(novtable) TESObjectREFR::HandleOutfitItemsFunctor
	{
	public:
		static constexpr auto RTTI{ RTTI::TESObjectREFR__HandleOutfitItemsFunctor };
		static constexpr auto VTABLE{ VTABLE::TESObjectREFR__HandleOutfitItemsFunctor };

		// add
		virtual BSContainer::ForEachResult operator()() = 0;  // 00 - PDB: RemoveOutfitItemsFunctor::operator()(BSTTuple<TESBoundObject *,int> const &)
		virtual void                       Unk_01();          // 01

		// members
		BSTArray<void*> items;          // 08 - the outfit's items found so far
		std::uint32_t   itemCount;      // 20
		std::uint32_t   outfitID;       // 24 - the outfit's form ID
		TESBoundObject* currentObject;  // 28
		TESObjectREFR*  reference;      // 30 - whose items they are
		void*           setSecondData;  // 38 - the function that fills an entry's second value
	};
	static_assert(sizeof(TESObjectREFR::HandleOutfitItemsFunctor) == 0x40);

	/**
	 * Equips an outfit's items.
	 */
	class __declspec(novtable) EquipActorOutfitItemsFunctor :
		public TESObjectREFR::HandleOutfitItemsFunctor  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::EquipActorOutfitItemsFunctor };
		static constexpr auto VTABLE{ VTABLE::EquipActorOutfitItemsFunctor };

		// members
		bool queueItem;  // 40
	};
	static_assert(sizeof(EquipActorOutfitItemsFunctor) == 0x48);

	/**
	 * Removes an outfit's items. It adds no fields.
	 */
	class __declspec(novtable) RemoveOutfitItemsFunctor :
		public TESObjectREFR::HandleOutfitItemsFunctor  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::RemoveOutfitItemsFunctor };
		static constexpr auto VTABLE{ VTABLE::RemoveOutfitItemsFunctor };
	};
	static_assert(sizeof(RemoveOutfitItemsFunctor) == 0x40);
}
