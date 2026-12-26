#pragma once

#include "RE/Bethesda/BSLock.h"
#include "RE/Bethesda/BSTArray.h"
#include "RE/Bethesda/BSTHashMap.h"
#include "RE/Bethesda/BSTSingleton.h"
#include "RE/Bethesda/TESForms.h"

namespace RE
{
	class BSNavmesh;
	class BSNavmeshInfo;
	class BSPathingCell;
	class BSPathingDoor;
	class NavMeshInfo;

	class __declspec(novtable) BSNavmeshInfoMap :
		public BSTSingletonExplicit<BSNavmeshInfoMap>  // 0
	{
	public:
		static constexpr auto RTTI{ RTTI::BSNavmeshInfoMap };
		static constexpr auto VTABLE{ VTABLE::BSNavmeshInfoMap };
		struct IRecursiveVisitor;
		struct IVisitor;

		struct IVisitor;

		virtual ~BSNavmeshInfoMap();  // 00

		// add
		virtual BSNavmeshInfo* GetNavMeshInfoFixID(std::uint32_t a_navMeshID) = 0;                                                          // 01
		virtual BSNavmeshInfo* GetNavmeshInfo(std::uint32_t a_navMeshID) = 0;                                                               // 02
		virtual void           GetAllNavMeshInfo(BSTArray<BSNavmeshInfo*>* a_returnArray) = 0;                                              // 03
		virtual void           BuildListOfConnectedInfos(const BSNavmeshInfo* a_navMeshInfo, BSTArray<BSNavmeshInfo*>* a_returnArray) = 0;  // 04
		virtual void           ForEach(IVisitor& a_visitor) = 0;                                                                            // 05
	};
	static_assert(sizeof(BSNavmeshInfoMap) == 0x8);

	class BSPrecomputedNavmeshInfoPathMap :
		public BSTSingletonExplicit<BSPrecomputedNavmeshInfoPathMap>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSPrecomputedNavmeshInfoPathMap };
		struct INavmeshInfoVisitor;

		// members
		BSTArray<BSTArray<const BSNavmeshInfo*>*>       allPaths;        // 00
		BSTHashMap<const BSNavmeshInfo*, std::uint32_t> infoToIndexMap;  // 18
	};
	static_assert(sizeof(BSPrecomputedNavmeshInfoPathMap) == 0x48);

	class PrecomputedNavmeshInfoPathMap :
		public BSPrecomputedNavmeshInfoPathMap  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::PrecomputedNavmeshInfoPathMap };
	};
	static_assert(sizeof(PrecomputedNavmeshInfoPathMap) == 0x48);

	class __declspec(novtable) NavMeshInfoMap :
		public TESForm,                       // 000
		public BSNavmeshInfoMap,              // 020
		public PrecomputedNavmeshInfoPathMap  // 030
	{
	public:
		static constexpr auto RTTI{ RTTI::NavMeshInfoMap };
		static constexpr auto VTABLE{ VTABLE::NavMeshInfoMap };
		static constexpr auto FORM_ID{ ENUM_FORM_ID::kNAVI };

		// members
		bool                                               updateAll;          // 078
		BSTArray<BSNavmeshInfo*>                           staleNavmeshInfos;  // 080
		BSTHashMap<std::uint32_t, NavMeshInfo*>            infoMap;            // 098
		BSTHashMap<std::size_t, BSTArray<BSNavmeshInfo*>*> ckNavMeshInfoMap;   // 0C8
		BSReadWriteLock                                    mapLock;            // 0F8
		bool                                               init;               // 100
	};
	static_assert(sizeof(NavMeshInfoMap) == 0x108);

	/**
	 * A class of the engine's.
	 */
	struct __declspec(novtable) BSNavmeshInfoMap::IRecursiveVisitor
	{
	public:
		static constexpr auto RTTI{ RTTI::BSNavmeshInfoMap__IRecursiveVisitor };
		static constexpr auto VTABLE{ VTABLE::BSNavmeshInfoMap__IRecursiveVisitor };

		// add
		virtual ~IRecursiveVisitor();  // 00
		virtual void Unk_01();         // 01
		virtual void Unk_02();         // 02
	};
	static_assert(sizeof(BSNavmeshInfoMap::IRecursiveVisitor) == 0x8);

	/**
	 * A class of the engine's.
	 */
	struct __declspec(novtable) BSNavmeshInfoMap::IVisitor
	{
	public:
		static constexpr auto RTTI{ RTTI::BSNavmeshInfoMap__IVisitor };
		static constexpr auto VTABLE{ VTABLE::BSNavmeshInfoMap__IVisitor };

		// add
		virtual ~IVisitor();    // 00
		virtual void Unk_01();  // 01
	};
	static_assert(sizeof(BSNavmeshInfoMap::IVisitor) == 0x8);

	/**
	 * A class of the engine's.
	 */
	struct __declspec(novtable) BSPrecomputedNavmeshInfoPathMap::INavmeshInfoVisitor
	{
	public:
		static constexpr auto RTTI{ RTTI::BSPrecomputedNavmeshInfoPathMap__INavmeshInfoVisitor };
		static constexpr auto VTABLE{ VTABLE::BSPrecomputedNavmeshInfoPathMap__INavmeshInfoVisitor };

		// add
		virtual ~INavmeshInfoVisitor();  // 00
		virtual void Unk_01();           // 01
	};
	static_assert(sizeof(BSPrecomputedNavmeshInfoPathMap::INavmeshInfoVisitor) == 0x8);

	/**
	 * What the pathing knows of a navmesh without loading it: where it is, and which navmeshes its edges and doors lead to.
	 */
	class BSNavmeshInfo
	{
	public:
		// members
		std::uint32_t                   navMeshID;              // 00 - the NAVM's form ID
		NiPoint3                        approxLocation;         // 04 - the middle of its vertices
		BSTSmartPointer<BSPathingDoor>* doors;                  // 10
		std::uint32_t*                  adjacentMeshes;         // 18 - the form IDs, the preferred ones first
		BSTArray<std::uint32_t>         adjacentDynamicMeshes;  // 20
		std::uint16_t                   numDoors;               // 38
		std::uint16_t                   numAdjacentMeshes;      // 3A
		float                           preferredPart;          // 3C - the preferred triangles' part of all, 0 to 1
		BSNavmesh*                      navMesh;                // 40 - null while it isn't loaded
		void*                           bounds;                 // 48
		BSTSmartPointer<BSPathingCell>  pathingCell;            // 50
		std::uint16_t                   numPreferredMeshes;     // 58 - of adjacentMeshes
		std::uint8_t                    flags;                  // 5A - 8: no triangles; 80: made in play
	};
	static_assert(sizeof(BSNavmeshInfo) == 0x60);

	/**
	 * The game's navmesh info: NavMeshInfoMap makes one for each NAVM. It adds no fields.
	 */
	class NavMeshInfo :
		public BSNavmeshInfo  // 00
	{};
	static_assert(sizeof(NavMeshInfo) == 0x60);
}
