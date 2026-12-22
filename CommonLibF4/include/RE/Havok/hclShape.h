#pragma once

#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's. It adds no fields to hkReferencedObject.
	 */
	class __declspec(novtable) hclShape :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hclShape };
		static constexpr auto VTABLE{ VTABLE::hclShape };

		// add
		virtual void Unk_04();  // 04
		virtual void Unk_05();  // 05
		virtual void Unk_06();  // 06
	};
	static_assert(sizeof(hclShape) == 0x10);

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
		std::uint8_t unk10[0x50];  // 10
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
		std::uint8_t unk10[0x110];  // 10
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
		std::uint8_t unk10[0xA0];  // 10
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
		std::uint8_t unk10[0xD0];  // 10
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
		std::uint8_t unk10[0x20];  // 10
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
		std::uint8_t unk10[0x10];  // 10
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
		std::uint8_t unk10[0x20];  // 10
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
		std::uint8_t unk10[0xA0];  // 10
	};
	static_assert(sizeof(hclTaperedCapsuleShape) == 0xB0);
}
