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

	/**
	 * An INavmeshSearchFilterSet of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) BSNavmeshSearchFilters :
		public INavmeshSearchFilterSet  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSNavmeshSearchFilters };
		static constexpr auto VTABLE{ VTABLE::BSNavmeshSearchFilters };

		// override (INavmeshSearchFilterSet)
		~BSNavmeshSearchFilters() override;  // 00
		void CanCrossEdge() override;        // 01

		// members
		std::uint8_t unk08[0x1B8];  // 08
	};
	static_assert(sizeof(BSNavmeshSearchFilters) == 0x1C0);

	/**
	 * A BSNavmeshSearchFilters of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) BSNavmeshSearchHideFilter :
		public BSNavmeshSearchFilters  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSNavmeshSearchHideFilter };
		static constexpr auto VTABLE{ VTABLE::BSNavmeshSearchHideFilter };

		// members
		std::uint8_t unk1C0[0x8];  // 1C0
	};
	static_assert(sizeof(BSNavmeshSearchHideFilter) == 0x1C8);

	/**
	 * A BSNavmeshSearchFilters of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) BSNavmeshSearchMaxCostFilters :
		public BSNavmeshSearchFilters  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSNavmeshSearchMaxCostFilters };
		static constexpr auto VTABLE{ VTABLE::BSNavmeshSearchMaxCostFilters };

		// members
		std::uint8_t unk1C0[0x8];  // 1C0
	};
	static_assert(sizeof(BSNavmeshSearchMaxCostFilters) == 0x1C8);
}
