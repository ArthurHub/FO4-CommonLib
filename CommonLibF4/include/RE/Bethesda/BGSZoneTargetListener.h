#pragma once

#include "RE/Bethesda/bhkTrapListener.h"

namespace RE
{
	class TargetEntry;

	/**
	 * A class of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) BGSZoneTargetListener
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSZoneTargetListener };
		static constexpr auto VTABLE{ VTABLE::BGSZoneTargetListener };

		// add
		virtual ~BGSZoneTargetListener();          // 00
		virtual void         CreateZoneEntry();    // 01 - PDB: TESTrapListener::CreateZoneEntry(BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>,hknpBodyId)
		virtual TargetEntry* CreateTargetEntry();  // 02 - PDB: BGSZoneTargetListener::CreateTargetEntry(BSPointerHandle<TESObjectREFR>,hknpBodyId)

		// members
		std::uint8_t unk08[0x8];  // 08
	};
	static_assert(sizeof(BGSZoneTargetListener) == 0x10);

	/**
	 * A trap's listener: the actors in its zone and its bodies' contacts.
	 */
	class __declspec(novtable) TESTrapListener :
		public BGSZoneTargetListener,  // 00
		public bhkTrapListener         // 10
	{
	public:
		static constexpr auto RTTI{ RTTI::TESTrapListener };
		static constexpr auto VTABLE{ VTABLE::TESTrapListener };

		// override (BGSZoneTargetListener)
		~TESTrapListener() override;      // 00
		void CreateZoneEntry() override;  // 01

		// members
		bool forceUpdateAll;  // 20
	};
	static_assert(sizeof(TESTrapListener) == 0x28);
}
