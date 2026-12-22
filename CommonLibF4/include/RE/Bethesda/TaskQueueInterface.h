#pragma once

namespace RE
{
	enum class DEFAULT_OBJECT;

	class BSPackedTask;
	class BSPackedTaskQueue;
	class NiAVObject;
	class TESAmmo;
	class TESObjectREFR;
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
			static REL::Relocation<func_t> func{ REL::RelocationID(1076851, 2229191) };  // VR: checked
			return func(this, a_ref, a_node, a_unk3);
		}

		// Queues the water splash effects at a_position.
		void QueueWaterSplashEffects(float a_scale, const NiPoint3& a_position)
		{
			using func_t = decltype(&TaskQueueInterface::QueueWaterSplashEffects);
			static REL::Relocation<func_t> func{ REL::RelocationID(60360, 2229241) };  // VR: checked
			return func(this, a_scale, a_position);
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

		void QueueUpdateDestructibleObject(TESObjectREFR* a_ref, float a_damage, ActorValueInfo* a_actorValue, bool a_unk)
		{
			using func_t = decltype(&TaskQueueInterface::QueueUpdateDestructibleObject);
			static REL::Relocation<func_t> func{ REL::RelocationID(1353443, 2229197) };  // VR: checked
			return func(this, a_ref, a_damage, a_actorValue, a_unk);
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

		// members
		BSPackedTaskQueue* queue;           // 00
		BSPackedTaskQueue* secondaryQueue;  // 08
		BSPackedTaskQueue* activeQueue;     // 18
	};
	static_assert(sizeof(TaskQueueInterface) == 0x18);
}
