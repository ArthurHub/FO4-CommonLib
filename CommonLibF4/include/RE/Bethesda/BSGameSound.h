#pragma once

namespace RE
{
	/**
	 * A class of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) BSGameSound
	{
	public:
		static constexpr auto RTTI{ RTTI::BSGameSound };
		static constexpr auto VTABLE{ VTABLE::BSGameSound };

		// add
		virtual void Unk_00();  // 00
		virtual void Unk_01();  // 01 - BSGameSound::`vector_deleting_destructor'
		virtual void Unk_02();  // 02
		virtual void Unk_03();  // 03
		virtual void Unk_04();  // 04
		virtual void Unk_05();  // 05
		virtual void Unk_06();  // 06
		virtual void Unk_07();  // 07
		virtual void Unk_08();  // 08
		virtual void Unk_09();  // 09
		virtual void Unk_0A();  // 0A
		virtual void Unk_0B();  // 0B - BSGameSound::Copy
		virtual void Unk_0C();  // 0C
		virtual void Unk_0D();  // 0D - BSGameSound::Update
		virtual void Unk_0E();  // 0E
		virtual void Unk_0F();  // 0F
		virtual void Unk_10();  // 10
		virtual void Unk_11();  // 11
		virtual void Unk_12();  // 12
		virtual void Unk_13();  // 13
		virtual void Unk_14();  // 14
		virtual void Unk_15();  // 15
		virtual void Unk_16();  // 16
		virtual void Unk_17();  // 17
		virtual void Unk_18();  // 18
		virtual void Unk_19();  // 19
		virtual void Unk_1A();  // 1A
		virtual void Unk_1B();  // 1B
		virtual void Unk_1C();  // 1C

		// members
		std::uint8_t unk08[0xC0];  // 08
	};
	static_assert(sizeof(BSGameSound) == 0xC8);

	/**
	 * A BSGameSound of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) BSNullImplGameSound :
		public BSGameSound  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSNullImplGameSound };
		static constexpr auto VTABLE{ VTABLE::BSNullImplGameSound };

		// members
		std::uint8_t unkC8[0x10];  // C8
	};
	static_assert(sizeof(BSNullImplGameSound) == 0xD8);
}
