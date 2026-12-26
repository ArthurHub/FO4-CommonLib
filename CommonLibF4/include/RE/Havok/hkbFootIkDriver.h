#pragma once

#include "RE/Havok/hkArray.h"
#include "RE/Havok/hkBitField.h"
#include "RE/Havok/hkReferencedObject.h"
#include "RE/Havok/hkVector4.h"

namespace RE
{
	class hkaFootPlacementIkSolver;

	/**
	 * A hkReferencedObject of the engine's.
	 */
	class __declspec(novtable) hkbFootIkDriver :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbFootIkDriver };
		static constexpr auto VTABLE{ VTABLE::hkbFootIkDriver };

		/**
		 * What the driver keeps for a leg.
		 */
		struct InternalLegData
		{
		public:
			// members
			hkVector4f                unk00;   // 00
			hkVector4f                unk10;   // 10
			hkaFootPlacementIkSolver* solver;  // 20 - made by Setup
			float                     unk28;   // 28
			bool                      unk2C;   // 2C
			bool                      unk2D;   // 2D
			std::uint16_t             pad2E;   // 2E
		};
		static_assert(sizeof(InternalLegData) == 0x30);

		// members
		hkArray<InternalLegData> internalLegData;         // 10
		hkVector4f               modelOffset;             // 20 - what the feedback adds to the character's place
		hkVector4f               unk30;                   // 30 - a rotation
		hkArray<std::byte>       unk40;                   // 40 - one for each leg
		hkBitField               unk50;                   // 50 - a bit for each leg
		float                    worldFromModelFeedback;  // 68
		float                    unk6C;                   // 6C
		bool                     unk70;                   // 70
		bool                     unk71;                   // 71
		bool                     isDisabled;              // 72
		std::uint8_t             pad73;                   // 73
		float                    timestep;                // 74
		std::uint32_t            unk78;                   // 78
		std::uint32_t            pad7C;                   // 7C
	};
	static_assert(sizeof(hkbFootIkDriver) == 0x80);
}
