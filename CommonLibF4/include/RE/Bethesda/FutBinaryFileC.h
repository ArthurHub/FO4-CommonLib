#pragma once

namespace RE
{
	/**
	 * The FaceGen SDK's binary file: 0x50 with the same offsets on all four runtimes (sized delete on 1.10.984 and later,
	 * the same furthest byte in its own code on 1.10.163 and VR). Its fields are not mapped.
	 */
	class __declspec(novtable) FutBinaryFileC
	{
	public:
		static constexpr auto RTTI{ RTTI::FutBinaryFileC };
		static constexpr auto VTABLE{ VTABLE::FutBinaryFileC };

		// add
		virtual ~FutBinaryFileC();  // 00
		virtual void Unk_01();      // 01
		virtual void Unk_02();      // 02
		virtual void Unk_03();      // 03
		virtual void Unk_04();      // 04
		virtual void Unk_05();      // 05
		virtual void Unk_06();      // 06
		virtual void Unk_07();      // 07
		virtual void Unk_08();      // 08
		virtual void Unk_09();      // 09
		virtual void Unk_0A();      // 0A
		virtual void Unk_0B();      // 0B

		// members
		std::uint8_t unk08[0x48];  // 08
	};
	static_assert(sizeof(FutBinaryFileC) == 0x50);

	/**
	 * A FutBinaryFileC over a BSResource stream: 0x58 with the same offsets on all four runtimes (its constructor, sized
	 * delete on 1.10.984 and later). Its fields are not mapped.
	 */
	class __declspec(novtable) BSResourceFaceGenBinaryFile :
		public FutBinaryFileC  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSResourceFaceGenBinaryFile };
		static constexpr auto VTABLE{ VTABLE::BSResourceFaceGenBinaryFile };

		// members
		std::uint8_t unk50[0x8];  // 50
	};
	static_assert(sizeof(BSResourceFaceGenBinaryFile) == 0x58);
}
