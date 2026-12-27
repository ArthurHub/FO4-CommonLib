#pragma once

#include "RE/Bethesda/Actor.h"
#include "RE/NetImmerse/NiRefObject.h"

namespace RE
{
	class DetectionListener;

	/**
	 * A NiRefObject of the engine's. Its fields are not mapped.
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
		std::uint8_t unk10[0x48];  // 10
	};
	static_assert(sizeof(ActorKnowledge) == 0x58);
}
