#pragma once

namespace RE
{
	struct hkbKeyFrameControlData
	{
	public:
		// members
		float hierarchyGain;               // 00 - default 0.17
		float velocityDamping;             // 04
		float accelerationGain;            // 08 - default 1
		float velocityGain;                // 0C - default 0.6
		float positionGain;                // 10 - default 0.05
		float positionMaxLinearVelocity;   // 14 - default 1.4
		float positionMaxAngularVelocity;  // 18 - default 1.8
		float snapGain;                    // 1C - default 0.1
		float snapMaxLinearVelocity;       // 20 - default 0.3
		float snapMaxAngularVelocity;      // 24 - default 0.3
		float snapMaxLinearDistance;       // 28 - default 0.03
		float snapMaxAngularDistance;      // 2C - default 0.1
	};
	static_assert(sizeof(hkbKeyFrameControlData) == 0x30);

	struct hkbPoweredRagdollControlData
	{
	public:
		// members
		alignas(0x10) float maxForce;        // 00 - default 50
		float tau;                           // 04 - default 0.8
		float damping;                       // 08 - default 1
		float proportionalRecoveryVelocity;  // 0C - default 2
		float constantRecoveryVelocity;      // 10 - default 1
	};
	static_assert(sizeof(hkbPoweredRagdollControlData) == 0x20);

	struct hkbRigidBodyRagdollControlData
	{
	public:
		// members
		alignas(0x10) hkbKeyFrameControlData keyFrameControlData;  // 00
		float durationToBlend;                                     // 30
	};
	static_assert(sizeof(hkbRigidBodyRagdollControlData) == 0x40);
}
