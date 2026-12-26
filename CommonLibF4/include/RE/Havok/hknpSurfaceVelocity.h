#pragma once

#include "RE/Havok/hkBaseTypes.h"
#include "RE/Havok/hkReferencedObject.h"
#include "RE/Havok/hkVector4.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's. It adds no fields to hkReferencedObject.
	 */
	class __declspec(novtable) hknpSurfaceVelocity :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hknpSurfaceVelocity };
		static constexpr auto VTABLE{ VTABLE::hknpSurfaceVelocity };

		enum class Space : std::int32_t
		{
			kLocalSpace = 0,
			kWorldSpace = 1
		};

		// add
		virtual void CalcSurfaceVelocity();  // 04 - PDB: hknpLinearSurfaceVelocity::calcSurfaceVelocity(hkVector4f&,hkVector4f&,hkTransformf&,hkVector4f*,hkVector4f*)
	};
	static_assert(sizeof(hknpSurfaceVelocity) == 0x10);

	/**
	 * A hknpSurfaceVelocity of the engine's.
	 */
	class __declspec(novtable) hknpCircularSurfaceVelocity :
		public hknpSurfaceVelocity  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hknpCircularSurfaceVelocity };
		static constexpr auto VTABLE{ VTABLE::hknpCircularSurfaceVelocity };

		// members
		hkBool     velocityIsLocalSpace;  // 10
		hkVector4f pivot;                 // 20
		hkVector4f angularVelocity;       // 30
	};
	static_assert(sizeof(hknpCircularSurfaceVelocity) == 0x40);

	/**
	 * A hknpSurfaceVelocity of the engine's.
	 */
	class __declspec(novtable) hknpLinearSurfaceVelocity :
		public hknpSurfaceVelocity  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hknpLinearSurfaceVelocity };
		static constexpr auto VTABLE{ VTABLE::hknpLinearSurfaceVelocity };

		enum class ProjectMethod : std::uint8_t
		{
			kProject = 0,
			kRescale = 1
		};

		// members
		hkEnum<hknpSurfaceVelocity::Space, std::uint8_t> space;                 // 10
		hkEnum<ProjectMethod, std::uint8_t>              projectMethod;         // 11
		float                                            maxVelocityScale;      // 14
		hkVector4f                                       velocityMeasurePlane;  // 20
		hkVector4f                                       velocity;              // 30
	};
	static_assert(sizeof(hknpLinearSurfaceVelocity) == 0x40);
}
