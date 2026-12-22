#pragma once

#include "RE/Bethesda/BSTArray.h"
#include "RE/Bethesda/BSTHashMap.h"
#include "RE/Bethesda/BSTSmartPointer.h"
#include "RE/Bethesda/FormComponents.h"
#include "RE/Bethesda/TESForms.h"
#include "RE/NetImmerse/NiPoint.h"
#include "RE/NetImmerse/NiSmartPointer.h"

namespace RE
{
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
	class FindTriangleForLocationFilter;

	struct FORM;

	struct BSNavmeshVertex
	{
	public:
		// members
		NiPoint3 location;  // 0
	};
	static_assert(sizeof(BSNavmeshVertex) == 0xC);

	struct BSNavmeshTriangle
	{
	public:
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
		// members
		REX::EnumSet<EDGE_EXTRA_INFO_TYPE, std::int32_t> type;    // 0
		BSNavmeshTriangleEdgePortal                      portal;  // 4
	};
	static_assert(sizeof(BSNavmeshEdgeExtraInfo) == 0xC);

	struct BSNavmeshTriangleDoorPortal
	{
	public:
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
		std::uint16_t                  iriangleIndex;  // 08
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
		// members
		NiPoint3      position;       // 00
		std::uint16_t triangleIndex;  // 0C
		std::uint32_t flags;          // 10
	};
	static_assert(sizeof(BSNavmeshWaypoint) == 0x14);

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
			static REL::Relocation<func_t> func{ REL::RelocationID(22035, 2301039) };  // VR: tested
			return func(this, a_location);
		}

		// The triangle a_location is over that a_filter takes, the nearest in z of those its grid cell lists; 0xFFFF when
		// there is none.
		[[nodiscard]] std::uint16_t FindTriangleForLocation(const NiPoint3& a_location, FindTriangleForLocationFilter& a_filter) const
		{
			using func_t = std::uint16_t (*)(const BSNavmesh*, const NiPoint3&, FindTriangleForLocationFilter&);
			static REL::Relocation<func_t> func{ REL::RelocationID(1338526, 2301040) };  // VR: tested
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
			static REL::Relocation<func_t> func{ REL::RelocationID(364617, 2301005) };  // VR: tested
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
			static REL::Relocation<func_t> func{ REL::RelocationID(405868, 2300996) };  // VR: tested
			return func(this, a_triangle, a_edge);
		}

		// False on a navmesh without obstacles; else whether a_coverIndex is at or past the count the first obstacle's undo
		// data keeps at +30.
		[[nodiscard]] bool IsCoverEdgeDynamic(std::uint16_t a_coverIndex) const
		{
			using func_t = decltype(&BSNavmesh::IsCoverEdgeDynamic);
			static REL::Relocation<func_t> func{ REL::RelocationID(910541, 2301001) };  // VR: tested
			return func(this, a_coverIndex);
		}

		// The triangles of grid cell a_cell (row * meshGrid.gridSize + column); null past the last cell.
		[[nodiscard]] const BSTArray<std::uint16_t>* GetTrianglesForGridCell(std::uint32_t a_cell) const
		{
			using func_t = decltype(&BSNavmesh::GetTrianglesForGridCell);
			static REL::Relocation<func_t> func{ REL::RelocationID(1415199, 2301083) };  // VR: tested
			return func(this, a_cell);
		}

		// The engine's AddVertex: appends a_vertex to vertices.
		void AddVertex(const BSNavmeshVertex& a_vertex)
		{
			using func_t = decltype(&BSNavmesh::AddVertex);
			static REL::Relocation<func_t> func{ REL::RelocationID(1106046, 2300983) };  // VR: checked
			return func(this, a_vertex);
		}

		// The engine's AddTriangle: appends a_triangle to triangles.
		void AddTriangle(const BSNavmeshTriangle& a_triangle)
		{
			using func_t = decltype(&BSNavmesh::AddTriangle);
			static REL::Relocation<func_t> func{ REL::RelocationID(135319, 2300984) };  // VR: checked
			return func(this, a_triangle);
		}

		/**
		 * Puts cover a_coverIndex on a_triangle's edge a_edge: sets the edge's cover flag in the triangle and maps
		 * the edge (a_triangle << 2 | a_edge) to it in coverMap. Does nothing for a triangle index of 0x4000 or more.
		 */
		void AddCoverToEdge(std::uint16_t a_triangle, std::int32_t a_edge, std::uint16_t a_coverIndex)
		{
			using func_t = decltype(&BSNavmesh::AddCoverToEdge);
			static REL::Relocation<func_t> func{ REL::RelocationID(181443, 2300993) };  // VR: checked
			return func(this, a_triangle, a_edge, a_coverIndex);
		}

		// The engine's BreakTriangleOnEdge; the arguments' meaning beyond their types is unproven. Gives 2.
		std::int32_t BreakTriangleOnEdge(std::uint16_t a_triangle, std::int32_t a_edge, std::uint16_t a_unk)
		{
			using func_t = decltype(&BSNavmesh::BreakTriangleOnEdge);
			static REL::Relocation<func_t> func{ REL::RelocationID(719764, 2300988) };  // VR: checked
			return func(this, a_triangle, a_edge, a_unk);
		}

		// Empties precuts, freeing each precut's triangle array.
		void ClearPrecuts()
		{
			using func_t = decltype(&BSNavmesh::ClearPrecuts);
			static REL::Relocation<func_t> func{ REL::RelocationID(1582257, 2301093) };  // VR: checked
			return func(this);
		}

		/**
		 * Gives a_target a_source's settings: its flags but bit 11 are cleared, then a_source's flags, traversal and
		 * height are copied over.
		 */
		void CloneTriangleSettings(std::uint16_t a_source, std::uint16_t a_target)
		{
			using func_t = decltype(&BSNavmesh::CloneTriangleSettings);
			static REL::Relocation<func_t> func{ REL::RelocationID(780845, 2301028) };  // VR: checked
			return func(this, a_source, a_target);
		}

		// The engine's CreateGrid: builds meshGrid from the vertices and triangles.
		void CreateGrid()
		{
			using func_t = decltype(&BSNavmesh::CreateGrid);
			static REL::Relocation<func_t> func{ REL::RelocationID(725967, 2301031) };  // VR: checked
			return func(this);
		}

		/**
		 * Removes extraEdgeInfo[a_index]: the triangle edges that used it lose their extra-info flag, and those that
		 * used the entry moved into its place are pointed at a_index.
		 */
		void DeleteExtraEdgeInfo(std::uint16_t a_index)
		{
			using func_t = decltype(&BSNavmesh::DeleteExtraEdgeInfo);
			static REL::Relocation<func_t> func{ REL::RelocationID(881234, 2300981) };  // VR: checked
			return func(this, a_index);
		}

		/**
		 * The open edge (one without a neighbouring triangle) whose midpoint is nearest a_location across, within
		 * a_maxDistance and a height window around a_location.z (a_flag swaps the window's spans above and below), in
		 * a_triangle and a_edge. False when there is none.
		 */
		bool FindClosestOpenEdgeForLocation(const NiPoint3& a_location, float a_maxDistance, std::uint16_t* a_triangle, std::int32_t* a_edge, bool a_flag) const
		{
			using func_t = decltype(&BSNavmesh::FindClosestOpenEdgeForLocation);
			static REL::Relocation<func_t> func{ REL::RelocationID(1349217, 2301044) };  // VR: tested
			return func(this, a_location, a_maxDistance, a_triangle, a_edge, a_flag);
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
			static REL::Relocation<func_t> func{ REL::RelocationID(565124, 2300998) };  // VR: checked
			return func(this, a_coverIndex, a_triangle, a_edge);
		}

		/**
		 * The obstacle triangleToObstacleMap gives a_triangle, in a_obstacle; false when there is none. Only for a
		 * navmesh with obstacles: the engine reads the map without checking it is there.
		 */
		bool GetObstacleForTriangle(std::uint16_t a_triangle, NiPointer<BSNavmeshObstacleData>& a_obstacle) const
		{
			using func_t = decltype(&BSNavmesh::GetObstacleForTriangle);
			static REL::Relocation<func_t> func{ REL::RelocationID(1539333, 2301077) };  // VR: checked
			return func(this, a_triangle, a_obstacle);
		}

		// Maps a_triangle's edge a_edge to a_otherTriangle's edge a_otherEdge in portalSwaps (keys triangle << 2 | edge).
		void SetPortalSwap(std::uint16_t a_triangle, std::int32_t a_edge, std::uint16_t a_otherTriangle, std::int32_t a_otherEdge)
		{
			using func_t = decltype(&BSNavmesh::SetPortalSwap);
			static REL::Relocation<func_t> func{ REL::RelocationID(1112798, 2301098) };  // VR: checked
			return func(this, a_triangle, a_edge, a_otherTriangle, a_otherEdge);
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
	};
}
