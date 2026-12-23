#pragma once

#include "RE/Bethesda/BSTEvent.h"

namespace RE
{
	/**
	 * A BSTEventSink of the engine's. It adds no fields to BSTEventSink<PositionPlayerEvent>.
	 */
	class __declspec(novtable) CharacterCollisionMessagePlayerAdapter :
		public BSTEventSink<PositionPlayerEvent>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::CharacterCollisionMessagePlayerAdapter };
		static constexpr auto VTABLE{ VTABLE::CharacterCollisionMessagePlayerAdapter };
	};
	static_assert(sizeof(CharacterCollisionMessagePlayerAdapter) == 0x8);
}
