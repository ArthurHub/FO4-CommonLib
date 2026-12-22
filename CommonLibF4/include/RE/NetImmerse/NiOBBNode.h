#pragma once

namespace RE
{
	/**
	 * A class of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) NiOBBNode
	{
	public:
		static constexpr auto RTTI{ RTTI::NiOBBNode };
		static constexpr auto VTABLE{ VTABLE::NiOBBNode };

		// add
		virtual ~NiOBBNode();   // 00
		virtual void Unk_01();  // 01
		virtual void Unk_02();  // 02
		virtual void Unk_03();  // 03
		virtual void Unk_04();  // 04 - NiOBBNode::FindIntersections

		// members
		std::uint8_t unk08[0x98];  // 08
	};
	static_assert(sizeof(NiOBBNode) == 0xA0);

	/**
	 * A NiOBBNode of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) NiOBBLeaf :
		public NiOBBNode  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NiOBBLeaf };
		static constexpr auto VTABLE{ VTABLE::NiOBBLeaf };

		// members
		std::uint8_t unkA0[0x18];  // A0
	};
	static_assert(sizeof(NiOBBLeaf) == 0xB8);
}
