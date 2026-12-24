#pragma once

#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's. It adds no fields to hkReferencedObject.
	 */
	class __declspec(novtable) hknpSurfaceVelocity :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hknpSurfaceVelocity };
		static constexpr auto VTABLE{ VTABLE::hknpSurfaceVelocity };

		// add
		virtual void CalcSurfaceVelocity();  // 04 - PDB: hknpLinearSurfaceVelocity::calcSurfaceVelocity(hkVector4f&,hkVector4f&,hkTransformf&,hkVector4f*,hkVector4f*)
	};
	static_assert(sizeof(hknpSurfaceVelocity) == 0x10);

	/**
	 * A hknpSurfaceVelocity of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hknpCircularSurfaceVelocity :
		public hknpSurfaceVelocity  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hknpCircularSurfaceVelocity };
		static constexpr auto VTABLE{ VTABLE::hknpCircularSurfaceVelocity };

		// members
		std::uint8_t unk10[0x30];  // 10
	};
	static_assert(sizeof(hknpCircularSurfaceVelocity) == 0x40);

	/**
	 * A hknpSurfaceVelocity of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hknpLinearSurfaceVelocity :
		public hknpSurfaceVelocity  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hknpLinearSurfaceVelocity };
		static constexpr auto VTABLE{ VTABLE::hknpLinearSurfaceVelocity };

		// members
		std::uint8_t unk10[0x30];  // 10
	};
	static_assert(sizeof(hknpLinearSurfaceVelocity) == 0x40);
}
