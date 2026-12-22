#pragma once

#include "RE/NetImmerse/NiAVObject.h"

namespace RE
{
	/**
	 * Gamebryo's geometry, which the game still loads beside BSGeometry. Its fields are not mapped.
	 */
	class __declspec(novtable) NiGeometry :
		public NiAVObject  // 000
	{
	public:
		static constexpr auto RTTI{ RTTI::NiGeometry };
		static constexpr auto VTABLE{ VTABLE::NiGeometry };
		static constexpr auto Ni_RTTI{ Ni_RTTI::NiGeometry };

		// members
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
		std::uint8_t pad120[0x40];  // 120 - NiAVObject's FO4VR fields
#endif
		std::uint64_t unk120[6];  // 120, VR 160 - the constructor clears all six
	};
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
	static_assert(sizeof(NiGeometry) == 0x190);
#else
	static_assert(sizeof(NiGeometry) == 0x150);
#endif

	class __declspec(novtable) NiTriBasedGeom :
		public NiGeometry  // 000
	{
	public:
		static constexpr auto RTTI{ RTTI::NiTriBasedGeom };
		static constexpr auto VTABLE{ VTABLE::NiTriBasedGeom };
		static constexpr auto Ni_RTTI{ Ni_RTTI::NiTriBasedGeom };
	};
	static_assert(sizeof(NiTriBasedGeom) == sizeof(NiGeometry));

	class __declspec(novtable) NiTriShape :
		public NiTriBasedGeom  // 000
	{
	public:
		static constexpr auto RTTI{ RTTI::NiTriShape };
		static constexpr auto VTABLE{ VTABLE::NiTriShape };
		static constexpr auto Ni_RTTI{ Ni_RTTI::NiTriShape };
	};
	static_assert(sizeof(NiTriShape) == sizeof(NiGeometry));

	class __declspec(novtable) NiTriStrips :
		public NiTriBasedGeom  // 000
	{
	public:
		static constexpr auto RTTI{ RTTI::NiTriStrips };
		static constexpr auto VTABLE{ VTABLE::NiTriStrips };
		static constexpr auto Ni_RTTI{ Ni_RTTI::NiTriStrips };
	};
	static_assert(sizeof(NiTriStrips) == sizeof(NiGeometry));

	/**
	 * A NiTriShape of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) BSSegmentedTriShape :
		public NiTriShape  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSSegmentedTriShape };
		static constexpr auto VTABLE{ VTABLE::BSSegmentedTriShape };

		// members
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
		std::uint8_t unk190[0x50];  // VR 190
#else
		std::uint8_t unk150[0x40];  // 150
#endif
	};
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
	static_assert(sizeof(BSSegmentedTriShape) == 0x1E0);
#else
	static_assert(sizeof(BSSegmentedTriShape) == 0x190);
#endif

	/**
	 * A NiTriShape of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) BSLODTriShape :
		public NiTriShape  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSLODTriShape };
		static constexpr auto VTABLE{ VTABLE::BSLODTriShape };

		// members
		std::uint8_t unk150[0x10];  // 150 (VR 190)
	};
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
	static_assert(sizeof(BSLODTriShape) == 0x1A0);
#else
	static_assert(sizeof(BSLODTriShape) == 0x160);
#endif
}
