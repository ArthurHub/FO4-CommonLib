#pragma once

#include "RE/Bethesda/BSTEvent.h"
#include "RE/Bethesda/BSTSingleton.h"

namespace RE
{
	class BGSActionData;

	struct BSAnimationGraphEvent;

	// Where an actor's actions are carried out: TESActionData::DoIt hands its action here, and the animation graph
	// events it hears are turned into actions and carried out the same way.
	class __declspec(novtable) ActorMediator :
		public BSTEventSink<BSAnimationGraphEvent>,  // 00
		public BSTSingletonSDM<ActorMediator>        // 08
	{
	public:
		static constexpr auto RTTI{ RTTI::ActorMediator };
		static constexpr auto VTABLE{ VTABLE::ActorMediator };

		using EventCallback_t = void(const BSAnimationGraphEvent&, BSTEventSource<BSAnimationGraphEvent>*);

		~ActorMediator() override;  // 00

		// override
		BSEventNotifyControl ProcessEvent(const BSAnimationGraphEvent& a_event, BSTEventSource<BSAnimationGraphEvent>* a_source) override;  // 01

		[[nodiscard]] static ActorMediator* GetSingleton()
		{
			static REL::Relocation<ActorMediator**> singleton{ REL::RelocationID(1358858, 2698109) };  // VR: checked
			return *singleton;
		}

		/**
		 * Carries out an action: DoActionGetEvent, then DoActionRunEvent, or, when the action's status (at +58) has bit 0,
		 * only sets the status to 2. False when the action's reference has no animation graph or DoActionGetEvent fails.
		 */
		bool DoAction(BGSActionData& a_action)
		{
			using func_t = decltype(&ActorMediator::DoAction);
			static REL::Relocation<func_t> func{ REL::RelocationID(502376, 2231428) };  // VR: tested
			return func(this, a_action);
		}

		/**
		 * Whether the action can happen: the actor's state manager allows it (TestAction, TestInterpretedAction), the
		 * action interpreter resolves it, and the synchronized animation manager lets it through. True at once when the
		 * action's status (at +58) has bit 1.
		 */
		bool DoActionGetEvent(BGSActionData& a_action)
		{
			using func_t = decltype(&ActorMediator::DoActionGetEvent);
			static REL::Relocation<func_t> func{ REL::RelocationID(661649, 2231431) };  // VR: tested
			return func(this, a_action);
		}

		/**
		 * Plays the action: the animation sequencer and the synchronized animation manager evaluate it, then the actor's
		 * animation graph processes it, with the state manager's states set before and after.
		 */
		bool DoActionRunEvent(BGSActionData& a_action)
		{
			using func_t = decltype(&ActorMediator::DoActionRunEvent);
			static REL::Relocation<func_t> func{ REL::RelocationID(1445652, 2231432) };  // VR: checked
			return func(this, a_action);
		}

		// members
		EventCallback_t* unk10;  // 10 - ProcessEvent calls it with the event and its source after the action, when set
	};
	static_assert(sizeof(ActorMediator) == 0x18);
}
