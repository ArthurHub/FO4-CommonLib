#pragma once

#include "RE/Havok/hkReferencedObject.h"
#include "RE/Havok/hkxAttributeHolder.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hkxMesh :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkxMesh };
		static constexpr auto VTABLE{ VTABLE::hkxMesh };
		class UserChannelInfo;

		// members
		std::uint8_t unk10[0x20];  // 10
	};
	static_assert(sizeof(hkxMesh) == 0x30);

	/**
	 * A hkxAttributeHolder of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hkxMesh::UserChannelInfo :
		public hkxAttributeHolder  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkxMesh__UserChannelInfo };
		static constexpr auto VTABLE{ VTABLE::hkxMesh__UserChannelInfo };

		// members
		std::uint8_t unk20[0x10];  // 20
	};
	static_assert(sizeof(hkxMesh::UserChannelInfo) == 0x30);
}
