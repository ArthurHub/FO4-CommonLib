#pragma once

#include "RE/Havok/hkArray.h"
#include "RE/Havok/hkReferencedObject.h"
#include "RE/Havok/hkVector4.h"
#include "RE/Havok/hkcdPlanarEntity.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's.
	 */
	class __declspec(novtable) hkcdPlanarGeometryPlanesCollection :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkcdPlanarGeometryPlanesCollection };
		static constexpr auto VTABLE{ VTABLE::hkcdPlanarGeometryPlanesCollection };

		enum class Bounds : std::int32_t
		{
			kBoundPosX = 0,
			kBoundNegX = 1,
			kBoundPosY = 2,
			kBoundNegY = 3,
			kBoundPosZ = 4,
			kBoundNegZ = 5,
			kNumBounds = 6
		};

		// members
		hkVector4f                                   offsetAndScale;  // 10
		hkArray<hkcdPlanarGeometryPrimitives::Plane> planes;          // 20
		void*                                        cache;           // 30
		void*                                        criticalAccess;  // 38
	};
	static_assert(sizeof(hkcdPlanarGeometryPlanesCollection) == 0x40);
}
