#pragma once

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

			// members
			std::uint8_t unk19[0xAF];  // 19
		};
		static_assert(sizeof(QuestCallbackMgr) == 0xC8);
	}
}
