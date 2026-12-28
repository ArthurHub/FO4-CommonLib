#pragma once

#include "RE/Havok/hkBaseTypes.h"
#include "RE/Havok/hkRelArray.h"
#include "RE/Havok/hkStridedVertices.h"
#include "RE/Havok/hkcdVertex.h"
#include "RE/Havok/hknpShape.h"

namespace RE
{
	class hkAabb;
	class hkTransformf;

	/**
	 * The base of every convex shape. The Create functions take Havok's units, allocate from the Havok heap of the calling
	 * thread, and return the shape with one reference, which RemoveReference gives back. The thread needs a hkMemoryRouter,
	 * which the game's own have.
	 */
	class __declspec(novtable) hknpConvexShape :
		public hknpShape  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hknpConvexShape };
		static constexpr auto VTABLE{ VTABLE::hknpConvexShape };

		/**
		 * How a convex shape is built, with Havok's defaults.
		 */
		struct BuildConfig
		{
		public:
			// members
			float         simplificationTolerance{ 0.01f };   // 00
			hkBool        shrinkByRadius{ true };             // 04 - move the faces in by the radius, so the surface is where the points are
			float         featurePreservationFactor{ 0.0f };  // 08
			hkBool        buildFaces{ true };                 // 0C
			hkBool        buildMassProperties{ true };        // 0D
			MassConfig    massConfig;                         // 10
			hkTransformf* extraTransform{ nullptr };          // 20 - applied to the points first
			std::uint32_t sizeOfBaseClass{ 0x50 };            // 28
			std::uint32_t maxNumVertices{ 252 };              // 2C
			hkBool        checkForDegenerateFaces{ false };   // 30
			hkBool        verbose{ false };                   // 31
		};
		static_assert(sizeof(BuildConfig) == 0x38);

		/**
		 * The hull of the points. With buildFaces, one point gives an hknpSphereShape, two an hknpCapsuleShape, three an
		 * hknpTriangleShape, more an hknpConvexPolytopeShape; points of which none can be made, or no buildFaces, give a
		 * shape without faces.
		 */
		[[nodiscard]] static hknpConvexShape* CreateFromVertices(const hkStridedVertices& a_vertices, float a_radius, const BuildConfig& a_config = {})
		{
			using func_t = decltype(&hknpConvexShape::CreateFromVertices);
			static REL::Relocation<func_t> func{ REL::RelocationID(1389383, 2257122) };  // VR: tested
			return func(a_vertices, a_radius, a_config);
		}

		/**
		 * A shape of the points that the indices name. It has no faces: nullptr unless buildFaces is false in a_config.
		 */
		[[nodiscard]] static hknpConvexShape* CreateFromIndexedVertices(const hkVector4f* a_vertexBuffer, const std::uint16_t* a_indexBuffer, std::int32_t a_numVertices, float a_radius, const BuildConfig& a_config)
		{
			using func_t = decltype(&hknpConvexShape::CreateFromIndexedVertices);
			static REL::Relocation<func_t> func{ REL::VariantID(308779, 2257123, 0x16D5480) };  // VR: tested
			return func(a_vertexBuffer, a_indexBuffer, a_numVertices, a_radius, a_config);
		}

		/**
		 * A box around the origin.
		 */
		[[nodiscard]] static hknpConvexShape* CreateFromHalfExtents(const hkVector4f& a_halfExtent, float a_radius, const BuildConfig& a_config = {})
		{
			using func_t = decltype(&hknpConvexShape::CreateFromHalfExtents);
			static REL::Relocation<func_t> func{ REL::RelocationID(972150, 2257124) };  // VR: tested
			return func(a_halfExtent, a_radius, a_config);
		}

		[[nodiscard]] static hknpConvexShape* CreateFromAabb(const hkAabb& a_aabb, float a_radius, const BuildConfig& a_config = {})
		{
			using func_t = decltype(&hknpConvexShape::CreateFromAabb);
			static REL::Relocation<func_t> func{ REL::RelocationID(1144958, 2257125) };  // VR: tested
			return func(a_aabb, a_radius, a_config);
		}

		/**
		 * A cylinder along y: x and z of a_halfExtent are its radii, y is half its height. Each end has half of a_numVertices.
		 */
		[[nodiscard]] static hknpConvexShape* CreateFromCylinder(const hkVector4f& a_halfExtent, std::int32_t a_numVertices, float a_radius, const BuildConfig& a_config = {})
		{
			using func_t = decltype(&hknpConvexShape::CreateFromCylinder);
			static REL::Relocation<func_t> func{ REL::VariantID(39591, 2257126, 0x16D5C20) };  // VR: tested
			return func(a_halfExtent, a_numVertices, a_radius, a_config);
		}

		/**
		 * The vertices without the copies that fill up the last group of four.
		 */
		[[nodiscard]] std::int32_t GetNumberOfUniqueVertices() const
		{
			using func_t = std::int32_t (*)(const hknpConvexShape*);
			static REL::Relocation<func_t> func{ REL::RelocationID(428905, 2260417) };  // VR: checked
			return func(this);
		}

		// members
		hkRelArray<hkcdVertex> vertices;     // 30 - the size is a multiple of four
		std::byte              pad34[0x0C];  // 34 - the vertices themselves start at 40 in a sphere or a shape without faces
	};
	static_assert(offsetof(hknpConvexShape, vertices) == 0x30);
	static_assert(sizeof(hknpConvexShape) == 0x40);
}
