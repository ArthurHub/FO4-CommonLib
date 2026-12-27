#pragma once

#include "RE/Bethesda/BSTEvent.h"
#include "RE/Bethesda/BSTSingleton.h"
#include "RE/Bethesda/Events.h"

namespace RE
{
	/**
	 * A class of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) AnimationClipDataSingleton :
		public BSTEventSink<AnimationDataSetupEvent>,       // 00
		public BSTEventSink<AnimationDataCleanupEvent>,     // 08
		public BSTSingletonSDM<AnimationClipDataSingleton>  // 10
	{
	public:
		static constexpr auto RTTI{ RTTI::AnimationClipDataSingleton };
		static constexpr auto VTABLE{ VTABLE::AnimationClipDataSingleton };

		// override (BSTEventSink<AnimationDataSetupEvent>)
		~AnimationClipDataSingleton() override;                                                                                                 // 00
		BSEventNotifyControl ProcessEvent(const AnimationDataSetupEvent& a_event, BSTEventSource<AnimationDataSetupEvent>* a_source) override;  // 01

		// members
		std::uint64_t unk18[0x13];  // 18
	};
	static_assert(sizeof(AnimationClipDataSingleton) == 0xB0);
}
