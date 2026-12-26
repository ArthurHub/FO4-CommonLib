#pragma once

#include "RE/Havok/hkArray.h"
#include "RE/Havok/hkBaseTypes.h"
#include "RE/Havok/hkReferencedObject.h"
#include "RE/Havok/hkVector4.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's. It adds no fields to hkReferencedObject.
	 */
	class __declspec(novtable) hkpParametricCurve :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkpParametricCurve };
		static constexpr auto VTABLE{ VTABLE::hkpParametricCurve };

		// add
		virtual void Unk_04();           // 04
		virtual void GetNearestPoint();  // 05 - PDB: hkpLinearParametricCurve::getNearestPoint(float,hkVector4f&,hkVector4f&)
		virtual void GetTangent();       // 06 - PDB: hkpLinearParametricCurve::getTangent(float,hkVector4f&)
		virtual void Unk_07();           // 07
		virtual void Unk_08();           // 08
		virtual void Unk_09();           // 09
		virtual void GetBinormal();      // 0A - PDB: hkpLinearParametricCurve::getBinormal(float,hkVector4f&)
		virtual void Unk_0B();           // 0B
		virtual void GetPointsToDraw();  // 0C - PDB: hkpLinearParametricCurve::getPointsToDraw(hkArray<hkVector4f,hkContainerHeapAllocator>&)
		virtual void Unk_0D();           // 0D
		virtual void Unk_0E();           // 0E
	};
	static_assert(sizeof(hkpParametricCurve) == 0x10);

	/**
	 * A hkpParametricCurve of the engine's.
	 */
	class __declspec(novtable) hkpLinearParametricCurve :
		public hkpParametricCurve  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkpLinearParametricCurve };
		static constexpr auto VTABLE{ VTABLE::hkpLinearParametricCurve };

		// members
		float               smoothingFactor;                        // 10
		hkBool              closedLoop;                             // 14
		hkVector4f          dirNotParallelToTangentAlongWholePath;  // 20
		hkArray<hkVector4f> points;                                 // 30
		hkArray<float>      distance;                               // 40
	};
	static_assert(sizeof(hkpLinearParametricCurve) == 0x50);
}
