#pragma once

#include "RE/Bethesda/BSPointerHandle.h"

namespace RE
{
	class CombatQueuedEvent;

	class Actor;
	class HitData;
	class TESWeather;

	class BGSHeadPart;
	class BGSInventoryItem;
	class NiNode;
	class TESTopicInfo;
	struct DISMEMBER_DATA;

	enum class COL_LAYER : std::uint32_t;
	enum class DEFAULT_OBJECT;

	class BGSMaterialSwap;
	class BGSTextureSet;
	class BSGeometry;
	class BSPackedTask;
	class BSPackedTaskQueue;
	class NiAVObject;
	class TESAmmo;
	class TESObjectREFR;
	class TESBoundObject;
	class TESObjectWEAP;

	class TaskQueueInterface
	{
	public:
		static TaskQueueInterface* GetSingleton()
		{
			static REL::Relocation<TaskQueueInterface**> singleton{ REL::RelocationID(7491, 2698331) };  // VR: tested
			return *singleton;
		}

		// Queues the repair of a workshop item, as Papyrus ObjectReference.Repair does: nothing for a reference that is
		// not a workshop item (Workshop::IsWorkshopItem). VR has no Address Library ID for it.
		void QueueWorkshopItemRepair(TESObjectREFR* a_ref)
		{
			using func_t = decltype(&TaskQueueInterface::QueueWorkshopItemRepair);
			static REL::Relocation<func_t> func{ REL::VariantID(1327804, 2229303, 0xDAFBF0) };  // VR: tested
			return func(this, a_ref);
		}

		// Queues the combatant starting combat with the target, applied on the engine's schedule a frame or more
		// later rather than at once; a_commandAlly as Papyrus Actor.StartCombat's abCommandAlly.
		void QueueActorStartCombat(Actor& a_combatant, Actor& a_target, bool a_commandAlly)
		{
			using func_t = decltype(&TaskQueueInterface::QueueActorStartCombat);
			static REL::Relocation<func_t> func{ REL::RelocationID(179777, 2229207) };  // VR: tested
			return func(this, a_combatant, a_target, a_commandAlly);
		}

		// Queues the attaching of an equipped weapon's 3D.
		void QueueAttachWeapon(Actor* a_actor, const BGSObjectInstanceT<TESObjectWEAP>& a_weapon, BGSEquipIndex a_equipIndex)
		{
			using func_t = decltype(&TaskQueueInterface::QueueAttachWeapon);
			static REL::Relocation<func_t> func{ REL::RelocationID(916430, 2229228) };  // VR: tested
			return func(this, a_actor, a_weapon, a_equipIndex);
		}

		// Queues taking a_node off the biped 3D of a_ref; does nothing with no node.
		void QueueBiped3DDetach(const ObjectRefHandle& a_ref, NiAVObject* a_node, bool a_unk3)
		{
			using func_t = decltype(&TaskQueueInterface::QueueBiped3DDetach);
			static REL::Relocation<func_t> func{ REL::RelocationID(1076851, 2229191) };  // VR: tested
			return func(this, a_ref, a_node, a_unk3);
		}

		// Queues the water splash effects at a_position.
		void QueueWaterSplashEffects(float a_scale, const NiPoint3& a_position)
		{
			using func_t = decltype(&TaskQueueInterface::QueueWaterSplashEffects);
			static REL::Relocation<func_t> func{ REL::RelocationID(60360, 2229241) };  // VR: verified
			return func(this, a_scale, a_position);
		}

		/**
		 * Applies a_textureSet to a_geometry, queued for the game thread's next task run. Takes a reference on a_geometry
		 * until then.
		 */
		void QueueSwapTextures(BSGeometry* a_geometry, BGSTextureSet* a_textureSet)
		{
			using func_t = decltype(&TaskQueueInterface::QueueSwapTextures);
			static REL::Relocation<func_t> func{ REL::RelocationID(591271, 2229281) };  // VR: tested
			return func(this, a_geometry, a_textureSet);
		}

		// The ID of the function that runs the queued tasks each frame: F4SE and devbench hook it (it is no call for mods).
		static constexpr REL::RelocationID ProcessQueuesID{ 882638, 2229181 };  // VR: tested

		/**
		 * Queues a water ripple of a_size at a_position.
		 */
		void QueueAddRipple(float a_size, const NiPoint3& a_position)
		{
			using func_t = decltype(&TaskQueueInterface::QueueAddRipple);
			static REL::Relocation<func_t> func{ REL::RelocationID(312656, 2229242) };  // VR: tested
			return func(this, a_size, a_position);
		}

		/**
		 * Queues moving a_node's collision to a_layer, with a_group as its collision group.
		 */
		void QueueHavokCollisionLayerGroupChange(NiAVObject* a_node, COL_LAYER a_layer, std::uint32_t a_group)
		{
			using func_t = decltype(&TaskQueueInterface::QueueHavokCollisionLayerGroupChange);
			static REL::Relocation<func_t> func{ REL::RelocationID(1040211, 2229217) };  // VR: tested
			return func(this, a_node, a_layer, a_group);
		}

		/**
		 * Queues telling the inventory UI that a_ref's stack of a_object changed.
		 */
		void QueueInventoryItemStackUpdated(const ObjectRefHandle& a_ref, TESBoundObject* a_object)
		{
			using func_t = decltype(&TaskQueueInterface::QueueInventoryItemStackUpdated);
			static REL::Relocation<func_t> func{ REL::RelocationID(178578, 2229319) };  // VR: tested
			return func(this, a_ref, a_object);
		}

		void QueueClosePipboy()
		{
			using func_t = decltype(&TaskQueueInterface::QueueClosePipboy);
			static REL::Relocation<func_t> func{ REL::VariantID(69886, 2229289, 0xDAEFD0) };
			return func(this);
		}

		void QueueRebuildBendableSpline(TESObjectREFR& a_ref, bool a_createPhysics, NiAVObject* a_childNode)
		{
			using func_t = decltype(&TaskQueueInterface::QueueRebuildBendableSpline);
			static REL::Relocation<func_t> func{ REL::RelocationID(198419, 2229302) };
			return func(this, a_ref, a_createPhysics, a_childNode);
		}

		void QueueShow1stPerson(bool a_show1stPerson)
		{
			using func_t = decltype(&TaskQueueInterface::QueueShow1stPerson);
			static REL::Relocation<func_t> func{ REL::VariantID(994377, 2229268, 0xDADDB0) };  // VR: checked
			return func(this, a_show1stPerson);
		}

		void QueueShowPipboy(DEFAULT_OBJECT a_animType)
		{
			using func_t = decltype(&TaskQueueInterface::QueueShowPipboy);
			static REL::Relocation<func_t> func{ REL::VariantID(1133684, 2229288, 0xDAEF10) };  // VR: checked
			return func(this, a_animType);
		}

		void QueueUpdateDestructibleObject(TESObjectREFR* a_ref, float a_damage, ActorValueInfo* a_actorValue, bool a_selfDamage)
		{
			using func_t = decltype(&TaskQueueInterface::QueueUpdateDestructibleObject);
			static REL::Relocation<func_t> func{ REL::RelocationID(1353443, 2229197) };  // VR: tested
			return func(this, a_ref, a_damage, a_actorValue, a_selfDamage);
		}

		void QueueUpdate3D(TESObjectREFR* a_ref, std::uint32_t a_flags)
		{
			using func_t = decltype(&TaskQueueInterface::QueueUpdate3D);
			static REL::Relocation<func_t> func{ REL::RelocationID(581890, 2229234) };
			return func(this, a_ref, a_flags);
		}

		void QueueWeaponFire(TESObjectWEAP* a_weapon, TESObjectREFR* a_refObject, BGSEquipIndex a_equipIndex, TESAmmo* a_ammo)
		{
			using func_t = decltype(&TaskQueueInterface::QueueWeaponFire);
			static REL::Relocation<func_t> func{ REL::RelocationID(15449, 2229186) };
			return func(this, a_weapon, a_refObject, a_equipIndex, a_ammo);
		}

		// Runs one packed task: what the task queue does with each it takes; static, the task says what it acts on.
		static void TaskUnpackFunc(BSPackedTask& a_task)
		{
			using func_t = decltype(&TaskQueueInterface::TaskUnpackFunc);
			static REL::Relocation<func_t> func{ REL::RelocationID(1546751, 2229323) };  // VR: checked
			return func(a_task);
		}

		/**
		 * Queues applying a material swap to the geometry under a_root.
		 */
		void QueueApplyMaterialSwap(NiAVObject* a_root, BGSMaterialSwap* a_swap, float a_colorRemap, bool a_unk4, bool a_unk5)
		{
			using func_t = decltype(&TaskQueueInterface::QueueApplyMaterialSwap);
			static REL::Relocation<func_t> func{ REL::RelocationID(1311077, 2229312) };  // VR: tested
			return func(this, a_root, a_swap, a_colorRemap, a_unk4, a_unk5);
		}

		/**
		 * Queues Actor::StartGreetingPlayer: a_actor opens a dialogue with the player, with a_topicInfo's line or null.
		 */
		void QueueActorGreetPlayer(Actor& a_actor, TESTopicInfo* a_topicInfo)
		{
			using func_t = decltype(&TaskQueueInterface::QueueActorGreetPlayer);
			static REL::Relocation<func_t> func{ REL::RelocationID(1509889, 2229206) };  // VR: tested
			return func(this, a_actor, a_topicInfo);
		}

		/**
		 * Queues PowerArmor::SyncFurnitureVisualsToInventory with the same arguments; a_tempItemToAdd must live until it runs.
		 */
		void QueueSyncPowerArmorFurnitureVisuals(TESObjectREFR* a_furniture, bool a_force3DUpdate, BGSInventoryItem* a_tempItemToAdd, bool a_hideCore, bool a_unk5)
		{
			using func_t = decltype(&TaskQueueInterface::QueueSyncPowerArmorFurnitureVisuals);
			static REL::Relocation<func_t> func{ REL::RelocationID(1437924, 2229293) };  // VR: checked
			return func(this, a_furniture, a_force3DUpdate, a_tempItemToAdd, a_hideCore, a_unk5);
		}

		/**
		 * Queues swapping one head part for another on a_actor's loaded face.
		 */
		void QueueReplaceHeadPart(const ActorHandle& a_actor, BGSHeadPart* a_old, BGSHeadPart* a_new)
		{
			using func_t = decltype(&TaskQueueInterface::QueueReplaceHeadPart);
			static REL::Relocation<func_t> func{ REL::RelocationID(384624, 2229301) };  // VR: tested
			return func(this, a_actor, a_old, a_new);
		}

		/**
		 * Queues a_parent->AttachChild(a_child, a_firstAvail). Takes a reference on both until then; neither may be null.
		 */
		void QueueNodeAttach(NiAVObject* a_child, NiNode* a_parent, bool a_firstAvail, bool a_unk4)
		{
			using func_t = decltype(&TaskQueueInterface::QueueNodeAttach);
			static REL::Relocation<func_t> func{ REL::RelocationID(492756, 2229188) };  // VR: tested
			return func(this, a_child, a_parent, a_firstAvail, a_unk4);
		}

		/**
		 * Queues Actor::KillImpl, by the actor's own killer handle (myKiller), and marks a_actor so that a second call does nothing.
		 * a_dismember may be null.
		 */
		void QueueActorKill(Actor* a_actor, float a_damage, DISMEMBER_DATA* a_dismember, bool a_sendEvent, bool a_ragdollInstant)
		{
			using func_t = decltype(&TaskQueueInterface::QueueActorKill);
			static REL::Relocation<func_t> func{ REL::RelocationID(275889, 2229199) };  // VR: tested
			return func(this, a_actor, a_damage, a_dismember, a_sendEvent, a_ragdollInstant);
		}

		/**
		 * Queues Workshop::HandleReferenceEvent; nothing unless the two are a workshop and a workshop item.
		 */
		void QueueProcessWorkshopSwitchEvent(TESObjectREFR& a_workshop, TESObjectREFR& a_item, bool a_open)
		{
			using func_t = decltype(&TaskQueueInterface::QueueProcessWorkshopSwitchEvent);
			static REL::Relocation<func_t> func{ REL::RelocationID(1141414, 2229304) };  // VR: tested
			return func(this, a_workshop, a_item, a_open);
		}

		/**
		 * Has a_target take a_hit, queued with a copy of it for the game thread's next task run. At once when a task that is
		 * being run calls it, or while the game takes no tasks (it loads or ends).
		 */
		void QueueActorHitMe(Actor* a_target, HitData& a_hit)
		{
			using func_t = decltype(&TaskQueueInterface::QueueActorHitMe);
			static REL::Relocation<func_t> func{ REL::RelocationID(1142570, 2229193) };  // VR: checked
			return func(this, a_target, a_hit);
		}

		/**
		 * Sets a_actor's fly state (ActorState::flyState), queued for the game thread's next task run. Any but 0 and 5 is in the
		 * air: only for an actor that can fly, as a walker whose movement is motion-driven then has no movement set, which ends the
		 * game.
		 */
		void QueueActorSetFlyState(Actor* a_actor, std::uint32_t a_flyState)
		{
			using func_t = decltype(&TaskQueueInterface::QueueActorSetFlyState);
			static REL::Relocation<func_t> func{ REL::RelocationID(1502499, 2229261) };  // VR: tested
			return func(this, a_actor, a_flyState);
		}

		/**
		 * Stops a_actor's combat, queued for the game thread's next task run.
		 */
		void QueueActorStopCombat(Actor& a_actor)
		{
			using func_t = decltype(&TaskQueueInterface::QueueActorStopCombat);
			static REL::Relocation<func_t> func{ REL::RelocationID(870380, 2229208) };  // VR: tested
			return func(this, a_actor);
		}

		/**
		 * Updates a_actor's 3D (RESET_3D_FLAGS), queued for the game thread's next task run.
		 */
		void QueueActorUpdateModel(Actor& a_actor, std::uint16_t a_flags)
		{
			using func_t = decltype(&TaskQueueInterface::QueueActorUpdateModel);
			static REL::Relocation<func_t> func{ REL::RelocationID(552812, 2229205) };  // VR: tested
			return func(this, a_actor, a_flags);
		}

		/**
		 * Disables a_ref, queued for the game thread's next task run.
		 */
		void QueueDisableReference(TESObjectREFR* a_ref)
		{
			using func_t = decltype(&TaskQueueInterface::QueueDisableReference);
			static REL::Relocation<func_t> func{ REL::RelocationID(1485704, 2229272) };  // VR: tested
			return func(this, a_ref);
		}

		/**
		 * Sky::ForceWeather for any thread, queued for the game thread's next task run.
		 */
		void QueueForceWeather(TESWeather* a_weather, bool a_override)
		{
			using func_t = decltype(&TaskQueueInterface::QueueForceWeather);
			static REL::Relocation<func_t> func{ REL::RelocationID(1571178, 2229255) };  // VR: tested
			return func(this, a_weather, a_override);
		}

		/**
		 * Turns the Pip-Boy light on or off, queued for the game thread's next task run.
		 */
		void QueueTogglePipboyLight()
		{
			using func_t = decltype(&TaskQueueInterface::QueueTogglePipboyLight);
			static REL::Relocation<func_t> func{ REL::VariantID(588241, 2229290, 0xDAF090) };  // VR: verified
			return func(this);
		}

		/**
		 * Runs every queued task now, whatever the frame's time. For the main thread.
		 */
		void ForceFlushQueues()
		{
			using func_t = decltype(&TaskQueueInterface::ForceFlushQueues);
			static REL::Relocation<func_t> func{ REL::RelocationID(509713, 2229183) };  // VR: tested
			return func(this);
		}

		/**
		 * Queues Actor::ReactToAttack of a_actor. The task keeps the two last pointers as they are: a_weapon, null for none, must
		 * live until it has run.
		 */
		void QueueActorReactToAttack(Actor* a_actor, Actor* a_attacker, const BGSObjectInstance* a_weapon, EffectItem* a_effect)
		{
			using func_t = decltype(&TaskQueueInterface::QueueActorReactToAttack);
			static REL::Relocation<func_t> func{ REL::VariantID(302072, 2229308, 0xDB00C0) };  // VR: checked
			return func(this, a_actor, a_attacker, a_weapon, a_effect);
		}

		/**
		 * Queues that the player's 3D is hidden or shown: the first person's or the third person's.
		 */
		void QueueCullPlayer3D(bool a_firstPerson, bool a_culled)
		{
			using func_t = decltype(&TaskQueueInterface::QueueCullPlayer3D);
			static REL::Relocation<func_t> func{ REL::VariantID(1548154, 2229282, 0xDAE9F0) };  // VR: checked
			return func(this, a_firstPerson, a_culled);
		}

		/**
		 * Gives an actor's combat an event, on the main thread's next turn.
		 */
		void QueueCombatEvent(const ActorHandle& a_actor, CombatQueuedEvent* a_event)
		{
			using func_t = decltype(&TaskQueueInterface::QueueCombatEvent);
			static REL::Relocation<func_t> func{ REL::RelocationID(245384, 2229209) };  // VR: checked
			return func(this, a_actor, a_event);
		}

		/**
		 * Runs one of the console's script commands, by its opcode (0x1000 and up), with the command's own arguments:
		 * now on the main thread, on its next turn from another.
		 */
		template <class... Args>
		void QueueScriptFunctionCall(std::uint32_t a_function, TESObjectREFR* a_ref, Args... a_args)
		{
			using func_t = void (*)(TaskQueueInterface*, std::uint32_t, TESObjectREFR*, ...);
			static REL::Relocation<func_t> func{ REL::RelocationID(1093677, 2229185) };  // VR: checked
			return func(this, a_function, a_ref, a_args...);
		}

		// members
		BSPackedTaskQueue* queue;           // 00
		BSPackedTaskQueue* secondaryQueue;  // 08
		BSPackedTaskQueue* activeQueue;     // 18
	};
	static_assert(sizeof(TaskQueueInterface) == 0x18);
}
