#pragma once

#include "RE/Bethesda/BSTEvent.h"
#include "RE/Bethesda/Events.h"
#include "RE/Bethesda/IMenu.h"

namespace RE
{
	/**
	 * A GameMenuBase of the engine's. Its fields are not mapped. 1.10.163 and 1.10.984 have it, 1.11 and VR do not.
	 */
	class __declspec(novtable) CreationClubMenu :
		public GameMenuBase,                     // 00
		public BSTEventSink<MenuOpenCloseEvent>  // E0
	{
	public:
		static constexpr auto RTTI{ RTTI::CreationClubMenu };
		static constexpr auto VTABLE{ VTABLE::CreationClubMenu };

		// override (GameMenuBase)
		~CreationClubMenu() override;            // 00
		void Call(const Params&) override;       // 01
		void MapCodeObjectFunctions() override;  // 02
		void PreDisplay() override;              // 05

		// members
		std::uint8_t unkE8[0x28];  // E8
	};
	static_assert(sizeof(CreationClubMenu) == 0x110);
}
