#pragma once

#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hkcdPlanarEntity :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkcdPlanarEntity };
		static constexpr auto VTABLE{ VTABLE::hkcdPlanarEntity };

		// add
		virtual void Unk_04();  // 04

		// members
		std::uint8_t unk10[0x8];  // 10
	};
	static_assert(sizeof(hkcdPlanarEntity) == 0x18);

	/**
	 * A hkcdPlanarEntity of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hkcdPlanarGeometry :
		public hkcdPlanarEntity  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkcdPlanarGeometry };
		static constexpr auto VTABLE{ VTABLE::hkcdPlanarGeometry };

		// members
		std::uint8_t unk18[0x18];  // 18
	};
	static_assert(sizeof(hkcdPlanarGeometry) == 0x30);

	/**
	 * A hkcdPlanarEntity of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hkcdPlanarSolid :
		public hkcdPlanarEntity  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkcdPlanarSolid };
		static constexpr auto VTABLE{ VTABLE::hkcdPlanarSolid };

		struct NodeStorage;

		// members
		std::uint8_t unk18[0x18];  // 18
	};
	static_assert(sizeof(hkcdPlanarSolid) == 0x30);

	/**
	 * A hkcdPlanarEntity of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hkcdVertexGeometry :
		public hkcdPlanarEntity  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkcdVertexGeometry };
		static constexpr auto VTABLE{ VTABLE::hkcdVertexGeometry };

		// members
		std::uint8_t unk18[0xDC8];  // 18
	};
	static_assert(sizeof(hkcdVertexGeometry) == 0xDE0);

	/**
	 * A hkReferencedObject of the engine's. Its fields are not mapped.
	 */
	struct __declspec(novtable) hkcdPlanarSolid::NodeStorage :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkcdPlanarSolid__NodeStorage };
		static constexpr auto VTABLE{ VTABLE::hkcdPlanarSolid__NodeStorage };

		// members
		std::uint8_t unk10[0x18];  // 10
	};
	static_assert(sizeof(hkcdPlanarSolid::NodeStorage) == 0x28);
}
