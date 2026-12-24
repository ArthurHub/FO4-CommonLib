#pragma once

namespace RE
{
	/**
	 * A class of the engine's.
	 */
	class __declspec(novtable) hkbBindableCollector
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbBindableCollector };
		static constexpr auto VTABLE{ VTABLE::hkbBindableCollector };

		// add
		virtual void CollectBindable();  // 00 - PDB: hkbBindable::CacheBindablesCollector::collectBindable(hkbBindable*)
		virtual void Unk_01();           // 01
	};
	static_assert(sizeof(hkbBindableCollector) == 0x8);
}
