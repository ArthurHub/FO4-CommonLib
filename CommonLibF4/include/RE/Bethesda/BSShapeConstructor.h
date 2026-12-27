#pragma once

namespace RE
{
	/**
	 * A class of the engine's.
	 */
	class __declspec(novtable) BSShapeConstructor
	{
	public:
		static constexpr auto RTTI{ RTTI::BSShapeConstructor };
		static constexpr auto VTABLE{ VTABLE::BSShapeConstructor };

		// add
		virtual ~BSShapeConstructor();      // 00
		virtual void CreateTriangleData();  // 01 - PDB: BSBoxConstructor::CreateTriangleData(BSScrapArray<NiPoint3>&,BSScrapArray<NiColorA>&,BSScrapArray<ushort>&)
		virtual void CreateWireData();      // 02 - PDB: BSShapeConstructor::CreateWireData(BSScrapArray<NiPoint3>&,BSScrapArray<NiColorA>&,BSScrapArray<uchar>&)
	};
	static_assert(sizeof(BSShapeConstructor) == 0x8);

	/**
	 * A BSShapeConstructor of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) BSBoxConstructor :
		public BSShapeConstructor  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSBoxConstructor };
		static constexpr auto VTABLE{ VTABLE::BSBoxConstructor };

		// members
		std::uint8_t unk08[0x10];  // 08
	};
	static_assert(sizeof(BSBoxConstructor) == 0x18);

	/**
	 * A BSShapeConstructor of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) BSCapsuleConstructor :
		public BSShapeConstructor  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSCapsuleConstructor };
		static constexpr auto VTABLE{ VTABLE::BSCapsuleConstructor };

		// members
		std::uint8_t unk08[0x10];  // 08
	};
	static_assert(sizeof(BSCapsuleConstructor) == 0x18);

	/**
	 * A BSShapeConstructor of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) BSCircleConstructor :
		public BSShapeConstructor  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSCircleConstructor };
		static constexpr auto VTABLE{ VTABLE::BSCircleConstructor };

		// members
		std::uint8_t unk08[0x8];  // 08
	};
	static_assert(sizeof(BSCircleConstructor) == 0x10);

	/**
	 * A BSShapeConstructor of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) BSCylinderConstructor :
		public BSShapeConstructor  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSCylinderConstructor };
		static constexpr auto VTABLE{ VTABLE::BSCylinderConstructor };

		// members
		std::uint8_t unk08[0x18];  // 08
	};
	static_assert(sizeof(BSCylinderConstructor) == 0x20);

	/**
	 * A BSShapeConstructor of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) BSDiskConstructor :
		public BSShapeConstructor  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSDiskConstructor };
		static constexpr auto VTABLE{ VTABLE::BSDiskConstructor };

		// members
		std::uint8_t unk08[0x10];  // 08
	};
	static_assert(sizeof(BSDiskConstructor) == 0x18);

	/**
	 * A BSShapeConstructor of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) BSFlatQuadConstructor :
		public BSShapeConstructor  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSFlatQuadConstructor };
		static constexpr auto VTABLE{ VTABLE::BSFlatQuadConstructor };

		// members
		std::uint8_t unk08[0x8];  // 08
	};
	static_assert(sizeof(BSFlatQuadConstructor) == 0x10);

	/**
	 * A BSShapeConstructor of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) BSOrientedBoxConstructor :
		public BSShapeConstructor  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSOrientedBoxConstructor };
		static constexpr auto VTABLE{ VTABLE::BSOrientedBoxConstructor };

		// members
		std::uint8_t unk08[0x20];  // 08
	};
	static_assert(sizeof(BSOrientedBoxConstructor) == 0x28);

	/**
	 * A BSShapeConstructor of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) BSRingConstructor :
		public BSShapeConstructor  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSRingConstructor };
		static constexpr auto VTABLE{ VTABLE::BSRingConstructor };

		// members
		std::uint8_t unk08[0x10];  // 08
	};
	static_assert(sizeof(BSRingConstructor) == 0x18);

	/**
	 * A BSShapeConstructor of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) BSSphereConstructor :
		public BSShapeConstructor  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSSphereConstructor };
		static constexpr auto VTABLE{ VTABLE::BSSphereConstructor };

		// members
		std::uint8_t unk08[0x8];  // 08
	};
	static_assert(sizeof(BSSphereConstructor) == 0x10);

	/**
	 * A BSShapeConstructor of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) BSArrowConstructor :
		public BSShapeConstructor  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSArrowConstructor };
		static constexpr auto VTABLE{ VTABLE::BSArrowConstructor };

		// override (BSShapeConstructor)
		~BSArrowConstructor() override;      // 00
		void CreateTriangleData() override;  // 01

		// members
		std::uint8_t unk08[0x10];  // 08
	};
	static_assert(sizeof(BSArrowConstructor) == 0x18);
}
