#pragma once

#include "RE/Bethesda/BSTEvent.h"
#include "RE/Bethesda/BSTSingleton.h"

namespace RE
{
	/**
	 * A BSTEventSink of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) BGSPlayerMusicChanger :
		public BSTEventSink<BGSActorCellEvent>,             // 00
		public BSTEventSink<BGSActorDeathEvent>,            // 08
		public BSTSingletonImplicit<BGSPlayerMusicChanger>  // 10
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSPlayerMusicChanger };
		static constexpr auto VTABLE{ VTABLE::BGSPlayerMusicChanger };

		// members
		std::uint8_t unk11[0xF];  // 11
	};
	static_assert(sizeof(BGSPlayerMusicChanger) == 0x20);
}
