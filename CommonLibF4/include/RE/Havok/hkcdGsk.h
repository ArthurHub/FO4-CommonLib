#pragma once

#include "RE/Bethesda/bhkCharacterController.h"
#include "RE/Havok/hkBaseTypes.h"
#include "RE/Havok/hkVector4.h"
#include "RE/Havok/hkcdVertex.h"

namespace RE
{
	/**
	 * Havok's distance and cast tests on the vertices of convex shapes, without a world: a hknpConvexShape's vertices
	 * will do. The shapes' radii aren't known here, the caller takes them off.
	 */
	namespace hkcdGsk
	{
		/**
		 * The features that were closest last time. Kept between calls for the same two shapes, it makes the next one
		 * faster.
		 */
		struct Cache
		{
		public:
			[[nodiscard]] std::uint32_t GetNumVerticesA() const noexcept { return dimensions >> 6; }
			[[nodiscard]] std::uint32_t GetNumVerticesB() const noexcept { return dimensions & 3; }

			// members
			std::uint8_t vertexIds[4]{};      // 00 - A's 1 to 3 vertices, then B's
			std::uint8_t dimensions{ 0x41 };  // 04 - bits 6-7: how many are A's; 0-1: B's; 2-4: the last Status
		};
		static_assert(sizeof(Cache) == 0x5);

		enum class Status : std::int32_t
		{
			kApart = 0,
			kPenetrating = 1,
			kPenetratingRoughly = 2,    // the numbers are an estimate
			kPenetratingTooDeeply = 3,  // the solver ran out of memory: the numbers are an estimate
			kTooFar = 5,                // farther than the tolerance: only the distance is set, and is only a lower bound
			kPenetratingNoDetails = 6   // handlePenetration was off
		};

		struct ClosestPointInput
		{
		public:
			ClosestPointInput() { aFromB.SetIdentity(); }

			// members
			hkTransformf  aFromB;                                                                       // 00
			std::uint32_t handlePenetration{ 1 };                                                       // 40
			hkVector4f    tolerance{ 1.8446726e+19f, 1.8446726e+19f, 1.8446726e+19f, 1.8446726e+19f };  // 50 - how far to look, the same in all four; with both radii
			float         terminationGrowthRate{ 1.4f };                                                // 60
		};
		static_assert(sizeof(ClosestPointInput) == 0x70);

		struct ClosestPointOutput
		{
		public:
			// members
			hkVector4f distance;   // 00 - the same in all four; below 0 when they penetrate
			hkVector4f normalInA;  // 10 - from B to A, in A's space
			hkVector4f pointOnA;   // 20 - in A's space
		};
		static_assert(sizeof(ClosestPointOutput) == 0x30);

		/**
		 * The closest points of the hulls of two sets of up to 256 vertices, in Havok's units. Results up to
		 * kPenetratingTooDeeply have a normal and a point.
		 */
		inline Status GetClosestPoint(const hkcdVertex* a_verticesA, std::int32_t a_numA, const hkcdVertex* a_verticesB, std::int32_t a_numB, const ClosestPointInput& a_input, Cache& a_cache, ClosestPointOutput& a_output)
		{
			using func_t = Status (*)(const hkcdVertex*, std::int32_t, const hkcdVertex*, std::int32_t, const ClosestPointInput&, Cache*, ClosestPointOutput&);
			static REL::Relocation<func_t> func{ REL::RelocationID(503371, 2256212) };  // VR: checked
			return func(a_verticesA, a_numA, a_verticesB, a_numB, a_input, &a_cache, a_output);
		}

		struct RayCastInput
		{
		public:
			/**
			 * A ray against a hull with a radius around it. a_epsilon is how near to the surface the hit may stop.
			 */
			RayCastInput(const hkVector4f& a_from, const hkVector4f& a_direction, float a_radius = 0.0f, float a_epsilon = 0.001f) :
				from(a_from), direction(a_direction), radiusAndTolerance(a_radius, (a_radius + a_epsilon) * (a_radius + a_epsilon), 0.0f)
			{
				shapeFromRay.SetIdentity();
			}

			// members
			hkVector4f   from;                // 00
			hkVector4f   direction;           // 10 - to the ray's end, not normalized
			hkTransformf shapeFromRay;        // 20 - the identity for a ray in the shape's space
			hkVector4f   radiusAndTolerance;  // 60 - x: the radius, y: radius plus epsilon, squared
		};
		static_assert(sizeof(RayCastInput) == 0x70);

		struct RayCastOutput
		{
		public:
			// members
			hkVector4f normal;                              // 00
			hkVector4f fraction{ 1.0f, 1.0f, 1.0f, 1.0f };  // 10 - in: the farthest hit wanted; out: the hit's; the same in all four
		};
		static_assert(sizeof(RayCastOutput) == 0x20);

		/**
		 * Whether a ray meets the hull of a_vertices before a_output's fraction. The engine reads the vertices in fours, so
		 * their memory has to go on to a multiple of four, filled with copies of the last one.
		 */
		inline bool RayCast(const hkcdVertex* a_vertices, std::int32_t a_numVertices, const RayCastInput& a_input, RayCastOutput& a_output)
		{
			using func_t = decltype(&RayCast);
			static REL::Relocation<func_t> func{ REL::RelocationID(795992, 2256215) };  // VR: checked
			return func(a_vertices, a_numVertices, a_input, a_output);
		}
	}
}
