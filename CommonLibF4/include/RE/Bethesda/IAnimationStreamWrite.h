#pragma once

namespace RE
{
	/**
	 * A class of the engine's.
	 */
	class __declspec(novtable) IAnimationStreamWrite
	{
	public:
		static constexpr auto RTTI{ RTTI::IAnimationStreamWrite };
		static constexpr auto VTABLE{ VTABLE::IAnimationStreamWrite };

		// add
		virtual ~IAnimationStreamWrite();  // 00
		virtual void Unk_01();             // 01
		virtual void Unk_02();             // 02
		virtual void Unk_03();             // 03
		virtual void Unk_04();             // 04
		virtual void Unk_05();             // 05
		virtual void Unk_06();             // 06
		virtual void Unk_07();             // 07
		virtual void Unk_08();             // 08
		virtual void Unk_09();             // 09
		virtual void Unk_0A();             // 0A
		virtual void Unk_0B();             // 0B
		virtual void Unk_0C();             // 0C
		virtual void Unk_0D();             // 0D
		virtual void Unk_0E();             // 0E
	};
	static_assert(sizeof(IAnimationStreamWrite) == 0x8);

	/**
	 * A IAnimationStreamWrite of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) AnimationStreamSaveGame :
		public IAnimationStreamWrite  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::AnimationStreamSaveGame };
		static constexpr auto VTABLE{ VTABLE::AnimationStreamSaveGame };

		// members
		std::uint8_t unk08[0x8];  // 08
	};
	static_assert(sizeof(AnimationStreamSaveGame) == 0x10);
}
