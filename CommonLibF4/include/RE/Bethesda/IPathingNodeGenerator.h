#pragma once

namespace RE
{
	/**
	 * A class of the engine's. Its fields are not mapped.
	 */
	struct __declspec(novtable) IPathingNodeGenerator
	{
	public:
		static constexpr auto RTTI{ RTTI::IPathingNodeGenerator };
		static constexpr auto VTABLE{ VTABLE::IPathingNodeGenerator };

		// add
		virtual ~IPathingNodeGenerator();        // 00
		virtual void AddPathingNode();           // 01 - PDB: IPathingNodeGenerator::AddPathingNode(BSFastNavmeshEdgeLocation&,NiPoint3&)
		virtual void GenerateNodesForArc();      // 02 - PDB: GroundPathPathingNodeGenerator::GenerateNodesForArc(AngleSinCosArc&,BSPathSmootherPOV&,BSFastNavmeshEdgeLocation&,BSFastNavmeshEdgeLocation&)
		virtual void GenerateNodesForSegment();  // 03 - PDB: GroundPathPathingNodeGenerator::GenerateNodesForSegment(BSFastNavmeshEdgeLocation&,BSFastNavmeshEdgeLocation&)

		// members
		std::uint8_t unk08[0x8];  // 08
	};
	static_assert(sizeof(IPathingNodeGenerator) == 0x10);

	/**
	 * A IPathingNodeGenerator of the engine's. Its fields are not mapped.
	 */
	struct __declspec(novtable) GroundPathPathingNodeGenerator :
		public IPathingNodeGenerator  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::GroundPathPathingNodeGenerator };
		static constexpr auto VTABLE{ VTABLE::GroundPathPathingNodeGenerator };

		// members
		std::uint8_t unk10[0x18];  // 10
	};
	static_assert(sizeof(GroundPathPathingNodeGenerator) == 0x28);

	/**
	 * A IPathingNodeGenerator of the engine's. Its fields are not mapped.
	 */
	struct __declspec(novtable) WaterPathPathingNodeGenerator :
		public IPathingNodeGenerator  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::WaterPathPathingNodeGenerator };
		static constexpr auto VTABLE{ VTABLE::WaterPathPathingNodeGenerator };

		// members
		std::uint8_t unk10[0x28];  // 10
	};
	static_assert(sizeof(WaterPathPathingNodeGenerator) == 0x38);
}
