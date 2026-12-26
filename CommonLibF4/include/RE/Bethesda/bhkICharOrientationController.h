#pragma once

#include "RE/Bethesda/BSTSingleton.h"
#include "RE/Havok/hkVector4.h"

namespace RE
{
	/**
	 * A class of the engine's.
	 */
	class __declspec(novtable) bhkICharOrientationController
	{
	public:
		static constexpr auto RTTI{ RTTI::bhkICharOrientationController };
		static constexpr auto VTABLE{ VTABLE::bhkICharOrientationController };

		// add
		virtual ~bhkICharOrientationController();                                                                                                      // 00
		virtual void SetSizeImpl();                                                                                                                    // 01 - PDB: bhkBipedOrientationController::SetSizeImpl(bhkCharacterController&,float)
		virtual void UpdateSupportQueryLocationsImpl();                                                                                                // 02 - PDB: bhkQuadOrientationController::UpdateSupportQueryLocationsImpl(bhkCharacterController&)
		virtual void AddToClosestSupportImpl();                                                                                                        // 03 - PDB: bhkQuadOrientationController::AddToClosestSupportImpl(hkVector4f&)
		virtual void AdjustCastBasedOnSupportImpl();                                                                                                   // 04 - PDB: bhkQuadOrientationController::AdjustCastBasedOnSupportImpl(bhkCharacterController&,hkVector4f&,hkVector4f&)
		virtual void AdjustMovingBumpedObjectImpl();                                                                                                   // 05 - PDB: bhkBipedOrientationController::AdjustMovingBumpedObjectImpl(bhkCharacterController&,hkVector4f&,float,hkVector4f&)
		virtual void ApplyRotationForBumpedCharacterImpl();                                                                                            // 06 - PDB: bhkQuadOrientationController::ApplyRotationForBumpedCharacterImpl(bhkCharacterController&,hkContactPoint&,bhkCharacterController&)
		virtual bool IsSupportInReachImpl(bhkCharacterController& a_controller, float a_reach, float a_height, std::int32_t a_leg, bool& a_isWithin);  // 07 - whether a_height is more than a_reach above the support of a leg; above it by less it answers false and sets a_isWithin. False for bipeds
		virtual void CalculatePitchAndRollImpl();                                                                                                      // 08 - PDB: bhkBipedOrientationController::CalculatePitchAndRollImpl(bhkCharacterController&)
		virtual void ResetSupportImpl();                                                                                                               // 09 - before each move, and when the state changes; nothing for bipeds
		virtual bool HasSupportImpl();                                                                                                                 // 0A - true from the quad's; the biped's does nothing
		virtual void PostCollideImpl();                                                                                                                // 0B - from bhkCharRigidBodyController::PostCollide; nothing in either
		virtual void SetWorldImpl();                                                                                                                   // 0C - from bhkCharacterController::SetWorld; nothing in either
		virtual void MoveImpl();                                                                                                                       // 0D - from bhkCharacterController::Move; nothing in either
		virtual void SetNoSimImpl();                                                                                                                   // 0E - from bhkCharacterController::SetNoSim; nothing in both
	};
	static_assert(sizeof(bhkICharOrientationController) == 0x8);

	/**
	 * A bhkICharOrientationController of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) bhkBipedOrientationController :
		public bhkICharOrientationController,                  // 00
		public BSTSingletonSDM<bhkBipedOrientationController>  // 08
	{
	public:
		static constexpr auto RTTI{ RTTI::bhkBipedOrientationController };
		static constexpr auto VTABLE{ VTABLE::bhkBipedOrientationController };

		// members
		std::uint8_t pad09[7];  // 09
	};
	static_assert(sizeof(bhkBipedOrientationController) == 0x10);

	/**
	 * A bhkICharOrientationController of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) bhkQuadOrientationController :
		public bhkICharOrientationController  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::bhkQuadOrientationController };
		static constexpr auto VTABLE{ VTABLE::bhkQuadOrientationController };

		// members
		std::uint64_t pad08;                  // 08
		hkVector4f    supportQueryPoints[4];  // 10 - by leg: where its support is looked for
		hkVector4f    supportOffsets[4];      // 50 - the same in the character's space
		hkVector4f    supportSums[4];         // 90 - by leg: the sum of the supports found
		std::int32_t  numSupports[4];         // D0
	};
	static_assert(sizeof(bhkQuadOrientationController) == 0xE0);
}
