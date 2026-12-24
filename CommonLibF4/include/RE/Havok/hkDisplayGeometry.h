#pragma once

#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hkDisplayGeometry :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkDisplayGeometry };
		static constexpr auto VTABLE{ VTABLE::hkDisplayGeometry };

		// add
		virtual void BuildGeometry();         // 04 - PDB: hkDisplaySphere::buildGeometry(void)
		virtual void GetWireframeGeometry();  // 05 - PDB: hkDisplaySphere::getWireframeGeometry(hkArrayBase<hkVector4f>&,hkMemoryAllocator&)

		// members
		std::uint8_t unk10[0x60];  // 10
	};
	static_assert(sizeof(hkDisplayGeometry) == 0x70);

	/**
	 * A hkDisplayGeometry of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hkDisplayAABB :
		public hkDisplayGeometry  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkDisplayAABB };
		static constexpr auto VTABLE{ VTABLE::hkDisplayAABB };

		// members
		std::uint8_t unk70[0x20];  // 70
	};
	static_assert(sizeof(hkDisplayAABB) == 0x90);

	/**
	 * A hkDisplayGeometry of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hkDisplayBox :
		public hkDisplayGeometry  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkDisplayBox };
		static constexpr auto VTABLE{ VTABLE::hkDisplayBox };

		// members
		std::uint8_t unk70[0x10];  // 70
	};
	static_assert(sizeof(hkDisplayBox) == 0x80);

	/**
	 * A hkDisplayGeometry of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hkDisplayCapsule :
		public hkDisplayGeometry  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkDisplayCapsule };
		static constexpr auto VTABLE{ VTABLE::hkDisplayCapsule };

		// members
		std::uint8_t unk70[0x30];  // 70
	};
	static_assert(sizeof(hkDisplayCapsule) == 0xA0);

	/**
	 * A hkDisplayGeometry of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hkDisplayCone :
		public hkDisplayGeometry  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkDisplayCone };
		static constexpr auto VTABLE{ VTABLE::hkDisplayCone };

		// members
		std::uint8_t unk70[0x30];  // 70
	};
	static_assert(sizeof(hkDisplayCone) == 0xA0);

	/**
	 * A hkDisplayGeometry of the engine's. It adds no fields to hkDisplayGeometry.
	 */
	class __declspec(novtable) hkDisplayConvex :
		public hkDisplayGeometry  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkDisplayConvex };
		static constexpr auto VTABLE{ VTABLE::hkDisplayConvex };
	};
	static_assert(sizeof(hkDisplayConvex) == 0x70);

	/**
	 * A hkDisplayGeometry of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hkDisplayCylinder :
		public hkDisplayGeometry  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkDisplayCylinder };
		static constexpr auto VTABLE{ VTABLE::hkDisplayCylinder };

		// members
		std::uint8_t unk70[0x30];  // 70
	};
	static_assert(sizeof(hkDisplayCylinder) == 0xA0);

	/**
	 * A hkDisplayGeometry of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hkDisplayMesh :
		public hkDisplayGeometry  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkDisplayMesh };
		static constexpr auto VTABLE{ VTABLE::hkDisplayMesh };

		// members
		std::uint8_t unk70[0x20];  // 70
	};
	static_assert(sizeof(hkDisplayMesh) == 0x90);

	/**
	 * A hkDisplayGeometry of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hkDisplayPlane :
		public hkDisplayGeometry  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkDisplayPlane };
		static constexpr auto VTABLE{ VTABLE::hkDisplayPlane };

		// members
		std::uint8_t unk70[0x40];  // 70
	};
	static_assert(sizeof(hkDisplayPlane) == 0xB0);

	/**
	 * A hkDisplayGeometry of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hkDisplaySemiCircle :
		public hkDisplayGeometry  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkDisplaySemiCircle };
		static constexpr auto VTABLE{ VTABLE::hkDisplaySemiCircle };

		// members
		std::uint8_t unk70[0x40];  // 70
	};
	static_assert(sizeof(hkDisplaySemiCircle) == 0xB0);

	/**
	 * A hkDisplayGeometry of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hkDisplaySphere :
		public hkDisplayGeometry  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkDisplaySphere };
		static constexpr auto VTABLE{ VTABLE::hkDisplaySphere };

		// members
		std::uint8_t unk70[0x20];  // 70
	};
	static_assert(sizeof(hkDisplaySphere) == 0x90);

	/**
	 * A hkDisplayGeometry of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hkDisplayTaperedCapsule :
		public hkDisplayGeometry  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkDisplayTaperedCapsule };
		static constexpr auto VTABLE{ VTABLE::hkDisplayTaperedCapsule };

		// members
		std::uint8_t unk70[0x30];  // 70
	};
	static_assert(sizeof(hkDisplayTaperedCapsule) == 0xA0);

	/**
	 * A hkDisplayGeometry of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hkDisplayWireframe :
		public hkDisplayGeometry  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkDisplayWireframe };
		static constexpr auto VTABLE{ VTABLE::hkDisplayWireframe };

		// members
		std::uint8_t unk70[0x10];  // 70
	};
	static_assert(sizeof(hkDisplayWireframe) == 0x80);
}
