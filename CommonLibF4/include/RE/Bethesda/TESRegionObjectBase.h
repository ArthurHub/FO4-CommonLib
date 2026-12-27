#pragma once

#include "RE/Bethesda/BSTList.h"

namespace RE
{
	class TESForm;
	class TESGrass;

	class TESRegionObjectList;

	/**
	 * A class of the engine's.
	 */
	class __declspec(novtable) TESRegionObjectBase
	{
	public:
		static constexpr auto RTTI{ RTTI::TESRegionObjectBase };
		static constexpr auto VTABLE{ VTABLE::TESRegionObjectBase };

		// add
		virtual ~TESRegionObjectBase();  // 00
		virtual void Unk_01();           // 01
		virtual void Unk_02();           // 02
	};
	static_assert(sizeof(TESRegionObjectBase) == 0x8);

	/**
	 * A TESRegionObjectBase of the engine's.
	 */
	class __declspec(novtable) TESRegionGrassObject :
		public TESRegionObjectBase  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::TESRegionGrassObject };
		static constexpr auto VTABLE{ VTABLE::TESRegionGrassObject };

		// add
		virtual void Unk_03();             // 03
		virtual void Unk_04();             // 04
		virtual void Copy();               // 05 - PDB: TESRegionGrassObject::Copy(TESRegionGrassObject*)
		virtual void GetGenerateChance();  // 06 - PDB: TESRegionGrassObject::GetGenerateChance(NiPoint3&,TESWorldSpace*,bool)

		// members
		TESGrass* grass;   // 08
		TESForm*  parent;  // 10 - a landscape texture
	};
	static_assert(sizeof(TESRegionGrassObject) == 0x18);

	/**
	 * A TESRegionObjectBase of the engine's.
	 */
	class __declspec(novtable) TESRegionObject :
		public TESRegionObjectBase  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::TESRegionObject };
		static constexpr auto VTABLE{ VTABLE::TESRegionObject };

		// members
		TESForm*             form;        // 08
		std::uint8_t         data[0x30];  // 10 - what the record says of it
		TESRegionObjectList* children;    // 40
		TESRegionObject*     parent;      // 48
	};
	static_assert(sizeof(TESRegionObject) == 0x50);

	/**
	 * A list of a region's objects. Its own fields after the list are unmapped.
	 */
	class __declspec(novtable) TESRegionObjectList :
		public BSSimpleList<TESRegionObject*>  // 08
	{
	public:
		static constexpr auto RTTI{ RTTI::TESRegionObjectList };
		static constexpr auto VTABLE{ VTABLE::TESRegionObjectList };

		// add
		virtual ~TESRegionObjectList();  // 00

		// members
		bool          ownsObjects;  // 18
		std::uint32_t count;        // 1C
	};
	static_assert(sizeof(TESRegionObjectList) == 0x20);

	/**
	 * A list of a region's grass objects. Its own fields after the list are unmapped.
	 */
	class __declspec(novtable) TESRegionGrassObjectList :
		public BSSimpleList<TESRegionGrassObject*>  // 08
	{
	public:
		static constexpr auto RTTI{ RTTI::TESRegionGrassObjectList };
		static constexpr auto VTABLE{ VTABLE::TESRegionGrassObjectList };

		// add
		virtual ~TESRegionGrassObjectList();  // 00

		// members
		bool          ownsObjects;  // 18
		std::uint32_t count;        // 1C
	};
	static_assert(sizeof(TESRegionGrassObjectList) == 0x20);
}
