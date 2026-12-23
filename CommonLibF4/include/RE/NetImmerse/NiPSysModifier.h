#pragma once

#include "RE/NetImmerse/NiObject.h"

namespace RE
{
	/**
	 * A NiObject of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) NiPSysModifier :
		public NiObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NiPSysModifier };
		static constexpr auto VTABLE{ VTABLE::NiPSysModifier };

		// members
		std::uint8_t unk10[0x20];  // 10
	};
	static_assert(sizeof(NiPSysModifier) == 0x30);

	/**
	 * A NiPSysModifier of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) NiPSysSpawnModifier :
		public NiPSysModifier  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NiPSysSpawnModifier };
		static constexpr auto VTABLE{ VTABLE::NiPSysSpawnModifier };

		// members
		std::uint8_t unk30[0x20];  // 30
	};
	static_assert(sizeof(NiPSysSpawnModifier) == 0x50);

	/**
	 * A NiPSysModifier of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) BSPSysInheritVelocityModifier :
		public NiPSysModifier  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSPSysInheritVelocityModifier };
		static constexpr auto VTABLE{ VTABLE::BSPSysInheritVelocityModifier };
		static constexpr auto Ni_RTTI{ Ni_RTTI::BSPSysInheritVelocityModifier };

		// members
		std::uint8_t unk30[0x30];  // 30
	};
	static_assert(sizeof(BSPSysInheritVelocityModifier) == 0x60);

	/**
	 * A NiPSysModifier of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) BSPSysLODModifier :
		public NiPSysModifier  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSPSysLODModifier };
		static constexpr auto VTABLE{ VTABLE::BSPSysLODModifier };

		// members
		std::uint8_t unk30[0x10];  // 30
	};
	static_assert(sizeof(BSPSysLODModifier) == 0x40);

	/**
	 * A NiPSysModifier of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) BSPSysRecycleBoundModifier :
		public NiPSysModifier  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSPSysRecycleBoundModifier };
		static constexpr auto VTABLE{ VTABLE::BSPSysRecycleBoundModifier };

		// members
		std::uint8_t unk30[0x20];  // 30
	};
	static_assert(sizeof(BSPSysRecycleBoundModifier) == 0x50);

	/**
	 * A NiPSysModifier of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) BSPSysScaleModifier :
		public NiPSysModifier  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSPSysScaleModifier };
		static constexpr auto VTABLE{ VTABLE::BSPSysScaleModifier };

		// members
		std::uint8_t unk30[0x8];  // 30
	};
	static_assert(sizeof(BSPSysScaleModifier) == 0x38);

	/**
	 * A NiPSysModifier of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) BSPSysSimpleColorModifier :
		public NiPSysModifier  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSPSysSimpleColorModifier };
		static constexpr auto VTABLE{ VTABLE::BSPSysSimpleColorModifier };

		// members
		std::uint8_t unk30[0x50];  // 30
	};
	static_assert(sizeof(BSPSysSimpleColorModifier) == 0x80);

	/**
	 * A NiPSysModifier of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) BSPSysStripUpdateModifier :
		public NiPSysModifier  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSPSysStripUpdateModifier };
		static constexpr auto VTABLE{ VTABLE::BSPSysStripUpdateModifier };

		// members
		std::uint8_t unk30[0x8];  // 30
	};
	static_assert(sizeof(BSPSysStripUpdateModifier) == 0x38);

	/**
	 * A NiPSysModifier of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) BSPSysSubTexModifier :
		public NiPSysModifier  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSPSysSubTexModifier };
		static constexpr auto VTABLE{ VTABLE::BSPSysSubTexModifier };

		// members
		std::uint8_t unk30[0x20];  // 30
	};
	static_assert(sizeof(BSPSysSubTexModifier) == 0x50);

	/**
	 * A NiPSysModifier of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) BSParentVelocityModifier :
		public NiPSysModifier  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSParentVelocityModifier };
		static constexpr auto VTABLE{ VTABLE::BSParentVelocityModifier };

		// members
		std::uint8_t unk30[0x28];  // 30
	};
	static_assert(sizeof(BSParentVelocityModifier) == 0x58);

	/**
	 * A NiPSysModifier of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) BSWindModifier :
		public NiPSysModifier  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSWindModifier };
		static constexpr auto VTABLE{ VTABLE::BSWindModifier };

		// members
		std::uint8_t unk30[0x8];  // 30
	};
	static_assert(sizeof(BSWindModifier) == 0x38);

	/**
	 * A NiPSysModifier of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) NiPSysAgeDeathModifier :
		public NiPSysModifier  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NiPSysAgeDeathModifier };
		static constexpr auto VTABLE{ VTABLE::NiPSysAgeDeathModifier };

		// members
		std::uint8_t unk30[0x10];  // 30
	};
	static_assert(sizeof(NiPSysAgeDeathModifier) == 0x40);

	/**
	 * A NiPSysModifier of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) NiPSysFieldModifier :
		public NiPSysModifier  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NiPSysFieldModifier };
		static constexpr auto VTABLE{ VTABLE::NiPSysFieldModifier };

		// members
		std::uint8_t unk30[0x20];  // 30
	};
	static_assert(sizeof(NiPSysFieldModifier) == 0x50);

	/**
	 * A NiPSysFieldModifier of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) NiPSysAirFieldModifier :
		public NiPSysFieldModifier  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NiPSysAirFieldModifier };
		static constexpr auto VTABLE{ VTABLE::NiPSysAirFieldModifier };

		// members
		std::uint8_t unk50[0x38];  // 50
	};
	static_assert(sizeof(NiPSysAirFieldModifier) == 0x88);

	/**
	 * A NiPSysModifier of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) NiPSysBombModifier :
		public NiPSysModifier  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NiPSysBombModifier };
		static constexpr auto VTABLE{ VTABLE::NiPSysBombModifier };

		// members
		std::uint8_t unk30[0x28];  // 30
	};
	static_assert(sizeof(NiPSysBombModifier) == 0x58);

	/**
	 * A NiPSysModifier of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) NiPSysBoundUpdateModifier :
		public NiPSysModifier  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NiPSysBoundUpdateModifier };
		static constexpr auto VTABLE{ VTABLE::NiPSysBoundUpdateModifier };

		// members
		std::uint8_t unk30[0x10];  // 30
	};
	static_assert(sizeof(NiPSysBoundUpdateModifier) == 0x40);

	/**
	 * A NiPSysModifier of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) NiPSysColliderManager :
		public NiPSysModifier  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NiPSysColliderManager };
		static constexpr auto VTABLE{ VTABLE::NiPSysColliderManager };

		// members
		std::uint8_t unk30[0x8];  // 30
	};
	static_assert(sizeof(NiPSysColliderManager) == 0x38);

	/**
	 * A NiPSysModifier of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) NiPSysColorModifier :
		public NiPSysModifier  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NiPSysColorModifier };
		static constexpr auto VTABLE{ VTABLE::NiPSysColorModifier };

		// members
		std::uint8_t unk30[0x10];  // 30
	};
	static_assert(sizeof(NiPSysColorModifier) == 0x40);

	/**
	 * A NiPSysFieldModifier of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) NiPSysDragFieldModifier :
		public NiPSysFieldModifier  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NiPSysDragFieldModifier };
		static constexpr auto VTABLE{ VTABLE::NiPSysDragFieldModifier };

		// members
		std::uint8_t unk50[0x10];  // 50
	};
	static_assert(sizeof(NiPSysDragFieldModifier) == 0x60);

	/**
	 * A NiPSysModifier of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) NiPSysDragModifier :
		public NiPSysModifier  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NiPSysDragModifier };
		static constexpr auto VTABLE{ VTABLE::NiPSysDragModifier };

		// members
		std::uint8_t unk30[0x20];  // 30
	};
	static_assert(sizeof(NiPSysDragModifier) == 0x50);

	/**
	 * A NiPSysFieldModifier of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) NiPSysGravityFieldModifier :
		public NiPSysFieldModifier  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NiPSysGravityFieldModifier };
		static constexpr auto VTABLE{ VTABLE::NiPSysGravityFieldModifier };

		// members
		std::uint8_t unk50[0x18];  // 50
	};
	static_assert(sizeof(NiPSysGravityFieldModifier) == 0x68);

	/**
	 * A NiPSysModifier of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) NiPSysGravityModifier :
		public NiPSysModifier  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NiPSysGravityModifier };
		static constexpr auto VTABLE{ VTABLE::NiPSysGravityModifier };
		static constexpr auto Ni_RTTI{ Ni_RTTI::NiPSysGravityModifier };

		// members
		std::uint8_t unk30[0x30];  // 30
	};
	static_assert(sizeof(NiPSysGravityModifier) == 0x60);

	/**
	 * A NiPSysModifier of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) NiPSysGrowFadeModifier :
		public NiPSysModifier  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NiPSysGrowFadeModifier };
		static constexpr auto VTABLE{ VTABLE::NiPSysGrowFadeModifier };

		// members
		std::uint8_t unk30[0x18];  // 30
	};
	static_assert(sizeof(NiPSysGrowFadeModifier) == 0x48);

	/**
	 * A NiPSysModifier of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) NiPSysMeshUpdateModifier :
		public NiPSysModifier  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NiPSysMeshUpdateModifier };
		static constexpr auto VTABLE{ VTABLE::NiPSysMeshUpdateModifier };
		static constexpr auto Ni_RTTI{ Ni_RTTI::NiPSysMeshUpdateModifier };

		// members
		std::uint8_t unk30[0x18];  // 30
	};
	static_assert(sizeof(NiPSysMeshUpdateModifier) == 0x48);

	/**
	 * A NiPSysModifier of the engine's. It adds no fields to NiPSysModifier.
	 */
	class __declspec(novtable) NiPSysPositionModifier :
		public NiPSysModifier  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NiPSysPositionModifier };
		static constexpr auto VTABLE{ VTABLE::NiPSysPositionModifier };
	};
	static_assert(sizeof(NiPSysPositionModifier) == 0x30);

	/**
	 * A NiPSysFieldModifier of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) NiPSysRadialFieldModifier :
		public NiPSysFieldModifier  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NiPSysRadialFieldModifier };
		static constexpr auto VTABLE{ VTABLE::NiPSysRadialFieldModifier };

		// members
		std::uint8_t unk50[0x8];  // 50
	};
	static_assert(sizeof(NiPSysRadialFieldModifier) == 0x58);

	/**
	 * A NiPSysModifier of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) NiPSysRotationModifier :
		public NiPSysModifier  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NiPSysRotationModifier };
		static constexpr auto VTABLE{ VTABLE::NiPSysRotationModifier };

		// members
		std::uint8_t unk30[0x20];  // 30
	};
	static_assert(sizeof(NiPSysRotationModifier) == 0x50);

	/**
	 * A NiPSysFieldModifier of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) NiPSysTurbulenceFieldModifier :
		public NiPSysFieldModifier  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NiPSysTurbulenceFieldModifier };
		static constexpr auto VTABLE{ VTABLE::NiPSysTurbulenceFieldModifier };

		// members
		std::uint8_t unk50[0x10];  // 50
	};
	static_assert(sizeof(NiPSysTurbulenceFieldModifier) == 0x60);

	/**
	 * A NiPSysFieldModifier of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) NiPSysVortexFieldModifier :
		public NiPSysFieldModifier  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NiPSysVortexFieldModifier };
		static constexpr auto VTABLE{ VTABLE::NiPSysVortexFieldModifier };

		// members
		std::uint8_t unk50[0x10];  // 50
	};
	static_assert(sizeof(NiPSysVortexFieldModifier) == 0x60);

	/**
	 * A NiPSysMeshUpdateModifier of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) BSPSysHavokUpdateModifier :
		public NiPSysMeshUpdateModifier  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSPSysHavokUpdateModifier };
		static constexpr auto VTABLE{ VTABLE::BSPSysHavokUpdateModifier };

		class ICollisionObjectHandler;
		static constexpr auto Ni_RTTI{ Ni_RTTI::BSPSysHavokUpdateModifier };

		// members
		std::uint8_t unk48[0x10];  // 48
	};
	static_assert(sizeof(BSPSysHavokUpdateModifier) == 0x58);

	/**
	 * A class of the engine's.
	 */
	class __declspec(novtable) BSPSysHavokUpdateModifier::ICollisionObjectHandler
	{
	public:
		static constexpr auto RTTI{ RTTI::BSPSysHavokUpdateModifier__ICollisionObjectHandler };
		static constexpr auto VTABLE{ VTABLE::BSPSysHavokUpdateModifier__ICollisionObjectHandler };

		// add
		virtual ~ICollisionObjectHandler();  // 00
		virtual void Unk_01();               // 01
		virtual void Unk_02();               // 02
	};
	static_assert(sizeof(BSPSysHavokUpdateModifier::ICollisionObjectHandler) == 0x8);

	/**
	 * A NiPSysModifier of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) NiPSysEmitter :
		public NiPSysModifier  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NiPSysEmitter };
		static constexpr auto VTABLE{ VTABLE::NiPSysEmitter };
		static constexpr auto Ni_RTTI{ Ni_RTTI::NiPSysEmitter };

		// members
		std::uint8_t unk30[0x40];  // 30
	};
	static_assert(sizeof(NiPSysEmitter) == 0x70);

	/**
	 * A NiPSysEmitter of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) NiPSysVolumeEmitter :
		public NiPSysEmitter  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NiPSysVolumeEmitter };
		static constexpr auto VTABLE{ VTABLE::NiPSysVolumeEmitter };
		static constexpr auto Ni_RTTI{ Ni_RTTI::NiPSysVolumeEmitter };

		// members
		std::uint8_t unk70[0x8];  // 70
	};
	static_assert(sizeof(NiPSysVolumeEmitter) == 0x78);

	/**
	 * A NiPSysVolumeEmitter of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) BSPSysArrayEmitter :
		public NiPSysVolumeEmitter  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSPSysArrayEmitter };
		static constexpr auto VTABLE{ VTABLE::BSPSysArrayEmitter };
		static constexpr auto Ni_RTTI{ Ni_RTTI::BSPSysArrayEmitter };

		// members
		std::uint8_t unk78[0x20];  // 78
	};
	static_assert(sizeof(BSPSysArrayEmitter) == 0x98);

	/**
	 * A NiPSysVolumeEmitter of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) NiPSysBoxEmitter :
		public NiPSysVolumeEmitter  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NiPSysBoxEmitter };
		static constexpr auto VTABLE{ VTABLE::NiPSysBoxEmitter };

		// members
		std::uint8_t unk78[0x10];  // 78
	};
	static_assert(sizeof(NiPSysBoxEmitter) == 0x88);

	/**
	 * A NiPSysVolumeEmitter of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) NiPSysCylinderEmitter :
		public NiPSysVolumeEmitter  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NiPSysCylinderEmitter };
		static constexpr auto VTABLE{ VTABLE::NiPSysCylinderEmitter };

		// members
		std::uint8_t unk78[0x8];  // 78
	};
	static_assert(sizeof(NiPSysCylinderEmitter) == 0x80);

	/**
	 * A NiPSysEmitter of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) NiPSysMeshEmitter :
		public NiPSysEmitter  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NiPSysMeshEmitter };
		static constexpr auto VTABLE{ VTABLE::NiPSysMeshEmitter };
		static constexpr auto Ni_RTTI{ Ni_RTTI::NiPSysMeshEmitter };

		// members
		std::uint8_t unk70[0x90];  // 70
	};
	static_assert(sizeof(NiPSysMeshEmitter) == 0x100);

	/**
	 * A NiPSysVolumeEmitter of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) NiPSysSphereEmitter :
		public NiPSysVolumeEmitter  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NiPSysSphereEmitter };
		static constexpr auto VTABLE{ VTABLE::NiPSysSphereEmitter };

		// members
		std::uint8_t unk78[0x8];  // 78
	};
	static_assert(sizeof(NiPSysSphereEmitter) == 0x80);
}
