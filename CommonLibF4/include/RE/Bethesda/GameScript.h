#pragma once

#include "RE/Bethesda/Atomic.h"
#include "RE/Bethesda/BSFixedString.h"
#include "RE/Bethesda/BSLock.h"
#include "RE/Bethesda/BSResource/BSResourceEnums.h"
#include "RE/Bethesda/BSScript.h"
#include "RE/Bethesda/BSStorage.h"
#include "RE/Bethesda/BSTEvent.h"
#include "RE/Bethesda/BSTFreeList.h"
#include "RE/Bethesda/BSTHashMap.h"
#include "RE/Bethesda/BSTMessageQueue.h"
#include "RE/Bethesda/BSTSingleton.h"
#include "RE/Bethesda/BSTSmartPointer.h"
#include "RE/Bethesda/BSTTuple.h"
#include "RE/Bethesda/BSTimer.h"
#include "RE/Bethesda/Events.h"
#include "RE/Bethesda/LOSEventData.h"
#include "RE/Bethesda/MemoryManager.h"
#include "RE/Bethesda/TESFile.h"
#include "RE/NetImmerse/NiPoint.h"
#include "RE/NetImmerse/NiSmartPointer.h"

namespace RE
{
	class BGSAction;
	class TESObjectCELL;
	class TESWorldSpace;
	class TESBoundObject;
	class TESQuest;
	class BSSoundHandle;
	class BGSPerk;

	class GameVM;

	class BSStorage;
	namespace BSScript
	{
		class IStore;
		class IVirtualMachine;
		class IVMDebugInterface;
		class IVMSaveLoadInterface;
		class Object;
		struct IHandleReaderWriter;
		struct StatsEvent;
	}

	namespace PlayerDifficultySettingChanged
	{
		struct Event;
	}

	namespace RadioManager
	{
		struct PipboyTransmitterDetectionEvent;

		/**
		 * A radio transmitter the player's receiver is in reach of.
		 */
		struct TransmitterData
		{
		public:
			// members
			std::uint8_t    unk00[0x28];  // 00
			float           minRange;     // 28
			float           maxRange;     // 2C
			ObjectRefHandle transmitter;  // 30
			ObjectRefHandle source;       // 34 - where the sound comes from; the transmitter without one
			float           frequency;    // 38
			std::uint8_t    unk3C[2];     // 3C
			bool            detected;     // 3E
		};
		static_assert(sizeof(TransmitterData) == 0x40);

		/**
		 * Counts a transmitter for its frequency. The first of a frequency shows the message that a station was found,
		 * and the Pip-Boy lists it.
		 */
		inline void AddDetectedTransmitter(const TransmitterData& a_transmitter)
		{
			using func_t = decltype(&AddDetectedTransmitter);
			static REL::Relocation<func_t> func{ REL::RelocationID(848510, 2227745) };  // VR: checked
			return func(a_transmitter);
		}

		/**
		 * The other way: with the last of a frequency the station is lost.
		 */
		inline void RemoveDetectedTransmitter(const TransmitterData& a_transmitter)
		{
			using func_t = decltype(&RemoveDetectedTransmitter);
			static REL::Relocation<func_t> func{ REL::RelocationID(1302608, 2227785) };  // VR: checked
			return func(a_transmitter);
		}

		/**
		 * Plays a file on a radio station, for the receivers that are tuned to it. a_sceneID keeps the lines of one
		 * scene apart.
		 */
		inline void RadioFile(std::uint32_t a_sceneID, TESObjectREFR& a_transmitter, BSSoundHandle& a_handle, const BSResource::ID& a_file, const char* a_path)
		{
			using func_t = decltype(&RadioFile);
			static REL::Relocation<func_t> func{ REL::RelocationID(822534, 2227677) };  // VR: checked
			return func(a_sceneID, a_transmitter, a_handle, a_file, a_path);
		}
	}

	namespace Workshop
	{
		struct ItemDestroyedEvent;
		struct ItemGrabbedEvent;
		struct ItemMovedEvent;
		struct ItemPlacedEvent;
		struct ItemRepairedEvent;
		struct PowerOffEvent;
		struct PowerOnEvent;
		struct WorkshopModeEvent;
	}

	enum class ENUM_FORM_ID;

	class Actor;
	class BSLog;
	class BSStorage;
	class InputEnableLayerDestroyedEvent;
	class LooksMenuEvent;
	class TESForm;
	class TESHitEvent;
	class TESObjectREFR;
	class TESTopic;
	class TESTopicInfo;

	struct BGSLocationLoadedEvent;
	struct BGSOnPlayerCompanionDismiss;
	struct BGSOnPlayerCreateRobotEvent;
	struct BGSOnPlayerEnterVertibirdEvent;
	struct BGSOnPlayerFallLongDistances;
	struct BGSOnPlayerFireWeaponEvent;
	struct BGSOnPlayerHealTeammateEvent;
	struct BGSOnPlayerModArmorWeaponEvent;
	struct BGSOnPlayerModRobotEvent;
	struct BGSOnPlayerInWaterShoulderDepthEvent;
	struct BGSOnPlayerSwimmingEvent;
	struct BGSOnPlayerUseWorkBenchEvent;
	struct BGSOnSpeechChallengeAvailable;
	struct BGSRadiationDamageEvent;
	struct HolotapeChatterEvent;
	struct PositionPlayerEvent;
	struct TESActivateEvent;
	struct TESActiveEffectApplyRemoveEvent;
	struct TESActorLocationChangeEvent;
	struct TESBookReadEvent;
	struct TESCellAttachDetachEvent;
	struct TESCellFullyLoadedEvent;
	struct TESCombatEvent;
	struct TESCommandModeCompleteCommandEvent;
	struct TESCommandModeEnterEvent;
	struct TESCommandModeExitEvent;
	struct TESCommandModeGiveCommandEvent;
	struct TESConsciousnessEvent;
	struct TESDeathEvent;
	struct TESDeferredKillEvent;
	struct TESDestructionStageChangedEvent;
	struct TESEnterBleedoutEvent;
	struct TESEnterSneakingEvent;
	struct TESEscortWaitStartEvent;
	struct TESEscortWaitStopEvent;
	struct TESExitFurnitureEvent;
	struct TESFormDeleteEvent;
	struct TESFormIDRemapEvent;
	struct TESFurnitureEvent;
	struct TESGrabReleaseEvent;
	struct TESLimbCrippleEvent;
	struct TESLoadGameEvent;
	struct TESLocationClearedEvent;
	struct TESLockChangedEvent;
	struct TESMagicEffectApplyEvent;
	struct TESObjectLoadedEvent;
	struct TESObjectREFRTranslationEvent;
	struct TESOnPCDialogueTargetEvent;
	struct TESOpenCloseEvent;
	struct TESPickpocketFailedEvent;
	struct TESQuestInitEvent;
	struct TESResetEvent;
	struct TESResolveNPCTemplatesEvent;
	struct TESSellEvent;
	struct TESSpellCastEvent;
	struct TESSwitchRaceCompleteEvent;
	struct TESTrapHitEvent;
	struct TESTriggerEnterEvent;
	struct TESTriggerLeaveEvent;
	struct TESUniqueIDChangeEvent;
	struct WorkshopNPCTransferEvent;

	namespace GameScript
	{
		class FormOrInventoryObj;

		class DelayFunctor;

		struct StatsEvent;

		namespace Internal
		{
			class HitRegistrationList;
			class MagicEffectApplyRegistrationList;
			class RadiationDamageRegistrationList;
		}

		inline void LogFormError(
			const TESForm*                  a_obj,
			const char*                     a_error,
			BSScript::IVirtualMachine*      a_vm,
			std::uint32_t                   a_stackID,
			BSScript::ErrorLogger::Severity a_severity = BSScript::ErrorLogger::Severity::kError)
		{
			using func_t = decltype(&LogFormError);
			static REL::Relocation<func_t> func{ REL::RelocationID(1081933, 2251028) };
			return func(a_obj, a_error, a_vm, a_stackID, a_severity);
		}

		/**
		 * Deletes a reference the way RemoveItem's worker drops the one it took: a reference that isn't persistent goes
		 * to the deferred deleter by its handle, a persistent one stays. The engine's DeleteRefr exists only on
		 * 1.10.163 and VR (1.10.984 and later inline it), so this does its two steps on every runtime.
		 */
		inline void DeleteRefr(TESObjectREFR* a_ref)
		{
			if (!a_ref) {
				return;
			}

			using persists_t = bool(TESObjectREFR*);                                                    // TESObjectREFR::GetRefPersists
			static REL::Relocation<persists_t*> getRefPersists{ REL::RelocationID(1239795, 2200812) };  // VR: checked
			if (getRefPersists(a_ref)) {
				return;
			}

			using handle_t = ObjectRefHandle*(TESObjectREFR*, ObjectRefHandle*);                 // TESObjectREFR::GetHandle
			static REL::Relocation<handle_t*> getHandle{ REL::RelocationID(1573130, 2201196) };  // VR: checked
			using add_t = void(ObjectRefHandle&);                                                // DeferredDeleter::Add
			static REL::Relocation<add_t*> add{ REL::RelocationID(1008116, 2228656) };           // VR: checked
			ObjectRefHandle                handle;
			add(*getHandle(a_ref, std::addressof(handle)));
		}

		/**
		 * ObjectReference.GetItemCount's worker: the count of a_item in a_ref's inventory (of the components when
		 * a_countComponents is set, GetComponentCount's way). A reference without a container logs a Papyrus error on
		 * the stack and gives 0.
		 */
		inline std::uint32_t GetItemCount(TESObjectREFR* a_ref, TESForm* a_item, bool a_countComponents, BSScript::IVirtualMachine* a_vm, std::uint32_t a_stackID)
		{
			using func_t = decltype(&GetItemCount);
			static REL::Relocation<func_t> func{ REL::RelocationID(1578713, 2254017) };  // VR: tested
			return func(a_ref, a_item, a_countComponents, a_vm, a_stackID);
		}

		/**
		 * ObjectReference.Say / SayCustom's worker: a_speaker says a_topicInfo of a_topic (as a_speakAs when set),
		 * to a_target, in the player's head when a_speakInPlayersHead is set.
		 */
		inline void SayTopic(TESObjectREFR* a_speaker, TESTopic* a_topic, TESTopicInfo* a_topicInfo, Actor* a_speakAs, TESObjectREFR* a_target, bool a_speakInPlayersHead)
		{
			using func_t = decltype(&SayTopic);
			static REL::Relocation<func_t> func{ REL::RelocationID(500225, 2254291) };  // VR: tested
			return func(a_speaker, a_topic, a_topicInfo, a_speakAs, a_target, a_speakInPlayersHead);
		}

		/**
		 * Actor.HasDetectionLOS's worker: whether a_actor has line of sight to a_target. For the player it asks
		 * PlayerCharacter::HasLOSToTarget, for another actor Actor::RequestLOS; a_pickPerformed says whether a check ran.
		 */
		inline bool DetectionLOSToTarget(Actor* a_actor, TESObjectREFR* a_target, bool& a_pickPerformed)
		{
			using func_t = decltype(&DetectionLOSToTarget);
			static REL::Relocation<func_t> func{ REL::RelocationID(1239758, 2251038) };  // VR: tested
			return func(a_actor, a_target, a_pickPerformed);
		}

		/**
		 * ObjectReference.PlaceAtMe's native: places a_count new references of a_form at a_target and returns the last
		 * one. A null a_form logs a Papyrus error on the stack and gives null; a null a_target gives null.
		 */
		inline TESObjectREFR* PlaceAtMe(BSScript::IVirtualMachine* a_vm, std::uint32_t a_stackID, TESObjectREFR* a_target, TESForm* a_form, std::int32_t a_count, bool a_forcePersist, bool a_initiallyDisabled, bool a_deleteWhenAble)
		{
			if (!a_target) {
				return nullptr;
			}

			struct Self  // the native's self, a RefrOrInventoryObj: a reference, else the container of an inventory item
			{
				TESObjectREFR* ref;
				TESObjectREFR* container;
				std::uint16_t  uniqueID;
			} self{ a_target, nullptr, 0 };
			using func_t = TESObjectREFR*(BSScript::IVirtualMachine*, std::uint32_t, Self*, TESForm*, std::int32_t, bool, bool, bool);
			static REL::Relocation<func_t*> func{ REL::RelocationID(984532, 2253499) };  // VR: tested
			return func(a_vm, a_stackID, std::addressof(self), a_form, a_count, a_forcePersist, a_initiallyDisabled, a_deleteWhenAble);
		}

		/**
		 * The worker of ObjectReference.AttachModToInventoryItem (a_attach set), RemoveModFromInventoryItem and
		 * RemoveAllModsFromInventoryItem (a_mod null): changes a_mod on the one a_item a_ref holds. False, with a Papyrus
		 * error on the stack, when a_item isn't a bound object or a_ref holds none or more than one.
		 */
		inline bool ModifyInventoryItemMod(BSScript::IVirtualMachine* a_vm, std::uint32_t a_stackID, TESObjectREFR* a_ref, TESForm* a_item, BGSMod::Attachment::Mod* a_mod, bool a_attach)
		{
			using func_t = decltype(&ModifyInventoryItemMod);
			static REL::Relocation<func_t> func{ REL::RelocationID(608383, 2254249) };  // VR: tested
			return func(a_vm, a_stackID, a_ref, a_item, a_mod, a_attach);
		}

		// What ObjectReference.GetWorkshopResourceObjects walks the workshop's linked references with: collects the ones with the
		// resource.
		struct GetWorkshopResourceObjectsLinkedRefChildVisitor
		{
		public:
			enum class OPTIONS : std::uint32_t
			{
				kAllObjects = 0,
				kDamagedObjects = 1,
				kUndamagedObjects = 2
			};

			// members
			BSScrapArray<TESObjectREFR*>*        array;   // 00
			const ActorValueInfo*                filter;  // 08
			REX::EnumSet<OPTIONS, std::uint32_t> option;  // 10
		};
		static_assert(sizeof(GetWorkshopResourceObjectsLinkedRefChildVisitor) == 0x18);

		class __declspec(novtable) DelayFunctor :
			public BSIntrusiveRefCounted  // 08
		{
		public:
			static constexpr auto RTTI{ RTTI::GameScript__DelayFunctor };
			static constexpr auto VTABLE{ VTABLE::GameScript__DelayFunctor };

			enum class FunctorType
			{
				kMoveTo,
				kMoveToOwnEditorLoc,
				kDamageObject,
				kEnable,
				kDisable,
				kDelete,
				kSetPosition,
				kSetAngle,
				kSetMotionType,
				kNonLatentDelete,
				kMoveToPackLoc,
				kSetScale,
				kDropObject,
				kAttachAshPile,
				kAddRemoveConstraint,
				kAddRemoveRagdoll,
				kApplyHavokImpulse,
				kResetRefr,
				kSendPlayerToJail,
				kAddItem,
				kResurrect,
				kCast,
				kScrollCast,
				kRemoveItem,
				kWaitFor3D,
				kPlayBink,
				kMoveToNearestNavmesh,
				kClearDestruction,
				kWaitForResourceRecalc,
				kRemoveComponent,
				kDropRef
			};

			virtual ~DelayFunctor();  // 00

			// add
			[[nodiscard]] virtual BSScript::Variable operator()() = 0;                                                                                // 01
			[[nodiscard]] virtual bool               IsLatent() const = 0;                                                                            // 02
			[[nodiscard]] virtual bool               WantsRequeue() const { return false; }                                                           // 03
			[[nodiscard]] virtual FunctorType        GetType() const = 0;                                                                             // 04
			virtual bool                             SaveImpl(BSStorage& a_storage) const = 0;                                                        // 05
			virtual bool                             LoadImpl(const BSStorage& a_storage, std::uint32_t a_scriptSaveVersion, bool& a_dataValid) = 0;  // 06

			F4_HEAP_REDEFINE_NEW(DelayFunctor);

			// members
			std::uint32_t stackID;  // 0C
		};
		static_assert(sizeof(DelayFunctor) == 0x10);

		// ObjectReference.SetMotionType's latent work (the game's class is in an anonymous namespace of GameScript).
		class __declspec(novtable) SetMotionTypeFunctor :
			public DelayFunctor  // 00
		{
		public:
			static constexpr auto RTTI{ RTTI::GameScript____SetMotionTypeFunctor };
			static constexpr auto VTABLE{ VTABLE::GameScript____SetMotionTypeFunctor };

			~SetMotionTypeFunctor() override;  // 00

			// override (DelayFunctor)
			[[nodiscard]] BSScript::Variable operator()() override;                                                                                // 01
			[[nodiscard]] bool               IsLatent() const override;                                                                            // 02
			[[nodiscard]] FunctorType        GetType() const override;                                                                             // 04
			bool                             SaveImpl(BSStorage& a_storage) const override;                                                        // 05
			bool                             LoadImpl(const BSStorage& a_storage, std::uint32_t a_scriptSaveVersion, bool& a_dataValid) override;  // 06

			// members
			ObjectRefHandle                            ref;            // 10
			std::uint32_t                              motionType;     // 14 - SetMotionType's aeMotionType
			BSTSmartPointer<BSScript::IVirtualMachine> vm;             // 18
			bool                                       allowActivate;  // 20 - SetMotionType's abAllowActivate
		};
		static_assert(sizeof(SetMotionTypeFunctor) == 0x28);

		class __declspec(novtable) Logger :
			public BSScript::ErrorLogger  // 00
		{
		public:
			static constexpr auto RTTI{ RTTI::GameScript__Logger };
			static constexpr auto VTABLE{ VTABLE::GameScript__Logger };

			// override (BSScript::ErrorLogger)
			void PostErrorImpl(const BSScript::ICachedErrorMessage* a_errMsg, Severity a_severity) override;  // 01

			// members
			BSFixedString logFolder;  // A0
			BSLog*        log;        // A8
		};
		static_assert(sizeof(Logger) == 0xB0);

		struct __declspec(novtable) HandlePolicy :
			public BSScript::IObjectHandlePolicy  // 00
		{
		public:
			static constexpr auto RTTI{ RTTI::GameScript__HandlePolicy };
			static constexpr auto VTABLE{ VTABLE::GameScript__HandlePolicy };

			// override (BSScript::IObjectHandlePolicy)
			bool        HandleIsType(std::uint32_t a_type, std::size_t a_handle) const override;              // 01
			bool        GetHandleType(std::size_t a_handle, std::uint32_t& a_type) const override;            // 02
			bool        IsHandleLoaded(std::size_t a_handle) const override;                                  // 03
			bool        IsHandleObjectAvailable(std::size_t a_handle) const override;                         // 04
			bool        ShouldAttemptToCleanHandle(std::size_t a_handle) const override;                      // 05
			std::size_t EmptyHandle() const override { return 0xFFFF00000000; }                               // 06
			std::size_t GetHandleForObject(std::uint32_t a_type, const void* a_object) const override;        // 07
			bool        HasParent(std::size_t a_childHandle) const override;                                  // 08
			std::size_t GetParentHandle(std::size_t a_childHandle) const override;                            // 09
			std::size_t GetHandleScriptsMovedFrom(std::size_t a_newHandle) const override;                    // 0A
			std::size_t GetSaveRemappedHandle(std::size_t a_saveHandle) const override;                       // 0B
			void*       GetObjectForHandle(std::uint32_t a_type, std::size_t a_handle) const override;        // 0C
			void        PersistHandle(std::size_t a_handle) override;                                         // 0D
			void        ReleaseHandle(std::size_t a_handle) override;                                         // 0E
			void        ConvertHandleToString(std::size_t a_handle, BSFixedString& a_string) const override;  // 0F

			[[nodiscard]] static std::uint64_t GetHandleForInventoryID(std::uint16_t a_uniqueID, std::uint32_t a_containerFormID) noexcept
			{
				return static_cast<std::uint64_t>(static_cast<std::uint32_t>(a_containerFormID)) |
				       (static_cast<std::uint64_t>(a_uniqueID) << 32ull) |
				       (1ull << (32ull + 16ull));
			}

			void DropSaveLoadRemapData()
			{
				using func_t = decltype(&HandlePolicy::DropSaveLoadRemapData);
				static REL::Relocation<func_t> func{ REL::RelocationID(647657, 2249995) };
				return func(this);
			}

			void GetInventoryObjFromHandle(std::uint64_t a_cobj, TESObjectREFR*& a_container, std::uint16_t& a_uniqueID, TESObjectREFR*& a_inWorldREFR)
			{
				using func_t = decltype(&HandlePolicy::GetInventoryObjFromHandle);
				static REL::Relocation<func_t> func{ REL::RelocationID(66597, 2249989) };
				return func(this, a_cobj, a_container, a_uniqueID, a_inWorldREFR);
			}

			void UpdatePersistence()
			{
				using func_t = decltype(&HandlePolicy::UpdatePersistence);
				static REL::Relocation<func_t> func{ REL::RelocationID(11020, 2249991) };
				return func(this);
			}

			// members
			BSSpinLock                               persistLock;      // 08
			BSTHashMap<std::size_t, std::uint32_t>   persistRefCount;  // 10
			BSTHashMap<std::size_t, bool>            queuedPromotes;   // 40
			BSSpinLock                               remapLock;        // 70
			BSTHashMap<std::uint32_t, std::uint32_t> changedFormIDs;   // 78
		};
		static_assert(sizeof(HandlePolicy) == 0xA8);

		class __declspec(novtable) ObjectBindPolicy :
			public BSScript::ObjectBindPolicy  // 00
		{
		public:
			static constexpr auto RTTI{ RTTI::GameScript__ObjectBindPolicy };
			static constexpr auto VTABLE{ VTABLE::GameScript__ObjectBindPolicy };

			struct QueuedObject
			{
			public:
				// members
				BSTSmartPointer<BSScript::Object> createdObject;  // 00
				BSScript::MergedBoundScript       boundInfo;      // 08
			};
			static_assert(sizeof(QueuedObject) == 0x18);

			// override (BSScript::ObjectBindPolicy)
			void          EnsureBaseDataLoaded(std::size_t a_objHandle) override;                                                                                                                                                                                               // 01
			void          ObjectNoLongerNeeded(std::size_t a_objHandle) override;                                                                                                                                                                                               // 02
			void          AddBoundInfoImpl(std::size_t a_objHandle) override;                                                                                                                                                                                                   // 03
			void          ClearBoundInfoImpl(std::size_t a_objHandle) override;                                                                                                                                                                                                 // 04
			void          ClearDiskLoadedBoundInfoImpl(std::size_t a_objHandle) override;                                                                                                                                                                                       // 05
			void          ClearAllBoundInfoImpl() override;                                                                                                                                                                                                                     // 06
			void          PostBindObject(std::size_t a_objHandle) override;                                                                                                                                                                                                     // 07
			std::uint32_t GetExtraInfoSize(std::size_t) const override { return 0; }                                                                                                                                                                                            // 08
			void          WriteExtraInfo(std::size_t, const BSScript::IHandleReaderWriter&, BSStorage&) const override { return; }                                                                                                                                              // 09
			void          ReadExtraInfo(std::size_t a_objHandle, std::uint16_t a_handleVersion, const BSScript::IHandleReaderWriter& a_handleReaderWriter, const BSStorage& a_storage) override;                                                                                // 0A
			bool          IsIgnoringClear() const override;                                                                                                                                                                                                                     // 0B
			void          ResolveProperties(std::size_t a_objTarget, const BSTSmartPointer<BSScript::Object>& a_object, const BSTSmartPointer<BSScript::BoundScript>& a_boundScript, bool a_postSaveConstOnly) override;                                                        // 0D
			void          ResolveProperties(std::size_t a_objTarget, const BSTSmartPointer<BSScript::Object>& a_object, const BSScript::MergedBoundScript& a_boundScript, bool a_postSaveConstOnly) override;                                                                   // 0C
			void          ConvertProperties(std::size_t a_objTarget, const BSTSmartPointer<BSScript::BoundScript>& a_boundScript, bool a_constOnly, BSTScrapHashMap<BSFixedString, BSScript::Variable>& a_properties, std::uint32_t& a_nonConvertedProperties) const override;  // 0F
			void          ConvertProperties(std::size_t a_objTarget, const BSScript::MergedBoundScript& a_mergedScript, bool a_constOnly, BSTScrapHashMap<BSFixedString, BSScript::Variable>& a_properties, std::uint32_t& a_nonConvertedProperties) const override;            // 0E

			void EndSaveLoad()
			{
				using func_t = decltype(&ObjectBindPolicy::EndSaveLoad);
				static REL::Relocation<func_t> func{ REL::RelocationID(1558837, 2250482) };
				return func(this);
			}

			// members
			BSSpinLock                                                 queueLock;               // 50
			bool                                                       resolveCalled;           // 58
			bool                                                       ignoringClear;           // 59
			bool                                                       initialLoadDone;         // 5A
			BSTHashMap<std::size_t, BSTSmallSharedArray<QueuedObject>> queuedObjects;           // 60
			BSTArray<std::size_t>                                      queuedAliases;           // 90
			BSTSet<std::size_t>                                        initiallyLoadedObjects;  // A8
		};
		static_assert(sizeof(ObjectBindPolicy) == 0xD8);

		class FragmentSystem
		{
		public:
			class Fragment :
				public BSIntrusiveRefCounted  // 00
			{
			public:
				F4_HEAP_REDEFINE_NEW(Fragment);

				// members
				BSFixedString objectName;    // 08
				BSFixedString functionName;  // 10
			};
			static_assert(sizeof(Fragment) == 0x18);

			class QuestStageFragments :
				public BSIntrusiveRefCounted  // 00
			{
			public:
				F4_HEAP_REDEFINE_NEW(QuestStageFragments);

				// members
				BSTHashMap<std::uint32_t, BSTSmartPointer<Fragment>> itemFragments;  // 08
			};
			static_assert(sizeof(QuestStageFragments) == 0x38);

			struct QuestFragments :
				public BSIntrusiveRefCounted  // 00
			{
			public:
				F4_HEAP_REDEFINE_NEW(QuestFragments);

				// members
				BSTHashMap<std::uint32_t, BSTSmartPointer<QuestStageFragments>> stageFragments;  // 08
			};
			static_assert(sizeof(QuestFragments) == 0x38);

			class BeginEndFragments :
				public BSIntrusiveRefCounted  // 00
			{
			public:
				F4_HEAP_REDEFINE_NEW(BeginEndFragments);

				// members
				BSTSmartPointer<Fragment> beginFragment;  // 08
				BSTSmartPointer<Fragment> endFragment;    // 10
			};
			static_assert(sizeof(BeginEndFragments) == 0x18);

			class SceneFragments :
				public BSIntrusiveRefCounted  // 00
			{
			public:
				F4_HEAP_REDEFINE_NEW(SceneFragments);

				// members
				BSTSmartPointer<Fragment>                                     beginFragment;    // 08
				BSTSmartPointer<Fragment>                                     endFragment;      // 10
				BSTHashMap<std::uint32_t, BSTSmartPointer<Fragment>>          actionFragments;  // 18
				BSTHashMap<std::uint32_t, BSTSmartPointer<BeginEndFragments>> phaseFragments;   // 48
			};
			static_assert(sizeof(SceneFragments) == 0x78);

			class PackageFragments :
				public BSIntrusiveRefCounted  // 00
			{
			public:
				F4_HEAP_REDEFINE_NEW(PackageFragments);

				// members
				BSTSmartPointer<Fragment> beginFragment;   // 08
				BSTSmartPointer<Fragment> endFragment;     // 10
				BSTSmartPointer<Fragment> changeFragment;  // 18
			};
			static_assert(sizeof(PackageFragments) == 0x20);

			class PerkFragments :
				public BSIntrusiveRefCounted  // 00
			{
			public:
				F4_HEAP_REDEFINE_NEW(PerkFragments);

				// members
				BSTHashMap<std::uint32_t, BSTSmartPointer<Fragment>> entryFragments;  // 08
			};
			static_assert(sizeof(PerkFragments) == 0x38);

			class TerminalFragments :
				public BSIntrusiveRefCounted  // 00
			{
			public:
				F4_HEAP_REDEFINE_NEW(TerminalFragments);

				// members
				BSTHashMap<std::uint32_t, BSTSmartPointer<Fragment>> menuItemFragments;  // 08
			};
			static_assert(sizeof(TerminalFragments) == 0x38);

			/**
			 * The script function a quest runs for an entry of a stage's log. False when it has none.
			 */
			bool GetQuestFragment(std::uint32_t a_questID, std::uint32_t a_stage, std::uint32_t a_item, BSFixedString& a_script, BSFixedString& a_function)
			{
				using func_t = decltype(&FragmentSystem::GetQuestFragment);
				static REL::Relocation<func_t> func{ REL::RelocationID(1172553, 2249900) };  // VR: tested
				return func(this, a_questID, a_stage, a_item, a_script, a_function);
			}

			/**
			 * Has a quest run a script function when that entry of a stage's log is reached.
			 */
			void SetQuestFragment(std::uint32_t a_questID, std::uint32_t a_stage, std::uint32_t a_item, const BSFixedString& a_script, const BSFixedString& a_function)
			{
				using func_t = decltype(&FragmentSystem::SetQuestFragment);
				static REL::Relocation<func_t> func{ REL::RelocationID(868093, 2249899) };  // VR: tested
				return func(this, a_questID, a_stage, a_item, a_script, a_function);
			}

			/**
			 * Has a line of dialogue run a script function when it begins.
			 */
			void SetTopicInfoBeginFragment(std::uint32_t a_infoID, const BSFixedString& a_script, const BSFixedString& a_function)
			{
				using func_t = decltype(&FragmentSystem::SetTopicInfoBeginFragment);
				static REL::Relocation<func_t> func{ REL::RelocationID(1131170, 2249901) };  // VR: tested
				return func(this, a_infoID, a_script, a_function);
			}

			/**
			 * Has a line of dialogue run a script function when it ends.
			 */
			void SetTopicInfoEndFragment(std::uint32_t a_infoID, const BSFixedString& a_script, const BSFixedString& a_function)
			{
				using func_t = decltype(&FragmentSystem::SetTopicInfoEndFragment);
				static REL::Relocation<func_t> func{ REL::RelocationID(146834, 2249902) };  // VR: tested
				return func(this, a_infoID, a_script, a_function);
			}

			// members
			BSTHashMap<std::uint32_t, BSTSmartPointer<QuestFragments>>        questFragments;              // 000
			BSSpinLock                                                        kQuestFragmentSpinLock;      // 030
			BSTHashMap<std::uint32_t, BSTSmartPointer<BeginEndFragments>>     topicInfoFragments;          // 038
			BSSpinLock                                                        kTopicInfoFragmentSpinLock;  // 068
			BSTHashMap<std::uint32_t, BSTSmartPointer<SceneFragments>>        sceneFragments;              // 070
			BSSpinLock                                                        kSceneFragmentSpinLock;      // 0A0
			BSTHashMap<std::uint32_t, BSTSmartPointer<PackageFragments>>      packageFragments;            // 0A8
			BSSpinLock                                                        kPackageFragmentSpinLock;    // 0D8
			BSTHashMap<std::uint32_t, BSTSmartPointer<PerkFragments>>         perkFragments;               // 0E0
			BSSpinLock                                                        kPerkFragmentSpinLock;       // 110
			BSTHashMap<std::uint32_t, BSTSmartPointer<TerminalFragments>>     terminalFragments;           // 118
			BSSpinLock                                                        kTerminalFragmentSpinLock;   // 148
			BSTHashMap<std::uint32_t, BSTSmartPointer<BSScript::BoundScript>> boundScripts;                // 150
			BSSpinLock                                                        kBindInfoSpinLock;           // 180
		};
		static_assert(sizeof(FragmentSystem) == 0x188);

		class __declspec(novtable) Profiler :
			public BSScript::IProfilePolicy  // 000
		{
		public:
			static constexpr auto RTTI{ RTTI::GameScript__Profiler };
			static constexpr auto VTABLE{ VTABLE::GameScript__Profiler };

			// override (BSScript::IProfilePolicy)
			void StackFramePushQueued(std::uint32_t a_stackID, std::uint32_t a_frameNumber, const BSTSmartPointer<BSScript::Internal::IFuncCallQuery>& a_funcCallQuery) override;                                                                 // 01
			void StackFramePushed(std::uint32_t a_stackID, std::uint32_t a_frameNumber, const BSScript::Variable& a_self, const BSFixedString& a_scriptName, const BSFixedString& a_stateName, const BSFixedString& a_functionName) override;     // 02
			void StackFramePopQueued(std::uint32_t a_stackID, std::uint32_t a_frameNumber, const BSScript::Variable& a_self, const BSFixedString& a_scriptName, const BSFixedString& a_stateName, const BSFixedString& a_functionName) override;  // 03
			void StackFramePopped(std::uint32_t a_stackID, std::uint32_t a_frameNumber, const BSScript::Variable& a_self, const BSFixedString& a_scriptName, const BSFixedString& a_stateName, const BSFixedString& a_functionName) override;     // 04

			// members
			BSSpinLock                                     dataLock;            // 008
			BSLog*                                         globalProfilingLog;  // 010
			BSTHashMap<std::uint32_t, BSLog*>              watchedStacks;       // 018
			BSTHashMap<BSFixedString, BSLog*>              watchedScripts;      // 048
			BSTHashMap<std::size_t, BSLog*>                watchedObjects;      // 078
			BSTArray<BSTTuple<BSFixedString, std::size_t>> watchedStackRoots;   // 0A8
			BSTimer                                        timer;               // 0C0
		};
		static_assert(sizeof(Profiler) == 0x100);  // 1.10.x's and VR's: 1.11.x's BSTimer, its last member, is 0x10 longer

		class __declspec(novtable) SavePatcher :
			public BSScript::ISavePatcherInterface  // 0
		{
		public:
			static constexpr auto RTTI{ RTTI::GameScript__SavePatcher };
			static constexpr auto VTABLE{ VTABLE::GameScript__SavePatcher };

			// override (BSScript::ISavePatcherInterface)
			void PatchStackFrame(BSScript::StackFrame&, BSScript::IVirtualMachine&) override { return; }  // 01
		};
		static_assert(sizeof(SavePatcher) == 0x8);

		/**
		 * ObjectReference.AddItem's worker for a form that isn't a reference: a bound object, a form list or a leveled item, which it
		 * rolls. Any other form logs a Papyrus error on the stack.
		 */
		inline void AddItemToContainer(TESObjectREFR& a_container, TESForm& a_item, std::uint32_t a_count, bool a_silent, std::uint32_t a_stackID, BSScript::IVirtualMachine* a_vm)
		{
			using func_t = decltype(&AddItemToContainer);
			static REL::Relocation<func_t> func{ REL::VariantID(991278, 2253996, 0x1480D30) };  // VR: tested
			return func(a_container, a_item, a_count, a_silent, a_stackID, a_vm);
		}

		namespace Internal
		{
			// A timer of a script's, one of TimerEventHandler::timers or gameTimeTimers.
			struct ScriptTimer :
				public BSIntrusiveRefCounted  // 00
			{
			public:
				F4_HEAP_REDEFINE_NEW(ScriptTimer);

				// members
				std::uint32_t                     targetTime;  // 04 - milliseconds, on the clock of its list
				std::int32_t                      timerID;     // 08
				BSTSmartPointer<BSScript::Object> object;      // 10
			};
			static_assert(sizeof(ScriptTimer) == 0x18);

			// A script's registration for a distance event, one of DistanceEventHandler::distanceEvents.
			struct DistanceEventData :
				public BSIntrusiveRefCounted  // 00
			{
			public:
				F4_HEAP_REDEFINE_NEW(DistanceEventData);

				enum class EventType : std::uint32_t
				{
					kLessThan = 0,
					kGreaterThan = 1
				};

				// members
				BSTSmartPointer<BSScript::Object> object;           // 08
				std::size_t                       first;            // 10 - the VM's handle of a reference
				std::size_t                       second;           // 18 - the VM's handle of the other
				float                             distanceSquared;  // 20
				EventType                         eventType;        // 24
			};
			static_assert(sizeof(DistanceEventData) == 0x28);
		}

		// Papyrus's timers and waits. A mod starts one for a script object of its own through StartTimer.
		class __declspec(novtable) TimerEventHandler :
			public BSTSingletonSDM<TimerEventHandler>  // 08
		{
		public:
			static constexpr auto RTTI{ RTTI::GameScript__TimerEventHandler };
			static constexpr auto VTABLE{ VTABLE::GameScript__TimerEventHandler };

			// A stack that waits (Utility.Wait and its kind).
			struct WaitingTimer
			{
			public:
				// members
				std::uint32_t                              targetTime;  // 00 - on the clock of its list, in milliseconds
				std::uint32_t                              stackID;     // 04
				BSTSmartPointer<BSScript::IVirtualMachine> vm;          // 08
			};
			static_assert(sizeof(WaitingTimer) == 0x10);

			virtual ~TimerEventHandler();  // 00

			[[nodiscard]] static TimerEventHandler* GetSingleton()
			{
				static REL::Relocation<TimerEventHandler**> singleton{ REL::RelocationID(1202884, 2692010, 1202884, 4799303) };  // VR: tested
				return *singleton;
			}

			/**
			 * Starts the object's timer a_timerID, or sets the one that runs: OnTimer comes after a_seconds of the VM's time, 33 ms at
			 * least and a day at most.
			 */
			void StartTimer(float a_seconds, std::int32_t a_timerID, BSTSmartPointer<BSScript::Object>& a_object)
			{
				using func_t = decltype(&TimerEventHandler::StartTimer);
				static REL::Relocation<func_t> func{ REL::VariantID(1285247, 2254896, 0x14F2F00) };  // VR: tested
				return func(this, a_seconds, a_timerID, a_object);
			}

			void CancelTimer(std::int32_t a_timerID, BSTSmartPointer<BSScript::Object>& a_object)
			{
				using func_t = decltype(&TimerEventHandler::CancelTimer);
				static REL::Relocation<func_t> func{ REL::VariantID(20523, 2254897, 0x14F31C0) };  // VR: tested
				return func(this, a_timerID, a_object);
			}

			void CancelAllTimers(BSTSmartPointer<BSScript::Object>& a_object)
			{
				using func_t = decltype(&TimerEventHandler::CancelAllTimers);
				static REL::Relocation<func_t> func{ REL::RelocationID(539426, 2254898) };  // VR: tested
				return func(this, a_object);
			}

			/**
			 * Starts or sets the object's game time timer a_timerID: OnTimerGameTime comes after a_hours of the calendar.
			 */
			void StartTimerGameTime(float a_hours, std::int32_t a_timerID, BSTSmartPointer<BSScript::Object>& a_object)
			{
				using func_t = decltype(&TimerEventHandler::StartTimerGameTime);
				static REL::Relocation<func_t> func{ REL::VariantID(618829, 2254899, 0x14F3330) };  // VR: tested
				return func(this, a_hours, a_timerID, a_object);
			}

			void CancelTimerGameTime(std::int32_t a_timerID, BSTSmartPointer<BSScript::Object>& a_object)
			{
				using func_t = decltype(&TimerEventHandler::CancelTimerGameTime);
				static REL::Relocation<func_t> func{ REL::VariantID(1375222, 2254900, 0x14F3600) };  // VR: verified
				return func(this, a_timerID, a_object);
			}

			void CancelAllGameTimeTimers(BSTSmartPointer<BSScript::Object>& a_object)
			{
				using func_t = decltype(&TimerEventHandler::CancelAllGameTimeTimers);
				static REL::Relocation<func_t> func{ REL::RelocationID(750487, 2254901) };  // VR: tested
				return func(this, a_object);
			}

			// members
			GameVM*                                          gameVM;                 // 10
			BSTSmartPointer<BSScript::IVirtualMachine>       vm;                     // 18
			BSSpinLock                                       waitTimerLock;          // 20
			BSTArray<WaitingTimer>                           waitingTimers;          // 28 - a heap: the first is the next to end, as in all five
			BSTArray<WaitingTimer>                           menuModeWaitingTimers;  // 40
			BSTArray<WaitingTimer>                           gameTimeWaitingTimers;  // 58
			BSSpinLock                                       timerLock;              // 70
			BSTArray<BSTSmartPointer<Internal::ScriptTimer>> timers;                 // 78 - on GameVM::GetCurrentVMTime's clock
			BSTArray<BSTSmartPointer<Internal::ScriptTimer>> gameTimeTimers;         // 90 - on GameVM::currentGameTime's
		};
		static_assert(sizeof(TimerEventHandler) == 0xA8);

		// Papyrus's line of sight events. The handles are the VM's, from IObjectHandlePolicy::GetHandleForObject.
		class __declspec(novtable) LOSEventHandler :
			public BSTSingletonSDM<LOSEventHandler>  // 08
		{
		public:
			static constexpr auto RTTI{ RTTI::GameScript__LOSEventHandler };
			static constexpr auto VTABLE{ VTABLE::GameScript__LOSEventHandler };

			virtual ~LOSEventHandler();  // 00

			[[nodiscard]] static LOSEventHandler* GetSingleton()
			{
				static REL::Relocation<LOSEventHandler**> singleton{ REL::RelocationID(983179, 2692011, 983179, 4799304) };  // VR: tested
				return *singleton;
			}

			/**
			 * Sends the object OnGainLOS once the viewer, an actor, sees the target. As every registration here it is for one event. An object
			 * has one registration for a pair: the last of gain and lost.
			 */
			void RegisterForDetectionLOSGain(BSTSmartPointer<BSScript::Object>& a_object, std::size_t a_viewer, std::size_t a_target)
			{
				using func_t = decltype(&LOSEventHandler::RegisterForDetectionLOSGain);
				static REL::Relocation<func_t> func{ REL::VariantID(948242, 2250657, 0x13B52D0) };  // VR: tested
				return func(this, a_object, a_viewer, a_target);
			}

			/**
			 * Sends the object OnLostLOS once the viewer, an actor, no longer sees the target. It takes the place of a registration for OnGainLOS.
			 */
			void RegisterForDetectionLOSLost(BSTSmartPointer<BSScript::Object>& a_object, std::size_t a_viewer, std::size_t a_target)
			{
				using func_t = decltype(&LOSEventHandler::RegisterForDetectionLOSLost);
				static REL::Relocation<func_t> func{ REL::VariantID(1466630, 2250658, 0x13B5390) };  // VR: tested
				return func(this, a_object, a_viewer, a_target);
			}

			/**
			 * Sends OnGainLOS once nothing is between the two references, or the nodes of them that are named.
			 */
			void RegisterForDirectLOSGain(BSTSmartPointer<BSScript::Object>& a_object, std::size_t a_viewer, const BSFixedString& a_viewerNode, std::size_t a_target, const BSFixedString& a_targetNode)
			{
				using func_t = decltype(&LOSEventHandler::RegisterForDirectLOSGain);
				static REL::Relocation<func_t> func{ REL::VariantID(402367, 2250659, 0x13B5450) };  // VR: tested
				return func(this, a_object, a_viewer, a_viewerNode, a_target, a_targetNode);
			}

			void RegisterForDirectLOSLost(BSTSmartPointer<BSScript::Object>& a_object, std::size_t a_viewer, const BSFixedString& a_viewerNode, std::size_t a_target, const BSFixedString& a_targetNode)
			{
				using func_t = decltype(&LOSEventHandler::RegisterForDirectLOSLost);
				static REL::Relocation<func_t> func{ REL::VariantID(216144, 2250660, 0x13B5530) };  // VR: tested
				return func(this, a_object, a_viewer, a_viewerNode, a_target, a_targetNode);
			}

			void UnregisterForLOSEvents(BSTSmartPointer<BSScript::Object>& a_object, std::size_t a_viewer, std::size_t a_target)
			{
				using func_t = decltype(&LOSEventHandler::UnregisterForLOSEvents);
				static REL::Relocation<func_t> func{ REL::RelocationID(29115, 2250661) };  // VR: tested
				return func(this, a_object, a_viewer, a_target);
			}

			void UnregisterForAllLOSEvents(BSTSmartPointer<BSScript::Object>& a_object)
			{
				using func_t = decltype(&LOSEventHandler::UnregisterForAllLOSEvents);
				static REL::Relocation<func_t> func{ REL::RelocationID(548008, 2250662) };  // VR: tested
				return func(this, a_object);
			}

			// members
			BSTSmartPointer<BSScript::IVirtualMachine>        vm;            // 10
			BSSpinLock                                        losLock;       // 18
			BSTArray<BSTSmartPointer<Internal::LOSEventData>> losEvents;     // 20
			std::uint32_t                                     nextLOSEvent;  // 38 - the index Update goes on from
		};
		static_assert(sizeof(LOSEventHandler) == 0x40);

		// Papyrus's distance events. The handles are the VM's, from IObjectHandlePolicy::GetHandleForObject.
		class __declspec(novtable) DistanceEventHandler :
			public BSTSingletonSDM<DistanceEventHandler>  // 08
		{
		public:
			static constexpr auto RTTI{ RTTI::GameScript__DistanceEventHandler };
			static constexpr auto VTABLE{ VTABLE::GameScript__DistanceEventHandler };

			virtual ~DistanceEventHandler();  // 00

			[[nodiscard]] static DistanceEventHandler* GetSingleton()
			{
				static REL::Relocation<DistanceEventHandler**> singleton{ REL::RelocationID(764245, 2692012, 764245, 4799305) };  // VR: tested
				return *singleton;
			}

			/**
			 * Sends the object OnDistanceLessThan once the two references are nearer than a_distance. A registration that is there gets
			 * the new distance.
			 */
			void RegisterForDistanceLessThanEvent(BSTSmartPointer<BSScript::Object>& a_object, std::size_t a_first, std::size_t a_second, float a_distance)
			{
				using func_t = decltype(&DistanceEventHandler::RegisterForDistanceLessThanEvent);
				static REL::Relocation<func_t> func{ REL::VariantID(696242, 2255020, 0x14FFD60) };  // VR: tested
				return func(this, a_object, a_first, a_second, a_distance);
			}

			void RegisterForDistanceGreaterThanEvent(BSTSmartPointer<BSScript::Object>& a_object, std::size_t a_first, std::size_t a_second, float a_distance)
			{
				using func_t = decltype(&DistanceEventHandler::RegisterForDistanceGreaterThanEvent);
				static REL::Relocation<func_t> func{ REL::VariantID(70734, 2255021, 0x14FFE30) };  // VR: tested
				return func(this, a_object, a_first, a_second, a_distance);
			}

			/**
			 * Ends the object's registrations for the two references, in either order.
			 */
			void UnregisterForDistanceEvents(BSTSmartPointer<BSScript::Object>& a_object, std::size_t a_first, std::size_t a_second)
			{
				using func_t = decltype(&DistanceEventHandler::UnregisterForDistanceEvents);
				static REL::Relocation<func_t> func{ REL::RelocationID(1027443, 2255022) };  // VR: tested
				return func(this, a_object, a_first, a_second);
			}

			void UnregisterForAllDistanceEvents(BSTSmartPointer<BSScript::Object>& a_object)
			{
				using func_t = decltype(&DistanceEventHandler::UnregisterForAllDistanceEvents);
				static REL::Relocation<func_t> func{ REL::RelocationID(1546010, 2255023) };  // VR: tested
				return func(this, a_object);
			}

			// members
			BSTSmartPointer<BSScript::IVirtualMachine>             vm;              // 10
			BSSpinLock                                             distanceLock;    // 18
			BSTArray<BSTSmartPointer<Internal::DistanceEventData>> distanceEvents;  // 20
		};
		static_assert(sizeof(DistanceEventHandler) == 0x38);

		/**
		 * The native of Actor.PlayIdleAction: runs an action's animation at once. A missing action or actor writes an
		 * error to the script log.
		 */
		[[nodiscard]] inline bool PlayIdleAction(Actor* a_actor, BGSAction* a_action, TESObjectREFR* a_target, BSScript::IVirtualMachine* a_vm, std::uint32_t a_stackID)
		{
			// 1.10.984 and 1.11.x have only the native itself, whose order is a native's: the VM and the stack first
			if (REL::Module::IsNG()) {
				using native_t = bool (*)(BSScript::IVirtualMachine*, std::uint32_t, Actor*, BGSAction*, TESObjectREFR*);
				static REL::Relocation<native_t> native{ REL::RelocationID(1451490, 2251634) };
				return native(a_vm, a_stackID, a_actor, a_action, a_target);
			}
			using func_t = decltype(&PlayIdleAction);
			static REL::Relocation<func_t> func{ REL::RelocationID(1451490, 2251634) };  // VR: tested
			return func(a_actor, a_action, a_target, a_vm, a_stackID);
		}

		/**
		 * The native of ObjectReference.Say. SayTopic does the work.
		 */
		inline void mem_ObjectReference_Say(BSScript::IVirtualMachine* a_vm, std::uint32_t a_stackID, TESObjectREFR* a_self, TESTopic* a_topic, Actor* a_speakAs, bool a_speakInPlayersHead, TESObjectREFR* a_target)
		{
			using func_t = decltype(&mem_ObjectReference_Say);
			static REL::Relocation<func_t> func{ REL::VariantID(19872, 2253528, 0x1493450) };  // VR: checked
			return func(a_vm, a_stackID, a_self, a_topic, a_speakAs, a_speakInPlayersHead, a_target);
		}

		/**
		 * The native of Actor.EvaluatePackage. Nothing for a deleted or disabled actor.
		 */
		inline void mem_Actor_EvaluatePackage(BSScript::IVirtualMachine* a_vm, std::uint32_t a_stackID, Actor* a_self, bool a_resetAI)
		{
			using func_t = decltype(&mem_Actor_EvaluatePackage);
			static REL::Relocation<func_t> func{ REL::VariantID(0, 2251587, 0) };  // VR: broken (VR has none)
			return func(a_vm, a_stackID, a_self, a_resetAI);
		}

		/**
		 * The native of Actor.SendAssaultAlarm: a_self reports an attack by the player and fights back.
		 */
		inline void mem_Actor_SendAssaultAlarm(BSScript::IVirtualMachine* a_vm, std::uint32_t a_stackID, Actor* a_self)
		{
			using func_t = decltype(&mem_Actor_SendAssaultAlarm);
			static REL::Relocation<func_t> func{ REL::VariantID(308040, 2251635, 0x140F250) };  // VR: tested
			return func(a_vm, a_stackID, a_self);
		}

		/**
		 * The native of Actor.StopCombatAlarm: ends the actor's fight and alarm, and its anger at the player.
		 */
		inline void mem_Actor_StopCombatAlarm(BSScript::IVirtualMachine* a_vm, std::uint32_t a_stackID, Actor* a_self)
		{
			using func_t = decltype(&mem_Actor_StopCombatAlarm);
			static REL::Relocation<func_t> func{ REL::VariantID(0, 2251667, 0) };  // VR: broken (VR has none)
			return func(a_vm, a_stackID, a_self);
		}

		/**
		 * The native of Actor.IsPlayerTeammate: niFlags' teammate bit.
		 */
		[[nodiscard]] inline bool mem_Actor_IsPlayerTeammate(BSScript::IVirtualMachine* a_vm, std::uint32_t a_stackID, const Actor* a_self)
		{
			using func_t = decltype(&mem_Actor_IsPlayerTeammate);
			static REL::Relocation<func_t> func{ REL::VariantID(0, 2251864, 0) };  // VR: broken (VR has none)
			return func(a_vm, a_stackID, a_self);
		}

		/**
		 * Makes references of a form at a place: what ObjectReference.PlaceAtMe does. The last one is returned. The
		 * engine's own is in an unnamed namespace.
		 */
		[[nodiscard]] inline TESObjectREFR* PlaceAtMeHelper(const NiPoint3& a_position, const NiPoint3& a_rotation, TESObjectCELL* a_cell, TESWorldSpace* a_world, TESForm& a_form, std::uint32_t a_count, std::uint16_t a_calcLevel, bool a_persist, bool a_disabled, bool a_deleteWhenAble, TESObjectREFR* a_ref)
		{
			using func_t = decltype(&PlaceAtMeHelper);
			static REL::Relocation<func_t> func{ REL::RelocationID(1267617, 2254270) };  // VR: tested
			return func(a_position, a_rotation, a_cell, a_world, a_form, a_count, a_calcLevel, a_persist, a_disabled, a_deleteWhenAble, a_ref);
		}

		/**
		 * Equips a thing again whose object mods were changed, when an actor wears it, and updates its 3D.
		 */
		inline void PostModifyInventoryItemMod(TESObjectREFR* a_ref, TESBoundObject* a_object, bool a_equipLocked)
		{
			using func_t = decltype(&PostModifyInventoryItemMod);
			static REL::Relocation<func_t> func{ REL::RelocationID(1153963, 2254271) };  // VR: tested
			return func(a_ref, a_object, a_equipLocked);
		}

		/**
		 * Removes things that are no references from a container, for ObjectReference.RemoveItem. A form list removes
		 * each of its forms. The engine's own is in an unnamed namespace.
		 */
		inline void RemoveNonRefItem(TESObjectREFR* a_from, TESForm* a_form, std::uint32_t a_count, bool a_silent, TESObjectREFR* a_to, bool a_removeByComponent, std::uint32_t a_stackID, BSScript::IVirtualMachine* a_vm)
		{
			using func_t = decltype(&RemoveNonRefItem);
			static REL::Relocation<func_t> func{ REL::RelocationID(892338, 2254288) };  // VR: checked
			return func(a_from, a_form, a_count, a_silent, a_to, a_removeByComponent, a_stackID, a_vm);
		}

		/**
		 * The native of Quest.SetCurrentStageID: sets the stage, and the stack waits until its fragment has run. The
		 * engine's own is latentMem_Quest_SetCurrentStageID in an unnamed namespace.
		 */
		[[nodiscard]] inline bool SetCurrentStageID_Latent(BSScript::IVirtualMachine* a_vm, std::uint32_t a_stackID, TESQuest* a_self, std::int32_t a_stage)
		{
			using func_t = decltype(&SetCurrentStageID_Latent);
			static REL::Relocation<func_t> func{ REL::RelocationID(844510, 2254380) };  // VR: checked
			return func(a_vm, a_stackID, a_self, a_stage);
		}

		/**
		 * The native of Actor.HasPerk: whether the actor has a rank of a perk. A null perk writes an error to the
		 * script log.
		 */
		[[nodiscard]] inline bool HasPerk(BSScript::IVirtualMachine* a_vm, std::uint32_t a_stackID, Actor* a_self, BGSPerk* a_perk)
		{
			using func_t = decltype(&HasPerk);
			static REL::Relocation<func_t> func{ REL::VariantID(581736, 2251564, 0x140BF30) };  // VR: tested
			return func(a_vm, a_stackID, a_self, a_perk);
		}

		/**
		 * The native of Actor.IsHostileToActor.
		 */
		[[nodiscard]] inline bool IsHostileToActor(BSScript::IVirtualMachine* a_vm, std::uint32_t a_stackID, Actor* a_self, Actor* a_other)
		{
			using func_t = decltype(&IsHostileToActor);
			static REL::Relocation<func_t> func{ REL::RelocationID(1022223, 0) };  // VR: checked
			return func(a_vm, a_stackID, a_self, a_other);
		}

		/**
		 * The native of ObjectReference.RemoveItem: the item goes on the main thread's next turn, and the script waits
		 * for it. False, with an error in the script log, when a_item is nothing or isn't in the container. The engine
		 * takes a_item by value and doesn't destroy it.
		 */
		[[nodiscard]] inline bool latentMem_ObjectReference_RemoveItem(BSScript::IVirtualMachine* a_vm, std::uint32_t a_stackID, TESObjectREFR* a_self, const FormOrInventoryObj& a_item, std::int32_t a_count, bool a_silent, TESObjectREFR* a_destination)
		{
			using func_t = decltype(&latentMem_ObjectReference_RemoveItem);
			static REL::Relocation<func_t> func{ REL::RelocationID(492460, 2253517) };  // VR: checked
			return func(a_vm, a_stackID, a_self, a_item, a_count, a_silent, a_destination);
		}

		/**
		 * The native of Actor.EquipItem: queues it for the main thread. A form that can't be worn writes an error to
		 * the script log.
		 */
		inline void mem_Actor_EquipItem(BSScript::IVirtualMachine* a_vm, std::uint32_t a_stackID, Actor* a_self, TESForm* a_item, bool a_preventRemoval, bool a_silent)
		{
			using func_t = decltype(&mem_Actor_EquipItem);
			static REL::Relocation<func_t> func{ REL::RelocationID(1466867, 2251583) };  // VR: checked
			return func(a_vm, a_stackID, a_self, a_item, a_preventRemoval, a_silent);
		}
	}

	class __declspec(novtable) GameVM :
		public BSScript::IClientVM,                           // 0000
		public BSScript::IStackCallbackSaveInterface,         // 0008
		public BSTEventSink<BSScript::StatsEvent>,            // 0010
		public BSTEventSink<InputEnableLayerDestroyedEvent>,  // 0018
		public BSTEventSink<PositionPlayerEvent>,             // 0020
		public BSTEventSink<TESFormDeleteEvent>,              // 0028
		public BSTEventSink<TESFormIDRemapEvent>,             // 0030
		public BSTEventSink<TESInitScriptEvent>,              // 0037
		public BSTEventSink<TESResolveNPCTemplatesEvent>,     // 0040
		public BSTEventSink<TESUniqueIDChangeEvent>,          // 0048
		public BSTSingletonSDM<GameVM>,                       // 0050
		public BSTEventSource<GameScript::StatsEvent>         // 0058
	{
	public:
		static constexpr auto RTTI{ RTTI::GameVM };
		static constexpr auto VTABLE{ VTABLE::GameVM };

		[[nodiscard]] static GameVM* GetSingleton()
		{
			static REL::Relocation<GameVM**> singleton{ REL::RelocationID(996227, 2689134, 996227, 4796420) };  // VR: tested
			return *singleton;
		}

		[[nodiscard]] BSTSmartPointer<BSScript::IVirtualMachine> GetVM() const noexcept { return impl; }

		/**
		 * The script VM's frame, which the main loop calls once a frame with its time budget: mods detour it to run on
		 * the game thread after the scripts. Calling it again runs a second VM frame.
		 */
		void Update(float a_budget)
		{
			using func_t = decltype(&GameVM::Update);
			static REL::Relocation<func_t> func{ REL::RelocationID(759508, 2251303) };  // VR: checked
			return func(this, a_budget);
		}

		bool QueuePostRenderCall(const BSTSmartPointer<GameScript::DelayFunctor>& a_functor)
		{
			using func_t = decltype(&GameVM::QueuePostRenderCall);
			static REL::Relocation<func_t> func{ REL::RelocationID(34412, 2251314) };
			return func(this, a_functor);
		}

		void RegisterForAllGameEvents()
		{
			using func_t = decltype(&GameVM::RegisterForAllGameEvents);
			static REL::Relocation<func_t> func{ REL::RelocationID(680454, 2251353) };
			return func(this);
		}

		void SendEventToObjectAndRelated(
			std::size_t                                                                   a_object,
			const BSFixedString&                                                          a_eventName,
			const BSTThreadScrapFunction<bool(BSScrapArray<BSScript::Variable>&)>&        a_args,
			const BSTThreadScrapFunction<bool(const BSTSmartPointer<BSScript::Object>&)>& a_filter,
			const BSTSmartPointer<BSScript::IStackCallbackFunctor>&                       a_callback)
		{
			using func_t = decltype(&GameVM::SendEventToObjectAndRelated);
			static REL::Relocation<func_t> func{ REL::RelocationID(367992, 2251344) };
			return func(this, a_object, a_eventName, a_args, a_filter, a_callback);
		}

		/**
		 * A member on the running game, as GetMember(&GameVM::frozen). profiler is 0x10 larger on 1.11.x, so from savePatcher
		 * on a member read directly is 1.10.x's and VR's only.
		 */
		template <class T>
		[[nodiscard]] T& GetMember(T GameVM::*a_member) noexcept
		{
			return REL::RelocateMember<T>(this, MemberOffset(&(this->*a_member)));
		}

		template <class T>
		[[nodiscard]] const T& GetMember(T GameVM::*a_member) const noexcept
		{
			return REL::RelocateMember<const T>(this, MemberOffset(&(this->*a_member)));
		}

		/**
		 * Sets the frozen flag, under freezeLock: no script runs while it is on, as during a save.
		 */
		void Freeze(bool a_freeze)
		{
			using func_t = decltype(&GameVM::Freeze);
			static REL::Relocation<func_t> func{ REL::RelocationID(553153, 2251315) };  // VR: tested
			return func(this, a_freeze);
		}

		/**
		 * Ends a save, load or reset: drops the save's buffers and remap data, registers for the game's events again and
		 * lets the scripts run.
		 */
		void EndSaveLoad()
		{
			using func_t = decltype(&GameVM::EndSaveLoad);
			static REL::Relocation<func_t> func{ REL::RelocationID(17473, 2251329) };  // VR: tested
			return func(this);
		}

		/**
		 * currentTime under vmTimeLock: the milliseconds the VM has run, which latent waits count in.
		 */
		[[nodiscard]] std::uint32_t GetCurrentVMTime()
		{
			using func_t = decltype(&GameVM::GetCurrentVMTime);
			static REL::Relocation<func_t> func{ REL::RelocationID(647969, 2251341) };  // VR: tested
			return func(this);
		}

		/**
		 * Runs the native calls that wait for a safe point of the frame, for a_budget milliseconds (0: the setting's
		 * share). The game calls it once a frame: hook it to run code where those natives do.
		 */
		void DispatchRenderSafeCalls(float a_budget)
		{
			using func_t = decltype(&GameVM::DispatchRenderSafeCalls);
			static REL::Relocation<func_t> func{ REL::RelocationID(1343068, 2251305) };  // VR: tested
			return func(this, a_budget);
		}

		/**
		 * Runs the calls QueuePostRenderCall queued, for a_budget milliseconds (0: the setting's share), after the frame's draw.
		 */
		void DispatchPostRenderCalls(float a_budget)
		{
			using func_t = decltype(&GameVM::DispatchPostRenderCalls);
			static REL::Relocation<func_t> func{ REL::RelocationID(890788, 2251306) };  // VR: tested
			return func(this, a_budget);
		}

		/**
		 * Runs whole VM frames (Update and both dispatches) until a_milliseconds have passed, blocking: the engine gives the
		 * scripts 500 behind a fast travel's loading screen.
		 */
		void ForceFullUpdate(float a_milliseconds)
		{
			using func_t = decltype(&GameVM::ForceFullUpdate);
			static REL::Relocation<func_t> func{ REL::RelocationID(438003, 2251307) };  // VR: tested
			return func(this, a_milliseconds);
		}

		/**
		 * Each frame's check for an overloaded VM: it logs the warnings and dumps the stacks once one lasts too long.
		 */
		void HandleOverflows()
		{
			using func_t = decltype(&GameVM::HandleOverflows);
			static REL::Relocation<func_t> func{ REL::RelocationID(857394, 2251364) };  // VR: checked
			return func(this);
		}

		/**
		 * Writes every running stack to the Papyrus log; it freezes the VM first, waiting up to 30 seconds.
		 */
		void DumpRunningStacksToLog()
		{
			using func_t = decltype(&GameVM::DumpRunningStacksToLog);
			static REL::Relocation<func_t> func{ REL::RelocationID(308336, 2251333) };  // VR: tested
			return func(this);
		}

		/**
		 * Reads the script part of a save. A hook target of the game's load.
		 */
		void LoadGame(BSStorage& a_storage)
		{
			using func_t = decltype(&GameVM::LoadGame);
			static REL::Relocation<func_t> func{ REL::RelocationID(428960, 2251331) };  // VR: tested
			return func(this, a_storage);
		}

		/**
		 * Adds the frame's time to currentMenuModeTime, and to currentTime out of menus, and reads the calendar into currentGameTime.
		 * The game calls it once a frame; while the VM is frozen the first two stand still.
		 */
		void UpdateTime()
		{
			using func_t = decltype(&GameVM::UpdateTime);
			static REL::Relocation<func_t> func{ REL::VariantID(1304916, 2251301, 0x13F6BE0) };  // VR: tested
			return func(this);
		}

		// members, at 1.10.x's and VR's offsets
		BSTSmartPointer<BSScript::IVirtualMachine>                          impl;                           // 00B0
		BSScript::IVMSaveLoadInterface*                                     saveLoadInterface;              // 00B8
		BSScript::IVMDebugInterface*                                        debugInterface;                 // 00C0
		BSScript::SimpleAllocMemoryPagePolicy                               memoryPagePolicy;               // 00C8
		BSScript::CompiledScriptLoader                                      scriptLoader;                   // 00F8
		GameScript::Logger                                                  logger;                         // 0130
		GameScript::HandlePolicy                                            handlePolicy;                   // 01E0
		GameScript::ObjectBindPolicy                                        objectBindPolicy;               // 0288
		BSTSmartPointer<BSScript::IStore>                                   scriptStore;                    // 0360
		GameScript::FragmentSystem                                          fragmentSystem;                 // 0368
		GameScript::Profiler                                                profiler;                       // 04F0
		GameScript::SavePatcher                                             savePatcher;                    // 05F0
		BSSpinLock                                                          freezeLock;                     // 05F8
		bool                                                                frozen;                         // 0600
		BSSpinLock                                                          vmTimeLock;                     // 0604
		std::uint32_t                                                       currentTime;                    // 060C
		std::uint32_t                                                       currentMenuModeTime;            // 0610
		std::uint32_t                                                       currentGameTime;                // 0614
		bool                                                                updateHasBeenRun;               // 0618
		bool                                                                saveLoad;                       // 0619
		BSTStaticFreeList<BSTSmartPointer<GameScript::DelayFunctor>, 512>   renderSafeFunctorPool1;         // 0620
		BSTCommonLLMessageQueue<BSTSmartPointer<GameScript::DelayFunctor>>  renderSafeFunctorQueue1;        // 2638
		BSTStaticFreeList<BSTSmartPointer<GameScript::DelayFunctor>, 512>   renderSafeFunctorPool2;         // 2660
		BSTCommonLLMessageQueue<BSTSmartPointer<GameScript::DelayFunctor>>  renderSafeFunctorQueue2;        // 4678
		BSTStaticFreeList<BSTSmartPointer<GameScript::DelayFunctor>, 512>   postRenderFunctorPool1;         // 46A0
		BSTCommonLLMessageQueue<BSTSmartPointer<GameScript::DelayFunctor>>  postRenderFunctorQueue1;        // 66B8
		BSTStaticFreeList<BSTSmartPointer<GameScript::DelayFunctor>, 512>   postRenderFunctorPool2;         // 66E0
		BSTCommonLLMessageQueue<BSTSmartPointer<GameScript::DelayFunctor>>  postRenderFunctorQueue2;        // 86F8
		BSSpinLock                                                          renderSafeQueueLock;            // 8720
		BSTCommonLLMessageQueue<BSTSmartPointer<GameScript::DelayFunctor>>* renderSafeQueueToReadFrom;      // 8728
		BSTCommonLLMessageQueue<BSTSmartPointer<GameScript::DelayFunctor>>* renderSafeQueueToWriteTo;       // 8730
		BSSpinLock                                                          postRenderQueueLock;            // 8738
		BSTCommonLLMessageQueue<BSTSmartPointer<GameScript::DelayFunctor>>* postRenderQueueToReadFrom;      // 8740
		BSTCommonLLMessageQueue<BSTSmartPointer<GameScript::DelayFunctor>>* postRenderQueueToWriteTo;       // 8748
		BSSpinLock                                                          userLogLock;                    // 8750
		BSTHashMap<BSFixedString, BSScript::ErrorLogger*>                   userLogs;                       // 8758
		BSSpinLock                                                          statsWarningLock;               // 8788
		std::uint32_t                                                       initialSuspendOverageTime;      // 8790
		std::uint32_t                                                       initialRunningOverageTime;      // 8794
		std::uint32_t                                                       initialStackMemoryOverageTime;  // 8798
		std::uint32_t                                                       lastWarningTime;                // 879C
		std::uint32_t                                                       overflowFlags;                  // 87A0

	private:
		[[nodiscard]] std::ptrdiff_t MemberOffset(const void* a_member) const noexcept
		{
			const auto offset = static_cast<const std::byte*>(a_member) - reinterpret_cast<const std::byte*>(this);
			return offset + (REL::Module::IsAE() && offset >= 0x5f0 ? 0x10 : 0);
		}
	};
	static_assert(sizeof(GameVM) == 0x87A8);

	namespace GameScript
	{
		class __declspec(novtable) BasicEventHandler :
			public BSTEventSink<BGSLocationLoadedEvent>,          // 000
			public BSTEventSink<BGSOnPlayerCompanionDismiss>,     // 008
			public BSTEventSink<BGSOnPlayerEnterVertibirdEvent>,  // 010
			public BSTEventSink<BGSOnPlayerFallLongDistances>,    // 018
			public BSTEventSink<BGSOnPlayerFireWeaponEvent>,      // 020
			public BSTEventSink<BGSOnPlayerHealTeammateEvent>,    // 028
			public BSTEventSink<BGSOnPlayerModArmorWeaponEvent>,  // 030
			public BSTEventSink<BGSOnPlayerCreateRobotEvent>,     // 038
			public BSTEventSink<BGSOnPlayerModRobotEvent>,        // 040
			public BSTEventSink<BGSOnPlayerSwimmingEvent>,        // 048
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
			public BSTEventSink<BGSOnPlayerInWaterShoulderDepthEvent>,  // 050 - VR only, every base below is 8 further there
#endif
			public BSTEventSink<BGSOnPlayerUseWorkBenchEvent>,                   // 050
			public BSTEventSink<BGSOnSpeechChallengeAvailable>,                  // 058
			public BSTEventSink<PlayerDifficultySettingChanged::Event>,          // 060
			public BSTEventSink<RadioManager::PipboyTransmitterDetectionEvent>,  // 068
			public BSTEventSink<TESActiveEffectApplyRemoveEvent>,                // 070
			public BSTEventSink<TESActivateEvent>,                               // 078
			public BSTEventSink<TESActorLocationChangeEvent>,                    // 080
			public BSTEventSink<TESBookReadEvent>,                               // 088
			public BSTEventSink<TESCellAttachDetachEvent>,                       // 090
			public BSTEventSink<TESCellFullyLoadedEvent>,                        // 098
			public BSTEventSink<TESCombatEvent>,                                 // 0A0
			public BSTEventSink<TESCommandModeCompleteCommandEvent>,             // 0A8
			public BSTEventSink<TESCommandModeEnterEvent>,                       // 0B0
			public BSTEventSink<TESCommandModeExitEvent>,                        // 0B8
			public BSTEventSink<TESCommandModeGiveCommandEvent>,                 // 0C0
			public BSTEventSink<TESDeathEvent>,                                  // 0C8
			public BSTEventSink<TESDeferredKillEvent>,                           // 0D0
			public BSTEventSink<TESDestructionStageChangedEvent>,                // 0D8
			public BSTEventSink<TESEnterBleedoutEvent>,                          // 0E0
			public BSTEventSink<TESEnterSneakingEvent>,                          // 0E8
			public BSTEventSink<TESEscortWaitStartEvent>,                        // 0F0
			public BSTEventSink<TESEscortWaitStopEvent>,                         // 0F8
			public BSTEventSink<TESExitFurnitureEvent>,                          // 100
			public BSTEventSink<TESFurnitureEvent>,                              // 108
			public BSTEventSink<TESGrabReleaseEvent>,                            // 110
			public BSTEventSink<TESConsciousnessEvent>,                          // 118
			public BSTEventSink<TESLimbCrippleEvent>,                            // 120
			public BSTEventSink<TESLoadGameEvent>,                               // 128
			public BSTEventSink<TESLocationClearedEvent>,                        // 130
			public BSTEventSink<TESLockChangedEvent>,                            // 138
			public BSTEventSink<TESObjectLoadedEvent>,                           // 140
			public BSTEventSink<TESObjectREFRTranslationEvent>,                  // 148
			public BSTEventSink<TESOnPCDialogueTargetEvent>,                     // 150
			public BSTEventSink<TESOpenCloseEvent>,                              // 158
			public BSTEventSink<TESPickpocketFailedEvent>,                       // 160
			public BSTEventSink<TESQuestInitEvent>,                              // 168
			public BSTEventSink<TESResetEvent>,                                  // 170
			public BSTEventSink<TESSellEvent>,                                   // 178
			public BSTEventSink<TESSpellCastEvent>,                              // 180
			public BSTEventSink<TESSwitchRaceCompleteEvent>,                     // 188
			public BSTEventSink<TESTrapHitEvent>,                                // 190
			public BSTEventSink<TESTriggerEnterEvent>,                           // 198
			public BSTEventSink<TESTriggerLeaveEvent>,                           // 1A0
			public BSTEventSink<Workshop::ItemDestroyedEvent>,                   // 1A8
			public BSTEventSink<Workshop::ItemMovedEvent>,                       // 1B0
			public BSTEventSink<Workshop::ItemPlacedEvent>,                      // 1B8
			public BSTEventSink<Workshop::ItemRepairedEvent>,                    // 1C0
			public BSTEventSink<Workshop::ItemGrabbedEvent>,                     // 1C8
			public BSTEventSink<Workshop::PowerOffEvent>,                        // 1D0
			public BSTEventSink<Workshop::PowerOnEvent>,                         // 1D8
			public BSTEventSink<WorkshopNPCTransferEvent>,                       // 1E0
			public BSTEventSink<Workshop::WorkshopModeEvent>,                    // 1E8
			public BSTSingletonSDM<BasicEventHandler>                            // 1F0
		{
		public:
			static constexpr auto RTTI{ RTTI::GameScript__BasicEventHandler };
			static constexpr auto VTABLE{ VTABLE::GameScript__BasicEventHandler };

			// members
			GameVM*                                    gameVM;            // 1F8, VR 200
			FragmentSystem*                            fragmentSystem;    // 200, VR 208
			HandlePolicy*                              handlePolicy;      // 208, VR 210
			ObjectBindPolicy*                          objectBindPolicy;  // 210, VR 218
			BSTSmartPointer<BSScript::IVirtualMachine> vm;                // 218, VR 220
		};
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
		static_assert(sizeof(BasicEventHandler) == 0x228);
#else
		static_assert(sizeof(BasicEventHandler) == 0x220);
#endif

		class __declspec(novtable) CombatEventHandler :
			public BSTEventSink<TESHitEvent>,               // 00
			public BSTEventSink<TESMagicEffectApplyEvent>,  // 08
			public BSTEventSink<BGSRadiationDamageEvent>,   // 10
			public BSTSingletonSDM<CombatEventHandler>      // 18
		{
		public:
			static constexpr auto RTTI{ RTTI::GameScript__CombatEventHandler };
			static constexpr auto VTABLE{ VTABLE::GameScript__CombatEventHandler };

			// members
			BSTSmartPointer<BSScript::IVirtualMachine>                                             vm;                      // 20
			BSSpinLock                                                                             hitLock;                 // 28
			BSTHashMap<std::uint64_t, BSTSmartPointer<Internal::HitRegistrationList>>              hitEvents;               // 30
			BSSpinLock                                                                             magicEffectApplyLock;    // 60
			BSTHashMap<std::uint64_t, BSTSmartPointer<Internal::MagicEffectApplyRegistrationList>> magicEffectApplyEvents;  // 68
			BSSpinLock                                                                             radiationDamageLock;     // 98
			BSTHashMap<std::uint64_t, BSTSmartPointer<Internal::RadiationDamageRegistrationList>>  radiationDamageEvents;   // A0
		};
		static_assert(sizeof(CombatEventHandler) == 0xD0);

		class __declspec(novtable) FragmentEventHandler :
			public BSTEventSink<TerminalMenuItemRunEvent>,  // 00
			public BSTEventSink<TESPackageEvent>,           // 08
			public BSTEventSink<TESPerkEntryRunEvent>,      // 10
			public BSTEventSink<TESQuestStageEvent>,        // 18
			public BSTEventSink<TESSceneActionEvent>,       // 20
			public BSTEventSink<TESSceneEvent>,             // 28
			public BSTEventSink<TESScenePhaseEvent>,        // 30
			public BSTEventSink<TESTopicInfoEvent>,         // 38
			public BSTSingletonSDM<FragmentEventHandler>    // 40
		{
		public:
			static constexpr auto RTTI{ RTTI::GameScript__FragmentEventHandler };
			static constexpr auto VTABLE{ VTABLE::GameScript__FragmentEventHandler };

			[[nodiscard]] static FragmentEventHandler* GetSingleton()
			{
				static REL::Relocation<FragmentEventHandler**> singleton{ REL::RelocationID(1417043, 2701848) };  // VR: tested
				return *singleton;
			}

			// members
			GameVM*                                    gameVM;          // 48
			FragmentSystem*                            fragmentSystem;  // 50
			HandlePolicy*                              handlePolicy;    // 58
			BSTSmartPointer<BSScript::IVirtualMachine> vm;              // 60
		};
		static_assert(sizeof(FragmentEventHandler) == 0x68);

		class __declspec(novtable) InventoryEventHandler :
			public BSTEventSink<HolotapeChatterEvent>,      // 00
			public BSTEventSink<HolotapePlayEvent>,         // 08
			public BSTEventSink<TESContainerChangedEvent>,  // 10
			public BSTEventSink<TESEquipEvent>,             // 18
			public BSTSingletonSDM<InventoryEventHandler>   // 20
		{
		public:
			static constexpr auto RTTI{ RTTI::GameScript__InventoryEventHandler };
			static constexpr auto VTABLE{ VTABLE::GameScript__InventoryEventHandler };

			[[nodiscard]] static InventoryEventHandler* GetSingleton()
			{
				static REL::Relocation<InventoryEventHandler**> singleton{ REL::RelocationID(1576434, 2701878) };  // VR: tested
				return *singleton;
			}

			// members
			GameVM*                                    gameVM;               // 28
			HandlePolicy*                              handlePolicy;         // 30
			BSTSmartPointer<BSScript::IVirtualMachine> vm;                   // 38
			BSSpinLock                                 inventoryFilterLock;  // 40
			BSTHashMap<BSScript::Object*, void*>       inventoryFilters;     // 48 - each script object's filter list, a reference-counted object
		};
		static_assert(sizeof(InventoryEventHandler) == 0x78);

		/**
		 * Papyrus's handler of menu open/close, looks-menu and tutorial events, the singleton that forwards them to
		 * the scripts registered for them. Its fields are not mapped.
		 */
		class __declspec(novtable) MenuEventHandler :
			public BSTEventSink<MenuOpenCloseEvent>,  // 00
			public BSTEventSink<LooksMenuEvent>,      // 08
			public BSTEventSink<TutorialEvent>,       // 10
			public BSTSingletonSDM<MenuEventHandler>  // 18
		{
		public:
			static constexpr auto RTTI{ RTTI::GameScript__MenuEventHandler };
			static constexpr auto VTABLE{ VTABLE::GameScript__MenuEventHandler };

			// members
			std::uint64_t unk20;        // 20
			BSSpinLock    unk28;        // 28
			std::uint8_t  unk30[0x88];  // 30
		};
		static_assert(sizeof(MenuEventHandler) == 0xB8);

		// A native's form argument: a form, or an inventory item by its container (form) and uniqueID.
		class FormOrInventoryObj
		{
		public:
			// members
			TESForm*      form{ nullptr };  // 00 - the container's reference when uniqueID isn't 0
			std::uint16_t uniqueID{ 0 };    // 08
		};
		static_assert(sizeof(FormOrInventoryObj) == 0x10);

		class RefrOrInventoryObj
		{
		public:
			RefrOrInventoryObj() = default;

			explicit RefrOrInventoryObj(std::uint64_t a_cobj)
			{
				const auto vm = GameVM::GetSingleton();
				vm->handlePolicy.GetInventoryObjFromHandle(a_cobj, _container, _uniqueID, _ref);
			}

			[[nodiscard]] TESObjectREFR* Container() const noexcept { return _container; }
			[[nodiscard]] TESObjectREFR* Reference() const noexcept { return _ref; }
			[[nodiscard]] std::uint16_t  UniqueID() const noexcept { return _uniqueID; }

		private:
			// members
			TESObjectREFR* _ref{ nullptr };        // 00
			TESObjectREFR* _container{ nullptr };  // 08
			std::uint16_t  _uniqueID{ 0 };         // 10
		};
		static_assert(sizeof(RefrOrInventoryObj) == 0x18);

		inline void BindCObject(const BSTSmartPointer<BSScript::Object>& a_scriptObj, const RefrOrInventoryObj& a_cobj, BSScript::IVirtualMachine& a_vm)
		{
			using func_t = decltype(&BindCObject);
			static REL::Relocation<func_t> func{ REL::VariantID(81787, 2249773, 0x134BA10) };
			return func(a_scriptObj, a_cobj, a_vm);
		}

		// Papyrus natives' bodies: (VM, stack ID, self, the Papyrus arguments). An error goes to the stack's log.

		/**
		 * ObjectReference.AddItem's latent native: queues the adding of a_count of a_item to a_ref (an AddItemFunctor
		 * on GameVM, which returns to stack a_stackID when done). A bad item or reference logs an error and returns at
		 * once. True when the call returned or was queued.
		 */
		inline bool AddItem(BSScript::IVirtualMachine* a_vm, std::uint32_t a_stackID, TESObjectREFR* a_ref, FormOrInventoryObj a_item, std::uint32_t a_count, bool a_silent)
		{
			using func_t = decltype(&AddItem);
			static REL::Relocation<func_t> func{ REL::RelocationID(1212351, 2253375) };  // VR: tested
			return func(a_vm, a_stackID, a_ref, a_item, a_count, a_silent);
		}

		/**
		 * ObjectReference.DropFirstObject's latent native: drops the first item of a_ref's inventory (DropObject's work,
		 * queued); the dropped reference goes back to stack a_stackID.
		 */
		inline bool DropFirstObject(BSScript::IVirtualMachine* a_vm, std::uint32_t a_stackID, TESObjectREFR* a_ref, bool a_initiallyDisabled)
		{
			using func_t = decltype(&DropFirstObject);
			static REL::Relocation<func_t> func{ REL::RelocationID(1262754, 2253408) };  // VR: tested
			return func(a_vm, a_stackID, a_ref, a_initiallyDisabled);
		}

		/**
		 * ObjectReference.GetBaseObject's native: a reference's base (its leveled base when it has one), or the base of
		 * the inventory item a_self names.
		 */
		[[nodiscard]] inline TESForm* GetBaseObject(BSScript::IVirtualMachine* a_vm, std::uint32_t a_stackID, const RefrOrInventoryObj* a_self)
		{
			using func_t = decltype(&GetBaseObject);
			static REL::Relocation<func_t> func{ REL::RelocationID(123860, 2253428) };  // VR: tested
			return func(a_vm, a_stackID, a_self);
		}

		/**
		 * ObjectReference.GetItemCount's native: GetItemCount(a_ref, a_item, false, a_vm, a_stackID). The name is
		 * FO4-CommonLib's, since GetItemCount names the worker.
		 */
		[[nodiscard]] inline std::int32_t ObjectReferenceGetItemCount(BSScript::IVirtualMachine* a_vm, std::uint32_t a_stackID, TESObjectREFR* a_ref, TESForm* a_item)
		{
			using func_t = decltype(&ObjectReferenceGetItemCount);
			static REL::Relocation<func_t> func{ REL::RelocationID(68900, 2253435) };  // VR: tested
			return func(a_vm, a_stackID, a_ref, a_item);
		}

		/**
		 * Utility.SetINIBool's native: sets the bool setting a_name ("bName:Section") of INISettingCollection, else of
		 * INIPrefSettingCollection. A missing setting or one of another type logs an error. a_self isn't read.
		 */
		inline void SetINIBool(BSScript::IVirtualMachine* a_vm, std::uint32_t a_stackID, void* a_self, const BSFixedString& a_name, bool a_value)
		{
			using func_t = decltype(&SetINIBool);
			static REL::Relocation<func_t> func{ REL::RelocationID(123418, 2254508) };  // VR: tested
			return func(a_vm, a_stackID, a_self, a_name, a_value);
		}

		/**
		 * Utility.SetINIInt's native: SetINIBool for an int setting ("iName:Section").
		 */
		inline void SetINIInt(BSScript::IVirtualMachine* a_vm, std::uint32_t a_stackID, void* a_self, const BSFixedString& a_name, std::int32_t a_value)
		{
			using func_t = decltype(&SetINIInt);
			static REL::Relocation<func_t> func{ REL::RelocationID(268747, 2254510) };  // VR: tested
			return func(a_vm, a_stackID, a_self, a_name, a_value);
		}

		/**
		 * Game.GetFormFromFile's native: the form a_formID (its file index replaced) of the loaded file a_fileName, or
		 * null. VR's has no light-plugin step: the file's compile index takes the ID's top byte. a_self isn't read.
		 */
		[[nodiscard]] inline TESForm* GetFormFromFile(BSScript::IVirtualMachine* a_vm, std::uint32_t a_stackID, void* a_self, std::uint32_t a_formID, const BSFixedString& a_fileName)
		{
			using func_t = decltype(&GetFormFromFile);
			static REL::Relocation<func_t> func{ REL::VariantID(696739, 2252434, 0x1445D20) };  // VR: tested
			return func(a_vm, a_stackID, a_self, a_formID, a_fileName);
		}

		class __declspec(novtable) BaseHandleReaderWriter :
			public RE::BSScript::IHandleReaderWriter
		{
		public:
			inline static constexpr auto RTTI = { RTTI::GameScript__BaseHandleReaderWriter };
			inline static constexpr auto VTABLE = { VTABLE::GameScript__BaseHandleReaderWriter };

			~BaseHandleReaderWriter() override;                                                                // 0
			virtual std::uint16_t GetHandleVersion() const override;                                           // 142D8E390
			virtual bool          WriteHandle(BSStorage& storage, std::uint64_t) const override;               // 142D8E398
			virtual bool          ReadHandle(BSStorage const& storage, std::uint64_t&) const override;         // 142D8E3A0
			virtual bool          ReadHandleNoRemap(BSStorage const& storage, std::uint64_t&) const override;  // 142D8E3A8

			virtual bool WriteFormID(BSStorage& storage, std::uint32_t) const = 0;        // 142D8E3B0
			virtual bool ReadFormID(const BSStorage& storage, std::uint32_t&) const = 0;  // 142D8E3B8

			// members
			BSScript::IObjectHandlePolicy* objectHandlePolicy;  //08
		};
		static_assert(sizeof(BaseHandleReaderWriter) == 0x10);
		class DataFileHandleReaderWriter :
			public BaseHandleReaderWriter
		{
		public:
			inline static constexpr auto RTTI = { RTTI::GameScript__DataFileHandleReaderWriter };
			inline static constexpr auto VTABLE = { VTABLE::GameScript__DataFileHandleReaderWriter };

			~DataFileHandleReaderWriter() override;  // 0
			//DataFileHandleReaderWriter(TESFile *f, BSScript::IObjectHandlePolicy * objectHandlePolicy);
			virtual bool WriteFormID(BSStorage& storage, std::uint32_t) const override;        // 142D8E3B0
			virtual bool ReadFormID(const BSStorage& storage, std::uint32_t&) const override;  // 142D8E3B8

			// members
			TESFile* file;  //10
		};
		static_assert(sizeof(DataFileHandleReaderWriter) == 0x18);

		/**
		 * The BaseHandleReaderWriter of a save file: it overrides only the form ID's read and write and adds no fields.
		 */
		class __declspec(novtable) SaveFileHandleReaderWriter :
			public BaseHandleReaderWriter  // 00
		{
		public:
			static constexpr auto RTTI{ RTTI::GameScript__SaveFileHandleReaderWriter };
			static constexpr auto VTABLE{ VTABLE::GameScript__SaveFileHandleReaderWriter };

			~SaveFileHandleReaderWriter() override;  // 00

			// override (BaseHandleReaderWriter)
			bool WriteFormID(BSStorage& a_storage, std::uint32_t a_formID) const override;        // 05
			bool ReadFormID(const BSStorage& a_storage, std::uint32_t& a_formID) const override;  // 06
		};
		static_assert(sizeof(SaveFileHandleReaderWriter) == 0x10);

	}

	namespace RadioManager
	{
		/**
		 * The Pip-Boy's radio starts or stops receiving a transmitter.
		 */
		struct PipboyTransmitterDetectionEvent
		{
		public:
			// members
			TESObjectREFR* transmitter;  // 00
			bool           detected;     // 08
		};
		static_assert(sizeof(PipboyTransmitterDetectionEvent) == 0x10);
	}

	class TESObjectREFR;

	namespace GameScript
	{
		/**
		 * Packs an actor as the one argument of a script event. It is the function object that is called with the arguments' array.
		 */
		struct SingleActorArgument
		{
		public:
			// members
			NiPointer<TESObjectREFR>   object;  // 00
			BSScript::IVirtualMachine& vm;      // 08
		};
		static_assert(sizeof(SingleActorArgument) == 0x10);

		/**
		 * Packs a reference as the one argument of a script event.
		 */
		struct SingleObjectRefrHandleArgument
		{
		public:
			// members
			NiPointer<TESObjectREFR>   object;  // 00
			BSScript::IVirtualMachine& vm;      // 08
		};
		static_assert(sizeof(SingleObjectRefrHandleArgument) == 0x10);
	}
}
