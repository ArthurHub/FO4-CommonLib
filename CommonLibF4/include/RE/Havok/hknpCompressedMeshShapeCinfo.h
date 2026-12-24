#pragma once

namespace RE
{
	/**
	 * A class of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hknpCompressedMeshShapeCinfo
	{
	public:
		static constexpr auto RTTI{ RTTI::hknpCompressedMeshShapeCinfo };
		static constexpr auto VTABLE{ VTABLE::hknpCompressedMeshShapeCinfo };

		// add
		virtual ~hknpCompressedMeshShapeCinfo();  // 00
		virtual void Unk_01();                    // 01
		virtual void Unk_02();                    // 02
		virtual void Unk_03();                    // 03
		virtual void Unk_04();                    // 04
		virtual void Unk_05();                    // 05
		virtual void Unk_06();                    // 06
		virtual void Unk_07();                    // 07
		virtual void Unk_08();                    // 08

		// members
		std::uint8_t unk08[0x30];  // 08
	};
	static_assert(sizeof(hknpCompressedMeshShapeCinfo) == 0x38);

	/**
	 * A hknpCompressedMeshShapeCinfo of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hknpDefaultCompressedMeshShapeCinfo :
		public hknpCompressedMeshShapeCinfo  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hknpDefaultCompressedMeshShapeCinfo };
		static constexpr auto VTABLE{ VTABLE::hknpDefaultCompressedMeshShapeCinfo };

		// members
		std::uint8_t unk38[0x18];  // 38
	};
	static_assert(sizeof(hknpDefaultCompressedMeshShapeCinfo) == 0x50);
}
