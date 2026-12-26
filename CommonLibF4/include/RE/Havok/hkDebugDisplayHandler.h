#pragma once

namespace RE
{
	class hkDisplayGeometry;
	class hkDisplayGeometryBuilder;

	/**
	 * A class of the engine's.
	 */
	class __declspec(novtable) hkDebugDisplayHandler
	{
	public:
		static constexpr auto RTTI{ RTTI::hkDebugDisplayHandler };
		static constexpr auto VTABLE{ VTABLE::hkDebugDisplayHandler };

		using Hash = std::uint64_t;

		// add
		virtual ~hkDebugDisplayHandler();                                                                                                              // 00
		virtual hkResult AddGeometry(hkDisplayGeometry* a_displayGeometry, std::uint64_t a_number1, std::int32_t a_number2, std::uint64_t a_number3);  // 02
		virtual void     Unk_01();                                                                                                                     // 01
		virtual void     Unk_03();                                                                                                                     // 03
		virtual void     Unk_04();                                                                                                                     // 04
		virtual void     Unk_05();                                                                                                                     // 05
		virtual void     Unk_06();                                                                                                                     // 06
		virtual void     Unk_07();                                                                                                                     // 07
		virtual void     Unk_09();                                                                                                                     // 09
		virtual void     Unk_08();                                                                                                                     // 08
		virtual hkResult UpdateGeometries(hkTransformf* a_transform, std::uint64_t* a_number1, std::int32_t a_number2, std::int32_t a_number3);        // 0A
		virtual void     Unk_0B();                                                                                                                     // 0B
		virtual void     Unk_0C();                                                                                                                     // 0C
		virtual void     Unk_0D();                                                                                                                     // 0D
		virtual void     Unk_0E();                                                                                                                     // 0E
		virtual void     Unk_0F();                                                                                                                     // 0F
		virtual void     Unk_10();                                                                                                                     // 10
		virtual void     Unk_11();                                                                                                                     // 11
		virtual void     Unk_12();                                                                                                                     // 12
		virtual void     Unk_13();                                                                                                                     // 13
		virtual void     Unk_14();                                                                                                                     // 14
		virtual void     Unk_15();                                                                                                                     // 15
		virtual void     Unk_16();                                                                                                                     // 16
		virtual void     Unk_17();                                                                                                                     // 17
		virtual void     Unk_18();                                                                                                                     // 18
		virtual void     Unk_19();                                                                                                                     // 19
		virtual void     Unk_1A();                                                                                                                     // 1A
		virtual void     Unk_1C();                                                                                                                     // 1C
		virtual void     Unk_1B();                                                                                                                     // 1B
		virtual void     Unk_1D();                                                                                                                     // 1D
		virtual void     Unk_1E();                                                                                                                     // 1E
		virtual void     Unk_1F();                                                                                                                     // 1F
		virtual void     Unk_20();                                                                                                                     // 20
		virtual void     AddGeometryLazily();                                                                                                          // 21 - PDB: hkDebugDisplayHandler::addGeometryLazily(hkReferencedObject*,hkDisplayGeometryBuilder*,hkTransformf&,unsigned___int64,int,unsigned___int64)
		virtual void     Unk_22();                                                                                                                     // 22
		virtual void     Unk_23();                                                                                                                     // 23
		virtual void     Unk_24();                                                                                                                     // 24
	};
	static_assert(sizeof(hkDebugDisplayHandler) == 0x8);
}
