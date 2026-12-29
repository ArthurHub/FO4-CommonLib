#pragma once

#include "RE/Bethesda/BSLock.h"
#include "RE/Bethesda/BSTArray.h"
#include "RE/Bethesda/BSTHashMap.h"
#include "RE/Bethesda/BSTSmartPointer.h"
#include "RE/Bethesda/BSThread.h"
#include "RE/Bethesda/FormComponents.h"
#include "RE/Bethesda/TESForms.h"
#include "RE/NetImmerse/NiPoint.h"
#include "RE/NetImmerse/NiSmartPointer.h"

namespace RE
{
	class NiBound;

	enum class EDGE_EXTRA_INFO_TYPE
	{
		kInvalid = -1,
		kPortal = 0,
		kLedgeUp = 1,
		kLedgeDown = 2,
		kEnableDisablePortal = 3
	};

	// The cover a navmesh edge gives, with the side to lean out of in the top two bits.
	enum class COVER_TYPE : std::uint32_t
	{
		kNone = 0x0,
		kLedge = 0x1,
		kCrouch = 0x2,
		kPartial = 0x2,
		kNarrow = 0x3,
		kVeryLow = 0x4,
		kLow = 0x4,
		kFull = 0x4,
		kMid = 0x5,
		kHigh = 0x6,
		kTypeCount = 0x7,

		kTypeMask = 0xFFFFFF,
		kDirectionLeft = 0x40000000,
		kDirectionRight = 0x80000000,
		kDirectionMask = 0xC0000000
	};

	class BSNavmesh;
	class BSNavmeshInfo;
	class BSNavmeshObstacleData;
	class BSNavmeshObstacleUndoData;
	class BSPathingCell;
	class BSPathingDoor;
	class BSPathingNumericIDVisitor;
	class BSPathingStreamRead;
	class BSPathingStreamWrite;
	class FindTriangleForLocationFilter;

	struct FORM;

	struct BSNavmeshVertex
	{
	public:
		/**
		 * Writes location to a_dst, x, y and z as floats.
		 */
		void Write(BSPathingStreamWrite& a_dst) const
		{
			using func_t = decltype(&BSNavmeshVertex::Write);
			static REL::Relocation<func_t> func{ REL::RelocationID(186429, 2303448) };  // VR: tested
			return func(this, a_dst);
		}

		// members
		NiPoint3 location;  // 0
	};
	static_assert(sizeof(BSNavmeshVertex) == 0xC);

	struct BSNavmeshTriangle
	{
	public:
		/**
		 * Writes the triangle to a_dst: its three vertices and three triangles (u16 each), height, traversalFlags (u8)
		 * and triangleFlags.
		 */
		void Write(BSPathingStreamWrite& a_dst) const
		{
			using func_t = decltype(&BSNavmeshTriangle::Write);
			static REL::Relocation<func_t> func{ REL::RelocationID(1541169, 2302251) };  // VR: tested
			return func(this, a_dst);
		}

		// members
		std::uint16_t vertices[3];     // 00
		std::uint16_t triangles[3];    // 06
		float         height;          // 0C
		std::uint32_t triangleFlags;   // 10
		std::int8_t   traversalFlags;  // 14
	};
	static_assert(sizeof(BSNavmeshTriangle) == 0x18);

	struct BSNavmeshTriangleEdgePortal
	{
	public:
		// members
		std::uint32_t otherMeshID;  // 0
		std::uint16_t triangle;     // 4
		std::int8_t   edgeIndex;    // 6
	};
	static_assert(sizeof(BSNavmeshTriangleEdgePortal) == 0x8);

	struct BSNavmeshEdgeExtraInfo
	{
	public:
		/**
		 * Writes type, then the portal: its other navmesh's ID, triangle and edge index.
		 */
		void Write(BSPathingStreamWrite& a_dst) const
		{
			using func_t = decltype(&BSNavmeshEdgeExtraInfo::Write);
			static REL::Relocation<func_t> func{ REL::RelocationID(1408903, 2303450) };  // VR: tested
			return func(this, a_dst);
		}

		/**
		 * Turns the portal's numeric navmesh ID, as read, into its navmesh through a_visitor.
		 */
		void FixupNumericID(BSPathingNumericIDVisitor& a_visitor)
		{
			using func_t = decltype(&BSNavmeshEdgeExtraInfo::FixupNumericID);
			static REL::Relocation<func_t> func{ REL::RelocationID(611284, 2303452) };  // VR: tested
			return func(this, a_visitor);
		}

		// members
		REX::EnumSet<EDGE_EXTRA_INFO_TYPE, std::int32_t> type;    // 0
		BSNavmeshTriangleEdgePortal                      portal;  // 4
	};
	static_assert(sizeof(BSNavmeshEdgeExtraInfo) == 0xC);

	struct BSNavmeshTriangleDoorPortal
	{
	public:
		/**
		 * Writes owningTriangleIndex, then the door's type and the door itself (type 0 without a door).
		 */
		void Write(BSPathingStreamWrite& a_dst) const
		{
			using func_t = decltype(&BSNavmeshTriangleDoorPortal::Write);
			static REL::Relocation<func_t> func{ REL::RelocationID(170055, 2302257) };  // VR: tested
			return func(this, a_dst);
		}

		/**
		 * Lets the door turn the numeric IDs it was read with into its objects through a_visitor. It calls the door
		 * at once: a portal without a door crashes.
		 */
		void FixupNumericID(BSPathingNumericIDVisitor& a_visitor)
		{
			using func_t = decltype(&BSNavmeshTriangleDoorPortal::FixupNumericID);
			static REL::Relocation<func_t> func{ REL::RelocationID(249362, 2302259) };  // VR: tested
			return func(this, a_visitor);
		}

		// members
		BSTSmartPointer<BSPathingDoor> door;                 // 00
		std::uint16_t                  owningTriangleIndex;  // 08
	};
	static_assert(sizeof(BSNavmeshTriangleDoorPortal) == 0x10);

	struct BSNavmeshClosedDoorInfo
	{
	public:
		// members
		BSTSmartPointer<BSPathingDoor> door;           // 00
		std::uint16_t                  triangleIndex;  // 08 RENAMED: was iriangleIndex
	};
	static_assert(sizeof(BSNavmeshClosedDoorInfo) == 0x10);

	struct BSNavmeshCoverEdgeBase
	{
	public:
	};
	static_assert(std::is_empty_v<BSNavmeshCoverEdgeBase>);

	class BSNavmeshCoverEdge :
		public BSNavmeshCoverEdgeBase  // 0
	{
	public:
		/**
		 * Writes the edge's two vertices (u16 each), then data.
		 */
		void Write(BSPathingStreamWrite& a_dst) const
		{
			using func_t = decltype(&BSNavmeshCoverEdge::Write);
			static REL::Relocation<func_t> func{ REL::RelocationID(101346, 2301865) };  // VR: tested
			return func(this, a_dst);
		}

		// members
		std::uint16_t vertexArray[2];  // 0
		std::uint32_t data;            // 4
	};
	static_assert(sizeof(BSNavmeshCoverEdge) == 0x8);

	// The cover an object on the navmesh gives.
	class __declspec(novtable) BSNavmeshObstacleCoverData :
		public NiRefObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSNavmeshObstacleCoverData };
		static constexpr auto VTABLE{ VTABLE::BSNavmeshObstacleCoverData };

		// members
		BSTArray<BSNavmeshCoverEdge> coverEdgeArray;  // 10
		std::uint32_t                flags;           // 28
	};
	static_assert(sizeof(BSNavmeshObstacleCoverData) == 0x30);

	// BSNavmesh::obstacles holds these. Allocated 0x128 on every runtime; its members are not mapped.
	class __declspec(novtable) BSNavmeshObstacleUndoData :
		public NiRefObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSNavmeshObstacleUndoData };
		static constexpr auto VTABLE{ VTABLE::BSNavmeshObstacleUndoData };

		// members
		std::byte unk010[0x118];  // 010
	};
	static_assert(sizeof(BSNavmeshObstacleUndoData) == 0x128);

	struct BSNavmeshTriHandle
	{
	public:
		// members
		BSNavmeshInfo* navMeshInfo;  // 00
		std::uint16_t  triangle;     // 08
	};
	static_assert(sizeof(BSNavmeshTriHandle) == 0x10);

	struct BSNavmeshTriLocation :
		public BSNavmeshTriHandle  // 00
	{
	public:
		// members
		NiPoint3 location;  // 10
	};
	static_assert(sizeof(BSNavmeshTriLocation) == 0x20);

	// A triangle of a loaded navmesh, held by the navmesh itself rather than by its info.
	struct BSFastNavmeshTriHandle
	{
	public:
		// members
		BSNavmesh*    navmesh{ nullptr };  // 00
		std::uint16_t triangle{ 0xFFFF };  // 08
	};
	static_assert(sizeof(BSFastNavmeshTriHandle) == 0x10);

	// One edge (0 to 2) of a triangle of a loaded navmesh.
	struct BSFastNavmeshEdgeHandle :
		public BSFastNavmeshTriHandle  // 00
	{
	public:
		// members
		std::int32_t edge{ -1 };  // 10
	};
	static_assert(sizeof(BSFastNavmeshEdgeHandle) == 0x18);

	// A point on a triangle of a loaded navmesh.
	struct BSFastNavmeshTriLocation :
		public BSFastNavmeshTriHandle  // 00
	{
	public:
		// members
		NiPoint3 location;  // 10
	};
	static_assert(sizeof(BSFastNavmeshTriLocation) == 0x20);

	// Which triangles of a navmesh are in sight of each other, packed.
	class __declspec(novtable) BGSLOSData :
		public NiRefObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSLOSData };
		static constexpr auto VTABLE{ VTABLE::BGSLOSData };

		// members
		std::uint8_t*  losData;              // 10
		std::uint16_t* quadGridOffsetArray;  // 18
		std::uint32_t  losDataSize;          // 20
		std::uint16_t  indexCount;           // 24
	};
	static_assert(sizeof(BGSLOSData) == 0x28);

	// An edge as its two vertices (indices into BSNavmesh::vertices).
	struct BSNavmeshEdge
	{
	public:
		// members
		std::uint16_t vertices[2];  // 0
	};
	static_assert(sizeof(BSNavmeshEdge) == 0x4);

	struct BSNavmeshGrid
	{
	public:
		// The triangles of the grid cell a_location is in, in a_triangles (indices into the navmesh's triangles); null when
		// a_location is outside the grid's bounds in x or y.
		void GetTriangleData(const NiPoint3& a_location, const BSTArray<std::uint16_t>*& a_triangles) const
		{
			using func_t = decltype(&BSNavmeshGrid::GetTriangleData);
			static REL::Relocation<func_t> func{ REL::RelocationID(819382, 2302213) };  // VR: tested
			return func(this, a_location, a_triangles);
		}

		/**
		 * Frees gridData, each cell's triangle list with it.
		 */
		void Clear()
		{
			using func_t = decltype(&BSNavmeshGrid::Clear);
			static REL::Relocation<func_t> func{ REL::RelocationID(1444536, 2302212) };  // VR: tested
			return func(this);
		}

		/**
		 * The low corner of cell a_column, a_row: gridBoundsMin moved by a_column section lengths in x and a_row in y.
		 */
		[[nodiscard]] NiPoint3 GetGridPosition(std::uint32_t a_column, std::uint32_t a_row) const
		{
			using func_t = decltype(&BSNavmeshGrid::GetGridPosition);
			static REL::Relocation<func_t> func{ REL::RelocationID(1109796, 2302216) };  // VR: tested
			return func(this, a_column, a_row);
		}

		/**
		 * Sets the bounds and a new, empty gridData: gridSize is 1 for up to 16 triangles (a_triangleCount), else
		 * a_triangleCount / 50 + 2 kept within 2 to 12, and the section lengths split the bounds by it. It doesn't free
		 * the cells it replaces: Clear first.
		 */
		void SetBoundingExtents(const NiPoint3& a_min, const NiPoint3& a_max, std::uint32_t a_triangleCount)
		{
			using func_t = decltype(&BSNavmeshGrid::SetBoundingExtents);
			static REL::Relocation<func_t> func{ REL::RelocationID(138993, 2302217) };  // VR: tested
			return func(this, a_min, a_max, a_triangleCount);
		}

		/**
		 * Reads the grid from a_src (BSNavmesh::Read's part), replacing gridData.
		 */
		void Read(BSPathingStreamRead& a_src)
		{
			using func_t = decltype(&BSNavmeshGrid::Read);
			static REL::Relocation<func_t> func{ REL::RelocationID(456726, 2302219) };  // VR: tested
			return func(this, a_src);
		}

		// members
		std::uint32_t            gridSize;          // 00
		float                    columnSectionLen;  // 04
		float                    rowSectionLen;     // 08
		NiPoint3                 gridBoundsMin;     // 0C
		NiPoint3                 gridBoundsMax;     // 18
		BSTArray<std::uint16_t>* gridData;          // 28
	};
	static_assert(sizeof(BSNavmeshGrid) == 0x30);

	struct BSNavmeshWaypoint
	{
	public:
		/**
		 * Reads position, triangleIndex and flags from a_src.
		 */
		void Read(BSPathingStreamRead& a_src)
		{
			using func_t = decltype(&BSNavmeshWaypoint::Read);
			static REL::Relocation<func_t> func{ REL::VariantID(659915, 2300973, 0x25366D0) };  // VR: tested
			return func(this, a_src);
		}

		/**
		 * Writes position, triangleIndex and flags to a_dst.
		 */
		void Write(BSPathingStreamWrite& a_dst) const
		{
			using func_t = decltype(&BSNavmeshWaypoint::Write);
			static REL::Relocation<func_t> func{ REL::VariantID(753152, 2300972, 0x2536660) };  // VR: tested
			return func(this, a_dst);
		}

		// members
		NiPoint3      position;       // 00
		std::uint16_t triangleIndex;  // 0C
		std::uint32_t flags;          // 10
	};
	static_assert(sizeof(BSNavmeshWaypoint) == 0x14);

	/**
	 * What BSNavmesh's searches fill in.
	 */
	namespace BSNavMeshInternal
	{
		/**
		 * The edge a line crosses: at 00 the kind of crossing (3 for an edge, 0 for none), at 04 the edge's number or -1, at 08 the
		 * place. The rest is not mapped.
		 */
		struct FIEResult;

		/**
		 * The edge a moving sphere meets. Its fields are not mapped.
		 */
		struct FSIEResult;
	}

	class __declspec(novtable) BSNavmesh :
		public BSIntrusiveRefCounted  // 008
	{
	public:
		static constexpr auto RTTI{ RTTI::BSNavmesh };
		static constexpr auto VTABLE{ VTABLE::BSNavmesh };

		struct DisabledLink
		{
		public:
			// members
			std::uint16_t triIndex;      // 0
			std::uint16_t adjTriIndex;   // 2
			std::int32_t  edgeIndex;     // 4
			std::int32_t  adjEdgeIndex;  // 8
		};
		static_assert(sizeof(DisabledLink) == 0xC);

		virtual ~BSNavmesh();  // 00

		// add
		virtual std::uint32_t QNavmeshID() const = 0;  // 01

		// The triangle a_location is over, through BSPathing's default filter; 0xFFFF when there is none.
		[[nodiscard]] std::uint16_t FindTriangleForLocation(const NiPoint3& a_location) const
		{
			using func_t = std::uint16_t (*)(const BSNavmesh*, const NiPoint3&);
			static REL::Relocation<func_t> func{ REL::RelocationID(22035, 2301039) };  // VR: verified
			return func(this, a_location);
		}

		// The triangle a_location is over that a_filter takes, the nearest in z of those its grid cell lists; 0xFFFF when
		// there is none. The first one less than 1 unit away in z ends the search, even when a later one is nearer.
		[[nodiscard]] std::uint16_t FindTriangleForLocation(const NiPoint3& a_location, FindTriangleForLocationFilter& a_filter) const
		{
			using func_t = std::uint16_t (*)(const BSNavmesh*, const NiPoint3&, FindTriangleForLocationFilter&);
			static REL::Relocation<func_t> func{ REL::RelocationID(1338526, 2301040) };  // VR: verified
			return func(this, a_location, a_filter);
		}

		// The same, with a_distanceZ set to how far a_location is from the triangle found in z, as IsPointInsideTriangle
		// counts it but unsigned (unchanged when none).
		[[nodiscard]] std::uint16_t FindTriangleForLocation(const NiPoint3& a_location, FindTriangleForLocationFilter& a_filter, float& a_distanceZ) const
		{
			using func_t = std::uint16_t (*)(const BSNavmesh*, const NiPoint3&, FindTriangleForLocationFilter&, float&);
			static REL::Relocation<func_t> func{ REL::RelocationID(634199, 2301041) };  // VR: tested
			return func(this, a_location, a_filter, a_distanceZ);
		}

		// The triangle a_location is over that a_filter takes, else the nearest of its grid cell, in a_triangle; a_inside
		// says which. False when the grid cell has no triangle.
		bool FindClosestTriangleForLocation(const NiPoint3& a_location, FindTriangleForLocationFilter& a_filter, std::uint16_t& a_triangle, bool& a_inside, float* a_distance) const
		{
			using func_t = bool (*)(const BSNavmesh*, const NiPoint3&, FindTriangleForLocationFilter&, std::uint16_t&, bool&, float*);
			static REL::Relocation<func_t> func{ REL::RelocationID(700196, 2301043) };  // VR: tested
			return func(this, a_location, a_filter, a_triangle, a_inside, a_distance);
		}

		// The same through BSPathing's default filter.
		bool FindClosestTriangleForLocation(const NiPoint3& a_location, std::uint16_t& a_triangle, bool& a_inside, float* a_distance) const
		{
			using func_t = bool (*)(const BSNavmesh*, const NiPoint3&, std::uint16_t&, bool&, float*);
			static REL::Relocation<func_t> func{ REL::RelocationID(527088, 2301042) };  // VR: tested
			return func(this, a_location, a_triangle, a_inside, a_distance);
		}

		// Whether a_location is over a_triangle in x and y and a_filter takes it. a_distanceZ is 0 between the triangle's
		// plane and its height above it, else how far above (positive) or below (negative) that band a_location is.
		[[nodiscard]] bool IsPointInsideTriangle(std::uint16_t a_triangle, const NiPoint3& a_location, FindTriangleForLocationFilter& a_filter, float& a_distanceZ) const
		{
			using func_t = decltype(&BSNavmesh::IsPointInsideTriangle);
			static REL::Relocation<func_t> func{ REL::RelocationID(1294355, 2301049) };  // VR: tested
			return func(this, a_triangle, a_location, a_filter, a_distanceZ);
		}

		// The height of a_triangle's plane at a_location's x and y, in a_z; false for a triangle without area.
		bool ComputeTriangleZForLocation(std::uint16_t a_triangle, const NiPoint3& a_location, float& a_z) const
		{
			using func_t = decltype(&BSNavmesh::ComputeTriangleZForLocation);
			static REL::Relocation<func_t> func{ REL::RelocationID(482628, 2301050) };  // VR: tested
			return func(this, a_triangle, a_location, a_z);
		}

		// The two vertices of a_triangle's edge a_edge (0 to 2, from vertex a_edge to the next).
		bool GetEdgeVertices(std::uint16_t a_triangle, std::int32_t a_edge, NiPoint3* a_start, NiPoint3* a_end) const
		{
			using func_t = decltype(&BSNavmesh::GetEdgeVertices);
			static REL::Relocation<func_t> func{ REL::RelocationID(364617, 2301005) };  // VR: verified
			return func(this, a_triangle, a_edge, a_start, a_end);
		}

		[[nodiscard]] NiPoint3 GetNormal(std::uint16_t a_triangle) const
		{
			using func_t = decltype(&BSNavmesh::GetNormal);
			static REL::Relocation<func_t> func{ REL::RelocationID(1369023, 2301035) };  // VR: tested
			return func(this, a_triangle);
		}

		// The box of the navmesh's grid (meshGrid's bounds); false while the grid is empty and its bounds unset.
		bool GetBounds(NiPoint3& a_min, NiPoint3& a_max) const
		{
			using func_t = decltype(&BSNavmesh::GetBounds);
			static REL::Relocation<func_t> func{ REL::RelocationID(319038, 2301034) };  // VR: tested
			return func(this, a_min, a_max);
		}

		[[nodiscard]] bool IsWaterTriangle(std::uint16_t a_triangle) const
		{
			using func_t = decltype(&BSNavmesh::IsWaterTriangle);
			static REL::Relocation<func_t> func{ REL::RelocationID(898824, 2301103) };  // VR: tested
			return func(this, a_triangle);
		}

		// The triangle and edge on the other side of a_triangle's edge a_edge, in this or the navmesh its portal leads
		// to; false at an open edge.
		bool GetMatchingEdge(std::uint16_t a_triangle, std::int32_t a_edge, BSNavmesh*& a_navmesh, std::uint16_t& a_matchingTriangle, std::int32_t& a_matchingEdge) const
		{
			using func_t = bool (*)(const BSNavmesh*, std::uint16_t, std::int32_t, BSNavmesh*&, std::uint16_t&, std::int32_t&);
			static REL::Relocation<func_t> func{ REL::RelocationID(496083, 2301012) };  // VR: tested
			return func(this, a_triangle, a_edge, a_navmesh, a_matchingTriangle, a_matchingEdge);
		}

		// The same for a fast handle: the edge across a_edge in a_matching.
		static bool GetMatchingEdge(const BSFastNavmeshEdgeHandle& a_edge, BSFastNavmeshEdgeHandle& a_matching)
		{
			using func_t = bool (*)(const BSFastNavmeshEdgeHandle&, BSFastNavmeshEdgeHandle&);
			static REL::Relocation<func_t> func{ REL::RelocationID(814326, 2301014) };  // VR: tested
			return func(a_edge, a_matching);
		}

		// The triangle on the other side of a_triangle's edge a_edge, with the navmesh it is in; false at an open edge.
		bool GetMatchingTri(std::uint16_t a_triangle, std::int32_t a_edge, BSTSmartPointer<BSNavmesh>& a_navmesh, std::uint16_t& a_matchingTriangle) const
		{
			using func_t = decltype(&BSNavmesh::GetMatchingTri);
			static REL::Relocation<func_t> func{ REL::RelocationID(523779, 2301007) };  // VR: tested
			return func(this, a_triangle, a_edge, a_navmesh, a_matchingTriangle);
		}

		// The extra information type of an edge, kInvalid for an edge without any.
		[[nodiscard]] static EDGE_EXTRA_INFO_TYPE GetEdgeType(const BSFastNavmeshEdgeHandle& a_edge)
		{
			using func_t = decltype(&BSNavmesh::GetEdgeType);
			static REL::Relocation<func_t> func{ REL::RelocationID(81954, 2301016) };  // VR: tested
			return func(a_edge);
		}

		// The index into coverArray of the cover on a_triangle's edge a_edge.
		[[nodiscard]] std::uint16_t GetCoverIndexForEdge(std::uint16_t a_triangle, std::int32_t a_edge) const
		{
			using func_t = decltype(&BSNavmesh::GetCoverIndexForEdge);
			static REL::Relocation<func_t> func{ REL::RelocationID(405868, 2300996) };  // VR: checked
			return func(this, a_triangle, a_edge);
		}

		// False on a navmesh without obstacles; else whether a_coverIndex is at or past the count the first obstacle's undo
		// data keeps at +30.
		[[nodiscard]] bool IsCoverEdgeDynamic(std::uint16_t a_coverIndex) const
		{
			using func_t = decltype(&BSNavmesh::IsCoverEdgeDynamic);
			static REL::Relocation<func_t> func{ REL::RelocationID(910541, 2301001) };  // VR: checked
			return func(this, a_coverIndex);
		}

		// The triangles of grid cell a_cell (row * meshGrid.gridSize + column); null past the last cell.
		[[nodiscard]] const BSTArray<std::uint16_t>* GetTrianglesForGridCell(std::uint32_t a_cell) const
		{
			using func_t = decltype(&BSNavmesh::GetTrianglesForGridCell);
			static REL::Relocation<func_t> func{ REL::RelocationID(1415199, 2301083) };  // VR: tested
			return func(this, a_cell);
		}

		// The engine's AddVertex: appends a_vertex to vertices and returns its index.
		std::uint16_t AddVertex(const BSNavmeshVertex& a_vertex)
		{
			using func_t = decltype(&BSNavmesh::AddVertex);
			static REL::Relocation<func_t> func{ REL::RelocationID(1106046, 2300983) };  // VR: tested
			return func(this, a_vertex);
		}

		// The engine's AddTriangle: appends a_triangle to triangles and returns its index.
		std::uint16_t AddTriangle(const BSNavmeshTriangle& a_triangle)
		{
			using func_t = decltype(&BSNavmesh::AddTriangle);
			static REL::Relocation<func_t> func{ REL::RelocationID(135319, 2300984) };  // VR: tested
			return func(this, a_triangle);
		}

		/**
		 * Puts cover a_coverIndex on a_triangle's edge a_edge: sets the edge's cover flag in the triangle and maps
		 * the edge (a_triangle << 2 | a_edge) to it in coverMap. Does nothing for a triangle index of 0x4000 or more.
		 */
		void AddCoverToEdge(std::uint16_t a_triangle, std::int32_t a_edge, std::uint16_t a_coverIndex)
		{
			using func_t = decltype(&BSNavmesh::AddCoverToEdge);
			static REL::Relocation<func_t> func{ REL::RelocationID(181443, 2300993) };  // VR: tested
			return func(this, a_triangle, a_edge, a_coverIndex);
		}

		// The engine's BreakTriangleOnEdge; the arguments' meaning beyond their types is unproven. Gives 2.
		std::int32_t BreakTriangleOnEdge(std::uint16_t a_triangle, std::int32_t a_edge, std::uint16_t a_cutVertIndex)
		{
			using func_t = decltype(&BSNavmesh::BreakTriangleOnEdge);
			static REL::Relocation<func_t> func{ REL::RelocationID(719764, 2300988) };  // VR: tested
			return func(this, a_triangle, a_edge, a_cutVertIndex);
		}

		// Empties precuts (activePrecuts stays). 1.10.984 and later also free each precut's triangle array; 1.10.163 and VR
		// leave the arrays allocated.
		void ClearPrecuts()
		{
			using func_t = decltype(&BSNavmesh::ClearPrecuts);
			static REL::Relocation<func_t> func{ REL::RelocationID(1582257, 2301093) };  // VR: tested
			return func(this);
		}

		/**
		 * Gives a_target a_source's settings: a_target's flags keep only bit 11 and take a_source's bits 13-15; height and
		 * traversalFlags are copied, and a_target joins every precut a_source is in.
		 */
		void CloneTriangleSettings(std::uint16_t a_source, std::uint16_t a_target)
		{
			using func_t = decltype(&BSNavmesh::CloneTriangleSettings);
			static REL::Relocation<func_t> func{ REL::RelocationID(780845, 2301028) };  // VR: tested
			return func(this, a_source, a_target);
		}

		// The engine's CreateGrid: builds meshGrid from the vertices and triangles.
		void CreateGrid()
		{
			using func_t = decltype(&BSNavmesh::CreateGrid);
			static REL::Relocation<func_t> func{ REL::RelocationID(725967, 2301031) };  // VR: tested
			return func(this);
		}

		/**
		 * Removes extraEdgeInfo[a_index]: the triangle edges that used it lose their extra-info flag, and those that
		 * used the entry moved into its place are pointed at a_index.
		 */
		void DeleteExtraEdgeInfo(std::uint16_t a_index)
		{
			using func_t = decltype(&BSNavmesh::DeleteExtraEdgeInfo);
			static REL::Relocation<func_t> func{ REL::RelocationID(881234, 2300981) };  // VR: tested
			return func(this, a_index);
		}

		/**
		 * The open edge (one without a neighbouring triangle) whose midpoint is nearest a_location across, within
		 * a_maxDistance and a height window around a_location.z (a_flipForStartNode swaps the window's spans above and below), in
		 * a_triangle and a_edge. False when there is none.
		 */
		bool FindClosestOpenEdgeForLocation(const NiPoint3& a_location, float a_maxDistance, std::uint16_t* a_triangle, std::int32_t* a_edge, bool a_flipForStartNode) const
		{
			using func_t = decltype(&BSNavmesh::FindClosestOpenEdgeForLocation);
			static REL::Relocation<func_t> func{ REL::RelocationID(1349217, 2301044) };  // VR: tested
			return func(this, a_location, a_maxDistance, a_triangle, a_edge, a_flipForStartNode);
		}

		/**
		 * The edge (0 to 2) of a_triangle through which the segment from a_start to a_end leaves it, with the crossing
		 * in a_exit; -1 when a_end is inside the triangle. When no edge crosses, the nearest corner stands in.
		 */
		[[nodiscard]] std::int32_t FindExitEdge(std::uint16_t a_triangle, const NiPoint3& a_start, const NiPoint3& a_end, NiPoint3& a_exit) const
		{
			using func_t = decltype(&BSNavmesh::FindExitEdge);
			static REL::Relocation<func_t> func{ REL::RelocationID(155729, 2301060) };  // VR: tested
			return func(this, a_triangle, a_start, a_end, a_exit);
		}

		/**
		 * The triangle (key >> 2) and edge of the coverMap key that maps to cover a_coverIndex; false when none does.
		 * The engine takes the edge as key & 2, so edge 1 comes back as 0.
		 */
		bool GetEdgeForCoverEdge(std::uint16_t a_coverIndex, std::uint16_t& a_triangle, std::int32_t& a_edge) const
		{
			using func_t = decltype(&BSNavmesh::GetEdgeForCoverEdge);
			static REL::Relocation<func_t> func{ REL::RelocationID(565124, 2300998) };  // VR: tested
			return func(this, a_coverIndex, a_triangle, a_edge);
		}

		/**
		 * The obstacle triangleToObstacleMap gives a_triangle, in a_obstacle; false when there is none. Only for a
		 * navmesh with obstacles: the engine reads the map without checking it is there.
		 */
		bool GetObstacleForTriangle(std::uint16_t a_triangle, NiPointer<BSNavmeshObstacleData>& a_obstacle) const
		{
			using func_t = decltype(&BSNavmesh::GetObstacleForTriangle);
			static REL::Relocation<func_t> func{ REL::RelocationID(1539333, 2301077) };  // VR: tested
			return func(this, a_triangle, a_obstacle);
		}

		// Maps a_triangle's edge a_edge to a_otherTriangle's edge a_otherEdge in portalSwaps (keys triangle << 2 | edge).
		void SetPortalSwap(std::uint16_t a_triangle, std::int32_t a_edge, std::uint16_t a_otherTriangle, std::int32_t a_otherEdge)
		{
			using func_t = decltype(&BSNavmesh::SetPortalSwap);
			static REL::Relocation<func_t> func{ REL::RelocationID(1112798, 2301098) };  // VR: tested
			return func(this, a_triangle, a_edge, a_otherTriangle, a_otherEdge);
		}

		/**
		 * The triangle a_handle names, null when its navmesh isn't loaded or the index is past its triangles.
		 */
		[[nodiscard]] static BSNavmeshTriangle* GetTriangle(const BSNavmeshTriHandle& a_handle)
		{
			using func_t = decltype(&BSNavmesh::GetTriangle);
			static REL::Relocation<func_t> func{ REL::RelocationID(1426860, 2300979) };  // VR: tested
			return func(a_handle);
		}

		/**
		 * The two vertices of a_triangle's edge a_edge (0 to 2): corner a_edge and the next one.
		 */
		[[nodiscard]] BSNavmeshEdge GetEdge(std::uint16_t a_triangle, std::int32_t a_edge) const
		{
			// a member function returns even a 4-byte struct through a place the caller gives (VR 0x2538C70 writes [rdx]),
			// which REL's call of a trivial 4-byte result doesn't pass
			BSNavmeshEdge result;
			using func_t = BSNavmeshEdge* (*)(const BSNavmesh*, BSNavmeshEdge*, std::uint16_t, std::int32_t);
			static REL::Relocation<func_t> func{ REL::RelocationID(551500, 2301003) };  // VR: tested
			func(this, &result, a_triangle, a_edge);
			return result;
		}

		/**
		 * The three corners of a_triangle, as pointers into vertices.
		 */
		void GetTriangleVertices(std::uint16_t a_triangle, BSNavmeshVertex*& a_first, BSNavmeshVertex*& a_second, BSNavmeshVertex*& a_third)
		{
			using func_t = decltype(&BSNavmesh::GetTriangleVertices);
			static REL::Relocation<func_t> func{ REL::RelocationID(4860, 2301006) };  // VR: tested
			return func(this, a_triangle, a_first, a_second, a_third);
		}

		/**
		 * The index into doorPortals of the first portal a_triangle owns; -1 when it owns none.
		 */
		[[nodiscard]] std::int32_t GetDoorPortalArrayIndex(std::uint16_t a_triangle) const
		{
			using func_t = decltype(&BSNavmesh::GetDoorPortalArrayIndex);
			static REL::Relocation<func_t> func{ REL::RelocationID(68249, 2301019) };  // VR: tested
			return func(this, a_triangle);
		}

		/**
		 * meshGrid.gridSize squared.
		 */
		[[nodiscard]] std::uint32_t GetGridCellCount() const
		{
			using func_t = decltype(&BSNavmesh::GetGridCellCount);
			static REL::Relocation<func_t> func{ REL::RelocationID(976517, 2301082) };  // VR: tested
			return func(this);
		}

		/**
		 * Whether a triangle is under a_location, through BSPathing's default filter.
		 */
		[[nodiscard]] bool IsPointInsideNavmesh(const NiPoint3& a_location) const
		{
			using func_t = decltype(&BSNavmesh::IsPointInsideNavmesh);
			static REL::Relocation<func_t> func{ REL::RelocationID(510199, 2301046) };  // VR: tested
			return func(this, a_location);
		}

		/**
		 * The height of the navmesh at a_location in a_z: the plane of the first triangle of a_location's grid cell that
		 * a_location is over and a_filter takes. False when none is.
		 */
		bool ComputeNavMeshZForLocation(const NiPoint3& a_location, FindTriangleForLocationFilter& a_filter, float& a_z) const
		{
			using func_t = bool (*)(const BSNavmesh*, const NiPoint3&, FindTriangleForLocationFilter&, float&);
			static REL::Relocation<func_t> func{ REL::RelocationID(1253277, 2301052) };  // VR: tested
			return func(this, a_location, a_filter, a_z);
		}

		/**
		 * The same through a FindTriangleForLocationFilterCheckDeltaZ of a_maxAbove and a_maxBelow.
		 */
		bool ComputeNavMeshZForLocation(const NiPoint3& a_location, float a_maxAbove, float a_maxBelow, float& a_z) const
		{
			using func_t = bool (*)(const BSNavmesh*, const NiPoint3&, float, float, float&);
			static REL::Relocation<func_t> func{ REL::RelocationID(1080364, 2301051) };  // VR: tested
			return func(this, a_location, a_maxAbove, a_maxBelow, a_z);
		}

		/**
		 * Up to 8 tries at a random point within a_radius of a_center in x and y that a triangle is under (BSPathing's
		 * default filter); the one found, moved off the edges by MoveAwayFromEdge, goes in a_point. False when all miss.
		 */
		bool FindRandomPointWithinRadius(const NiPoint3& a_center, float a_radius, NiPoint3* a_point) const
		{
			using func_t = decltype(&BSNavmesh::FindRandomPointWithinRadius);
			static REL::Relocation<func_t> func{ REL::RelocationID(413685, 2301054) };  // VR: tested
			return func(this, a_center, a_radius, a_point);
		}

		/**
		 * The same with the tries on the circle of a_radius around a_center.
		 */
		bool FindRandomPointAroundRadius(const NiPoint3& a_center, float a_radius, NiPoint3* a_point) const
		{
			using func_t = decltype(&BSNavmesh::FindRandomPointAroundRadius);
			static REL::Relocation<func_t> func{ REL::VariantID(1492009, 2301053, 0x253D680) };  // VR: tested
			return func(this, a_center, a_radius, a_point);
		}

		/**
		 * The engine's MoveAwayFromEdge: a_location moved off the edges of the triangle under it (BSPathing's default
		 * filter) by a_distance; how it picks the direction is not mapped.
		 */
		[[nodiscard]] NiPoint3 MoveAwayFromEdge(const NiPoint3& a_location, float a_distance) const
		{
			using func_t = decltype(&BSNavmesh::MoveAwayFromEdge);
			static REL::Relocation<func_t> func{ REL::RelocationID(1184433, 2301055) };  // VR: tested
			return func(this, a_location, a_distance);
		}

		/**
		 * The first edge of a_triangle other than a_skipEdge that the segment a_start to a_end crosses in x and y, with
		 * the crossing in a_crossing; -1 when none does.
		 */
		[[nodiscard]] std::int32_t FindInterectingEdge(std::uint16_t a_triangle, std::int32_t a_skipEdge, const NiPoint2& a_start, const NiPoint2& a_end, NiPoint2* a_crossing) const
		{
			using func_t = decltype(&BSNavmesh::FindInterectingEdge);
			static REL::Relocation<func_t> func{ REL::RelocationID(528690, 2301059) };  // VR: tested
			return func(this, a_triangle, a_skipEdge, a_start, a_end, a_crossing);
		}

		/**
		 * The engine's FindIntersectingEdgeFast: an edge of a_triangle other than a_skipEdge that the segment a_start to
		 * a_end crosses; -1 when none does.
		 */
		[[nodiscard]] std::int32_t FindIntersectingEdgeFast(std::uint16_t a_triangle, std::int32_t a_skipEdge, const NiPoint3& a_start, const NiPoint3& a_end) const
		{
			using func_t = decltype(&BSNavmesh::FindIntersectingEdgeFast);
			static REL::Relocation<func_t> func{ REL::VariantID(1323377, 2301062, 0x253EB70) };  // VR: verified
			return func(this, a_triangle, a_skipEdge, a_start, a_end);
		}

		/**
		 * Whether the segment a_start to a_end crosses a_triangle's edge a_edge in x and y.
		 */
		[[nodiscard]] bool DoesSegmentCrossEdge(std::uint16_t a_triangle, std::int32_t a_edge, const NiPoint2& a_start, const NiPoint2& a_end) const
		{
			using func_t = decltype(&BSNavmesh::DoesSegmentCrossEdge);
			static REL::Relocation<func_t> func{ REL::VariantID(695653, 2301065, 0x253F3B0) };  // VR: tested
			return func(this, a_triangle, a_edge, a_start, a_end);
		}

		/**
		 * The centre of the circle through a_triangle's corners, in x and y.
		 */
		[[nodiscard]] NiPoint3 GetCircumCenter(std::uint16_t a_triangle) const
		{
			using func_t = decltype(&BSNavmesh::GetCircumCenter);
			static REL::Relocation<func_t> func{ REL::RelocationID(650972, 2301036) };  // VR: tested
			return func(this, a_triangle);
		}

		/**
		 * The same in a_center, with its z 0.
		 */
		void GetCircumCenter2D(std::uint16_t a_triangle, NiPoint3& a_center) const
		{
			using func_t = decltype(&BSNavmesh::GetCircumCenter2D);
			static REL::Relocation<func_t> func{ REL::RelocationID(982300, 2301037) };  // VR: tested
			return func(this, a_triangle, a_center);
		}

		/**
		 * The engine's GetClosestVertex: a point of a_triangle measured against a_otherTriangle's circumcentre; the
		 * rule it picks by is not mapped.
		 */
		[[nodiscard]] NiPoint3 GetClosestVertex(std::uint16_t a_triangle, std::uint16_t a_otherTriangle) const
		{
			using func_t = decltype(&BSNavmesh::GetClosestVertex);
			static REL::Relocation<func_t> func{ REL::VariantID(703242, 2301038, 0x253C0C0) };  // VR: checked
			return func(this, a_triangle, a_otherTriangle);
		}

		/**
		 * The box of the triangles' corners; false for a navmesh without triangles.
		 */
		bool ComputeGeometricBounds(NiPoint3& a_min, NiPoint3& a_max) const
		{
			using func_t = decltype(&BSNavmesh::ComputeGeometricBounds);
			static REL::Relocation<func_t> func{ REL::VariantID(1098695, 2301030, 0x253A790) };  // VR: tested
			return func(this, a_min, a_max);
		}

		/**
		 * The engine's logical box of the triangles, which reads their heights as well as their corners; false for a
		 * navmesh without triangles.
		 */
		bool ComputeLogicalBounds(NiPoint3& a_min, NiPoint3& a_max) const
		{
			using func_t = decltype(&BSNavmesh::ComputeLogicalBounds);
			static REL::Relocation<func_t> func{ REL::RelocationID(62085, 2301029) };  // VR: tested
			return func(this, a_min, a_max);
		}

		/**
		 * Fills a_vertices with the vertices a_triangles' corners use, each once.
		 */
		void GetVerticesForTriangles(const BSScrapArray<std::uint16_t>& a_triangles, BSScrapArray<std::uint16_t>& a_vertices) const
		{
			using func_t = decltype(&BSNavmesh::GetVerticesForTriangles);
			static REL::Relocation<func_t> func{ REL::VariantID(1367350, 2301025, 0x2539FF0) };  // VR: tested
			return func(this, a_triangles, a_vertices);
		}

		/**
		 * Fills a_extraInfos with the extraEdgeInfo indices a_triangles' edges use, each once.
		 */
		void GetExtraEdgeInfoForTriangles(const BSScrapArray<std::uint16_t>& a_triangles, BSScrapArray<std::uint16_t>& a_extraInfos) const
		{
			using func_t = decltype(&BSNavmesh::GetExtraEdgeInfoForTriangles);
			static REL::Relocation<func_t> func{ REL::VariantID(1087839, 2301026, 0x253A140) };  // VR: tested
			return func(this, a_triangles, a_extraInfos);
		}

		/**
		 * Appends to a_edges each triangle edge (as its two vertices) that isn't there yet in either direction.
		 */
		void BuildEdgeList(BSTArray<BSNavmeshEdge>* a_edges) const
		{
			using func_t = decltype(&BSNavmesh::BuildEdgeList);
			static REL::Relocation<func_t> func{ REL::VariantID(317636, 2301056, 0x253E040) };  // VR: tested
			return func(this, a_edges);
		}

		/**
		 * Fills a_triangles (emptied first) with the triangles that have an edge whose portal leads into a_info's
		 * navmesh; false when there are none.
		 */
		bool FindPortalTriangles(const BSNavmeshInfo* a_info, BSScrapArray<std::int32_t>& a_triangles) const
		{
			using func_t = decltype(&BSNavmesh::FindPortalTriangles);
			static REL::Relocation<func_t> func{ REL::RelocationID(344816, 2301023) };  // VR: tested
			return func(this, a_info, a_triangles);
		}

		/**
		 * Whether a triangle edge has a portal that leads into a_info's navmesh.
		 */
		[[nodiscard]] bool HasPortalTriangles(const BSNavmeshInfo& a_info) const
		{
			using func_t = decltype(&BSNavmesh::HasPortalTriangles);
			static REL::Relocation<func_t> func{ REL::RelocationID(1381171, 2301024) };  // VR: tested
			return func(this, a_info);
		}

		/**
		 * Fills a_doors (emptied on the first find) with the doors of closedDoors on a_triangle, each once; false when
		 * there are none.
		 */
		bool GetClosedDoorInfoForTriangle(std::uint16_t a_triangle, BSScrapArray<BSTSmartPointer<BSPathingDoor>>& a_doors) const
		{
			using func_t = decltype(&BSNavmesh::GetClosedDoorInfoForTriangle);
			static REL::Relocation<func_t> func{ REL::RelocationID(1550036, 2301080) };  // VR: tested
			return func(this, a_triangle, a_doors);
		}

		/**
		 * The closed door whose triangle's centre is nearest a_location in x and y within a_radius (and close enough
		 * in z), in a_door, with that centre in a_center; false when there is none.
		 */
		bool GetClosedDoorClosestToPoint(const NiPoint3A& a_location, float a_radius, BSTSmartPointer<BSPathingDoor>& a_door, NiPoint3& a_center) const
		{
			using func_t = decltype(&BSNavmesh::GetClosedDoorClosestToPoint);
			static REL::Relocation<func_t> func{ REL::RelocationID(910991, 2301081) };  // VR: tested
			return func(this, a_location, a_radius, a_door, a_center);
		}

		/**
		 * Whether the obstacle's box, widened by a_padding in x and y, overlaps a_triangle.
		 */
		[[nodiscard]] bool IsTriangleOverlapped(std::uint16_t a_triangle, const NiPointer<BSNavmeshObstacleData>& a_obstacle, const NiPoint3& a_padding) const
		{
			using func_t = decltype(&BSNavmesh::IsTriangleOverlapped);
			static REL::Relocation<func_t> func{ REL::RelocationID(706466, 2301071) };  // VR: tested
			return func(this, a_triangle, a_obstacle, a_padding);
		}

		/**
		 * Fills a_triangles with the triangles the obstacle overlaps (its box widened by a_padding).
		 */
		void GetOverlappedTriangleList(const NiPointer<BSNavmeshObstacleData>& a_obstacle, const NiPoint3& a_padding, BSTArray<std::uint16_t>& a_triangles) const
		{
			using func_t = void (*)(const BSNavmesh*, const NiPointer<BSNavmeshObstacleData>&, const NiPoint3&, BSTArray<std::uint16_t>&);
			static REL::Relocation<func_t> func{ REL::VariantID(609856, 2301072, 0x25401E0) };  // VR: verified
			return func(this, a_obstacle, a_padding, a_triangles);
		}

		/**
		 * The same into a scrap array.
		 */
		void GetOverlappedTriangleList(const NiPointer<BSNavmeshObstacleData>& a_obstacle, const NiPoint3& a_padding, BSScrapArray<std::uint16_t>& a_triangles) const
		{
			using func_t = void (*)(const BSNavmesh*, const NiPointer<BSNavmeshObstacleData>&, const NiPoint3&, BSScrapArray<std::uint16_t>&);
			static REL::Relocation<func_t> func{ REL::RelocationID(19462, 2301115) };  // VR: tested
			return func(this, a_obstacle, a_padding, a_triangles);
		}

		/**
		 * The index into obstacles of the undo data of a_obstacle; -1 when it has none. Not on 1.10.163.
		 */
		[[nodiscard]] std::int32_t GetUndoDataIndexForObstacle(const NiPointer<BSNavmeshObstacleData>& a_obstacle) const
		{
			using func_t = decltype(&BSNavmesh::GetUndoDataIndexForObstacle);
			static REL::Relocation<func_t> func{ REL::VariantID(0, 2301075, 0x2540380) };  // VR: tested
			return func(this, a_obstacle);
		}

		/**
		 * Empties the navmesh: its arrays, maps, grid and precuts.
		 */
		void DoClearNavMesh()
		{
			using func_t = decltype(&BSNavmesh::DoClearNavMesh);
			static REL::Relocation<func_t> func{ REL::RelocationID(843169, 2300978) };  // VR: tested
			return func(this);
		}

		/**
		 * Removes vertices[a_vertex], moving the later ones down and renumbering the triangles' corners.
		 */
		void DeleteVertex(std::uint16_t a_vertex)
		{
			using func_t = decltype(&BSNavmesh::DeleteVertex);
			static REL::Relocation<func_t> func{ REL::RelocationID(190623, 2300980) };  // VR: tested
			return func(this, a_vertex);
		}

		/**
		 * Makes a_triangle's edge a_edge a portal to a_otherTriangle's edge a_otherEdge in a_other, and that edge one back:
		 * an extraEdgeInfo entry on each side the edge points at. Does nothing when a_other is null or this navmesh.
		 */
		void CreatePortal(std::uint16_t a_triangle, std::uint32_t a_edge, BSNavmesh* a_other, std::uint16_t a_otherTriangle, std::uint32_t a_otherEdge)
		{
			using func_t = decltype(&BSNavmesh::CreatePortal);
			static REL::Relocation<func_t> func{ REL::RelocationID(162956, 2300982) };  // VR: tested
			return func(this, a_triangle, a_edge, a_other, a_otherTriangle, a_otherEdge);
		}

		/**
		 * Appends a_info to extraEdgeInfo; its index, -1 when the array can't grow.
		 */
		std::uint32_t AddExtraEdgeInfo(const BSNavmeshEdgeExtraInfo& a_info)
		{
			using func_t = decltype(&BSNavmesh::AddExtraEdgeInfo);
			static REL::Relocation<func_t> func{ REL::VariantID(747092, 2300985, 0x2537540) };  // VR: tested
			return func(this, a_info);
		}

		/**
		 * Appends a_portal to doorPortals; its index, -1 when the array can't grow.
		 */
		std::uint32_t AddDoorPortal(const BSNavmeshTriangleDoorPortal& a_portal)
		{
			using func_t = decltype(&BSNavmesh::AddDoorPortal);
			static REL::Relocation<func_t> func{ REL::VariantID(1358086, 2300986, 0x2537590) };  // VR: tested
			return func(this, a_portal);
		}

		/**
		 * The last vertex within a_tolerance of a_location, else a new one there; its index.
		 */
		std::uint16_t GetOrCreateVertexAt(const NiPoint3& a_location, float a_tolerance)
		{
			using func_t = decltype(&BSNavmesh::GetOrCreateVertexAt);
			static REL::Relocation<func_t> func{ REL::RelocationID(387531, 2300987) };  // VR: tested
			return func(this, a_location, a_tolerance);
		}

		/**
		 * Opens each edge of a triangle that leads to a disabled one (triangleFlags 0x20), except portal edges and the
		 * disabled triangles' own edges. disabledLinks isn't used.
		 */
		void ClearDisabledTriangleLinks()
		{
			using func_t = decltype(&BSNavmesh::ClearDisabledTriangleLinks);
			static REL::Relocation<func_t> func{ REL::RelocationID(222665, 2300990) };  // VR: tested
			return func(this);
		}

		/**
		 * The engine's LinkAdjacentTriangleEdges: sets each triangle's neighbours from the edges the triangles share.
		 */
		void LinkAdjacentTriangleEdges()
		{
			using func_t = decltype(&BSNavmesh::LinkAdjacentTriangleEdges);
			static REL::Relocation<func_t> func{ REL::RelocationID(1179501, 2300991) };  // VR: tested
			return func(this);
		}

		/**
		 * Appends a_edge to coverArray and returns its index, 0xFFFF when the array couldn't grow.
		 */
		std::uint16_t AddCoverEdge(const BSNavmeshCoverEdge& a_edge)
		{
			using func_t = decltype(&BSNavmesh::AddCoverEdge);
			static REL::Relocation<func_t> func{ REL::RelocationID(274545, 2300992) };  // VR: tested
			return func(this, a_edge);
		}

		/**
		 * Takes the cover off a_triangle's edge a_edge: its cover flag in the triangle and its coverMap entry.
		 */
		void RemoveCoverFromEdge(std::uint16_t a_triangle, std::int32_t a_edge)
		{
			using func_t = decltype(&BSNavmesh::RemoveCoverFromEdge);
			static REL::Relocation<func_t> func{ REL::RelocationID(1577173, 2300994) };  // VR: tested
			return func(this, a_triangle, a_edge);
		}

		/**
		 * The same for all three edges of a_triangle.
		 */
		void RemoveCoverFromTriangle(std::uint16_t a_triangle)
		{
			using func_t = decltype(&BSNavmesh::RemoveCoverFromTriangle);
			static REL::Relocation<func_t> func{ REL::RelocationID(1563520, 2300995) };  // VR: tested
			return func(this, a_triangle);
		}

		/**
		 * The engine's FlipTriangle: reverses a_triangle's winding, with its neighbours and edge data.
		 */
		void FlipTriangle(std::uint16_t a_triangle)
		{
			using func_t = decltype(&BSNavmesh::FlipTriangle);
			static REL::Relocation<func_t> func{ REL::RelocationID(1513167, 2301027) };  // VR: verified
			return func(this, a_triangle);
		}

		/**
		 * Adds triangles a_first to a_last to the grid cells they cover; false when a_first is past a_last.
		 */
		bool AddTrianglesToGrid(std::uint16_t a_first, std::uint16_t a_last)
		{
			using func_t = decltype(&BSNavmesh::AddTrianglesToGrid);
			static REL::Relocation<func_t> func{ REL::RelocationID(774800, 2301032) };  // VR: tested
			return func(this, a_first, a_last);
		}

		/**
		 * Takes triangles a_first to a_last out of the grid cells' lists.
		 */
		bool RemoveTrianglesFromGrid(std::uint16_t a_first, std::uint16_t a_last)
		{
			using func_t = decltype(&BSNavmesh::RemoveTrianglesFromGrid);
			static REL::Relocation<func_t> func{ REL::RelocationID(985334, 2301033) };  // VR: tested
			return func(this, a_first, a_last);
		}

		/**
		 * Gives a_triangle's edge a_edge an extraEdgeInfo entry (its own, else a new one) with its portal cleared
		 * (mesh 0, triangle 0xFFFF, edge 3); the entry.
		 */
		BSNavmeshEdgeExtraInfo* SetEmptyEdgeExtraInfo(std::uint16_t a_triangle, std::int32_t a_edge)
		{
			using func_t = decltype(&BSNavmesh::SetEmptyEdgeExtraInfo);
			static REL::Relocation<func_t> func{ REL::VariantID(476499, 2301057, 0x253E1A0) };  // VR: tested
			return func(this, a_triangle, a_edge);
		}

		/**
		 * Cuts the obstacle into the navmesh (BSNavmeshObstacleCutter); false when it can't.
		 */
		bool AddObstacle(NiPointer<BSNavmeshObstacleData>& a_obstacle)
		{
			using func_t = decltype(&BSNavmesh::AddObstacle);
			static REL::Relocation<func_t> func{ REL::VariantID(1213820, 2301066, 0x253F470) };  // VR: verified
			return func(this, a_obstacle);
		}

		/**
		 * Undoes the cut of obstacles[a_index] and drops its undo data. a_updateState is handed to the cutter.
		 */
		bool RemoveObstacle(std::uint32_t a_index, bool a_updateState)
		{
			using func_t = decltype(&BSNavmesh::RemoveObstacle);
			static REL::Relocation<func_t> func{ REL::RelocationID(494868, 2301068) };  // VR: tested
			return func(this, a_index, a_updateState);
		}

		/**
		 * RemoveObstacle for every obstacle, with a_updateState.
		 */
		void ClearAllObstacles(bool a_updateState)
		{
			using func_t = decltype(&BSNavmesh::ClearAllObstacles);
			static REL::Relocation<func_t> func{ REL::RelocationID(1424299, 2301069) };  // VR: tested
			return func(this, a_updateState);
		}

		/**
		 * Appends a_undoData to obstacles.
		 */
		void AddObstacleUndoData(BSNavmeshObstacleUndoData* a_undoData)
		{
			using func_t = decltype(&BSNavmesh::AddObstacleUndoData);
			static REL::Relocation<func_t> func{ REL::RelocationID(1048479, 2301073) };  // VR: tested
			return func(this, a_undoData);
		}

		/**
		 * Adds a_door to closedDoors on each triangle a_obstacle overlaps (once per triangle) and sets bit 3 of those
		 * triangles' traversalFlags. a_obstacle is read at once: it must not be null.
		 */
		bool AddClosedDoor(const BSTSmartPointer<BSPathingDoor>& a_door, const NiPointer<BSNavmeshObstacleData>& a_obstacle)
		{
			using func_t = decltype(&BSNavmesh::AddClosedDoor);
			static REL::Relocation<func_t> func{ REL::VariantID(1007085, 2301078, 0x2540550) };  // VR: tested
			return func(this, a_door, a_obstacle);
		}

		/**
		 * Empties closedDoors, releasing its doors, and clears bit 3 of every triangle's traversalFlags.
		 */
		void ClearAllClosedDoors()
		{
			using func_t = decltype(&BSNavmesh::ClearAllClosedDoors);
			static REL::Relocation<func_t> func{ REL::RelocationID(1065184, 2301070) };  // VR: tested
			return func(this);
		}

		/**
		 * Reads the navmesh from a_src: its arrays, cover, grid, parent cell and waypoints.
		 */
		void Read(BSPathingStreamRead& a_src)
		{
			using func_t = decltype(&BSNavmesh::Read);
			static REL::Relocation<func_t> func{ REL::RelocationID(1011272, 2301021) };  // VR: tested
			return func(this, a_src);
		}

		/**
		 * Turns the numeric IDs read into pointers through a_visitor: parentCell's first (its FixupNumericID), then the
		 * edge portals' and the door portals'. The navmesh needs a parentCell, and each door portal a door.
		 */
		void FixupNumericIDs(BSPathingNumericIDVisitor& a_visitor)
		{
			using func_t = decltype(&BSNavmesh::FixupNumericIDs);
			static REL::Relocation<func_t> func{ REL::VariantID(265480, 2301022, 0x2539CA0) };  // VR: tested
			return func(this, a_visitor);
		}

		/**
		 * Writes the navmesh to a_dst, as Read reads it: the version, the parent cell, its arrays (each count first),
		 * cover, waypoints and grid.
		 */
		void Write(BSPathingStreamWrite& a_dst) const
		{
			using func_t = decltype(&BSNavmesh::Write);
			static REL::Relocation<func_t> func{ REL::VariantID(240943, 2301020, 0x2539770) };  // VR: tested
			return func(this, a_dst);
		}

		/**
		 * Closes the way over an edge of a triangle to the navmesh next to it.
		 */
		void DisablePortal(std::uint16_t a_triangle, std::int32_t a_edge)
		{
			using func_t = decltype(&BSNavmesh::DisablePortal);
			static REL::Relocation<func_t> func{ REL::RelocationID(394201, 2301100) };  // VR: tested
			return func(this, a_triangle, a_edge);
		}

		/**
		 * Opens the way DisablePortal closed.
		 */
		void ReenablePortal(std::uint16_t a_triangle, std::int32_t a_edge)
		{
			using func_t = decltype(&BSNavmesh::ReenablePortal);
			static REL::Relocation<func_t> func{ REL::RelocationID(128258, 2301101) };  // VR: tested
			return func(this, a_triangle, a_edge);
		}

		/**
		 * An angle as its cosine and sine.
		 */
		struct AngleSinCos
		{
		public:
			// members
			float cos;  // 0
			float sin;  // 4
		};
		static_assert(sizeof(AngleSinCos) == 0x8);

		/**
		 * What FindNextSphereIntersectingEdge found.
		 */
		struct SphereEdgeResult
		{
		public:
			// members
			std::uint32_t type;   // 00 - 0 for nothing
			std::int32_t  edge;   // 04 - 0 to 2, the triangle's
			AngleSinCos   angle;  // 08 - where on the circle
		};
		static_assert(sizeof(SphereEdgeResult) == 0x10);

		/**
		 * The edge of a triangle a line leaves it by, apart from the one it came in by. The engine's name has the
		 * misspelling.
		 */
		void FindInterectingEdge2(BSNavMeshInternal::FIEResult& a_result, std::uint16_t a_triangle, std::int32_t a_edge, const NiPoint3& a_from, const NiPoint3& a_to)
		{
			using func_t = decltype(&BSNavmesh::FindInterectingEdge2);
			static REL::Relocation<func_t> func{ REL::RelocationID(553284, 2301061) };  // VR: checked
			return func(this, a_result, a_triangle, a_edge, a_from, a_to);
		}

		/**
		 * Goes around a circle from one of a triangle's edges to the next edge the circle cuts. a_direction is 0 for
		 * clockwise, 1 for the other way.
		 */
		void FindNextSphereIntersectingEdge(SphereEdgeResult& a_result, std::uint16_t a_triangle, std::int32_t a_fromEdge, const AngleSinCos& a_fromAngle, std::uint32_t a_direction, const NiBound& a_circle)
		{
			using func_t = decltype(&BSNavmesh::FindNextSphereIntersectingEdge);
			static REL::Relocation<func_t> func{ REL::RelocationID(1468980, 2301063) };  // VR: checked
			return func(this, a_result, a_triangle, a_fromEdge, a_fromAngle, a_direction, a_circle);
		}

		// members
		BSTArray<BSNavmeshVertex>                                    vertices;               // 010
		BSTArray<BSNavmeshTriangle>                                  triangles;              // 028
		BSTArray<BSNavmeshEdgeExtraInfo>                             extraEdgeInfo;          // 040
		BSTArray<BSNavmeshTriangleDoorPortal>                        doorPortals;            // 058
		BSTArray<BSNavmeshClosedDoorInfo>                            closedDoors;            // 070
		BSTArray<BSNavmeshCoverEdge>                                 coverArray;             // 088
		BSTHashMap<std::uint16_t, std::uint16_t>                     coverMap;               // 0A0
		BSNavmeshGrid                                                meshGrid;               // 0D0
		BSTArray<NiPointer<BSNavmeshObstacleUndoData>>               obstacles;              // 100
		BSTHashMap<std::uint16_t, NiPointer<BSNavmeshObstacleData>>* triangleToObstacleMap;  // 118
		BSTArray<std::uint16_t>                                      obstaclePOVs;           // 120
		BSTHashMap<std::uint32_t, BSTArray<std::uint16_t>*>          precuts;                // 138
		BSTSet<std::uint32_t>                                        activePrecuts;          // 168
		BSTHashMap<std::uint32_t, std::uint32_t>                     portalSwaps;            // 198
		BSTArray<BSNavmesh::DisabledLink>                            disabledLinks;          // 1C8
		BSTSmartPointer<BSPathingCell>                               parentCell;             // 1E0
		BSNavmeshInfo*                                               navmeshInfo;            // 1E8
		BSTArray<BSNavmeshWaypoint>                                  waypoints;              // 1F0
	};
	static_assert(sizeof(BSNavmesh) == 0x208);

	class __declspec(novtable) NavMesh :
		public TESForm,       // 00
		public TESChildCell,  // 20
		public BSNavmesh      // 28
	{
	public:
		static constexpr auto RTTI{ RTTI::NavMesh };
		static constexpr auto VTABLE{ VTABLE::NavMesh };
		static constexpr auto FORM_ID{ ENUM_FORM_ID::kNAVM };

		// add
		virtual void Save() { return; }                                                 // 4A
		virtual bool SavesBefore([[maybe_unused]] FORM* a_groupFORM) { return false; }  // 4B
		virtual bool SavesBefore([[maybe_unused]] TESForm* a_form) { return false; }    // 4C
		virtual bool ProcessBeforeSave() { return false; }                              // 4D
	};
	static_assert(sizeof(NavMesh) == 0x230);

	class DynamicNavmesh
	{
	public:
		/**
		 * A precut of a workshop object, to switch on or off. 0x80 bytes.
		 */
		struct PrecutActivationRecord;

		/**
		 * An object that cuts the navmesh, or stops to. 0xC0 bytes.
		 */
		struct OperationRecord;

		class BuildThread;
		static DynamicNavmesh* GetSingleton()
		{
			REL::Relocation<DynamicNavmesh**> singleton{ REL::RelocationID(908540, 2690147, 908540, 4797436) };
			return *singleton;
		}

		void ForceUpdate()
		{
			using func_t = decltype(&DynamicNavmesh::ForceUpdate);
			static REL::Relocation<func_t> func{ REL::RelocationID(854653, 2301428) };
			return func(this);
		}

		// members
		std::uint64_t                    unk00;                  // 00
		BSTArray<PrecutActivationRecord> precutToggles;          // 08
		BSTArray<std::uint32_t>          newNavmeshesToPrecut;   // 20 - form IDs
		std::uint8_t                     activePrecutIDs[0x30];  // 38 - a hash set
		BSTArray<OperationRecord>        operations;             // 68
		BSSpinLock                       updatePrecutLock;       // 80
		BSSpinLock                       updateOperationsLock;   // 88
		BuildThread*                     buildThread;            // 90
		float                            lastModificationTime;   // 98
		bool                             needsBuild;             // 9C
		bool                             waitingForPathManager;  // 9D
	};

	/**
	 * A BSThread of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) DynamicNavmesh::BuildThread :
		public BSThread  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::DynamicNavmesh__BuildThread };
		static constexpr auto VTABLE{ VTABLE::DynamicNavmesh__BuildThread };

		// members
		std::uint8_t unk50[0x68];  // 50
	};
	static_assert(sizeof(DynamicNavmesh::BuildThread) == 0xB8);
}
