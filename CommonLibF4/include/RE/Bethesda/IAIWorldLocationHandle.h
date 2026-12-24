#pragma once

namespace RE
{
	/**
	 * A class of the engine's.
	 */
	class __declspec(novtable) IAIWorldLocationHandle
	{
	public:
		static constexpr auto RTTI{ RTTI::IAIWorldLocationHandle };
		static constexpr auto VTABLE{ VTABLE::IAIWorldLocationHandle };

		// add
		virtual ~IAIWorldLocationHandle();  // 00
		virtual void AllocateLocation();    // 01 - PDB: BGSPackageDataObjectList::AllocateLocation(AIWorldLocationContext&)
		virtual void Unk_02();              // 02
		virtual void IsRefAtLocation();     // 03 - PDB: BGSPackageDataLocation::IsRefAtLocation(AIWorldLocationContext&,TESObjectREFR*)
	};
	static_assert(sizeof(IAIWorldLocationHandle) == 0x8);

	/**
	 * A IAIWorldLocationHandle of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) PackageLocation :
		public IAIWorldLocationHandle  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::PackageLocation };
		static constexpr auto VTABLE{ VTABLE::PackageLocation };

		// members
		std::uint8_t unk08[0x18];  // 08
	};
	static_assert(sizeof(PackageLocation) == 0x20);
}
