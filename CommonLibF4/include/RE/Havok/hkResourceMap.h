#pragma once

namespace RE
{
	/**
	 * A class of the engine's.
	 */
	class __declspec(novtable) hkResourceMap
	{
	public:
		static constexpr auto RTTI{ RTTI::hkResourceMap };
		static constexpr auto VTABLE{ VTABLE::hkResourceMap };

		// add
		virtual void Unk_00();  // 00
		virtual void Unk_01();  // 01 - hkResourceMap::`vector_deleting_destructor'
	};
	static_assert(sizeof(hkResourceMap) == 0x8);

	/**
	 * A hkResourceMap of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hkContainerResourceMap :
		public hkResourceMap  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkContainerResourceMap };
		static constexpr auto VTABLE{ VTABLE::hkContainerResourceMap };

		// members
		std::uint8_t unk08[0x18];  // 08
	};
	static_assert(sizeof(hkContainerResourceMap) == 0x20);
}
