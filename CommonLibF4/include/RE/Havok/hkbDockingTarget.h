#pragma once

#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's. It adds no fields to hkReferencedObject.
	 */
	class __declspec(novtable) hkbDockingTarget :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbDockingTarget };
		static constexpr auto VTABLE{ VTABLE::hkbDockingTarget };

		// add
		virtual void GetDockedTransform();  // 04 - PDB: hkbLineDockingTarget::getDockedTransform(hkQsTransformf&,float,float,hkQsTransformf&)
	};
	static_assert(sizeof(hkbDockingTarget) == 0x10);

	/**
	 * A hkbDockingTarget of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hkbLineDockingTarget :
		public hkbDockingTarget  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbLineDockingTarget };
		static constexpr auto VTABLE{ VTABLE::hkbLineDockingTarget };

		// members
		std::uint8_t unk10[0x70];  // 10
	};
	static_assert(sizeof(hkbLineDockingTarget) == 0x80);

	/**
	 * A hkbDockingTarget of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hkbPlaneDockingTarget :
		public hkbDockingTarget  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbPlaneDockingTarget };
		static constexpr auto VTABLE{ VTABLE::hkbPlaneDockingTarget };

		// members
		std::uint8_t unk10[0x20];  // 10
	};
	static_assert(sizeof(hkbPlaneDockingTarget) == 0x30);
}
