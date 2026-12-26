#pragma once

#include "RE/Havok/hkArray.h"
#include "RE/Havok/hkRefPtr.h"
#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	class hkReferencedObject;
	class hkxIndexBuffer;
	class hkxMaterial;
	class hkxVertexAnimation;
	class hkxVertexBuffer;
	struct hkMeshBoneIndexMapping;

	/**
	 * A hkReferencedObject of the engine's.
	 */
	class __declspec(novtable) hkxMeshSection :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkxMeshSection };
		static constexpr auto VTABLE{ VTABLE::hkxMeshSection };

		// members
		hkRefPtr<hkxVertexBuffer>       vertexBuffer;         // 10
		hkArray<hkxIndexBuffer*>        indexBuffers;         // 18
		hkRefPtr<hkxMaterial>           material;             // 28
		hkArray<hkReferencedObject*>    userChannels;         // 30
		hkArray<hkxVertexAnimation*>    vertexAnimations;     // 40
		hkArray<float>                  linearKeyFrameHints;  // 50
		hkArray<hkMeshBoneIndexMapping> boneMatrixMap;        // 60
	};
	static_assert(sizeof(hkxMeshSection) == 0x70);
}
