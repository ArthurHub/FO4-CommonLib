#pragma once

#include "RE/Bethesda/bhkCharacterController.h"
#include "RE/Havok/hkAabb.h"
#include "RE/Havok/hkArray.h"
#include "RE/Havok/hkMatrix4.h"
#include "RE/Havok/hkReferencedObject.h"
#include "RE/Havok/hkSphere.h"
#include "RE/Havok/hkVector4.h"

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
		std::int32_t type;  // 10
	};
	static_assert(sizeof(hclShape) == 0x18);

	/**
	 * A hclShape of the engine's.
	 */
	class __declspec(novtable) hclCapsuleShape :
		public hclShape  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hclCapsuleShape };
		static constexpr auto VTABLE{ VTABLE::hclCapsuleShape };

		// members
		hkVector4f start;          // 20
		hkVector4f end;            // 30
		hkVector4f dir;            // 40
		float      radius;         // 50
		float      capLenSqrdInv;  // 54
	};
	static_assert(sizeof(hclCapsuleShape) == 0x60);

	/**
	 * A hclShape of the engine's.
	 */
	class __declspec(novtable) hclConvexGeometryShape :
		public hclShape  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hclConvexGeometryShape };
		static constexpr auto VTABLE{ VTABLE::hclConvexGeometryShape };

		// members
		hkArray<std::uint16_t> tetrahedraGrid;       // 18
		hkArray<std::uint8_t>  gridCells;            // 28
		hkArray<hkMatrix4f>    tetrahedraEquations;  // 38
		hkTransformf           localFromWorld;       // 50
		hkTransformf           worldFromLocal;       // 90
		hkAabb                 objAabb;              // D0
		hkVector4f             geomCentroid;         // F0
		hkVector4f             invCellSize;          // 100
		std::uint16_t          gridRes;              // 110
	};
	static_assert(sizeof(hclConvexGeometryShape) == 0x120);

	/**
	 * A hclShape of the engine's.
	 */
	class __declspec(novtable) hclConvexHeightFieldShape :
		public hclShape  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hclConvexHeightFieldShape };
		static constexpr auto VTABLE{ VTABLE::hclConvexHeightFieldShape };

		// members
		std::uint16_t         res;                    // 18
		std::uint16_t         resIncBorder;           // 1A
		hkVector4f            floatCorrectionOffset;  // 20
		hkArray<std::uint8_t> heights;                // 30
		std::int32_t          faces[6];               // 40
		hkTransformf          localToMapTransform;    // 60
		hkVector4f            localToMapScale;        // A0
	};
	static_assert(sizeof(hclConvexHeightFieldShape) == 0xB0);

	/**
	 * A hclShape of the engine's.
	 */
	class __declspec(novtable) hclConvexPlanesShape :
		public hclShape  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hclConvexPlanesShape };
		static constexpr auto VTABLE{ VTABLE::hclConvexPlanesShape };

		// members
		hkArray<hkVector4f> planeEquations;  // 18
		hkTransformf        localFromWorld;  // 30
		hkTransformf        worldFromLocal;  // 70
		hkAabb              objAabb;         // B0
		hkVector4f          geomCentroid;    // D0
	};
	static_assert(sizeof(hclConvexPlanesShape) == 0xE0);

	/**
	 * A hclShape of the engine's.
	 */
	class __declspec(novtable) hclPlaneShape :
		public hclShape  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hclPlaneShape };
		static constexpr auto VTABLE{ VTABLE::hclPlaneShape };

		// members
		hkVector4f planeEquation;  // 20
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
	 * A hclShape of the engine's.
	 */
	class __declspec(novtable) hclSphereShape :
		public hclShape  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hclSphereShape };
		static constexpr auto VTABLE{ VTABLE::hclSphereShape };

		// members
		hkSphere sphere;  // 20
	};
	static_assert(sizeof(hclSphereShape) == 0x30);

	/**
	 * A hclShape of the engine's.
	 */
	class __declspec(novtable) hclTaperedCapsuleShape :
		public hclShape  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hclTaperedCapsuleShape };
		static constexpr auto VTABLE{ VTABLE::hclTaperedCapsuleShape };

		// members
		hkVector4f small;           // 20
		hkVector4f big;             // 30
		hkVector4f coneApex;        // 40
		hkVector4f coneAxis;        // 50
		hkVector4f lVec;            // 60
		hkVector4f dVec;            // 70
		hkVector4f tanThetaVecNeg;  // 80
		float      smallRadius;     // 90
		float      bigRadius;       // 94
		float      l;               // 98
		float      d;               // 9C
		float      cosTheta;        // A0
		float      sinTheta;        // A4
		float      tanTheta;        // A8
		float      tanThetaSqr;     // AC
	};
	static_assert(sizeof(hclTaperedCapsuleShape) == 0xB0);
}
