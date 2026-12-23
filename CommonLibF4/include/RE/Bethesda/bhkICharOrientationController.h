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
		virtual ~bhkICharOrientationController();  // 00
		virtual void Unk_01();                     // 01
		virtual void Unk_02();                     // 02
		virtual void Unk_03();                     // 03
		virtual void Unk_04();                     // 04
		virtual void Unk_05();                     // 05
		virtual void Unk_06();                     // 06
		virtual void Unk_07();                     // 07
		virtual void Unk_08();                     // 08
		virtual void Unk_09();                     // 09
		virtual void Unk_0A();                     // 0A
		virtual void Unk_0B();                     // 0B
		virtual void Unk_0C();                     // 0C
		virtual void Unk_0D();                     // 0D
		virtual void Unk_0E();                     // 0E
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
