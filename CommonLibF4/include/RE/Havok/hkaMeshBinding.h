#pragma once

#include "RE/Bethesda/bhkCharacterController.h"
#include "RE/Havok/hkArray.h"
#include "RE/Havok/hkRefPtr.h"
#include "RE/Havok/hkReferencedObject.h"
#include "RE/Havok/hkStringPtr.h"

namespace RE
{
	class hkaSkeleton;
	class hkxMesh;

	/**
	 * A hkReferencedObject of the engine's.
	 */
	class __declspec(novtable) hkaMeshBinding :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkaMeshBinding };
		static constexpr auto VTABLE{ VTABLE::hkaMeshBinding };

		struct Mapping
		{
		public:
			// members
			hkArray<std::int16_t> mapping;  // 00
		};
		static_assert(sizeof(Mapping) == 0x10);

		// members
		hkRefPtr<hkxMesh>     mesh;                        // 10
		hkStringPtr           originalSkeletonName;        // 18
		hkStringPtr           name;                        // 20
		hkRefPtr<hkaSkeleton> skeleton;                    // 28
		hkArray<Mapping>      mappings;                    // 30
		hkArray<hkTransformf> boneFromSkinMeshTransforms;  // 40
	};
	static_assert(sizeof(hkaMeshBinding) == 0x50);
}
