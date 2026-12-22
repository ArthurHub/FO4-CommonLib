#pragma once

#include "RE/NetImmerse/NiObject.h"

namespace RE
{
	/**
	 * A NiObject of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) NiPSysCollider :
		public NiObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NiPSysCollider };
		static constexpr auto VTABLE{ VTABLE::NiPSysCollider };

		// members
		std::uint8_t unk10[0x30];  // 10
	};
	static_assert(sizeof(NiPSysCollider) == 0x40);

	/**
	 * A NiPSysCollider of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) NiPSysPlanarCollider :
		public NiPSysCollider  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NiPSysPlanarCollider };
		static constexpr auto VTABLE{ VTABLE::NiPSysPlanarCollider };

		// members
		std::uint8_t unk40[0x100];  // 40
	};
	static_assert(sizeof(NiPSysPlanarCollider) == 0x140);

	/**
	 * A NiPSysCollider of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) NiPSysSphericalCollider :
		public NiPSysCollider  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NiPSysSphericalCollider };
		static constexpr auto VTABLE{ VTABLE::NiPSysSphericalCollider };

		// members
		std::uint8_t unk40[0xA0];  // 40
	};
	static_assert(sizeof(NiPSysSphericalCollider) == 0xE0);
}
