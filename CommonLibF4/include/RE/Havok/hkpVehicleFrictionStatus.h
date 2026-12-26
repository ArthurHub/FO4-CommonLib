#pragma once

namespace RE
{
	struct hkpVehicleFrictionStatus
	{
	public:
		struct AxisStatus
		{
		public:
			// members
			float forward_slip_velocity;    // 00
			float side_slip_velocity;       // 04
			float skid_energy_density;      // 08
			float side_force;               // 0C
			float delayed_forward_impulse;  // 10
			float sideRhs;                  // 14
			float forwardRhs;               // 18
			float relativeSideForce;        // 1C
			float relativeForwardForce;     // 20
		};
		static_assert(sizeof(AxisStatus) == 0x24);

		// members
		AxisStatus axis[2];  // 00
	};
	static_assert(sizeof(hkpVehicleFrictionStatus) == 0x48);
}
