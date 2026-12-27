#pragma once

namespace RE
{
	class hknpCollisionCacheStream;
	class hknpCollisionCacheWriter;
	class hknpSimulationThreadContext;
	struct hknpCdBodyBase;
	struct hknpCollisionCache;
	struct hknpCompositeCollisionCache;
	struct hknpModifierSharedData;

	/**
	 * Collides the pairs of one collision cache type: hknpModifierManager::collisionDetectors.
	 */
	class __declspec(novtable) hknpCollisionDetector
	{
	public:
		static constexpr auto RTTI{ RTTI::hknpCollisionDetector };
		static constexpr auto VTABLE{ VTABLE::hknpCollisionDetector };

		virtual ~hknpCollisionDetector();  // 00

		// add
		virtual void collide();                                                                                                                                                                                                                                                                                                 // 01 - PDB: hknpCollisionDetector::collide(hknpSimulationThreadContext const &,hknpModifierSharedData const &,hknpCdBody *,hknpShape const *,hknpCdBody *,hknpShape const *,hknpCollisionCache *,hknpCsContactJacInjector *)
		virtual void DestructCollisionCache(hknpSimulationThreadContext& a_context, hknpModifierSharedData& a_shared, hknpCollisionCache* a_cache, hknpCollisionCacheStream* a_childStream, hknpCollisionCacheStream* a_otherChildStream, hknpCdBodyBase* a_bodyA, hknpCdBodyBase* a_bodyB, std::int32_t a_reason);             // 02 - PDB: hknpConvexConvexCollisionDetector::destructCollisionCache; raises the manifold destroyed callbacks
		virtual void DestructCollisionCacheAndJacobian(hknpSimulationThreadContext& a_context, hknpModifierSharedData& a_shared, hknpCollisionCache* a_cache, hknpCollisionCacheStream* a_childStream, hknpCollisionCacheStream* a_otherChildStream, hknpCdBodyBase* a_bodyA, hknpCdBodyBase* a_bodyB, std::int32_t a_reason);  // 03 - as 02, after it switched off the contacts of the cache's jacobian in this step

		// members
		std::int32_t  type;   // 08 - its collision cache type
		std::uint32_t pad0C;  // 0C
	};
	static_assert(sizeof(hknpCollisionDetector) == 0x10);

	/**
	 * The base of the detectors for shapes with parts: compounds, meshes and height fields.
	 */
	class __declspec(novtable) hknpCompositeCollisionDetector :
		public hknpCollisionDetector  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hknpCompositeCollisionDetector };
		static constexpr auto VTABLE{ VTABLE::hknpCompositeCollisionDetector };

		// add
		virtual void Collide();                                                                                                                                                                                                                                               // 04 - the pair's parts, into its child caches; it takes 13 arguments, not settled
		virtual void MoveAndConsumeChildCachesZeroJacobianPointers(hknpSimulationThreadContext& a_context, hknpCompositeCollisionCache* a_cache, hknpCollisionCacheStream* a_childStream, hknpCollisionCacheStream* a_otherChildStream, hknpCollisionCacheWriter* a_writer);  // 05 - PDB name
		virtual void MoveChildCachesWithoutConsuming(hknpSimulationThreadContext& a_context, hknpCompositeCollisionCache* a_cache, hknpCollisionCacheWriter* a_writer);                                                                                                       // 06 - PDB name
	};
	static_assert(sizeof(hknpCompositeCollisionDetector) == 0x10);

	/**
	 * One of the default modifier set's two detectors for a composite's parts.
	 */
	class __declspec(novtable) hknpShapeKeyArrayCacheCdDetector :
		public hknpCollisionDetector  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hknpShapeKeyArrayCacheCdDetector };
		static constexpr auto VTABLE{ VTABLE::hknpShapeKeyArrayCacheCdDetector };
	};
	static_assert(sizeof(hknpShapeKeyArrayCacheCdDetector) == 0x10);

	/**
	 * One of the default modifier set's two detectors for a composite's parts.
	 */
	class __declspec(novtable) hknpSetShapeKeyACdDetector :
		public hknpCollisionDetector  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hknpSetShapeKeyACdDetector };
		static constexpr auto VTABLE{ VTABLE::hknpSetShapeKeyACdDetector };
	};
	static_assert(sizeof(hknpSetShapeKeyACdDetector) == 0x10);

	/**
	 * Two convex shapes.
	 */
	class __declspec(novtable) hknpConvexConvexCollisionDetector :
		public hknpCollisionDetector  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hknpConvexConvexCollisionDetector };
		static constexpr auto VTABLE{ VTABLE::hknpConvexConvexCollisionDetector };
	};
	static_assert(sizeof(hknpConvexConvexCollisionDetector) == 0x10);

	/**
	 * A convex shape and one with parts.
	 */
	class __declspec(novtable) hknpConvexCompositeCollisionDetector :
		public hknpCompositeCollisionDetector  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hknpConvexCompositeCollisionDetector };
		static constexpr auto VTABLE{ VTABLE::hknpConvexCompositeCollisionDetector };
	};
	static_assert(sizeof(hknpConvexCompositeCollisionDetector) == 0x10);

	/**
	 * Two shapes with parts.
	 */
	class __declspec(novtable) hknpCompositeCompositeCollisionDetector :
		public hknpCompositeCollisionDetector  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hknpCompositeCompositeCollisionDetector };
		static constexpr auto VTABLE{ VTABLE::hknpCompositeCompositeCollisionDetector };
	};
	static_assert(sizeof(hknpCompositeCompositeCollisionDetector) == 0x10);

	/**
	 * A shape by a signed distance field.
	 */
	class __declspec(novtable) hknpSignedDistanceFieldCollisionDetector :
		public hknpCompositeCollisionDetector  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hknpSignedDistanceFieldCollisionDetector };
		static constexpr auto VTABLE{ VTABLE::hknpSignedDistanceFieldCollisionDetector };
	};
	static_assert(sizeof(hknpSignedDistanceFieldCollisionDetector) == 0x10);

	/**
	 * A pair of which one is a trigger volume.
	 */
	class __declspec(novtable) hknpTriggerCollisionDetector :
		public hknpCollisionDetector  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hknpTriggerCollisionDetector };
		static constexpr auto VTABLE{ VTABLE::hknpTriggerCollisionDetector };
	};
	static_assert(sizeof(hknpTriggerCollisionDetector) == 0x10);
}
