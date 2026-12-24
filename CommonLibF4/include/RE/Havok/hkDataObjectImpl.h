#pragma once

#include "RE/Havok/hkArray.h"

namespace RE
{
	class hkDataObjectImpl;

	/**
	 * The reference count Havok's tagged-data objects share: a vtable and the count. 0x10 on every runtime by its own
	 * deleting destructor's Havok sized delete.
	 */
	class __declspec(novtable) hkDataRefCounted
	{
	public:
		static constexpr auto RTTI{ RTTI::hkDataRefCounted };
		static constexpr auto VTABLE{ VTABLE::hkDataRefCounted };

		// add
		virtual ~hkDataRefCounted();  // 00

		// members
		std::uint8_t unk08[0x8];  // 08
	};
	static_assert(sizeof(hkDataRefCounted) == 0x10);

	/**
	 * The interface of a tagged-data array. It adds no fields to hkDataRefCounted (0x10 by its own Havok sized delete).
	 */
	class __declspec(novtable) hkDataArrayImpl :
		public hkDataRefCounted  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkDataArrayImpl };
		static constexpr auto VTABLE{ VTABLE::hkDataArrayImpl };

		// add
		virtual void Unk_01();  // 01
		virtual void Unk_02();  // 02
		virtual void Unk_03();  // 03
		virtual void Unk_04();  // 04
		virtual void Unk_05();  // 05
		virtual void Unk_06();  // 06
		virtual void Unk_07();  // 07
		virtual void Unk_08();  // 08
		virtual void Unk_09();  // 09
		virtual void Unk_0A();  // 0A
		virtual void Unk_0B();  // 0B
		virtual void Unk_0C();  // 0C
		virtual void Unk_0D();  // 0D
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
		virtual void Unk_1D();  // 1D
		virtual void Unk_1E();  // 1E
		virtual void Unk_1F();  // 1F
		virtual void Unk_20();  // 20
		virtual void Unk_21();  // 21
		virtual void Unk_22();  // 22
		virtual void Unk_23();  // 23
		virtual void Unk_24();  // 24
		virtual void Unk_25();  // 25
		virtual void Unk_26();  // 26
	};
	static_assert(sizeof(hkDataArrayImpl) == 0x10);

	/**
	 * A tagged-data array of T values: the values in an hkArray at 0x10, freed through the allocator of the object at
	 * 0x20 (its destructor reads +0x18 of it). It adds no virtual function; 0x30 for every T by its own Havok sized delete.
	 */
	template <class T>
	class __declspec(novtable) BasicArrayImplementation :
		public hkDataArrayImpl  // 00
	{
	public:
		// members
		hkArrayBase<T> values;      // 10
		void*          unk20;       // 20
		std::uint8_t   unk28[0x8];  // 28
	};
	static_assert(sizeof(BasicArrayImplementation<std::uint8_t>) == 0x30);
	static_assert(sizeof(BasicArrayImplementation<float>) == 0x30);
	static_assert(sizeof(BasicArrayImplementation<char*>) == 0x30);
	static_assert(sizeof(BasicArrayImplementation<hkDataArrayImpl*>) == 0x30);
	static_assert(sizeof(BasicArrayImplementation<hkDataObjectImpl*>) == 0x30);

	/**
	 * A BasicArrayImplementation of the engine's. It adds no fields to BasicArrayImplementation<hkDataArrayImpl*>.
	 */
	struct __declspec(novtable) ArrayArrayImplementation :
		public BasicArrayImplementation<hkDataArrayImpl*>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ArrayArrayImplementation };
		static constexpr auto VTABLE{ VTABLE::ArrayArrayImplementation };
	};
	static_assert(sizeof(ArrayArrayImplementation) == 0x30);

	/**
	 * A BasicArrayImplementation of the engine's. It adds no fields to BasicArrayImplementation<std::uint8_t>.
	 */
	struct __declspec(novtable) ByteArrayImplementation :
		public BasicArrayImplementation<std::uint8_t>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ByteArrayImplementation };
		static constexpr auto VTABLE{ VTABLE::ByteArrayImplementation };
	};
	static_assert(sizeof(ByteArrayImplementation) == 0x30);

	/**
	 * A BasicArrayImplementation of the engine's. It adds no fields to BasicArrayImplementation<char*>.
	 */
	struct __declspec(novtable) CstringArrayImplementation :
		public BasicArrayImplementation<char*>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::CstringArrayImplementation };
		static constexpr auto VTABLE{ VTABLE::CstringArrayImplementation };
	};
	static_assert(sizeof(CstringArrayImplementation) == 0x30);

	/**
	 * A BasicArrayImplementation of the engine's. It adds no fields to BasicArrayImplementation<hkDataObjectImpl*>.
	 */
	struct __declspec(novtable) PointerArrayImplementation :
		public BasicArrayImplementation<hkDataObjectImpl*>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::PointerArrayImplementation };
		static constexpr auto VTABLE{ VTABLE::PointerArrayImplementation };
	};
	static_assert(sizeof(PointerArrayImplementation) == 0x30);

	/**
	 * A BasicArrayImplementation of the engine's. It adds no fields to BasicArrayImplementation<float>.
	 */
	struct __declspec(novtable) RealArrayImplementation :
		public BasicArrayImplementation<float>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::RealArrayImplementation };
		static constexpr auto VTABLE{ VTABLE::RealArrayImplementation };
	};
	static_assert(sizeof(RealArrayImplementation) == 0x30);

	/**
	 * A hkDataArrayImpl of the engine's. Its fields are not mapped.
	 */
	struct __declspec(novtable) ArrayOfTuplesImplementation :
		public hkDataArrayImpl  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ArrayOfTuplesImplementation };
		static constexpr auto VTABLE{ VTABLE::ArrayOfTuplesImplementation };

		// members
		std::uint8_t unk10[0x20];  // 10
	};
	static_assert(sizeof(ArrayOfTuplesImplementation) == 0x30);

	/**
	 * A hkDataArrayImpl of the engine's. Its fields are not mapped.
	 */
	struct __declspec(novtable) RealArrayView :
		public hkDataArrayImpl  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::RealArrayView };
		static constexpr auto VTABLE{ VTABLE::RealArrayView };

		// members
		std::uint8_t unk10[0x18];  // 10
	};
	static_assert(sizeof(RealArrayView) == 0x28);

	/**
	 * A hkDataArrayImpl of the engine's. Its fields are not mapped.
	 */
	struct __declspec(novtable) StructArrayImplementation :
		public hkDataArrayImpl  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::StructArrayImplementation };
		static constexpr auto VTABLE{ VTABLE::StructArrayImplementation };

		// members
		std::uint8_t unk10[0x30];  // 10
	};
	static_assert(sizeof(StructArrayImplementation) == 0x40);

	/**
	 * A hkDataArrayImpl of the engine's. Its fields are not mapped.
	 */
	struct __declspec(novtable) VariableIntArrayImplementation :
		public hkDataArrayImpl  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::VariableIntArrayImplementation };
		static constexpr auto VTABLE{ VTABLE::VariableIntArrayImplementation };

		// add
		virtual void Unk_27();  // 27

		// members
		std::uint8_t unk10[0x38];  // 10
	};
	static_assert(sizeof(VariableIntArrayImplementation) == 0x48);

	/**
	 * A hkDataArrayImpl of the engine's. Its fields are not mapped.
	 */
	struct __declspec(novtable) VecArrayImplementation :
		public hkDataArrayImpl  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::VecArrayImplementation };
		static constexpr auto VTABLE{ VTABLE::VecArrayImplementation };

		// members
		std::uint8_t unk10[0x20];  // 10
	};
	static_assert(sizeof(VecArrayImplementation) == 0x30);

	/**
	 * A hkDataArrayImpl of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hkDataArrayNative :
		public hkDataArrayImpl  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkDataArrayNative };
		static constexpr auto VTABLE{ VTABLE::hkDataArrayNative };

		// members
		std::uint8_t unk10[0x40];  // 10
	};
	static_assert(sizeof(hkDataArrayNative) == 0x50);

	/**
	 * A hkDataRefCounted of the engine's. It adds no fields to hkDataRefCounted.
	 */
	class __declspec(novtable) hkDataClassImpl :
		public hkDataRefCounted  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkDataClassImpl };
		static constexpr auto VTABLE{ VTABLE::hkDataClassImpl };

		// add
		virtual void Unk_01();  // 01
		virtual void Unk_02();  // 02
		virtual void Unk_03();  // 03
		virtual void Unk_04();  // 04
		virtual void Unk_05();  // 05
		virtual void Unk_06();  // 06
		virtual void Unk_07();  // 07
		virtual void Unk_08();  // 08
		virtual void Unk_09();  // 09
		virtual void Unk_0A();  // 0A
		virtual void Unk_0B();  // 0B
		virtual void Unk_0C();  // 0C
	};
	static_assert(sizeof(hkDataClassImpl) == 0x10);

	/**
	 * A hkDataClassImpl of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hkDataClassDict :
		public hkDataClassImpl  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkDataClassDict };
		static constexpr auto VTABLE{ VTABLE::hkDataClassDict };

		// members
		std::uint8_t unk10[0x50];  // 10
	};
	static_assert(sizeof(hkDataClassDict) == 0x60);

	/**
	 * A hkDataClassImpl of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hkDataClassNative :
		public hkDataClassImpl  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkDataClassNative };
		static constexpr auto VTABLE{ VTABLE::hkDataClassNative };

		// members
		std::uint8_t unk10[0x10];  // 10
	};
	static_assert(sizeof(hkDataClassNative) == 0x20);

	/**
	 * A hkDataRefCounted of the engine's. It adds no fields to hkDataRefCounted.
	 */
	class __declspec(novtable) hkDataObjectImpl :
		public hkDataRefCounted  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkDataObjectImpl };
		static constexpr auto VTABLE{ VTABLE::hkDataObjectImpl };

		// add
		virtual void Unk_01();  // 01
		virtual void Unk_02();  // 02
		virtual void Unk_03();  // 03
		virtual void Unk_04();  // 04
		virtual void Unk_05();  // 05
		virtual void Unk_06();  // 06
		virtual void Unk_07();  // 07
		virtual void Unk_08();  // 08
		virtual void Unk_09();  // 09
		virtual void Unk_0A();  // 0A
		virtual void Unk_0B();  // 0B
		virtual void Unk_0C();  // 0C
		virtual void Unk_0D();  // 0D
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
		virtual void Unk_1D();  // 1D
		virtual void Unk_1E();  // 1E
	};
	static_assert(sizeof(hkDataObjectImpl) == 0x10);

	/**
	 * A hkDataObjectImpl of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hkDataObjectDict :
		public hkDataObjectImpl  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkDataObjectDict };
		static constexpr auto VTABLE{ VTABLE::hkDataObjectDict };

		// members
		std::uint8_t unk10[0x20];  // 10
	};
	static_assert(sizeof(hkDataObjectDict) == 0x30);

	/**
	 * A hkDataObjectImpl of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hkDataObjectNative :
		public hkDataObjectImpl  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkDataObjectNative };
		static constexpr auto VTABLE{ VTABLE::hkDataObjectNative };

		// members
		std::uint8_t unk10[0x20];  // 10
	};
	static_assert(sizeof(hkDataObjectNative) == 0x30);

}
