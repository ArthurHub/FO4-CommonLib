#pragma once

namespace RE
{
	/**
	 * A class of the engine's.
	 */
	struct __declspec(novtable) INavmeshSearchFilterSet
	{
	public:
		static constexpr auto RTTI{ RTTI::INavmeshSearchFilterSet };
		static constexpr auto VTABLE{ VTABLE::INavmeshSearchFilterSet };

		// add
		virtual ~INavmeshSearchFilterSet();  // 00
		virtual void CanCrossEdge();         // 01 - PDB: BSNavmeshSearchFilters::CanCrossEdge(NavmeshSearchTraversalData&,float&)
	};
	static_assert(sizeof(INavmeshSearchFilterSet) == 0x8);
}
