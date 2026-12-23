#pragma once

namespace RE
{
	/**
	 * A class of the engine's.
	 */
	class __declspec(novtable) IAIWorldLocation
	{
	public:
		static constexpr auto RTTI{ RTTI::IAIWorldLocation };
		static constexpr auto VTABLE{ VTABLE::IAIWorldLocation };

		// add
		virtual ~IAIWorldLocation();  // 00
		virtual void Unk_01();        // 01
		virtual void Unk_02();        // 02
		virtual void Unk_03();        // 03
		virtual void Unk_04();        // 04
		virtual void Unk_05();        // 05
		virtual void Unk_06();        // 06
		virtual void Unk_07();        // 07
		virtual void Unk_08();        // 08
		virtual void Unk_09();        // 09
		virtual void Unk_0A();        // 0A
		virtual void Unk_0B();        // 0B
		virtual void Unk_0C();        // 0C
		virtual void Unk_0D();        // 0D
		virtual void Unk_0E();        // 0E
		virtual void Unk_0F();        // 0F
		virtual void Unk_10();        // 10
		virtual void Unk_11();        // 11
		virtual void Unk_12();        // 12
		virtual void Unk_13();        // 13
		virtual void Unk_14();        // 14
		virtual void Unk_15();        // 15
		virtual void Unk_16();        // 16
		virtual void Unk_17();        // 17
		virtual void Unk_18();        // 18
		virtual void Unk_19();        // 19
		virtual void Unk_1A();        // 1A
	};
	static_assert(sizeof(IAIWorldLocation) == 0x8);

	/**
	 * A IAIWorldLocation of the engine's. It adds no fields to IAIWorldLocation.
	 */
	class __declspec(novtable) BGSAIWorldLocation :
		public IAIWorldLocation  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSAIWorldLocation };
		static constexpr auto VTABLE{ VTABLE::BGSAIWorldLocation };
	};
	static_assert(sizeof(BGSAIWorldLocation) == 0x8);
}
