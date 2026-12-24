#pragma once

#include "RE/Havok/hkContainerHeapAllocator.h"
#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	namespace hkgpMeshBase
	{
		struct Edge;
		struct Triangle;
		struct Vertex;
	}

	namespace hkgpIndexedMeshDefinitions
	{
		struct Edge;
		struct Triangle;
		struct Vertex;
	}

	/**
	 * Havok's half-edge mesh of the given edge, vertex and triangle types. It adds one virtual function; 0x40 for both
	 * instantiations the game has (hkgpMesh's and hkgpIndexedMesh's) by its own Havok sized delete.
	 */
	template <class Edge, class Vertex, class Triangle, class Allocator>
	class __declspec(novtable) hkgpAbstractMesh :
		public hkReferencedObject  // 00
	{
	public:
		// add
		virtual void Unk_04();  // 04

		// members
		std::uint8_t unk10[0x30];  // 10
	};
	static_assert(sizeof(hkgpAbstractMesh<hkgpMeshBase::Edge, hkgpMeshBase::Vertex, hkgpMeshBase::Triangle, hkContainerHeapAllocator>) == 0x40);
	static_assert(sizeof(hkgpAbstractMesh<hkgpIndexedMeshDefinitions::Edge, hkgpIndexedMeshDefinitions::Vertex, hkgpIndexedMeshDefinitions::Triangle, hkContainerHeapAllocator>) == 0x40);

	/**
	 * A hkgpAbstractMesh of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hkgpMesh :
		public hkgpAbstractMesh<hkgpMeshBase::Edge, hkgpMeshBase::Vertex, hkgpMeshBase::Triangle, hkContainerHeapAllocator>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkgpMesh };
		static constexpr auto VTABLE{ VTABLE::hkgpMesh };

		class IConvexOverlap;

		// members
		std::uint8_t unk40[0x58];  // 40
	};
	static_assert(sizeof(hkgpMesh) == 0x98);

	/**
	 * A class of the engine's.
	 */
	class __declspec(novtable) hkgpMesh::IConvexOverlap
	{
	public:
		static constexpr auto RTTI{ RTTI::hkgpMesh__IConvexOverlap };
		static constexpr auto VTABLE{ VTABLE::hkgpMesh__IConvexOverlap };

		class IConvexShape;

		// add
		virtual void Unk_00();  // 00
		virtual void Unk_01();  // 01
		virtual void Unk_02();  // 02
	};
	static_assert(sizeof(hkgpMesh::IConvexOverlap) == 0x8);

	/**
	 * A hkgpMesh::IConvexOverlap of the engine's. It adds no fields to hkgpMesh::IConvexOverlap.
	 */
	struct __declspec(novtable) IConvexOverlapImpl :
		public hkgpMesh::IConvexOverlap  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::IConvexOverlapImpl };
		static constexpr auto VTABLE{ VTABLE::IConvexOverlapImpl };
	};
	static_assert(sizeof(IConvexOverlapImpl) == 0x8);

	/**
	 * A hkgpAbstractMesh of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hkgpIndexedMesh :
		public hkgpAbstractMesh<hkgpIndexedMeshDefinitions::Edge, hkgpIndexedMeshDefinitions::Vertex, hkgpIndexedMeshDefinitions::Triangle, hkContainerHeapAllocator>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkgpIndexedMesh };
		static constexpr auto VTABLE{ VTABLE::hkgpIndexedMesh };

		// members
		std::uint8_t unk40[0x50];  // 40
	};
	static_assert(sizeof(hkgpIndexedMesh) == 0x90);

	/**
	 * A class of the engine's.
	 */
	class __declspec(novtable) hkgpMesh::IConvexOverlap::IConvexShape
	{
	public:
		static constexpr auto RTTI{ RTTI::hkgpMesh__IConvexOverlap__IConvexShape };
		static constexpr auto VTABLE{ VTABLE::hkgpMesh__IConvexOverlap__IConvexShape };

		// add
		virtual ~IConvexShape();  // 00
		virtual void Unk_01();    // 01
		virtual void Unk_02();    // 02
		virtual void Unk_03();    // 03
	};
	static_assert(sizeof(hkgpMesh::IConvexOverlap::IConvexShape) == 0x8);
}
