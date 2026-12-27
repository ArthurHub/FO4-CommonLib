#pragma once

#include "RE/Bethesda/BSTSmartPointer.h"
#include "RE/NetImmerse/NiPoint.h"

namespace RE
{
	class BSPathingStreamRead;
	class BSPathingStreamWrite;

	/**
	 * The speeds and accelerations a movement request runs with: a reference-counted interface whose two engine
	 * classes, MovementParameters and MovementParametersFixed, keep the same seven floats from 10 on.
	 */
	class __declspec(novtable) IMovementParameters :
		public BSIntrusiveRefCounted  // 08
	{
	public:
		static constexpr auto RTTI{ RTTI::IMovementParameters };
		static constexpr auto VTABLE{ VTABLE::IMovementParameters };

		virtual ~IMovementParameters();  // 00

		// add
		virtual float         GetMaxSpeed() const = 0;                       // 01
		virtual float         Unk_02() const = 0;                            // 02
		virtual float         Unk_03() const = 0;                            // 03
		virtual float         GetAngleAcceleration() const = 0;              // 04
		virtual void          Unk_05(float* a_out) const = 0;                // 05 - copies the three floats at 10 to a_out
		virtual std::uint32_t GetType() const = 0;                           // 06
		virtual void          Write(BSPathingStreamWrite& a_dst) const = 0;  // 07
		virtual void          Read(BSPathingStreamRead& a_src) = 0;          // 08
	};
	static_assert(sizeof(IMovementParameters) == 0x10);

	/**
	 * The IMovementParameters a movement request is made with. Its getters return its floats as they are; Write
	 * writes 1C, 20, 24, then 10, 14, 18.
	 */
	class __declspec(novtable) MovementParameters :
		public IMovementParameters  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::MovementParameters };
		static constexpr auto VTABLE{ VTABLE::MovementParameters };

		~MovementParameters() override;  // 00

		// override (IMovementParameters)
		float         GetMaxSpeed() const override;                       // 01
		float         Unk_02() const override;                            // 02
		float         Unk_03() const override;                            // 03
		float         GetAngleAcceleration() const override;              // 04
		void          Unk_05(float* a_out) const override;                // 05
		std::uint32_t GetType() const override;                           // 06
		void          Write(BSPathingStreamWrite& a_dst) const override;  // 07
		void          Read(BSPathingStreamRead& a_src) override;          // 08

		// members
		NiPoint3      rotationSpeedMult;  // 10
		float         maxSpeed;           // 1C
		float         acceleration;       // 20
		float         deceleration;       // 24
		float         angleAcceleration;  // 28
		std::uint32_t unk2C;              // 2C
	};
	static_assert(sizeof(MovementParameters) == 0x30);
	static_assert(offsetof(MovementParameters, maxSpeed) == 0x1C);
	static_assert(offsetof(MovementParameters, angleAcceleration) == 0x28);

	/**
	 * The IMovementParameters of a fixed movement: GetMaxSpeed and GetAngleAcceleration scale its floats at 1C and 28
	 * by the actor the reference at 2C resolves to; slots 02 and 03 return one constant.
	 */
	class __declspec(novtable) MovementParametersFixed :
		public IMovementParameters  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::MovementParametersFixed };
		static constexpr auto VTABLE{ VTABLE::MovementParametersFixed };

		~MovementParametersFixed() override;  // 00

		// override (IMovementParameters)
		float         GetMaxSpeed() const override;                       // 01
		float         Unk_02() const override;                            // 02
		float         Unk_03() const override;                            // 03
		float         GetAngleAcceleration() const override;              // 04
		void          Unk_05(float* a_out) const override;                // 05
		std::uint32_t GetType() const override;                           // 06
		void          Write(BSPathingStreamWrite& a_dst) const override;  // 07
		void          Read(BSPathingStreamRead& a_src) override;          // 08

		// members
		NiPoint3      maxRotationSpeedMult;  // 10
		float         maxSpeed;              // 1C
		float         acceleration;          // 20
		float         deceleration;          // 24
		float         unk28;                 // 28
		std::uint32_t unk2C;                 // 2C
	};
	static_assert(sizeof(MovementParametersFixed) == 0x30);
}
