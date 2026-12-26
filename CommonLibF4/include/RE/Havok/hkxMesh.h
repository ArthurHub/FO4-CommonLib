#pragma once

#include "RE/Havok/hkArray.h"
#include "RE/Havok/hkReferencedObject.h"
#include "RE/Havok/hkStringPtr.h"
#include "RE/Havok/hkxAttributeHolder.h"

namespace RE
{
	class hkxMeshSection;

	/**
	 * A hkReferencedObject of the engine's.
	 */
	class __declspec(novtable) hkxMesh :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkxMesh };
		static constexpr auto VTABLE{ VTABLE::hkxMesh };
		class UserChannelInfo;

		// members
		hkArray<hkxMeshSection*>  sections;          // 10
		hkArray<UserChannelInfo*> userChannelInfos;  // 20
	};
	static_assert(sizeof(hkxMesh) == 0x30);

	/**
	 * A hkxAttributeHolder of the engine's.
	 */
	class __declspec(novtable) hkxMesh::UserChannelInfo :
		public hkxAttributeHolder  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkxMesh__UserChannelInfo };
		static constexpr auto VTABLE{ VTABLE::hkxMesh__UserChannelInfo };

		// members
		hkStringPtr name;       // 20
		hkStringPtr className;  // 28
	};
	static_assert(sizeof(hkxMesh::UserChannelInfo) == 0x30);
}
