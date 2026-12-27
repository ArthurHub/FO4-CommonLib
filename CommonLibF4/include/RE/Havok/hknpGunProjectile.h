#pragma once

#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	class hknpWorld;

	/**
	 * A hkReferencedObject of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hknpGunProjectile :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hknpGunProjectile };
		static constexpr auto VTABLE{ VTABLE::hknpGunProjectile };

		// add
		virtual void onDestroy(hknpWorld* a_npWorld);  // 04
		virtual void Unk_05();                         // 05
		virtual void Unk_06();                         // 06

		// members
		std::uint8_t unk10[0x18];  // 10
	};
	static_assert(sizeof(hknpGunProjectile) == 0x28);
}
