#pragma once

namespace RE
{
	/**
	 * A class of the engine's.
	 */
	class __declspec(novtable) NiAllocator
	{
	public:
		static constexpr auto RTTI{ RTTI::NiAllocator };
		static constexpr auto VTABLE{ VTABLE::NiAllocator };

		// add
		virtual ~NiAllocator();  // 00
		virtual void Unk_01();   // 01
		virtual void Unk_02();   // 02
		virtual void Unk_03();   // 03
		virtual void Unk_04();   // 04
		virtual void Unk_05();   // 05
		virtual void Unk_06();   // 06
		virtual void Unk_07();   // 07
		virtual void Unk_08();   // 08
		virtual void Unk_09();   // 09
	};
	static_assert(sizeof(NiAllocator) == 0x8);

	/**
	 * A NiAllocator of the engine's. It adds no fields to NiAllocator.
	 */
	class __declspec(novtable) BSNiAllocator :
		public NiAllocator  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSNiAllocator };
		static constexpr auto VTABLE{ VTABLE::BSNiAllocator };
	};
	static_assert(sizeof(BSNiAllocator) == 0x8);

	/**
	 * A NiAllocator of the engine's. It adds no fields to NiAllocator.
	 */
	class __declspec(novtable) NiStandardAllocator :
		public NiAllocator  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NiStandardAllocator };
		static constexpr auto VTABLE{ VTABLE::NiStandardAllocator };
	};
	static_assert(sizeof(NiStandardAllocator) == 0x8);
}
