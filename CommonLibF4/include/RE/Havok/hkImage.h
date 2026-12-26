#pragma once

#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's. It adds no fields to hkReferencedObject.
	 */
	class __declspec(novtable) hkImage :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkImage };
		static constexpr auto VTABLE{ VTABLE::hkImage };

		struct Descriptor;

		// add
		virtual void  GetDescriptor(Descriptor& a_imageInfoOut) const;  // 04
		virtual void* AccessData();                                     // 05
	};
	static_assert(sizeof(hkImage) == 0x10);

	/**
	 * Havok's hkImage that keeps its pixels in memory. 0x38 on every runtime (allocation); 41 slots on all four (the
	 * vtable of 1.10.984/1.11.240 has no null after it, so the next function table looks like more slots).
	 */
	class __declspec(novtable) hkDefaultImage :
		public hkImage  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkDefaultImage };
		static constexpr auto VTABLE{ VTABLE::hkDefaultImage };

		// add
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
		virtual void Unk_27();  // 27
		virtual void Unk_28();  // 28

		// members
		std::uint8_t unk10[0x28];  // 10
	};
	static_assert(sizeof(hkDefaultImage) == 0x38);
}
