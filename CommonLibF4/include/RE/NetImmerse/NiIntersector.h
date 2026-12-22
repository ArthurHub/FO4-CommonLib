#pragma once

namespace RE
{
	/**
	 * A class of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) NiIntersector
	{
	public:
		static constexpr auto RTTI{ RTTI::NiIntersector };
		static constexpr auto VTABLE{ VTABLE::NiIntersector };

		// add
		virtual ~NiIntersector();  // 00
		virtual void Unk_01();     // 01 - NiIntersector::Test
		virtual void Unk_02();     // 02 - NiIntersector::Find
		virtual void Unk_03();     // 03
		virtual void Unk_04();     // 04

		// members
		std::uint8_t unk08[0x38];  // 08
	};
	static_assert(sizeof(NiIntersector) == 0x40);
}
