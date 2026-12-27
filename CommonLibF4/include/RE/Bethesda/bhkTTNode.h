#pragma once

#include "RE/Bethesda/BSPointerHandle.h"

namespace RE
{
	class ZoneEntry;

	/**
	 * The engine's node of a bhk trigger tree (the zone and target entries of traps derive from it). Its constructor
	 * is always inlined into its children's: ZoneEntry's (OG 815573) writes 08, 10, 18 and 1C before its own 20.
	 */
	template <class T>
	class __declspec(novtable) bhkTTNode
	{
	public:
		// add
		virtual ~bhkTTNode();  // 00

		// members
		std::uint32_t unk08;  // 08
		std::uint64_t unk10;  // 10
		std::uint32_t unk18;  // 18
		std::uint32_t unk1C;  // 1C - ZoneEntry's constructor stores its handle argument here
	};
	static_assert(sizeof(bhkTTNode<ObjectRefHandle>) == 0x20);

	/**
	 * A bhkTTNode of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) TargetEntry :
		public bhkTTNode<ObjectRefHandle>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::TargetEntry };
		static constexpr auto VTABLE{ VTABLE::TargetEntry };

		// add
		virtual void Run();                                                      // 01 - PDB: TrapTargetEntry::Run(bhkWorld&,ZoneEntry*,bool&)
		virtual void DataSetupFinished(ZoneEntry* a_zone, bool a_isNewlyAdded);  // 02

		// members
		std::uint8_t unk20[0x30];  // 20
	};
	static_assert(sizeof(TargetEntry) == 0x50);

	/**
	 * A bhkTTNode of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) ZoneEntry :
		public bhkTTNode<ObjectRefHandle>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ZoneEntry };
		static constexpr auto VTABLE{ VTABLE::ZoneEntry };

		// add
		virtual void AddTarget();                              // 01 - PDB: ZoneEntry::AddTarget(BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>,hknpBodyId,uint,bool&)
		virtual void Run(bhkWorld& a_bhkWorld, bool& a_flag);  // 02

		// members
		std::uint8_t unk20[0x8];  // 20
	};
	static_assert(sizeof(ZoneEntry) == 0x28);

	/**
	 * A ZoneEntry of the engine's. It adds no fields to ZoneEntry.
	 */
	class __declspec(novtable) TrapEntry :
		public ZoneEntry  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::TrapEntry };
		static constexpr auto VTABLE{ VTABLE::TrapEntry };
	};
	static_assert(sizeof(TrapEntry) == 0x28);

	/**
	 * A TargetEntry of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) TrapTargetEntry :
		public TargetEntry  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::TrapTargetEntry };
		static constexpr auto VTABLE{ VTABLE::TrapTargetEntry };

		// members
		std::uint8_t unk50[0x10];  // 50
	};
	static_assert(sizeof(TrapTargetEntry) == 0x60);
}
