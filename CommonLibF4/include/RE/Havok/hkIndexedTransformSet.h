#pragma once

#include "RE/Havok/hkArray.h"
#include "RE/Havok/hkBaseTypes.h"
#include "RE/Havok/hkMatrix4.h"
#include "RE/Havok/hkReferencedObject.h"
#include "RE/Havok/hkStringPtr.h"

namespace RE
{
	struct hkMeshBoneIndexMapping;

	/**
	 * A hkReferencedObject of the engine's.
	 */
	class __declspec(novtable) hkIndexedTransformSet :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkIndexedTransformSet };
		static constexpr auto VTABLE{ VTABLE::hkIndexedTransformSet };

		// members
		hkArray<hkMatrix4f>             matrices;              // 10
		hkArray<hkMatrix4f>             inverseMatrices;       // 20
		hkArray<std::int16_t>           matricesOrder;         // 30
		hkArray<hkStringPtr>            matricesNames;         // 40
		hkArray<hkMeshBoneIndexMapping> indexMappings;         // 50
		hkBool                          allMatricesAreAffine;  // 60
	};
	static_assert(sizeof(hkIndexedTransformSet) == 0x68);
}
