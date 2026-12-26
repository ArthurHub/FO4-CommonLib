#pragma once

#include "RE/Havok/hkBaseTypes.h"
#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's.
	 */
	class __declspec(novtable) hkbAttachmentSetup :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbAttachmentSetup };
		static constexpr auto VTABLE{ VTABLE::hkbAttachmentSetup };

		enum class AttachmentType : std::int8_t
		{
			kKeyframeRigidBody = 0,
			kBallSocketConstraint = 1,
			kRagdollConstraint = 2,
			kSetWorldFromModel = 3,
			kNone = 4
		};

		// members
		float                               blendInTime;            // 10
		float                               moveAttacherFraction;   // 14
		float                               gain;                   // 18 - default 0.3
		float                               extrapolationTimeStep;  // 1C
		float                               fixUpGain;              // 20
		float                               maxLinearDistance;      // 24 - default 1
		float                               maxAngularDistance;     // 28 - default 180
		hkEnum<AttachmentType, std::int8_t> attachmentType;         // 2C
	};
	static_assert(sizeof(hkbAttachmentSetup) == 0x30);
}
