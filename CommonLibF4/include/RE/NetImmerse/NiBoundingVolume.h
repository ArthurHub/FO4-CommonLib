#pragma once

#include "RE/NetImmerse/NiPlane.h"
#include "RE/NetImmerse/NiPoint.h"
#include "RE/NetImmerse/NiTArray.h"

namespace RE
{
	/**
	 * A class of the engine's.
	 */
	class __declspec(novtable) NiBoundingVolume
	{
	public:
		static constexpr auto RTTI{ RTTI::NiBoundingVolume };
		static constexpr auto VTABLE{ VTABLE::NiBoundingVolume };

		// add
		virtual void LoadBinary(NiStream& a_stream);                     // 00
		virtual void SaveBinary();                                       // 01 - PDB: NiBoundingVolume::SaveBinary(NiStream&)
		virtual ~NiBoundingVolume();                                     // 02
		virtual void Unk_03();                                           // 03
		virtual void Unk_04();                                           // 04
		virtual void UpdateWorldData();                                  // 05 - PDB: NiBoxBV::UpdateWorldData(NiBoundingVolume&,NiTransform&)
		virtual void Create();                                           // 06 - PDB: NiCapsuleBV::Create(void)
		virtual void Clone();                                            // 07 - PDB: NiBoxBV::Clone(void)
		virtual void Unk_08();                                           // 08
		virtual bool operator==(const NiBoundingVolume& a_other) const;  // 09
		virtual bool operator!=(const NiBoundingVolume& a_other) const;  // 0A
	};
	static_assert(sizeof(NiBoundingVolume) == 0x8);

	/**
	 * A NiBoundingVolume of the engine's.
	 */
	class __declspec(novtable) NiBoxBV :
		public NiBoundingVolume  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NiBoxBV };
		static constexpr auto VTABLE{ VTABLE::NiBoxBV };

		// members
		NiPoint3 center;      // 08
		NiPoint3 axes[3];     // 14
		float    extents[3];  // 38
	};
	static_assert(sizeof(NiBoxBV) == 0x48);

	/**
	 * A NiBoundingVolume of the engine's.
	 */
	class __declspec(novtable) NiCapsuleBV :
		public NiBoundingVolume  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NiCapsuleBV };
		static constexpr auto VTABLE{ VTABLE::NiCapsuleBV };

		// members
		NiPoint3 center;     // 08
		NiPoint3 axis;       // 14
		float    extent;     // 20
		NiPoint3 start;      // 24 - of the segment center - axis * extent to center + axis * extent
		NiPoint3 direction;  // 30 - to its end, not of length 1
		float    radius;     // 3C
	};
	static_assert(sizeof(NiCapsuleBV) == 0x40);

	/**
	 * A NiBoundingVolume of the engine's.
	 */
	class __declspec(novtable) NiHalfSpaceBV :
		public NiBoundingVolume  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NiHalfSpaceBV };
		static constexpr auto VTABLE{ VTABLE::NiHalfSpaceBV };

		// members
		NiPlane  plane;   // 08
		NiPoint3 center;  // 18
	};
	static_assert(sizeof(NiHalfSpaceBV) == 0x28);

	/**
	 * A NiBoundingVolume of the engine's.
	 */
	class __declspec(novtable) NiSphereBV :
		public NiBoundingVolume  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NiSphereBV };
		static constexpr auto VTABLE{ VTABLE::NiSphereBV };

		// members
		NiPoint3 center;  // 08
		float    radius;  // 14
	};
	static_assert(sizeof(NiSphereBV) == 0x18);

	/**
	 * A NiBoundingVolume of the engine's.
	 */
	class __declspec(novtable) NiUnionBV :
		public NiBoundingVolume  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NiUnionBV };
		static constexpr auto VTABLE{ VTABLE::NiUnionBV };

		// members
		NiTPrimitiveArray<NiBoundingVolume*> volumes;               // 08
		std::uint32_t                        whichObjectIntersect;  // 20
	};
	static_assert(sizeof(NiUnionBV) == 0x28);
}
