#pragma once

#include "RE/Bethesda/BSLock.h"
#include "RE/Bethesda/BSScript/IVirtualMachine.h"
#include "RE/Bethesda/BSTEvent.h"
#include "RE/Bethesda/BSTSingleton.h"

namespace RE
{
	struct BGSEventProcessedEvent;

	namespace GameScript
	{
		/**
		 * A BSTEventSink of the engine's. Its fields are not mapped.
		 */
		class __declspec(novtable) QuestCallbackMgr :
			public BSTEventSink<TESQuestStageItemDoneEvent>,      // 00
			public BSTEventSink<TESQuestStartStopEvent>,          // 08
			public BSTEventSink<BGSEventProcessedEvent>,          // 10
			public BSTSingletonSDM<GameScript::QuestCallbackMgr>  // 18
		{
		public:
			static constexpr auto RTTI{ RTTI::GameScript__QuestCallbackMgr };
			static constexpr auto VTABLE{ VTABLE::GameScript__QuestCallbackMgr };

			/**
			 * Notes a script's stack to be woken when a quest's stage is set, whether or not that stage is done already. False when the
			 * form isn't a quest.
			 */
			[[nodiscard]] bool WaitForQuestStage(std::uint32_t a_questID, std::uint32_t a_stage, std::uint32_t a_stackID, BSScript::IVirtualMachine* a_vm)
			{
				using func_t = decltype(&QuestCallbackMgr::WaitForQuestStage);
				static REL::Relocation<func_t> func{ REL::RelocationID(1302675, 2250898) };  // VR: tested
				return func(this, a_questID, a_stage, a_stackID, a_vm);
			}

			/**
			 * Keeps a script's stack until a quest has started. a_setStage sets a_stage then.
			 */
			void WaitForQuestStartImpl(std::uint32_t a_questID, bool a_setStage, std::uint32_t a_stage, std::uint32_t a_stackID, BSScript::IVirtualMachine* a_vm)
			{
				using func_t = decltype(&QuestCallbackMgr::WaitForQuestStartImpl);
				static REL::Relocation<func_t> func{ REL::RelocationID(1186741, 2250906) };  // VR: checked
				return func(this, a_questID, a_setStage, a_stage, a_stackID, a_vm);
			}

			// members
			std::uint8_t unk19[0x3F];  // 19
			BSSpinLock   unk58;        // 58 - WaitForQuestStage takes it
			std::uint8_t unk60[0x68];  // 60
		};
		static_assert(sizeof(QuestCallbackMgr) == 0xC8);
	}
}
