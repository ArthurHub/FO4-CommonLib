#pragma once

#include "RE/Havok/hkBaseTypes.h"
#include "RE/Havok/hkMatrix3.h"
#include "RE/Havok/hkVector4.h"
#include "RE/Havok/hknpBodyCinfo.h"

namespace RE
{
	/**
	 * What hknpWorld::CreateMotion makes a motion from.
	 */
	struct hknpMotionCinfo
	{
	public:
		/**
		 * A dynamic motion of mass 1 at the origin, with the default motion properties.
		 */
		hknpMotionCinfo()
		{
			using func_t = hknpMotionCinfo* (*)(hknpMotionCinfo*);
			static REL::Relocation<func_t> func{ REL::RelocationID(1248706, 2258369) };  // VR: tested
			func(this);
		}

		/**
		 * Makes it a keyframed motion for these bodies: infinite mass, KEYFRAMED properties, at their center of mass. The
		 * velocities stay as they are.
		 */
		void InitializeAsKeyFramed(const hknpBodyCinfo* a_bodyCinfos, std::int32_t a_numBodies)
		{
			using func_t = decltype(&hknpMotionCinfo::InitializeAsKeyFramed);
			static REL::Relocation<func_t> func{ REL::RelocationID(1204390, 2258373) };  // VR: tested
			func(this, a_bodyCinfos, a_numBodies);
		}

		/**
		 * Makes it a dynamic motion of a_mass for these bodies, with the inertia of their shapes, at their center of mass.
		 */
		void InitializeWithMass(const hknpBodyCinfo* a_bodyCinfos, std::int32_t a_numBodies, float a_mass)
		{
			using func_t = decltype(&hknpMotionCinfo::InitializeWithMass);
			static REL::Relocation<func_t> func{ REL::RelocationID(1379720, 2258371) };  // VR: tested
			func(this, a_bodyCinfos, a_numBodies, a_mass);
		}

		/**
		 * Makes it a dynamic motion for these bodies with the mass their shapes have at a_density, the inertia of their
		 * shapes, at their center of mass.
		 */
		void InitializeWithDensity(const hknpBodyCinfo* a_bodyCinfos, std::int32_t a_numBodies, float a_density)
		{
			using func_t = decltype(&hknpMotionCinfo::InitializeWithDensity);
			static REL::Relocation<func_t> func{ REL::RelocationID(1072643, 2258372) };  // VR: tested
			func(this, a_bodyCinfos, a_numBodies, a_density);
		}

		// members
		hknpMotionPropertiesId_Handle motionPropertiesId;                    // 00
		hkBool                        enableDeactivation;                    // 02
		float                         inverseMass;                           // 04
		float                         massFactor;                            // 08
		float                         maxLinearAccelerationDistancePerStep;  // 0C
		float                         maxRotationToPreventTunneling;         // 10
		hkVector4f                    inverseInertiaLocal;                   // 20
		hkVector4f                    centerOfMassWorld;                     // 30
		hkQuaternionf                 orientation;                           // 40
		hkVector4f                    linearVelocity;                        // 50
		hkVector4f                    angularVelocity;                       // 60
	};
	static_assert(sizeof(hknpMotionCinfo) == 0x70);
}
