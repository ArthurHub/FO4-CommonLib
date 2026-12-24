#pragma once

#include "RE/Bethesda/BSTSingleton.h"

namespace RE
{
	/**
	 * A class of the engine's.
	 */
	class __declspec(novtable) BSCompanionIListener
	{
	public:
		static constexpr auto RTTI{ RTTI::BSCompanionIListener };
		static constexpr auto VTABLE{ VTABLE::BSCompanionIListener };

		// add
		virtual ~BSCompanionIListener();  // 00
		virtual void Accept();            // 01 - PDB: BSCompanionDirectListener::Accept(bool&)
	};
	static_assert(sizeof(BSCompanionIListener) == 0x8);

	/**
	 * A BSTSingletonSDM of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) BSCompanionAutodiscover :
		public BSTSingletonSDM<BSCompanionAutodiscover>  // 08
	{
	public:
		static constexpr auto RTTI{ RTTI::BSCompanionAutodiscover };
		static constexpr auto VTABLE{ VTABLE::BSCompanionAutodiscover };

		// add
		virtual ~BSCompanionAutodiscover();  // 00

		// members
		std::uint8_t unk09[0x77];  // 09
	};
	static_assert(sizeof(BSCompanionAutodiscover) == 0x80);
}
