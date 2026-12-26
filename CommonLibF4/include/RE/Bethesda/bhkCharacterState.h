#pragma once

#include "RE/Havok/hknpCharacterState.h"

namespace RE
{
	class bhkCharacterController;

	/**
	 * A hknpCharacterState of the engine's. It adds no fields to hknpCharacterState.
	 */
	class __declspec(novtable) bhkCharacterState :
		public hknpCharacterState  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::bhkCharacterState };
		static constexpr auto VTABLE{ VTABLE::bhkCharacterState };

		using hknpCharacterState::Update;

		// add
		virtual void Update(bhkCharacterController& a_controller);  // 09 - result unproven (void kept)
	};
	static_assert(sizeof(bhkCharacterState) == 0x10);

	/**
	 * A bhkCharacterState of the engine's. It adds no fields to bhkCharacterState.
	 */
	class __declspec(novtable) bhkCharacterStateClimbing :
		public bhkCharacterState  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::bhkCharacterStateClimbing };
		static constexpr auto VTABLE{ VTABLE::bhkCharacterStateClimbing };
	};
	static_assert(sizeof(bhkCharacterStateClimbing) == 0x10);

	/**
	 * A bhkCharacterState of the engine's. It adds no fields to bhkCharacterState.
	 */
	class __declspec(novtable) bhkCharacterStateFloating :
		public bhkCharacterState  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::bhkCharacterStateFloating };
		static constexpr auto VTABLE{ VTABLE::bhkCharacterStateFloating };
	};
	static_assert(sizeof(bhkCharacterStateFloating) == 0x10);

	/**
	 * A bhkCharacterState of the engine's. It adds no fields to bhkCharacterState.
	 */
	class __declspec(novtable) bhkCharacterStateFlying :
		public bhkCharacterState  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::bhkCharacterStateFlying };
		static constexpr auto VTABLE{ VTABLE::bhkCharacterStateFlying };
	};
	static_assert(sizeof(bhkCharacterStateFlying) == 0x10);

	/**
	 * A bhkCharacterState of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) bhkCharacterStateInAir :
		public bhkCharacterState  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::bhkCharacterStateInAir };
		static constexpr auto VTABLE{ VTABLE::bhkCharacterStateInAir };

		// members
		float         gain;   // 10 - of the movement in the air: hknpCharacterMovementUtil::calculateMovement's
		std::uint32_t pad14;  // 14
	};
	static_assert(sizeof(bhkCharacterStateInAir) == 0x18);

	/**
	 * A bhkCharacterState of the engine's. It adds no fields to bhkCharacterState.
	 */
	class __declspec(novtable) bhkCharacterStateJumping :
		public bhkCharacterState  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::bhkCharacterStateJumping };
		static constexpr auto VTABLE{ VTABLE::bhkCharacterStateJumping };
	};
	static_assert(sizeof(bhkCharacterStateJumping) == 0x10);

	/**
	 * A bhkCharacterState of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) bhkCharacterStateOnGround :
		public bhkCharacterState  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::bhkCharacterStateOnGround };
		static constexpr auto VTABLE{ VTABLE::bhkCharacterStateOnGround };

		// members
		bool         clearsVerticalVelocity;  // 10 - true from the constructor: walking off an edge starts the fall at speed 0
		std::uint8_t pad11[7];                // 11
	};
	static_assert(sizeof(bhkCharacterStateOnGround) == 0x18);

	/**
	 * A bhkCharacterState of the engine's. It adds no fields to bhkCharacterState.
	 */
	class __declspec(novtable) bhkCharacterStateSwimming :
		public bhkCharacterState  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::bhkCharacterStateSwimming };
		static constexpr auto VTABLE{ VTABLE::bhkCharacterStateSwimming };
	};
	static_assert(sizeof(bhkCharacterStateSwimming) == 0x10);
}
