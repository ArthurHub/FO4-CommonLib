#pragma once

namespace RE
{
	/**
	 * A class of the engine's.
	 */
	class __declspec(novtable) NiOBBNode
	{
	public:
		static constexpr auto RTTI{ RTTI::NiOBBNode };
		static constexpr auto VTABLE{ VTABLE::NiOBBNode };

		// add
		virtual ~NiOBBNode();                                                                                                                                                                              // 00
		virtual void Unk_01();                                                                                                                                                                             // 01
		virtual bool TestCollision(NiOBBNode* a_obbNode, NiAVObject* a_object1, NiAVObject* a_object2, std::int32_t a_number1, std::int32_t a_number2, std::uint32_t a_number3, std::uint32_t a_number4);  // 02
		virtual void FindCollisions();                                                                                                                                                                     // 03 - PDB: NiOBBLeaf::FindCollisions(NiOBBNode*,NiAVObject*,NiAVObject*,NiAVObject*,NiAVObject*,int,int,uint,uint,bool&)
		virtual void FindIntersections();                                                                                                                                                                  // 04 - PDB: NiOBBNode::FindIntersections(NiPoint3&,NiPoint3&,NiPick&,bool&,NiAVObject*,uint)

		// members
		std::uint8_t  box[0x80];    // 08 - the box in the model's space and in the world's
		NiOBBNode*    left;         // 88
		NiOBBNode*    right;        // 90
		std::uint32_t changeStamp;  // 98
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
