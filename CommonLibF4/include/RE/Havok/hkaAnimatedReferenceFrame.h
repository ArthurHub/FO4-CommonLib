#pragma once

#include "RE/Havok/hkArray.h"
#include "RE/Havok/hkBaseTypes.h"
#include "RE/Havok/hkReferencedObject.h"
#include "RE/Havok/hkVector4.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's. Its fields are not mapped (0x18 by its sized delete on all four runtimes).
	 */
	class __declspec(novtable) hkaAnimatedReferenceFrame :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkaAnimatedReferenceFrame };
		static constexpr auto VTABLE{ VTABLE::hkaAnimatedReferenceFrame };

		enum class FrameType : std::int8_t
		{
			kUnknown = 0,
			kDefault = 1,
			kParametric = 2
		};

		// add
		virtual void  GetReferenceFrame(float a_time, hkQsTransformf& a_motionOut) const;                                                                                                    // 04
		virtual void  GetDeltaReferenceFrame(float a_time, float a_nextTime, std::int32_t a_loops, hkQsTransformf& a_deltaMotionOut, float a_cropStartAmount, float a_cropEndAmount) const;  // 05
		virtual float GetDuration() const;                                                                                                                                                   // 06

		// members
		hkEnum<FrameType, std::int8_t> frameType;  // 10
	};
	static_assert(sizeof(hkaAnimatedReferenceFrame) == 0x18);

	/**
	 * A hkaAnimatedReferenceFrame of the engine's.
	 */
	class __declspec(novtable) hkaDefaultAnimatedReferenceFrame :
		public hkaAnimatedReferenceFrame  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkaDefaultAnimatedReferenceFrame };
		static constexpr auto VTABLE{ VTABLE::hkaDefaultAnimatedReferenceFrame };

		// members
		hkVector4f          up;                     // 20
		hkVector4f          forward;                // 30
		float               duration;               // 40
		hkArray<hkVector4f> referenceFrameSamples;  // 48
	};
	static_assert(sizeof(hkaDefaultAnimatedReferenceFrame) == 0x60);

	/**
	 * A hkaDefaultAnimatedReferenceFrame of the engine's. It adds no fields to hkaDefaultAnimatedReferenceFrame.
	 */
	class __declspec(novtable) hkaParameterizedReferenceFrame :
		public hkaDefaultAnimatedReferenceFrame  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkaParameterizedReferenceFrame };
		static constexpr auto VTABLE{ VTABLE::hkaParameterizedReferenceFrame };

		// add
		virtual void  GetParameters(hkVector4f& a_outParamVec) const;  // 07
		virtual float GetDistanceCovered() const;                      // 08
	};
	static_assert(sizeof(hkaParameterizedReferenceFrame) == 0x60);

	/**
	 * A hkaParameterizedReferenceFrame of the engine's.
	 */
	class __declspec(novtable) hkaAngularReferenceFrame :
		public hkaParameterizedReferenceFrame  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkaAngularReferenceFrame };
		static constexpr auto VTABLE{ VTABLE::hkaAngularReferenceFrame };

		// members
		float topAngle;  // 60
		float radius;    // 64
	};
	static_assert(sizeof(hkaAngularReferenceFrame) == 0x70);

	/**
	 * A hkaParameterizedReferenceFrame of the engine's.
	 */
	class __declspec(novtable) hkaDirectionalReferenceFrame :
		public hkaParameterizedReferenceFrame  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkaDirectionalReferenceFrame };
		static constexpr auto VTABLE{ VTABLE::hkaDirectionalReferenceFrame };

		// members
		hkVector4f movementDir;  // 60
	};
	static_assert(sizeof(hkaDirectionalReferenceFrame) == 0x70);

	/**
	 * A hkaDefaultAnimatedReferenceFrame of the engine's.
	 */
	class __declspec(novtable) hkaParameterizedAnimationReferenceFrame :
		public hkaDefaultAnimatedReferenceFrame  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkaParameterizedAnimationReferenceFrame };
		static constexpr auto VTABLE{ VTABLE::hkaParameterizedAnimationReferenceFrame };

		enum class ParameterType : std::int32_t
		{
			kUnknown = 0,
			kLinearSpeed = 1,
			kLinearDirection = 2,
			kTurnSpeed = 3
		};

		// members
		hkArray<float>        parameterValues;  // 60
		hkArray<std::int32_t> parameterTypes;   // 70
	};
	static_assert(sizeof(hkaParameterizedAnimationReferenceFrame) == 0x80);
}
