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

		// override (BSTEventSink<BGSActorCellEvent>)
		BSEventNotifyControl ProcessEvent(const BGSActorCellEvent& a_event, BSTEventSource<BGSActorCellEvent>* a_source) override;  // 01

		/**
		 * Ends the music track the changer had started, as a save is loaded.
		 */
		void Revert()
		{
			using func_t = decltype(&BGSPlayerMusicChanger::Revert);
			static REL::Relocation<func_t> func{ REL::RelocationID(482479, 2232684) };  // VR: checked
			return func(this);
		}

		// members
		std::uint8_t unk11[0xF];  // 11
	};
	static_assert(sizeof(BGSPlayerMusicChanger) == 0x20);

	/**
	 * What a change of the music asks for: the music manager takes it. Its fields are not mapped.
	 */
	class BSMusicEvent
	{
	public:
		/**
		 * Hands an event to the music manager.
		 */
		static void ProcessEvent(BSMusicEvent& a_event)
		{
			using func_t = decltype(&BSMusicEvent::ProcessEvent);
			static REL::Relocation<func_t> func{ REL::RelocationID(1077896, 2300610) };  // VR: checked
			return func(a_event);
		}

		// members
		void*         track;  // 00 - the music type's interface (BSIMusicType)
		std::uint32_t type;   // 08
		std::uint32_t pad0C;  // 0C
		const char*   name;   // 10
	};
}
