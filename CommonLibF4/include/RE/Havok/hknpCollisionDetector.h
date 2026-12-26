#pragma once

namespace RE
{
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
		virtual void Unk_01();  // 01
		virtual void Unk_02();  // 02
		virtual void Unk_03();  // 03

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
		virtual void Unk_04();  // 04
		virtual void Unk_05();  // 05
		virtual void Unk_06();  // 06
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
