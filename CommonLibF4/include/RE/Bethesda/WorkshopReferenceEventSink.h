#pragma once

#include "RE/Bethesda/BSTEvent.h"
#include "RE/Bethesda/Events.h"

namespace RE
{
	namespace Workshop
	{
		/**
		 * A BSTEventSink of the engine's. It adds no fields to BSTEventSink<TESOpenCloseEvent>.
		 */
		class __declspec(novtable) WorkshopReferenceEventSink :
			public BSTEventSink<TESOpenCloseEvent>,                // 00
			public BSTEventSink<TESDestructionStageChangedEvent>,  // 08
			public BSTEventSink<TESHarvestEvent::ItemHarvested>,   // 10
			public BSTEventSink<LocationLinked::Event>,            // 18
			public BSTEventSink<Bleedout::Event>                   // 20
		{
		public:
			static constexpr auto RTTI{ RTTI::Workshop__WorkshopReferenceEventSink };
			static constexpr auto VTABLE{ VTABLE::Workshop__WorkshopReferenceEventSink };
		};
		static_assert(sizeof(WorkshopReferenceEventSink) == 0x28);
	}
}
