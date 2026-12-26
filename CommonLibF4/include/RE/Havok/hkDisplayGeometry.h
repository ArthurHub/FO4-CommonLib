#pragma once

#include "RE/Havok/hkArray.h"
#include "RE/Havok/hkBaseTypes.h"
#include "RE/Havok/hkMotionState.h"
#include "RE/Havok/hkReferencedObject.h"
#include "RE/Havok/hkSphere.h"
#include "RE/Havok/hkVector4.h"

namespace RE
{
	class hkMemoryAllocator;
	class hkMeshBody;
	struct hkGeometry;

	/**
	 * A hkReferencedObject of the engine's.
	 */
	class __declspec(novtable) hkDisplayGeometry :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkDisplayGeometry };
		static constexpr auto VTABLE{ VTABLE::hkDisplayGeometry };

		enum class Type : std::int32_t
		{
			kRectangle = 0,
			kSphere = 1,
			kBox = 2,
			kAabb = 3,
			kCone = 4,
			kSemiCircle = 5,
			kConvex = 6,
			kPlane = 7,
			kCapsule = 8,
			kCylinder = 9,
			kTaperedCapsule = 10,
			kMesh = 11,
			kWireframe = 12
		};

		// add
		virtual void BuildGeometry();         // 04 - PDB: hkDisplaySphere::buildGeometry(void)
		virtual void GetWireframeGeometry();  // 05 - PDB: hkDisplaySphere::getWireframeGeometry(hkArrayBase<hkVector4f>&,hkMemoryAllocator&)

		// members
		hkGeometry*   geometry;   // 10 - null until BuildGeometry
		std::uint64_t pad18;      // 18
		hkTransformf  transform;  // 20
		Type          type;       // 60
		std::uint32_t pad64[3];   // 64
	};
	static_assert(sizeof(hkDisplayGeometry) == 0x70);

	/**
	 * A hkDisplayGeometry of the engine's.
	 */
	class __declspec(novtable) hkDisplayAABB :
		public hkDisplayGeometry  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkDisplayAABB };
		static constexpr auto VTABLE{ VTABLE::hkDisplayAABB };

		// members
		hkVector4f minExtent;  // 70
		hkVector4f maxExtent;  // 80
	};
	static_assert(sizeof(hkDisplayAABB) == 0x90);

	/**
	 * A hkDisplayGeometry of the engine's.
	 */
	class __declspec(novtable) hkDisplayBox :
		public hkDisplayGeometry  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkDisplayBox };
		static constexpr auto VTABLE{ VTABLE::hkDisplayBox };

		// members
		hkVector4f halfExtents;  // 70
	};
	static_assert(sizeof(hkDisplayBox) == 0x80);

	/**
	 * A hkDisplayGeometry of the engine's.
	 */
	class __declspec(novtable) hkDisplayCapsule :
		public hkDisplayGeometry  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkDisplayCapsule };
		static constexpr auto VTABLE{ VTABLE::hkDisplayCapsule };

		// members
		hkVector4f    top;                // 70
		hkVector4f    bottom;             // 80
		float         radius;             // 90
		std::int32_t  numSides;           // 94
		std::int32_t  numHeightSegments;  // 98
		std::uint32_t pad9C;              // 9C
	};
	static_assert(sizeof(hkDisplayCapsule) == 0xA0);

	/**
	 * A hkDisplayGeometry of the engine's.
	 */
	class __declspec(novtable) hkDisplayCone :
		public hkDisplayGeometry  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkDisplayCone };
		static constexpr auto VTABLE{ VTABLE::hkDisplayCone };

		// members
		hkVector4f    start;        // 70
		hkVector4f    axis;         // 80
		std::int32_t  numSegments;  // 90
		float         angle;        // 94
		float         height;       // 98
		std::uint32_t pad9C;        // 9C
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
	 * A hkDisplayGeometry of the engine's.
	 */
	class __declspec(novtable) hkDisplayCylinder :
		public hkDisplayGeometry  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkDisplayCylinder };
		static constexpr auto VTABLE{ VTABLE::hkDisplayCylinder };

		// members
		hkVector4f    top;                // 70
		hkVector4f    bottom;             // 80
		float         radius;             // 90
		std::int32_t  numSides;           // 94
		std::int32_t  numHeightSegments;  // 98
		std::uint32_t pad9C;              // 9C
	};
	static_assert(sizeof(hkDisplayCylinder) == 0xA0);

	/**
	 * A hkDisplayGeometry of the engine's.
	 */
	class __declspec(novtable) hkDisplayMesh :
		public hkDisplayGeometry  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkDisplayMesh };
		static constexpr auto VTABLE{ VTABLE::hkDisplayMesh };

		// members
		hkMeshBody*   mesh;           // 70 - a counted reference
		hkArray<char> meshAsTagfile;  // 78
		std::uint64_t pad88;          // 88
	};
	static_assert(sizeof(hkDisplayMesh) == 0x90);

	/**
	 * A hkDisplayGeometry of the engine's.
	 */
	class __declspec(novtable) hkDisplayPlane :
		public hkDisplayGeometry  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkDisplayPlane };
		static constexpr auto VTABLE{ VTABLE::hkDisplayPlane };

		// members
		hkVector4f normal;         // 70
		hkVector4f center;         // 80
		hkVector4f perpendicular;  // 90
		hkVector4f extent;         // A0
	};
	static_assert(sizeof(hkDisplayPlane) == 0xB0);

	/**
	 * A hkDisplayGeometry of the engine's.
	 */
	class __declspec(novtable) hkDisplaySemiCircle :
		public hkDisplayGeometry  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkDisplaySemiCircle };
		static constexpr auto VTABLE{ VTABLE::hkDisplaySemiCircle };

		// members
		hkVector4f   normal;         // 70
		hkVector4f   perpendicular;  // 80
		hkVector4f   center;         // 90
		float        minAngle;       // A0
		float        maxAngle;       // A4
		float        radius;         // A8
		std::int32_t numSegments;    // AC
	};
	static_assert(sizeof(hkDisplaySemiCircle) == 0xB0);

	/**
	 * A hkDisplayGeometry of the engine's.
	 */
	class __declspec(novtable) hkDisplaySphere :
		public hkDisplayGeometry  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkDisplaySphere };
		static constexpr auto VTABLE{ VTABLE::hkDisplaySphere };

		// members
		hkSphere      sphere;        // 70
		std::int32_t  subdivisions;  // 80
		std::uint32_t pad84[3];      // 84
	};
	static_assert(sizeof(hkDisplaySphere) == 0x90);

	/**
	 * A hkDisplayGeometry of the engine's.
	 */
	class __declspec(novtable) hkDisplayTaperedCapsule :
		public hkDisplayGeometry  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkDisplayTaperedCapsule };
		static constexpr auto VTABLE{ VTABLE::hkDisplayTaperedCapsule };

		// members
		hkVector4f   top;                // 70
		hkVector4f   bottom;             // 80
		float        topRadius;          // 90
		float        bottomRadius;       // 94
		std::int32_t numSides;           // 98
		std::int32_t numHeightSegments;  // 9C
	};
	static_assert(sizeof(hkDisplayTaperedCapsule) == 0xA0);

	/**
	 * A hkDisplayGeometry of the engine's.
	 */
	class __declspec(novtable) hkDisplayWireframe :
		public hkDisplayGeometry  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkDisplayWireframe };
		static constexpr auto VTABLE{ VTABLE::hkDisplayWireframe };

		// members
		hkArray<hkVector4f> lines;  // 70 - two points each
	};
	static_assert(sizeof(hkDisplayWireframe) == 0x80);
}
