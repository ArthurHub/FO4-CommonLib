#pragma once

#include "RE/Bethesda/BSTSmartPointer.h"

namespace RE
{
	namespace GameScript::Internal
	{
		/**
		 * A BSTEventSink of the engine's. Its fields are not mapped.
		 */
		class __declspec(novtable) AnimationCallbacks :
			public BSTEventSink<BSAnimationGraphEvent>,  // 00
			public BSIntrusiveRefCounted                 // 08
		{
		public:
			static constexpr auto RTTI{ RTTI::GameScript__Internal__AnimationCallbacks };
			static constexpr auto VTABLE{ VTABLE::GameScript__Internal__AnimationCallbacks };

			// members
			std::uint8_t unk0C[0x34];  // 0C
		};
		static_assert(sizeof(AnimationCallbacks) == 0x40);
	}
}
