#pragma once

#include "RE/Bethesda/AITimeStamp.h"
#include "RE/Bethesda/Actor.h"
#include "RE/Bethesda/BSLock.h"
#include "RE/Bethesda/BSPointerHandle.h"
#include "RE/Bethesda/BSTArray.h"
#include "RE/NetImmerse/NiRefObject.h"
#include "RE/NetImmerse/NiSmartPointer.h"

namespace RE
{
	class DetectionState;

	class DetectionListener;

	/**
	 * A NiRefObject of the engine's.
	 */
	class __declspec(novtable) ActorKnowledge :
		public NiRefObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ActorKnowledge };
		static constexpr auto VTABLE{ VTABLE::ActorKnowledge };

		/**
		 * Adds a listener to this pair of actors' detection, and asks for a detection update at the priority. The
		 * knowledge keeps the pointer without a reference: the listener has to outlive it or be removed.
		 */
		void AddDetectionListener(DetectionListener* a_listener, Actor::DETECTION_PRIORITY a_priority)
		{
			using func_t = decltype(&ActorKnowledge::AddDetectionListener);
			static REL::Relocation<func_t> func{ REL::RelocationID(168425, 2235114) };  // VR: checked
			return func(this, a_listener, a_priority);
		}

		// members
		ActorHandle                            owner;                   // 10
		ActorHandle                            target;                  // 14 - the actor the owner knows this of
		std::uint32_t                          fightReaction;           // 18
		float                                  shouldAttackTargetTime;  // 1C
		float                                  damagePerSecond;         // 20
		NiPointer<DetectionState>              detectionState;          // 28
		BSTArray<NiPointer<DetectionListener>> listeners;               // 30 - told when the detection changes
		std::uint32_t                          flags;                   // 48
		AITimeStamp                            detectionQueuedTime;     // 4C
		BSSpinLock                             lock;                    // 50
	};
	static_assert(sizeof(ActorKnowledge) == 0x58);
}
