#pragma once

// hknpShape — Havok 2014 (New Physics) collision shape base class
//
// All collision shapes inherit from hknpShape. The shape defines the geometric
// volume used for collision detection. Shapes are reference-counted via
// hkReferencedObject and can be shared between multiple bodies.
//
// Shape hierarchy in FO4:
//   hknpShape (abstract base)
//   ├── hknpConvexShape (convex primitives)
//   │   ├── hknpSphereShape     — sphere
//   │   └── hknpConvexPolytopeShape — arbitrary convex hull; hknpTriangleShape and hknpCapsuleShape derive from it
//   ├── hknpCompressedMeshShape — triangle mesh (most static world geometry)
//   ├── hknpCompoundShape — child shapes, each with a transform: hknpStaticCompoundShape, hknpDynamicCompoundShape
//   ├── hknpScaledConvexShape — another convex shape at a scale
//   └── hknpHeightFieldShape    — terrain
//
// Shape types (hknpShapeType::Enum):
//   kConvex = 0           — generic convex
//   kCapsule = 3          — capsule (used for VR hand colliders)
//   kCompressedMesh = 5   — static world geometry
//   kStaticCompound = 7   — compound containers
//
// Creating shapes:
//   // Capsule (for hand colliders):
//   auto* capsule = RE::hknpCapsuleShape::CreateCapsuleShape(start, end, radius);
//   auto* sphere = RE::hknpSphereShape::CreateSphereShape(center, radius);
//   auto* box = RE::hknpConvexShape::CreateFromHalfExtents(halfExtent, radius);
//   auto* hull = RE::hknpConvexShape::CreateFromVertices({ points, count }, radius);
//   sphere->RemoveReference();  // each holds one reference, and frees itself with the last
//
//   // Bethesda's cached capsule factory (auto-scales, 10-entry cache):
//   // REL::ID(1526865) — bhkCharacterControllerShapeManager::GetCapsuleShape
//
// Shape lifetime:
//   Shapes are ref-counted. When assigned to a body via hknpBodyCinfo::shape,
//   the body does NOT take ownership. The caller must keep the shape alive
//   for the body's lifetime, or use hkRefPtr<hknpShape> for automatic management.
//
// userData field (offset +0x18):
//   The game keeps the shape's material in it, as bhkUtilFunctions::GetMaterialForShape reads it. 0 = none.

#include "RE/Havok/hkAabb.h"
#include "RE/Havok/hkBaseTypes.h"
#include "RE/Havok/hkBlockStream.h"
#include "RE/Havok/hkReferencedObject.h"
#include "RE/Havok/hknpShapeSignals.h"

namespace RE
{
	namespace hkcdGsk
	{
		struct Cache;
	}

	class hkAabb;
	class hkcdVertex;
	class hknpCollisionQueryCollector;
	class hknpShapeSignals;
	class hkRefCountedProperties;
	class hkTransformf;

	template <class, class>
	class hkArray;

	struct hkDiagonalizedMassProperties;
	struct hkGeometry;
	struct hknpAabbQuery;  // Full definition in RE/Havok/hknpAabbQuery.h
	struct hknpCdBody;
	struct hknpCollisionQueryContext;
	struct hknpPointQuery;
	struct hknpQueryFilterData;
	struct hknpRayCastQuery;
	struct hknpShapeCollector;
	struct hknpShapeKeyMask;
	struct hknpShapeQueryInfo;
	struct hknpSolverInfo;

	/// Collision dispatch type — determines which collision algorithm is used
	/// for narrowphase collision detection between two shapes.
	struct hknpCollisionDispatchType
	{
	public:
		enum Enum
		{
			kNone,           ///< No collision
			kConvex,         ///< Convex-convex (GJK/EPA)
			kComposite,      ///< Composite shape (iterate children)
			kDistanceField,  ///< SDF-based collision
			kUser            ///< Custom collision algorithm
		};
	};
	static_assert(std::is_empty_v<hknpCollisionDispatchType>);

	/// Shape type enum — identifies the concrete shape subclass.
	/// Use GetType() to query at runtime.
	struct hknpShapeType
	{
	public:
		enum class Enum
		{
			kConvex,                 ///< Generic convex shape
			kConvexPolytope,         ///< Convex hull with explicit vertices/faces
			kSphere,                 ///< Sphere (radius only)
			kCapsule,                ///< Capsule / pill shape (line segment + radius)
			kTriangle,               ///< Single triangle
			kCompressedMesh,         ///< Compressed triangle mesh (most world geometry)
			kExternMesh,             ///< External mesh reference
			kStaticCompound,         ///< Static compound of child shapes
			kDynamicCompound,        ///< Dynamic compound (children can move)
			kHeightField,            ///< Terrain height field
			kCompressedHeightField,  ///< Compressed terrain
			kScaledConvex,           ///< Uniformly scaled convex shape
			kMasked,                 ///< Shape with disabled regions
			kMaskedCompound,         ///< Compound with masked children
			kLOD,                    ///< Level-of-detail shape
			kDummy,                  ///< Placeholder shape
			kUser0,                  ///< User-defined type 0
			kUser1,                  ///< User-defined type 1
			kUser2,                  ///< User-defined type 2
			kUser3,                  ///< User-defined type 3

			kTotal,

			kInvalid
		};
	};
	static_assert(std::is_empty_v<hknpShapeType>);

	/// hknpShape — abstract base class for all Havok 2014 collision shapes.
	///
	/// Memory layout: 0x30 bytes (16-byte aligned).
	/// Inherits hkReferencedObject (ref count at +0x08, size at +0x0C).
	class __declspec(novtable) alignas(0x10) hknpShape :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hknpShape };
		static constexpr auto VTABLE{ VTABLE::hknpShape };

		/// Shape capability flags — indicate what operations a shape supports.
		enum class FlagsEnum
		{
			kIsConvexShape = 1u << 0,           ///< Shape is a convex primitive
			kIsConvexPolytopeShape = 1u << 1,   ///< Shape has explicit vertex/face data
			kIsCompositeShape = 1u << 2,        ///< Shape contains child shapes
			kIsHeightFieldShape = 1u << 3,      ///< Shape is a height field
			kUseSinglePointManifold = 1u << 4,  ///< Use single-point contact manifold
			kIsInteriorTriangle = 1u << 5,
			kSupportsCollisionsWithInteriorTriangles = 1u << 6,
			kUseNormalToFindSupportPlane = 1u << 7,
			kUseSmallFaceIndices = 1u << 8,
			kNoGetShapeKeysOnSPU = 1u << 9,
			kShapeNotSupportedOnSPU = 1u << 10,
			kIsTriangleOrQuadShape = 1u << 11,
			kIsQuadShape = 1u << 12
		};

		/// Which of a shape's dimensions a scale keeps: its surface, or its vertices without the radius.
		enum class ScaleMode
		{
			kSurface = 0,
			kVertices = 1
		};

		/// How the mass of a shape is computed, with Havok's defaults.
		struct MassConfig
		{
		public:
			enum class Quality : std::int32_t
			{
				kLow = 0,
				kMedium = 1,
				kHigh = 2
			};

			// members
			Quality quality{ Quality::kHigh };       // 0
			float   inertiaFactor{ 1.5f };           // 4
			float   massOrNegativeDensity{ -1.0f };  // 8 — the mass, or a density as a negative number
		};
		static_assert(sizeof(MassConfig) == 0xC);

		/// What BuildSurfaceGeometry does with a convex shape's radius.
		enum class ConvexRadiusDisplayMode : std::int32_t
		{
			kNone = 0,    ///< Leaves it out: the hull of the vertices
			kPlanar = 1,  ///< Moves each face out by it, with sharp edges
			kRounded = 2  ///< Rounds the edges by it
		};

		/// What BuildSurfaceGeometry builds. A sphere and a capsule always come with their radius.
		struct BuildSurfaceGeometryConfig
		{
		public:
			// members
			ConvexRadiusDisplayMode radiusMode{ ConvexRadiusDisplayMode::kNone };  // 00
			bool                    storeFaceIdsAsMaterials{ false };              // 04 - a compressed mesh's: the triangles' material
			const hknpShapeKeyMask* mask{ nullptr };                               // 08 - of the shape's own kind (CreateShapeKeyMask): a compound leaves out the children it turns off
			std::int32_t            levelOfDetail{ 0 };                            // 10 - an hknpLodShape's level, at most its last
		};
		static_assert(sizeof(BuildSurfaceGeometryConfig) == 0x18);

		struct GetShapeKeysConfig;
		struct SdfContactPoint;
		struct SdfQuery;

		// Virtual methods (vtable indices relative to hkBaseObject)
		virtual hknpShapeType::Enum GetType() const;                                                                                                                                                                                                                                                                                                          // 04
		virtual std::int32_t        CalcSize() const;                                                                                                                                                                                                                                                                                                         // 05
		virtual void                CalcAabb(const hkTransformf& a_transform, hkAabb& a_aabbOut) const;                                                                                                                                                                                                                                                       // 06
		virtual hknpShapeSignals*   GetMutationSignals();                                                                                                                                                                                                                                                                                                     // 07
		virtual std::int32_t        GetNumberOfSupportVertices() const;                                                                                                                                                                                                                                                                                       // 08
		virtual const hkcdVertex*   GetSupportVertices(hkcdVertex* a_vertexBuffer, std::int32_t a_bufferSize) const;                                                                                                                                                                                                                                          // 09
		virtual void                GetSupportingVertex(const hkVector4f& a_direction, hkcdVertex* a_vertexBufferOut) const;                                                                                                                                                                                                                                  // 0A
		virtual void                ConvertVertexIdsToVertices(const std::uint8_t* a_ids, std::int32_t a_numIDs, hkcdVertex* a_verticesOut) const;                                                                                                                                                                                                            // 0B
		virtual std::int32_t        GetNumberOfFaces() const;                                                                                                                                                                                                                                                                                                 // 0C
		virtual void                GetFaceInfo(std::int32_t a_faceID, hkVector4f& a_planeOut, std::int32_t& a_minAngleOut) const;                                                                                                                                                                                                                            // 0D
		virtual std::int32_t        GetFaceVertices(std::int32_t a_faceID, hkVector4f& a_planeOut, hkcdVertex* a_vertexBufferOut) const;                                                                                                                                                                                                                      // 0E
		virtual std::int32_t        GetSupportingFace(hkVector4f& a_direction, hkVector4f& a_surfacePoint, const hkcdGsk::Cache* a_gskCache, bool a_useB, std::uint32_t a_prevFaceID, hkVector4f& a_planeOut, std::int32_t& a_minAngleOut) const;                                                                                                             // 0F
		virtual float               CalcMinAngleBetweenFaces() const;                                                                                                                                                                                                                                                                                         // 10
		virtual void                GetSignedDistances(const SdfQuery& a_query, SdfContactPoint* a_contactsOut) const;                                                                                                                                                                                                                                        // 11
		virtual std::int32_t        GetSignedDistanceContacts(const hknpCdBody& a_queryBody, float a_maxDistance, std::int32_t a_vertexIdOffset, hkBlockStream<SdfContactPoint>::Writer& a_contactPointsOut) const;                                                                                                                                           // 12
		virtual hknpShapeKeyMask*   CreateShapeKeyMask() const;                                                                                                                                                                                                                                                                                               // 13
		virtual std::int32_t        GetShapeKeys(std::uint32_t* a_shapeKeysOut, std::int32_t a_capacity, std::uint32_t a_previousKey, const GetShapeKeysConfig& a_config) const;                                                                                                                                                                              // 14
		virtual std::int32_t        GetLeafShapes(const std::uint32_t* a_keys, std::int32_t a_numKeys, hknpShapeCollector* a_collector) const;                                                                                                                                                                                                                // 15
		virtual void                CastRayImpl(hknpCollisionQueryContext* a_queryContext, const hknpRayCastQuery& a_query, const hknpQueryFilterData& a_targetShapeFilterData, const hknpShapeQueryInfo& a_targetShapeInfo, hknpCollisionQueryCollector* a_collector) const;                                                                                 // 16
		virtual void                QueryPointImpl(hknpCollisionQueryContext* a_queryContext, const hknpPointQuery& a_query, const hknpQueryFilterData& a_targetShapeFilterData, const hknpShapeQueryInfo& a_targetShapeInfo, hknpCollisionQueryCollector* a_collector) const;                                                                                // 17
		virtual void                QueryAabbImpl(hknpCollisionQueryContext* a_queryContext, const hknpAabbQuery& a_query, const hknpShapeQueryInfo& a_queryShapeInfo, const hknpQueryFilterData& a_targetShapeFilterData, const hknpShapeQueryInfo& a_targetShapeInfo, hkArray<std::uint32_t, hkContainerHeapAllocator>* a_hits, hkAabb* a_nmpInOut) const;  // 19
		virtual void                QueryAabbImpl(hknpCollisionQueryContext* a_queryContext, const hknpAabbQuery& a_query, const hknpShapeQueryInfo& a_queryShapeInfo, const hknpQueryFilterData& a_targetShapeFilterData, const hknpShapeQueryInfo& a_targetShapeInfo, hknpCollisionQueryCollector* a_collector, hkAabb* a_nmpInOut) const;                  // 18
		virtual std::int32_t        SelectLevelOfDetail(const hknpSolverInfo& a_si, const hknpCdBody& a_partner, std::int32_t a_previousLevelOfDetail) const;                                                                                                                                                                                                 // 1A
		virtual void                BuildMassProperties(const MassConfig& a_massConfig, hkDiagonalizedMassProperties& a_massPropertiesOut) const;                                                                                                                                                                                                             // 1B
		virtual hkResult            BuildSurfaceGeometry(const BuildSurfaceGeometryConfig& a_config, hkGeometry* a_geometryOut) const;                                                                                                                                                                                                                        // 1C
		virtual void                CheckConsistency() const;                                                                                                                                                                                                                                                                                                 // 1D

		// members
		hkFlags<FlagsEnum, std::uint16_t>                     flags;            // 10 — shape capability flags
		std::uint8_t                                          numShapeKeyBits;  // 12 — bits used for shape key encoding
		hkEnum<hknpCollisionDispatchType::Enum, std::uint8_t> dispatchType;     // 13 — collision algorithm selection
		float                                                 convexRadius;     // 14 — convex radius (margin for GJK)
		std::uintptr_t                                        userData;         // 18 — the game's material ID, 0 for none
		hkRefCountedProperties*                               properties;       // 20 — optional ref-counted properties
		std::uint64_t                                         pad28;            // 28 — the compiler would start a derived class here
	};
	static_assert(sizeof(hknpShape) == 0x30);

	/**
	 * What GetShapeKeys puts around a shape's keys. The default gives the shape's own, all of them.
	 */
	struct hknpShape::GetShapeKeysConfig
	{
	public:
		// members
		std::uint32_t           parentKey{ 0 };      // 00 - the key of the shape in its composite
		std::int32_t            parentKeyBits{ 0 };  // 04
		const hknpShapeKeyMask* mask{ nullptr };     // 08 - leaves out the keys that are off
	};
	static_assert(sizeof(hknpShape::GetShapeKeysConfig) == 0x10);

	/**
	 * A hknpShape of the engine's.
	 */
	class __declspec(novtable) hknpDummyShape :
		public hknpShape  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hknpDummyShape };
		static constexpr auto VTABLE{ VTABLE::hknpDummyShape };

		// members
		hkAabb           aabb;     // 30
		hknpShapeSignals signals;  // 50
	};
	static_assert(sizeof(hknpDummyShape) == 0x60);

	/**
	 * The mass of a shape, with its inertia along the axes where it is a diagonal matrix.
	 */
	struct alignas(0x10) hkDiagonalizedMassProperties
	{
	public:
		// members
		float         volume;          // 00
		float         mass;            // 04
		std::uint64_t pad08;           // 08
		hkVector4f    centerOfMass;    // 10
		hkVector4f    inertiaTensor;   // 20 - the diagonal
		hkVector4f    majorAxisSpace;  // 30 - the rotation to those axes, a quaternion
	};
	static_assert(sizeof(hkDiagonalizedMassProperties) == 0x40);

	/**
	 * The mass of simple shapes, for a body of one's own: hknpWorld::SetBodyMass scales what comes out.
	 */
	namespace hknpShapeUtil
	{
		/**
		 * Of a box along the shape's axes.
		 */
		inline hkResult BuildAabbMassProperties(const hknpShape::MassConfig& a_config, const hkAabb& a_box, hkDiagonalizedMassProperties& a_properties)
		{
			using func_t = decltype(&BuildAabbMassProperties);
			static REL::Relocation<func_t> func{ REL::RelocationID(1123661, 2259159) };  // VR: tested
			return func(a_config, a_box, a_properties);
		}

		/**
		 * Of a capsule.
		 */
		inline hkResult BuildCapsuleMassProperties(const hknpShape::MassConfig& a_config, const hkVector4f& a_start, const hkVector4f& a_end, float a_radius, hkDiagonalizedMassProperties& a_properties)
		{
			using func_t = decltype(&BuildCapsuleMassProperties);
			static REL::Relocation<func_t> func{ REL::RelocationID(1455671, 2259161) };  // VR: tested
			return func(a_config, a_start, a_end, a_radius, a_properties);
		}

		/**
		 * Of a ball.
		 */
		inline hkResult BuildSphereMassProperties(const hknpShape::MassConfig& a_config, const hkVector4f& a_center, float a_radius, hkDiagonalizedMassProperties& a_properties)
		{
			using func_t = decltype(&BuildSphereMassProperties);
			static REL::Relocation<func_t> func{ REL::RelocationID(232672, 2259160) };  // VR: tested
			return func(a_config, a_center, a_radius, a_properties);
		}

		/**
		 * Of the hull of points, with a_radius around it.
		 */
		inline hkResult BuildHullMassProperties(const hknpShape::MassConfig& a_config, const hkVector4f* a_vertices, std::int32_t a_numVertices, float a_radius, hkDiagonalizedMassProperties& a_properties)
		{
			using func_t = decltype(&BuildHullMassProperties);
			static REL::Relocation<func_t> func{ REL::RelocationID(1079472, 2259165) };  // VR: tested
			return func(a_config, a_vertices, a_numVertices, a_radius, a_properties);
		}
	}
}
