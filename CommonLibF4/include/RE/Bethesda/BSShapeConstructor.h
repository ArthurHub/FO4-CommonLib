#pragma once

#include "RE/NetImmerse/NiPoint.h"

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
	 * A BSShapeConstructor of the engine's.
	 */
	class __declspec(novtable) BSBoxConstructor :
		public BSShapeConstructor  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSBoxConstructor };
		static constexpr auto VTABLE{ VTABLE::BSBoxConstructor };

		// members
		NiPoint3 extents;  // 08 - the whole lengths of the sides
	};
	static_assert(sizeof(BSBoxConstructor) == 0x18);

	/**
	 * A BSShapeConstructor of the engine's.
	 */
	class __declspec(novtable) BSCapsuleConstructor :
		public BSShapeConstructor  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSCapsuleConstructor };
		static constexpr auto VTABLE{ VTABLE::BSCapsuleConstructor };

		// members
		float         radius;  // 08
		float         height;  // 0C - with the round ends
		std::uint32_t slices;  // 10
	};
	static_assert(sizeof(BSCapsuleConstructor) == 0x18);

	/**
	 * A BSShapeConstructor of the engine's.
	 */
	class __declspec(novtable) BSCircleConstructor :
		public BSShapeConstructor  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSCircleConstructor };
		static constexpr auto VTABLE{ VTABLE::BSCircleConstructor };

		// members
		float         radius;  // 08
		std::uint32_t slices;  // 0C
	};
	static_assert(sizeof(BSCircleConstructor) == 0x10);

	/**
	 * A BSShapeConstructor of the engine's.
	 */
	class __declspec(novtable) BSCylinderConstructor :
		public BSShapeConstructor  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSCylinderConstructor };
		static constexpr auto VTABLE{ VTABLE::BSCylinderConstructor };

		// members
		float         topRadius;     // 08
		float         bottomRadius;  // 0C
		float         height;        // 10
		std::uint32_t slices;        // 14
		bool          tube;          // 18 - open at both ends
	};
	static_assert(sizeof(BSCylinderConstructor) == 0x20);

	/**
	 * A BSShapeConstructor of the engine's.
	 */
	class __declspec(novtable) BSDiskConstructor :
		public BSShapeConstructor  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSDiskConstructor };
		static constexpr auto VTABLE{ VTABLE::BSDiskConstructor };

		// members
		float         radius;      // 08
		float         startAngle;  // 0C
		float         endAngle;    // 10
		std::uint32_t slices;      // 14 - of the whole circle
	};
	static_assert(sizeof(BSDiskConstructor) == 0x18);

	/**
	 * A BSShapeConstructor of the engine's.
	 */
	class __declspec(novtable) BSFlatQuadConstructor :
		public BSShapeConstructor  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSFlatQuadConstructor };
		static constexpr auto VTABLE{ VTABLE::BSFlatQuadConstructor };

		// members
		float length;  // 08 - along Y
		float width;   // 0C - along X
	};
	static_assert(sizeof(BSFlatQuadConstructor) == 0x10);

	/**
	 * A BSShapeConstructor of the engine's.
	 */
	class __declspec(novtable) BSOrientedBoxConstructor :
		public BSShapeConstructor  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSOrientedBoxConstructor };
		static constexpr auto VTABLE{ VTABLE::BSOrientedBoxConstructor };

		// members
		NiPoint3 start;      // 08
		NiPoint3 end;        // 14
		float    halfWidth;  // 20
		float    height;     // 24 - up from the line between the two ends
	};
	static_assert(sizeof(BSOrientedBoxConstructor) == 0x28);

	/**
	 * A BSShapeConstructor of the engine's.
	 */
	class __declspec(novtable) BSRingConstructor :
		public BSShapeConstructor  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSRingConstructor };
		static constexpr auto VTABLE{ VTABLE::BSRingConstructor };

		// members
		float         outerRadius;  // 08
		float         innerRadius;  // 0C
		std::uint32_t slices;       // 10
	};
	static_assert(sizeof(BSRingConstructor) == 0x18);

	/**
	 * A BSShapeConstructor of the engine's.
	 */
	class __declspec(novtable) BSSphereConstructor :
		public BSShapeConstructor  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSSphereConstructor };
		static constexpr auto VTABLE{ VTABLE::BSSphereConstructor };

		// members
		float         radius;      // 08
		std::uint32_t iterations;  // 0C - 0 lets the radius choose
	};
	static_assert(sizeof(BSSphereConstructor) == 0x10);

	/**
	 * A BSShapeConstructor of the engine's.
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
		float    size;    // 08 - the shaft's thickness; the head is five times as long
		NiPoint3 vector;  // 0C - from the start to the tip
	};
	static_assert(sizeof(BSArrowConstructor) == 0x18);
}
