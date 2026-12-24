#pragma once

namespace RE
{
	/**
	 * A class of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) BGSZoneTargetListener
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSZoneTargetListener };
		static constexpr auto VTABLE{ VTABLE::BGSZoneTargetListener };

		// add
		virtual ~BGSZoneTargetListener();  // 00
		virtual void CreateZoneEntry();    // 01 - PDB: TESTrapListener::CreateZoneEntry(BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>,hknpBodyId)
		virtual void Unk_02();             // 02

		// members
		std::uint8_t unk08[0x8];  // 08
	};
	static_assert(sizeof(BGSZoneTargetListener) == 0x10);
}
