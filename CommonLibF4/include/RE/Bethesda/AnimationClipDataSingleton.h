#pragma once

#include "RE/Bethesda/BSFixedString.h"
#include "RE/Bethesda/BSLock.h"
#include "RE/Bethesda/BSTEvent.h"
#include "RE/Bethesda/BSTSingleton.h"
#include "RE/Bethesda/Events.h"

namespace RE
{
	struct SubgraphIdentifier;
	class IAnimationEventDataForEachFunctor;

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

		/**
		 * What the game keeps of one animation clip. Its fields are not mapped.
		 */
		struct AnimationClipData;

		/**
		 * Fills in the data of an animation clip in a subgraph. False when it isn't known.
		 */
		[[nodiscard]] bool GetClipInformation(const SubgraphIdentifier& a_subgraph, const BSFixedString& a_clip, const BSFixedString& a_variation, AnimationClipData& a_data)
		{
			using func_t = bool (*)(AnimationClipDataSingleton*, const SubgraphIdentifier&, const BSFixedString&, const BSFixedString&, AnimationClipData&);
			static REL::Relocation<func_t> func{ REL::RelocationID(1039027, 2256735) };  // VR: checked
			return func(this, a_subgraph, a_clip, a_variation, a_data);
		}

		/**
		 * The same without a variation.
		 */
		[[nodiscard]] bool GetClipInformation(const SubgraphIdentifier& a_subgraph, const BSFixedString& a_clip, AnimationClipData& a_data)
		{
			using func_t = bool (*)(AnimationClipDataSingleton*, const SubgraphIdentifier&, const BSFixedString&, AnimationClipData&);
			static REL::Relocation<func_t> func{ REL::RelocationID(254964, 2256734) };  // VR: checked
			return func(this, a_subgraph, a_clip, a_data);
		}

		// members
		std::uint64_t   unk18[0x12];  // 18
		BSReadWriteLock unkA8;        // A8
	};
	static_assert(sizeof(AnimationClipDataSingleton) == 0xB0);

	/**
	 * The table of the animation events of each behavior project that matter to the AI (hits, shots), with their
	 * times. Its fields are not mapped.
	 */
	class AnimationEventLookupSingleton
	{
	public:
		/**
		 * Calls a functor for each important event of an animation file.
		 */
		static void ForEachImportantEventData(const BSFixedString& a_animation, IAnimationEventDataForEachFunctor& a_functor)
		{
			using func_t = decltype(&AnimationEventLookupSingleton::ForEachImportantEventData);
			static REL::Relocation<func_t> func{ REL::RelocationID(744630, 2188799) };  // VR: checked
			return func(a_animation, a_functor);
		}
	};
}
