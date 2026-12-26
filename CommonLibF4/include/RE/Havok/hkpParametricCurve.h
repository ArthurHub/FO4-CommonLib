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
		virtual void                GetPoint(float a_t, hkVector4f& a_pointOnPathOut) const;                                        // 04
		virtual float               GetNearestPoint(float a_t, const hkVector4f& a_nearPoint, hkVector4f& a_pointOnPathOut) const;  // 05
		virtual void                GetTangent(float a_t, hkVector4f& a_tangentOut) const;                                          // 06
		virtual float               GetStart() const;                                                                               // 07
		virtual float               GetEnd() const;                                                                                 // 08
		virtual float               GetLengthFromStart(float a_t) const;                                                            // 09
		virtual void                GetBinormal(float a_t, hkVector4f& a_up) const;                                                 // 0A
		virtual hkBool              IsClosedLoop() const;                                                                           // 0B
		virtual void                GetPointsToDraw(hkArray<hkVector4f>& a_pathPoints) const;                                       // 0C
		virtual void                TransformPoints(const hkTransformf& a_transformation);                                          // 0D
		virtual hkpParametricCurve* Clone();                                                                                        // 0E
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
