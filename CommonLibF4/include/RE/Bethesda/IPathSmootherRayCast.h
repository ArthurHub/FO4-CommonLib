#pragma once

namespace RE
{
	/**
	 * A class of the engine's.
	 */
	struct __declspec(novtable) IPathSmootherRayCast
	{
	public:
		static constexpr auto RTTI{ RTTI::IPathSmootherRayCast };
		static constexpr auto VTABLE{ VTABLE::IPathSmootherRayCast };

		// add
		virtual void Unk_00();                      // 00
		virtual void CheckSegmentAgainstNavMesh();  // 01 - PDB: PathSmootherRayCastUsePreferredTris::CheckSegmentAgainstNavMesh(BSFastNavmeshEdgeLocation&,NiPoint3&,BSFastNavmeshEdgeLocation&,float&)
	};
	static_assert(sizeof(IPathSmootherRayCast) == 0x8);

	/**
	 * A IPathSmootherRayCast of the engine's. Its fields are not mapped.
	 */
	struct __declspec(novtable) PathSmootherRayCastUsePreferredTris :
		public IPathSmootherRayCast  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::PathSmootherRayCastUsePreferredTris };
		static constexpr auto VTABLE{ VTABLE::PathSmootherRayCastUsePreferredTris };

		// members
		std::uint8_t unk08[0x18];  // 08
	};
	static_assert(sizeof(PathSmootherRayCastUsePreferredTris) == 0x20);

	/**
	 * An IPathSmootherRayCast of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) PathSmootherRayCastUseTrianglePath :
		public IPathSmootherRayCast  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::PathSmootherRayCastUseTrianglePath };
		static constexpr auto VTABLE{ VTABLE::PathSmootherRayCastUseTrianglePath };

		// override (IPathSmootherRayCast)
		void Unk_00() override;                      // 00
		void CheckSegmentAgainstNavMesh() override;  // 01

		// members
		std::uint8_t unk08[0x50];  // 08
	};
	static_assert(sizeof(PathSmootherRayCastUseTrianglePath) == 0x58);
}
