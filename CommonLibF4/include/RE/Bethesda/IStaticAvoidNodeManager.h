#pragma once

#include "RE/Bethesda/BSTSingleton.h"

namespace RE
{
	class BSPathingLocation;

	/**
	 * The interface of the manager of the static avoid nodes; the game's is StaticAvoidNodeManager.
	 */
	class __declspec(novtable) IStaticAvoidNodeManager :
		public BSTSingletonExplicit<IStaticAvoidNodeManager>  // 08
	{
	public:
		static constexpr auto RTTI{ RTTI::IStaticAvoidNodeManager };
		static constexpr auto VTABLE{ VTABLE::IStaticAvoidNodeManager };

		virtual ~IStaticAvoidNodeManager();  // 00

		// add
		virtual void AddAvoidNode(BSPathingLocation& a_location, float a_radius, std::uint32_t a_flags);            // 01
		virtual bool RemoveAvoidNode(BSPathingLocation& a_pathingLocation, float a_value, std::uint32_t a_number);  // 02
		virtual void GetAvoidNodesForNavmesh();                                                                     // 03 - PDB: StaticAvoidNodeManager::GetAvoidNodesForNavmesh(BSNavmeshInfo&,BSScrapArray<StaticAvoidNode>&)
	};
	static_assert(sizeof(IStaticAvoidNodeManager) == 0x8);
}
