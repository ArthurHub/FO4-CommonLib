#pragma once

#include "RE/Bethesda/BSTEvent.h"
#include "RE/Bethesda/TESObjectREFRs.h"
#include "RE/NetImmerse/NiSmartPointer.h"

namespace RE
{
	class TESObjectCELL;

	struct TESCellAttachDetachEvent
	{
	public:
		[[nodiscard]] static BSTEventSource<TESCellAttachDetachEvent>* GetEventSource()
		{
			using func_t = decltype(&TESCellAttachDetachEvent::GetEventSource);
			static REL::Relocation<func_t> func{ REL::VariantID(311270, 2201823, 0x42A610) };  // VR: tested
			return func();
		}

		// members
		NiPointer<TESObjectREFR> reference;  // 00
		bool                     attached;   // 08	- 01 - attached, 00 - detached
	};

	inline void RegisterForCellAttachDetach(BSTEventSink<TESCellAttachDetachEvent>* a_sink)
	{
		using func_t = decltype(&RegisterForCellAttachDetach);
		static REL::Relocation<func_t> func{ REL::RelocationID(409767, 2201568) };
		return func(a_sink);
	}
	static_assert(sizeof(TESCellAttachDetachEvent) == 0x10);
}
