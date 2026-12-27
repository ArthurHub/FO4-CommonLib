#pragma once

#include "RE/Bethesda/BSFixedString.h"
#include "RE/NetImmerse/NiColor.h"
#include "RE/NetImmerse/NiColorData.h"
#include "RE/NetImmerse/NiFloatData.h"
#include "RE/NetImmerse/NiMatrix3.h"
#include "RE/NetImmerse/NiObject.h"
#include "RE/NetImmerse/NiPoint.h"
#include "RE/NetImmerse/NiQuaternion.h"
#include "RE/NetImmerse/NiSmartPointer.h"
#include "RE/NetImmerse/NiTransform.h"

namespace RE
{
	class NiAVObject;
	class NiBoolData;
	class NiBSplineBasisData;
	class NiBSplineData;
	class NiPosData;
	class NiRotData;
	class NiTransformData;

	/**
	 * A NiObject of the engine's.
	 */
	class __declspec(novtable) NiInterpolator :
		public NiObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NiInterpolator };
		static constexpr auto VTABLE{ VTABLE::NiInterpolator };

		// members
		float lastTime;  // 10
	};
	static_assert(sizeof(NiInterpolator) == 0x18);

	/**
	 * A NiInterpolator of the engine's. It adds no fields to NiInterpolator.
	 */
	class __declspec(novtable) NiKeyBasedInterpolator :
		public NiInterpolator  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NiKeyBasedInterpolator };
		static constexpr auto VTABLE{ VTABLE::NiKeyBasedInterpolator };
	};
	static_assert(sizeof(NiKeyBasedInterpolator) == 0x18);

	/**
	 * A NiKeyBasedInterpolator of the engine's.
	 */
	class __declspec(novtable) NiColorInterpolator :
		public NiKeyBasedInterpolator  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NiColorInterpolator };
		static constexpr auto VTABLE{ VTABLE::NiColorInterpolator };
		static constexpr auto Ni_RTTI{ Ni_RTTI::NiColorInterpolator };

		// members
		NiColorA               value;      // 18
		NiPointer<NiColorData> data;       // 28
		std::uint32_t          lastIndex;  // 30
	};
	static_assert(sizeof(NiColorInterpolator) == 0x38);

	/**
	 * A NiInterpolator of the engine's.
	 */
	class __declspec(novtable) NiBSplineInterpolator :
		public NiInterpolator  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NiBSplineInterpolator };
		static constexpr auto VTABLE{ VTABLE::NiBSplineInterpolator };

		// members
		float                         startTime;   // 18
		float                         endTime;     // 1C
		NiPointer<NiBSplineData>      splineData;  // 20
		NiPointer<NiBSplineBasisData> basisData;   // 28
	};
	static_assert(sizeof(NiBSplineInterpolator) == 0x30);

	/**
	 * A NiBSplineInterpolator of the engine's.
	 */
	class __declspec(novtable) NiBSplineColorInterpolator :
		public NiBSplineInterpolator  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NiBSplineColorInterpolator };
		static constexpr auto VTABLE{ VTABLE::NiBSplineColorInterpolator };

		// members
		NiColorA      colorValue;     // 30
		std::uint32_t colorCPHandle;  // 40 - where its control points start in splineData; 0xFFFF: it has none
	};
	static_assert(sizeof(NiBSplineColorInterpolator) == 0x48);

	/**
	 * A NiBSplineColorInterpolator of the engine's.
	 */
	class __declspec(novtable) NiBSplineCompColorInterpolator :
		public NiBSplineColorInterpolator  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NiBSplineCompColorInterpolator };
		static constexpr auto VTABLE{ VTABLE::NiBSplineCompColorInterpolator };

		// members
		float colorOffset;     // 48 - of the compact control points: value = point * halfRange + offset
		float colorHalfRange;  // 4C
	};
	static_assert(sizeof(NiBSplineCompColorInterpolator) == 0x50);

	/**
	 * A NiBSplineInterpolator of the engine's.
	 */
	class __declspec(novtable) NiBSplineFloatInterpolator :
		public NiBSplineInterpolator  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NiBSplineFloatInterpolator };
		static constexpr auto VTABLE{ VTABLE::NiBSplineFloatInterpolator };

		// members
		float         floatValue;     // 30
		std::uint32_t floatCPHandle;  // 34 - where its control points start in splineData; 0xFFFF: it has none
	};
	static_assert(sizeof(NiBSplineFloatInterpolator) == 0x38);

	/**
	 * A NiBSplineFloatInterpolator of the engine's.
	 */
	class __declspec(novtable) NiBSplineCompFloatInterpolator :
		public NiBSplineFloatInterpolator  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NiBSplineCompFloatInterpolator };
		static constexpr auto VTABLE{ VTABLE::NiBSplineCompFloatInterpolator };

		// members
		float floatOffset;     // 38 - of the compact control points: value = point * halfRange + offset
		float floatHalfRange;  // 3C
	};
	static_assert(sizeof(NiBSplineCompFloatInterpolator) == 0x40);

	/**
	 * A NiBSplineInterpolator of the engine's.
	 */
	class __declspec(novtable) NiBSplinePoint3Interpolator :
		public NiBSplineInterpolator  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NiBSplinePoint3Interpolator };
		static constexpr auto VTABLE{ VTABLE::NiBSplinePoint3Interpolator };

		// members
		NiPoint3      point3Value;     // 30
		std::uint32_t point3CPHandle;  // 3C - where its control points start in splineData; 0xFFFF: it has none
	};
	static_assert(sizeof(NiBSplinePoint3Interpolator) == 0x40);

	/**
	 * A NiBSplinePoint3Interpolator of the engine's.
	 */
	class __declspec(novtable) NiBSplineCompPoint3Interpolator :
		public NiBSplinePoint3Interpolator  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NiBSplineCompPoint3Interpolator };
		static constexpr auto VTABLE{ VTABLE::NiBSplineCompPoint3Interpolator };

		// members
		float point3Offset;     // 40 - of the compact control points: value = point * halfRange + offset
		float point3HalfRange;  // 44
	};
	static_assert(sizeof(NiBSplineCompPoint3Interpolator) == 0x48);

	/**
	 * A NiBSplineInterpolator of the engine's.
	 */
	class __declspec(novtable) NiBSplineTransformInterpolator :
		public NiBSplineInterpolator  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NiBSplineTransformInterpolator };
		static constexpr auto VTABLE{ VTABLE::NiBSplineTransformInterpolator };

		// members
		NiQuatTransform transformValue;  // 30
		std::uint32_t   transCPHandle;   // 50 - where its control points start in splineData; 0xFFFF: it has none
		std::uint32_t   rotCPHandle;     // 54
		std::uint32_t   scaleCPHandle;   // 58
	};
	static_assert(sizeof(NiBSplineTransformInterpolator) == 0x60);

	/**
	 * A NiBSplineTransformInterpolator of the engine's.
	 */
	class __declspec(novtable) NiBSplineCompTransformInterpolator :
		public NiBSplineTransformInterpolator  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NiBSplineCompTransformInterpolator };
		static constexpr auto VTABLE{ VTABLE::NiBSplineCompTransformInterpolator };

		// members
		float transOffset;     // 60 - of the compact control points: value = point * halfRange + offset
		float transHalfRange;  // 64
		float rotOffset;       // 68
		float rotHalfRange;    // 6C
		float scaleOffset;     // 70
		float scaleHalfRange;  // 74
	};
	static_assert(sizeof(NiBSplineCompTransformInterpolator) == 0x78);

	/**
	 * A NiKeyBasedInterpolator of the engine's.
	 */
	class __declspec(novtable) NiTransformInterpolator :
		public NiKeyBasedInterpolator  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NiTransformInterpolator };
		static constexpr auto VTABLE{ VTABLE::NiTransformInterpolator };
		static constexpr auto Ni_RTTI{ Ni_RTTI::NiTransformInterpolator };

		// members
		NiQuatTransform            transformValue;  // 18 - the pose where data is null
		NiPointer<NiTransformData> data;            // 38
		std::uint16_t              lastTransIdx;    // 40
		std::uint16_t              lastRotIdx;      // 42
		std::uint16_t              lastScaleIdx;    // 44
		bool                       pose;            // 46 - it has no keys, only transformValue
	};
	static_assert(sizeof(NiTransformInterpolator) == 0x48);

	/**
	 * A NiTransformInterpolator of the engine's.
	 */
	class __declspec(novtable) BSRotAccumTransfInterpolator :
		public NiTransformInterpolator  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSRotAccumTransfInterpolator };
		static constexpr auto VTABLE{ VTABLE::BSRotAccumTransfInterpolator };

		// members
		NiQuaternion prevKeyRot;  // 48
	};
	static_assert(sizeof(BSRotAccumTransfInterpolator) == 0x58);

	/**
	 * A NiKeyBasedInterpolator of the engine's.
	 */
	class __declspec(novtable) BSTreadTransfInterpolator :
		public NiKeyBasedInterpolator  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSTreadTransfInterpolator };
		static constexpr auto VTABLE{ VTABLE::BSTreadTransfInterpolator };

		/**
		 * A link of the tread: its node goes from first to second while the lerp goes from 0 to 1.
		 */
		struct LinkInfo
		{
		public:
			// members
			BSFixedString   name;    // 00
			NiQuatTransform first;   // 08
			NiQuatTransform second;  // 28
		};
		static_assert(sizeof(LinkInfo) == 0x48);

		// members
		LinkInfo*              links;        // 18
		std::uint32_t          numLinks;     // 20
		float                  currLerp;     // 24
		float                  diffLerp;     // 28 - what the last update added
		std::uint32_t          lastLerpIdx;  // 2C
		NiPointer<NiFloatData> lerpData;     // 30
	};
	static_assert(sizeof(BSTreadTransfInterpolator) == 0x38);

	/**
	 * A NiKeyBasedInterpolator of the engine's.
	 */
	class __declspec(novtable) NiBoolInterpolator :
		public NiKeyBasedInterpolator  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NiBoolInterpolator };
		static constexpr auto VTABLE{ VTABLE::NiBoolInterpolator };
		static constexpr auto Ni_RTTI{ Ni_RTTI::NiBoolInterpolator };

		// members
		std::uint8_t          boolValue;  // 18
		NiPointer<NiBoolData> boolData;   // 20
		std::uint32_t         lastIdx;    // 28
	};
	static_assert(sizeof(NiBoolInterpolator) == 0x30);

	/**
	 * A NiBoolInterpolator of the engine's.
	 */
	class __declspec(novtable) NiBoolTimelineInterpolator :
		public NiBoolInterpolator  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NiBoolTimelineInterpolator };
		static constexpr auto VTABLE{ VTABLE::NiBoolTimelineInterpolator };
		static constexpr auto Ni_RTTI{ Ni_RTTI::NiBoolTimelineInterpolator };

		// members
		std::uint32_t previousIdx;    // 30
		bool          previousValue;  // 34
	};
	static_assert(sizeof(NiBoolTimelineInterpolator) == 0x38);

	/**
	 * A NiKeyBasedInterpolator of the engine's.
	 */
	class __declspec(novtable) NiPathInterpolator :
		public NiKeyBasedInterpolator  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NiPathInterpolator };
		static constexpr auto VTABLE{ VTABLE::NiPathInterpolator };
		static constexpr auto Ni_RTTI{ Ni_RTTI::NiPathInterpolator };

		// members
		std::uint16_t          flags;           // 18
		std::uint32_t          unk1C;           // 1C
		std::uint32_t          lastPctIdx;      // 20
		NiPointer<NiPosData>   pathData;        // 28
		NiPointer<NiFloatData> pctData;         // 30
		float*                 partialLength;   // 38
		float                  totalLength;     // 40
		float                  maxBankAngle;    // 44
		float                  smoothing;       // 48
		std::int16_t           followAxis;      // 4C
		float                  maxCurvature;    // 50
		std::int32_t           bankDir;         // 54
		NiQuaternion           rotation;        // 58
		NiPoint3               position;        // 68
		float                  lastUpdateTime;  // 74
	};
	static_assert(sizeof(NiPathInterpolator) == 0x78);

	/**
	 * A NiKeyBasedInterpolator of the engine's.
	 */
	class __declspec(novtable) NiPoint3Interpolator :
		public NiKeyBasedInterpolator  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NiPoint3Interpolator };
		static constexpr auto VTABLE{ VTABLE::NiPoint3Interpolator };
		static constexpr auto Ni_RTTI{ Ni_RTTI::NiPoint3Interpolator };

		// members
		NiPoint3             point3Value;  // 18
		NiPointer<NiPosData> point3Data;   // 28
		std::uint32_t        lastIdx;      // 30
	};
	static_assert(sizeof(NiPoint3Interpolator) == 0x38);

	/**
	 * A NiKeyBasedInterpolator of the engine's.
	 */
	class __declspec(novtable) NiQuaternionInterpolator :
		public NiKeyBasedInterpolator  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NiQuaternionInterpolator };
		static constexpr auto VTABLE{ VTABLE::NiQuaternionInterpolator };

		// members
		NiQuaternion         quaternionValue;  // 18
		NiPointer<NiRotData> quaternionData;   // 28
		std::uint32_t        lastIdx;          // 30
	};
	static_assert(sizeof(NiQuaternionInterpolator) == 0x38);

	/**
	 * Blends the values of several interpolators by priority, weight and ease.
	 */
	class __declspec(novtable) NiBlendInterpolator :
		public NiInterpolator  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NiBlendInterpolator };
		static constexpr auto VTABLE{ VTABLE::NiBlendInterpolator };
		static constexpr auto Ni_RTTI{ Ni_RTTI::NiBlendInterpolator };

		/**
		 * One of the interpolators that are blended.
		 */
		struct InterpArrayItem
		{
		public:
			// members
			NiPointer<NiInterpolator> interpolator;      // 00
			float                     weight;            // 08
			float                     normalizedWeight;  // 0C
			std::int8_t               priority;          // 10
			float                     easeSpinner;       // 14
			float                     updateTime;        // 18
		};
		static_assert(sizeof(InterpArrayItem) == 0x20);

		// members
		std::uint8_t     flags;                 // 18 - bit 0: a NiControllerManager drives it
		std::uint8_t     arraySize;             // 19
		std::uint8_t     interpCount;           // 1A
		std::uint8_t     singleIdx;             // 1B - 0xFF: none
		std::int8_t      highPriority;          // 1C
		std::int8_t      nextHighPriority;      // 1D
		InterpArrayItem* interpArray;           // 20
		NiInterpolator*  singleInterpolator;    // 28 - the only one there is while interpCount is 1
		float            weightThreshold;       // 30
		float            singleTime;            // 34
		float            highSumOfWeights;      // 38
		float            nextHighSumOfWeights;  // 3C
		float            highEaseSpinner;       // 40
	};
	static_assert(sizeof(NiBlendInterpolator) == 0x48);

	/**
	 * A NiBlendInterpolator of the engine's.
	 */
	class __declspec(novtable) NiBlendAccumTransformInterpolator :
		public NiBlendInterpolator  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NiBlendAccumTransformInterpolator };
		static constexpr auto VTABLE{ VTABLE::NiBlendAccumTransformInterpolator };
		static constexpr auto Ni_RTTI{ Ni_RTTI::NiBlendAccumTransformInterpolator };

		struct AccumArrayItem
		{
		public:
			// members
			float           lastTime;  // 00
			NiQuatTransform first;     // 04 - at the start of the animation
			NiQuatTransform second;    // 24
			NiMatrix3       rotation;  // 50
		};
		static_assert(sizeof(AccumArrayItem) == 0x80);

		// members
		NiQuatTransform accumulatedTransformValue;  // 48
		AccumArrayItem* accumArray;                 // 68 - one for each of interpArray
		bool            reset;                      // 70
	};
	static_assert(sizeof(NiBlendAccumTransformInterpolator) == 0x78);

	/**
	 * A NiBlendInterpolator of the engine's.
	 */
	class __declspec(novtable) BSBlendTreadTransfInterpolator :
		public NiBlendInterpolator  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSBlendTreadTransfInterpolator };
		static constexpr auto VTABLE{ VTABLE::BSBlendTreadTransfInterpolator };

		// members
		float currLerp;  // 48 - 0 to 1, how far the tread has gone
	};
	static_assert(sizeof(BSBlendTreadTransfInterpolator) == 0x50);

	/**
	 * A NiBlendInterpolator of the engine's.
	 */
	class __declspec(novtable) NiBlendBoolInterpolator :
		public NiBlendInterpolator  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NiBlendBoolInterpolator };
		static constexpr auto VTABLE{ VTABLE::NiBlendBoolInterpolator };
		static constexpr auto Ni_RTTI{ Ni_RTTI::NiBlendBoolInterpolator };

		// members
		std::uint8_t boolValue;  // 48
	};
	static_assert(sizeof(NiBlendBoolInterpolator) == 0x50);

	/**
	 * A NiBlendInterpolator of the engine's.
	 */
	class __declspec(novtable) NiBlendColorInterpolator :
		public NiBlendInterpolator  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NiBlendColorInterpolator };
		static constexpr auto VTABLE{ VTABLE::NiBlendColorInterpolator };

		// members
		NiColorA colorValue;  // 48
		bool     validValue;  // 58
	};
	static_assert(sizeof(NiBlendColorInterpolator) == 0x60);

	/**
	 * A NiBlendInterpolator of the engine's.
	 */
	class __declspec(novtable) NiBlendFloatInterpolator :
		public NiBlendInterpolator  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NiBlendFloatInterpolator };
		static constexpr auto VTABLE{ VTABLE::NiBlendFloatInterpolator };
		static constexpr auto Ni_RTTI{ Ni_RTTI::NiBlendFloatInterpolator };

		// members
		float floatValue;  // 48
	};
	static_assert(sizeof(NiBlendFloatInterpolator) == 0x50);

	/**
	 * A NiBlendInterpolator of the engine's.
	 */
	class __declspec(novtable) NiBlendPoint3Interpolator :
		public NiBlendInterpolator  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NiBlendPoint3Interpolator };
		static constexpr auto VTABLE{ VTABLE::NiBlendPoint3Interpolator };

		// members
		NiPoint3 point3Value;  // 48
		bool     validValue;   // 54
	};
	static_assert(sizeof(NiBlendPoint3Interpolator) == 0x58);

	/**
	 * A NiBlendInterpolator of the engine's.
	 */
	class __declspec(novtable) NiBlendQuaternionInterpolator :
		public NiBlendInterpolator  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NiBlendQuaternionInterpolator };
		static constexpr auto VTABLE{ VTABLE::NiBlendQuaternionInterpolator };

		// members
		NiQuaternion quaternionValue;  // 48
	};
	static_assert(sizeof(NiBlendQuaternionInterpolator) == 0x58);

	/**
	 * A NiBlendInterpolator of the engine's. It adds no fields to NiBlendInterpolator.
	 */
	class __declspec(novtable) NiBlendTransformInterpolator :
		public NiBlendInterpolator  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NiBlendTransformInterpolator };
		static constexpr auto VTABLE{ VTABLE::NiBlendTransformInterpolator };
	};
	static_assert(sizeof(NiBlendTransformInterpolator) == 0x48);

	/**
	 * A NiInterpolator of the engine's.
	 */
	class __declspec(novtable) NiLookAtInterpolator :
		public NiInterpolator  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NiLookAtInterpolator };
		static constexpr auto VTABLE{ VTABLE::NiLookAtInterpolator };
		static constexpr auto Ni_RTTI{ Ni_RTTI::NiLookAtInterpolator };

		// members
		std::uint16_t             flags;             // 18
		NiAVObject*               lookAt;            // 20
		BSFixedString             lookAtName;        // 28
		NiQuatTransform           transformValue;    // 30
		NiPointer<NiInterpolator> interpolators[3];  // 50 - for the translation, the roll and the scale; each may be null
	};
	static_assert(sizeof(NiLookAtInterpolator) == 0x68);

	/**
	 * A NiKeyBasedInterpolator of the engine's.
	 */
	class __declspec(novtable) NiFloatInterpolator :
		public NiKeyBasedInterpolator  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NiFloatInterpolator };
		static constexpr auto VTABLE{ VTABLE::NiFloatInterpolator };
		static constexpr auto Ni_RTTI{ Ni_RTTI::NiFloatInterpolator };

		// members
		float                  value;      // 18
		NiPointer<NiFloatData> data;       // 20
		std::uint32_t          lastIndex;  // 28
	};
	static_assert(sizeof(NiFloatInterpolator) == 0x30);
}
