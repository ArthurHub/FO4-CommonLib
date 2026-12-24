#pragma once

#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's. Its fields are not mapped (0x18 by its sized delete on all four runtimes).
	 */
	class __declspec(novtable) hclShape :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hclShape };
		static constexpr auto VTABLE{ VTABLE::hclShape };

		// add
		virtual void CreateTransformedShapeVirtual();  // 04 - PDB: hclPlaneShape::createTransformedShapeVirtual(hkTransformf&,hclShape::hclShapeBufferStorage&)
		virtual void GetClosestPointVirtual();         // 05 - PDB: hclCapsuleShape::getClosestPointVirtual(hkVector4f&,hkSimdFloat32&,ushort,hkVector4f&,hkVector4f&,hkSimdFloat32&)
		virtual void GetClosestPoint4Virtual();        // 06 - PDB: hclConvexGeometryShape::getClosestPoint4Virtual(hkVector4f*,hkVector4f&,ushort*,hkVector4f*,hkVector4f*,hkVector4f&)

		// members
		std::uint8_t unk10[0x8];  // 10
	};
	static_assert(sizeof(hclShape) == 0x18);

	/**
	 * A hclShape of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hclCapsuleShape :
		public hclShape  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hclCapsuleShape };
		static constexpr auto VTABLE{ VTABLE::hclCapsuleShape };

		// members
		std::uint8_t unk18[0x48];  // 18
	};
	static_assert(sizeof(hclCapsuleShape) == 0x60);

	/**
	 * A hclShape of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hclConvexGeometryShape :
		public hclShape  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hclConvexGeometryShape };
		static constexpr auto VTABLE{ VTABLE::hclConvexGeometryShape };

		// members
		std::uint8_t unk18[0x108];  // 18
	};
	static_assert(sizeof(hclConvexGeometryShape) == 0x120);

	/**
	 * A hclShape of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hclConvexHeightFieldShape :
		public hclShape  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hclConvexHeightFieldShape };
		static constexpr auto VTABLE{ VTABLE::hclConvexHeightFieldShape };

		// members
		std::uint8_t unk18[0x98];  // 18
	};
	static_assert(sizeof(hclConvexHeightFieldShape) == 0xB0);

	/**
	 * A hclShape of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hclConvexPlanesShape :
		public hclShape  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hclConvexPlanesShape };
		static constexpr auto VTABLE{ VTABLE::hclConvexPlanesShape };

		// members
		std::uint8_t unk18[0xC8];  // 18
	};
	static_assert(sizeof(hclConvexPlanesShape) == 0xE0);

	/**
	 * A hclShape of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hclPlaneShape :
		public hclShape  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hclPlaneShape };
		static constexpr auto VTABLE{ VTABLE::hclPlaneShape };

		// members
		std::uint8_t unk18[0x18];  // 18
	};
	static_assert(sizeof(hclPlaneShape) == 0x30);

	/**
	 * A hclShape of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hclPointContactPlanesShape :
		public hclShape  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hclPointContactPlanesShape };
		static constexpr auto VTABLE{ VTABLE::hclPointContactPlanesShape };

		// members
		std::uint8_t unk18[0x8];  // 18
	};
	static_assert(sizeof(hclPointContactPlanesShape) == 0x20);

	/**
	 * A hclShape of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hclSphereShape :
		public hclShape  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hclSphereShape };
		static constexpr auto VTABLE{ VTABLE::hclSphereShape };

		// members
		std::uint8_t unk18[0x18];  // 18
	};
	static_assert(sizeof(hclSphereShape) == 0x30);

	/**
	 * A hclShape of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hclTaperedCapsuleShape :
		public hclShape  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hclTaperedCapsuleShape };
		static constexpr auto VTABLE{ VTABLE::hclTaperedCapsuleShape };

		// members
		std::uint8_t unk18[0x98];  // 18
	};
	static_assert(sizeof(hclTaperedCapsuleShape) == 0xB0);
}
