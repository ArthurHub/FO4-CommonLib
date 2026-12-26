#pragma once

#include "RE/Havok/hkRefPtr.h"
#include "RE/Havok/hkReferencedObject.h"
#include "RE/Havok/hkVector4.h"

namespace RE
{
	class hkbCharacterController;

	/**
	 * A hkReferencedObject of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hkbCharacterControllerDriver :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbCharacterControllerDriver };
		static constexpr auto VTABLE{ VTABLE::hkbCharacterControllerDriver };

		// members
		hkRefPtr<hkbCharacterController> controller;        // 10 - made by CreateController
		std::uint64_t                    pad18;             // 18
		std::uint8_t                     unk20[0x24];       // 20 - two vectors and a float, 0 from Reset
		bool                             unk44;             // 44 - IsSupported's answer is its opposite
		std::uint8_t                     pad45[0xB];        // 45
		hkVector4f                       supportingNormal;  // 50
		std::uint8_t                     unk60[0x20];       // 60
		bool                             unk80;             // 80 - true from the constructor
		std::uint8_t                     pad81[0xF];        // 81
	};
	static_assert(sizeof(hkbCharacterControllerDriver) == 0x90);
}
