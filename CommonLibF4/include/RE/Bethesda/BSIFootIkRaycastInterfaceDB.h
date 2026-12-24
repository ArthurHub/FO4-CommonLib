#pragma once

namespace RE
{
	/**
	 * A class of the engine's.
	 */
	class __declspec(novtable) BSIFootIkRaycastInterfaceDB
	{
	public:
		static constexpr auto RTTI{ RTTI::BSIFootIkRaycastInterfaceDB };
		static constexpr auto VTABLE{ VTABLE::BSIFootIkRaycastInterfaceDB };

		// add
		virtual ~BSIFootIkRaycastInterfaceDB();  // 00
		virtual void RequestImpl();              // 01 - PDB: BGSFootIkRaycastInterfaceDB::RequestImpl(hkbCharacter*)
		virtual void Unk_02();                   // 02
	};
	static_assert(sizeof(BSIFootIkRaycastInterfaceDB) == 0x8);
}
