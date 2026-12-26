#pragma once

#include "RE/Havok/hkArray.h"
#include "RE/Havok/hkRefPtr.h"
#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	class hkcdPlanarGeometry;
	class hkcdPlanarSolid;

	/**
	 * A hkReferencedObject of the engine's.
	 */
	class __declspec(novtable) hkcdPlanarCsgOperand :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkcdPlanarCsgOperand };
		static constexpr auto VTABLE{ VTABLE::hkcdPlanarCsgOperand };

		struct GeomSource
		{
		public:
			// members
			hkcdPlanarGeometry* geometry;        // 00
			std::int32_t        materialOffset;  // 08
			std::int32_t        numMaterialIds;  // 0C
			std::uint32_t       flipPolygons;    // 10
		};
		static_assert(sizeof(GeomSource) == 0x18);

		// members
		hkRefPtr<hkcdPlanarGeometry> geometry;          // 10
		hkRefPtr<hkcdPlanarGeometry> danglingGeometry;  // 18
		hkRefPtr<hkcdPlanarSolid>    solid;             // 20
		hkArray<GeomSource>          geomSources;       // 28
		void*                        regions;           // 38
	};
	static_assert(sizeof(hkcdPlanarCsgOperand) == 0x40);
}
