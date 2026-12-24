#pragma once

#include "RE/Bethesda/BSTSingleton.h"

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
		virtual ~bhkICharOrientationController();            // 00
		virtual void SetSizeImpl();                          // 01 - PDB: bhkBipedOrientationController::SetSizeImpl(bhkCharacterController&,float)
		virtual void UpdateSupportQueryLocationsImpl();      // 02 - PDB: bhkQuadOrientationController::UpdateSupportQueryLocationsImpl(bhkCharacterController&)
		virtual void AddToClosestSupportImpl();              // 03 - PDB: bhkQuadOrientationController::AddToClosestSupportImpl(hkVector4f&)
		virtual void AdjustCastBasedOnSupportImpl();         // 04 - PDB: bhkQuadOrientationController::AdjustCastBasedOnSupportImpl(bhkCharacterController&,hkVector4f&,hkVector4f&)
		virtual void AdjustMovingBumpedObjectImpl();         // 05 - PDB: bhkBipedOrientationController::AdjustMovingBumpedObjectImpl(bhkCharacterController&,hkVector4f&,float,hkVector4f&)
		virtual void ApplyRotationForBumpedCharacterImpl();  // 06 - PDB: bhkQuadOrientationController::ApplyRotationForBumpedCharacterImpl(bhkCharacterController&,hkContactPoint&,bhkCharacterController&)
		virtual void Unk_07();                               // 07
		virtual void CalculatePitchAndRollImpl();            // 08 - PDB: bhkBipedOrientationController::CalculatePitchAndRollImpl(bhkCharacterController&)
		virtual void Unk_09();                               // 09
		virtual void Unk_0A();                               // 0A
		virtual void Unk_0B();                               // 0B
		virtual void Unk_0C();                               // 0C
		virtual void Unk_0D();                               // 0D
		virtual void Unk_0E();                               // 0E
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
		std::uint8_t unk09[0x7];  // 09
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
		std::uint8_t unk08[0xD8];  // 08
	};
	static_assert(sizeof(bhkQuadOrientationController) == 0xE0);
}
