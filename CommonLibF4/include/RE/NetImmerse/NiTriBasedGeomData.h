#pragma once

#include "RE/NetImmerse/NiGeometryData.h"

namespace RE
{
	/**
	 * A class of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) NiOBBRoot
	{
	public:
		static constexpr auto RTTI{ RTTI::NiOBBRoot };
		static constexpr auto VTABLE{ VTABLE::NiOBBRoot };

		// add
		virtual ~NiOBBRoot();   // 00
		virtual void Unk_01();  // 01
		virtual void Unk_02();  // 02
		virtual void Unk_03();  // 03

		// members
		std::uint8_t unk08[0x78];  // 08
	};
	static_assert(sizeof(NiOBBRoot) == 0x80);

	/**
	 * A NiGeometryData of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) NiTriBasedGeomData :
		public NiGeometryData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NiTriBasedGeomData };
		static constexpr auto VTABLE{ VTABLE::NiTriBasedGeomData };

		// override (NiGeometryData)
		const NiRTTI* GetRTTI() const override;  // 02

		// add
		virtual void Unk_2D();  // 2D
		virtual void Unk_2E();  // 2E
		virtual void Unk_2F();  // 2F
		virtual void Unk_30();  // 30

		// members
		std::uint8_t unk70[0x10];  // 70
	};
	static_assert(sizeof(NiTriBasedGeomData) == 0x80);

	/**
	 * A NiTriBasedGeomData of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) NiTriShapeData :
		public NiTriBasedGeomData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NiTriShapeData };
		static constexpr auto VTABLE{ VTABLE::NiTriShapeData };

		// members
		std::uint8_t unk80[0x10];  // 80
	};
	static_assert(sizeof(NiTriShapeData) == 0x90);

	/**
	 * A NiTriBasedGeomData of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) NiTriStripsData :
		public NiTriBasedGeomData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NiTriStripsData };
		static constexpr auto VTABLE{ VTABLE::NiTriStripsData };

		// members
		std::uint8_t unk80[0x20];  // 80
	};
	static_assert(sizeof(NiTriStripsData) == 0xA0);
}
