#pragma once

#include "RE/Bethesda/BSTSmartPointer.h"
#include "RE/Bethesda/IMovementInterface.h"

namespace RE
{
	/**
	 * A BSIntrusiveRefCounted of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) MovementArbiter :
		public BSIntrusiveRefCounted  // 08
	{
	public:
		static constexpr auto RTTI{ RTTI::MovementArbiter };
		static constexpr auto VTABLE{ VTABLE::MovementArbiter };

		// add
		virtual ~MovementArbiter();  // 00
		virtual void Unk_01();       // 01
		virtual void Unk_02();       // 02
		virtual void Unk_03();       // 03
		virtual void Unk_04();       // 04
		virtual void Unk_05();       // 05
		virtual void Unk_06();       // 06
		virtual void Unk_07();       // 07
		virtual void Unk_08();       // 08
		virtual void Unk_09();       // 09
		virtual void Unk_0A();       // 0A
		virtual void Unk_0B();       // 0B
		virtual void Unk_0C();       // 0C
		virtual void Unk_0D();       // 0D
		virtual void Unk_0E();       // 0E
		virtual void Unk_0F();       // 0F
		virtual void Unk_10();       // 10
		virtual void Unk_11();       // 11

		// members
		std::uint8_t unk0C[0xC];  // 0C
	};
	static_assert(sizeof(MovementArbiter) == 0x18);

	/**
	 * A MovementArbiter of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) MovementHandlerArbiter :
		public MovementArbiter  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::MovementHandlerArbiter };
		static constexpr auto VTABLE{ VTABLE::MovementHandlerArbiter };

		// members
		std::uint8_t unk18[0x68];  // 18
	};
	static_assert(sizeof(MovementHandlerArbiter) == 0x80);

	/**
	 * A MovementArbiter of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) MovementPathManagerArbiter :
		public MovementArbiter,            // 00
		public IMovementSetGoal,           // 18
		public IMovementQueryPathingState  // 20
	{
	public:
		static constexpr auto RTTI{ RTTI::MovementPathManagerArbiter };
		static constexpr auto VTABLE{ VTABLE::MovementPathManagerArbiter };

		// members
		std::uint8_t unk28[0x58];  // 28
	};
	static_assert(sizeof(MovementPathManagerArbiter) == 0x80);

	/**
	 * A MovementArbiter of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) MovementPostUpdateArbiter :
		public MovementArbiter,       // 00
		public IMovementQueryDeltas,  // 18
		public IMovementDeltaStore    // 20
	{
	public:
		static constexpr auto RTTI{ RTTI::MovementPostUpdateArbiter };
		static constexpr auto VTABLE{ VTABLE::MovementPostUpdateArbiter };

		// members
		std::uint8_t unk28[0x88];  // 28
	};
	static_assert(sizeof(MovementPostUpdateArbiter) == 0xB0);

	/**
	 * A MovementArbiter of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) MovementTweenerArbiter :
		public MovementArbiter,       // 00
		public IMovementSetTweener,   // 18
		public IMovementQueryTweener  // 20
	{
	public:
		static constexpr auto RTTI{ RTTI::MovementTweenerArbiter };
		static constexpr auto VTABLE{ VTABLE::MovementTweenerArbiter };

		// members
		std::uint8_t unk28[0xE8];  // 28
	};
	static_assert(sizeof(MovementTweenerArbiter) == 0x110);
}
