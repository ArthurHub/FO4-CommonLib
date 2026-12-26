#pragma once

#include "RE/Havok/hkBaseTypes.h"
#include "RE/Havok/hkMatrix3.h"
#include "RE/Havok/hkVector4.h"

namespace RE
{
	struct BSLookAtModifierBoneData
	{
	public:
		enum class AxisColor : std::int8_t
		{
			kRed = 0,
			kGreen = 1,
			kBlue = 2
		};

		// members
		std::int16_t                   index;                   // 000 - default -1
		hkVector4f                     fwdAxisLS;               // 010 - default 0, 1, 0, 0
		hkVector4f                     upAxisLS;                // 020 - default 0, 1, 0, 0
		hkBool                         specifyAxesByColor;      // 030
		hkEnum<AxisColor, std::int8_t> forwardAxisColor;        // 031
		hkEnum<AxisColor, std::int8_t> upAxisColor;             // 032
		float                          limitAngleDegrees;       // 034 - default 180
		float                          limitAngleDegreesLeft;   // 038 - default 180
		float                          limitAngleDegreesRight;  // 03C - default 180
		float                          limitAngleDegreesUp;     // 040 - default 90
		float                          limitAngleDegreesDown;   // 044 - default 90
		float                          onGain;                  // 048 - default 0.05
		float                          offGain;                 // 04C - default 0.05
		float                          onLeadIn;                // 050 - default 1
		float                          offLeadIn;               // 054 - default 1
		hkBool                         rotateAboutAxes;         // 058 - default true
		hkBool                         enabled;                 // 059 - default true
		hkBool                         drawDebugInfo;           // 05A
		hkVector4f                     axisFwdLS;               // 060
		hkVector4f                     axisUpLS;                // 070
		hkVector4f                     axisSideLS;              // 080
		hkVector4f                     currentFwdAxisLS;        // 090
		hkQuaternionf                  currentRotMS;            // 0A0
		float                          currentGain;             // 0B0
		hkQsTransformf                 defaultRefTransformMS;   // 0C0
		hkQsTransformf                 defaultRefTransformLS;   // 0F0
		float                          defaultOffsetFwd;        // 120
		float                          defaultOffsetVert;       // 124
		hkQsTransformf                 customRefTransformMS;    // 130
		hkQsTransformf                 customRefTransformLS;    // 160
		float                          customOffsetFwd;         // 190
		float                          customOffsetVert;        // 194
		hkQsTransformf                 currentRefTransformMS;   // 1A0
		hkQsTransformf                 currentRefTransformLS;   // 1D0
		float                          currentOffsetFwd;        // 200
		float                          currentOffsetVert;       // 204
	};
	static_assert(sizeof(BSLookAtModifierBoneData) == 0x210);
}
