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
		hkArray<InternalLegData> internalLegData;             // 10
		hkVector4f               modelOffset;                 // 20 - what the feedback adds to the character's place
		hkVector4f               alignWithGroundRotation;     // 30 - a quaternion: leans the character with the slope
		hkArray<std::byte>       previousAnkleRotations;      // 40 - one for each leg
		hkBitField               previousSetup;               // 50 - a bit for each leg
		float                    worldFromModelFeedback;      // 68
		float                    previousEnabled;             // 6C - how far the foot placement was on in the last step, 0 to 1
		bool                     isSetUp;                     // 70
		bool                     isGroundPositionValid;       // 71
		bool                     isDisabled;                  // 72
		std::uint8_t             pad73;                       // 73
		float                    timestep;                    // 74
		float                    worldFromModelFeedbackGain;  // 78
		std::uint32_t            pad7C;                       // 7C
	};
	static_assert(sizeof(hkbFootIkDriver) == 0x80);
}
