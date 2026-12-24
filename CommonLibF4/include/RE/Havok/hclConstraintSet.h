#pragma once

#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hclConstraintSet :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hclConstraintSet };
		static constexpr auto VTABLE{ VTABLE::hclConstraintSet };

		// add
		virtual void CreateInstanceData();    // 04 - PDB: hclAntiPinchConstraintSet::createInstanceData(hclSimClothInstance*)
		virtual void Unk_05();                // 05
		virtual void Unk_06();                // 06
		virtual void GetBufferUsage();        // 07 - PDB: hclAntiPinchConstraintSet::getBufferUsage(hclBufferUsageTracker&)
		virtual void GetTransformSetUsage();  // 08 - PDB: hclBonePlanesConstraintSet::getTransformSetUsage(hclTransformSetUsageTracker&)
		virtual void Apply();                 // 09 - PDB: hclAntiPinchConstraintSet::apply(hclSimClothInstance*,hclClothInstance*,int,float,bool)

		// members
		std::uint8_t unk10[0x10];  // 10
	};
	static_assert(sizeof(hclConstraintSet) == 0x20);

	/**
	 * A hclConstraintSet of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hclAntiPinchConstraintSet :
		public hclConstraintSet  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hclAntiPinchConstraintSet };
		static constexpr auto VTABLE{ VTABLE::hclAntiPinchConstraintSet };

		// members
		std::uint8_t unk20[0x20];  // 20
	};
	static_assert(sizeof(hclAntiPinchConstraintSet) == 0x40);

	/**
	 * A hclConstraintSet of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hclBendLinkConstraintSet :
		public hclConstraintSet  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hclBendLinkConstraintSet };
		static constexpr auto VTABLE{ VTABLE::hclBendLinkConstraintSet };

		// members
		std::uint8_t unk20[0x10];  // 20
	};
	static_assert(sizeof(hclBendLinkConstraintSet) == 0x30);

	/**
	 * A hclConstraintSet of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hclBendLinkConstraintSetMx :
		public hclConstraintSet  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hclBendLinkConstraintSetMx };
		static constexpr auto VTABLE{ VTABLE::hclBendLinkConstraintSetMx };

		// members
		std::uint8_t unk20[0x20];  // 20
	};
	static_assert(sizeof(hclBendLinkConstraintSetMx) == 0x40);

	/**
	 * A hclConstraintSet of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hclBendStiffnessConstraintSet :
		public hclConstraintSet  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hclBendStiffnessConstraintSet };
		static constexpr auto VTABLE{ VTABLE::hclBendStiffnessConstraintSet };

		// members
		std::uint8_t unk20[0x18];  // 20
	};
	static_assert(sizeof(hclBendStiffnessConstraintSet) == 0x38);

	/**
	 * A hclConstraintSet of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hclBendStiffnessConstraintSetMx :
		public hclConstraintSet  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hclBendStiffnessConstraintSetMx };
		static constexpr auto VTABLE{ VTABLE::hclBendStiffnessConstraintSetMx };

		// members
		std::uint8_t unk20[0x28];  // 20
	};
	static_assert(sizeof(hclBendStiffnessConstraintSetMx) == 0x48);

	/**
	 * A hclConstraintSet of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hclBonePlanesConstraintSet :
		public hclConstraintSet  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hclBonePlanesConstraintSet };
		static constexpr auto VTABLE{ VTABLE::hclBonePlanesConstraintSet };

		// members
		std::uint8_t unk20[0x18];  // 20
	};
	static_assert(sizeof(hclBonePlanesConstraintSet) == 0x38);

	/**
	 * A hclConstraintSet of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hclCompressibleLinkConstraintSet :
		public hclConstraintSet  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hclCompressibleLinkConstraintSet };
		static constexpr auto VTABLE{ VTABLE::hclCompressibleLinkConstraintSet };

		// members
		std::uint8_t unk20[0x10];  // 20
	};
	static_assert(sizeof(hclCompressibleLinkConstraintSet) == 0x30);

	/**
	 * A hclConstraintSet of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hclCompressibleLinkConstraintSetMx :
		public hclConstraintSet  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hclCompressibleLinkConstraintSetMx };
		static constexpr auto VTABLE{ VTABLE::hclCompressibleLinkConstraintSetMx };

		// members
		std::uint8_t unk20[0x20];  // 20
	};
	static_assert(sizeof(hclCompressibleLinkConstraintSetMx) == 0x40);

	/**
	 * A hclConstraintSet of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hclLocalRangeConstraintSet :
		public hclConstraintSet  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hclLocalRangeConstraintSet };
		static constexpr auto VTABLE{ VTABLE::hclLocalRangeConstraintSet };

		// members
		std::uint8_t unk20[0x20];  // 20
	};
	static_assert(sizeof(hclLocalRangeConstraintSet) == 0x40);

	/**
	 * A hclConstraintSet of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hclStandardLinkConstraintSet :
		public hclConstraintSet  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hclStandardLinkConstraintSet };
		static constexpr auto VTABLE{ VTABLE::hclStandardLinkConstraintSet };

		// members
		std::uint8_t unk20[0x10];  // 20
	};
	static_assert(sizeof(hclStandardLinkConstraintSet) == 0x30);

	/**
	 * A hclConstraintSet of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hclStandardLinkConstraintSetMx :
		public hclConstraintSet  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hclStandardLinkConstraintSetMx };
		static constexpr auto VTABLE{ VTABLE::hclStandardLinkConstraintSetMx };

		// members
		std::uint8_t unk20[0x20];  // 20
	};
	static_assert(sizeof(hclStandardLinkConstraintSetMx) == 0x40);

	/**
	 * A hclConstraintSet of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hclStretchLinkConstraintSet :
		public hclConstraintSet  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hclStretchLinkConstraintSet };
		static constexpr auto VTABLE{ VTABLE::hclStretchLinkConstraintSet };

		// members
		std::uint8_t unk20[0x10];  // 20
	};
	static_assert(sizeof(hclStretchLinkConstraintSet) == 0x30);

	/**
	 * A hclConstraintSet of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hclStretchLinkConstraintSetMx :
		public hclConstraintSet  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hclStretchLinkConstraintSetMx };
		static constexpr auto VTABLE{ VTABLE::hclStretchLinkConstraintSetMx };

		// members
		std::uint8_t unk20[0x20];  // 20
	};
	static_assert(sizeof(hclStretchLinkConstraintSetMx) == 0x40);

	/**
	 * A hclConstraintSet of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hclTransitionConstraintSet :
		public hclConstraintSet  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hclTransitionConstraintSet };
		static constexpr auto VTABLE{ VTABLE::hclTransitionConstraintSet };

		// members
		std::uint8_t unk20[0x28];  // 20
	};
	static_assert(sizeof(hclTransitionConstraintSet) == 0x48);

	/**
	 * A hclConstraintSet of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hclVolumeConstraint :
		public hclConstraintSet  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hclVolumeConstraint };
		static constexpr auto VTABLE{ VTABLE::hclVolumeConstraint };

		// members
		std::uint8_t unk20[0x20];  // 20
	};
	static_assert(sizeof(hclVolumeConstraint) == 0x40);

	/**
	 * A hclConstraintSet of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hclVolumeConstraintMx :
		public hclConstraintSet  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hclVolumeConstraintMx };
		static constexpr auto VTABLE{ VTABLE::hclVolumeConstraintMx };

		// members
		std::uint8_t unk20[0x40];  // 20
	};
	static_assert(sizeof(hclVolumeConstraintMx) == 0x60);
}
